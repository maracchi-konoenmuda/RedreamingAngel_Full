/* filmed.c: has ffmpeg fetch frames of the rehearsal video on a thread of its own, and keeps them.
 * In:     the video, and which of its frames are wanted
 * Out:    each of them, as brightness and color
 * Test:   tests/2_wish/test_pictures.c */
#include "filmed.h"
#include "dance_text.h"
#include "memory.h"
#include "run.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>

static struct filmed kept;
static struct { wchar_t command[2048], log[MAX_PATH]; bool right; char why[REASON_ROOM]; HANDLE thread; } fetches = { .right = true };

static size_t frame_bytes(const struct filmed *f) { return (size_t)f->wide * f->high * 3 / 2; }

static DWORD WINAPI fetch(void *none)
{
    struct program p;
    (void)none;
    if (!(fetches.right = program_start(&p, fetches.command, fetches.log, FROM_IT, fetches.why))) return 0;
    const size_t wanted = frame_bytes(&kept) * kept.count, got = fread(kept.bytes, 1, wanted, p.pipe);
    fetches.right = program_end(&p, fetches.why) && (got == wanted || refuse(fetches.why, "the video has not all frames from %d on, %d of them.", kept.first, kept.count * kept.each));
    WIN32_FILE_ATTRIBUTE_DATA about;
    if (GetFileAttributesExW(fetches.log, GetFileExInfoStandard, &about) && !about.nFileSizeLow && !about.nFileSizeHigh) DeleteFileW(fetches.log);
    return 0;
}

static void finish(void)
{
    if (!fetches.thread) return;
    WaitForSingleObject(fetches.thread, INFINITE);
    CloseHandle(fetches.thread);
    fetches.thread = NULL;
}

void filmed_begin(const wchar_t *video, const wchar_t *log, int first, int count, int each, int wide, int high)
{
    const bool runs = fetches.thread != NULL;
    if ((runs || fetches.right) && kept.bytes && kept.first == first && kept.count == count && kept.each == each && kept.wide == wide && kept.high == high) return;
    if (runs) finish();                                      /* it still writes into what is about to go */
    free(kept.bytes);
    kept = (struct filmed){ first, count, each, wide, high, NULL };
    kept.bytes = room_for(frame_bytes(&kept) * count, 1);
    wcscpy_s(fetches.log, MAX_PATH, log);
    swprintf_s(fetches.command, _countof(fetches.command), L"ffmpeg -v error -nostdin -ss %.6f -i \"%s\" -frames:v %d -vf \"select=not(mod(n\\,%d)),scale=%d:%d\" -fps_mode passthrough -f rawvideo -pix_fmt nv12 -",
               fmax(((double)first - 0.25) / FRAMES_A_SECOND, 0), video, count, each, wide, high);
    fetches.thread = CreateThread(NULL, 0, fetch, NULL, 0, NULL);
    if (!fetches.thread) stop_for_memory();
}

const struct filmed *filmed_wait(char *why)
{
    finish();
    if (fetches.right) return &kept;
    refuse(why, "%s", fetches.why);
    return NULL;
}

static double as_byte(double x) { return fmin(fmax(x, 0), 255); }

void filmed_color(const struct filmed *f, int nth, double x, double y, double size, uint8_t to[3])
{
    static const double DARK = 16, LIGHT = 219, MIDDLE = 128;    /* how video keeps brightness and color in a byte */
    const uint8_t *bright = f->bytes + frame_bytes(f) * nth, *color = bright + (size_t)f->wide * f->high;
    const int from_x = (int)floor(x - size / 2 + 0.5), from_y = (int)floor(y - size / 2 + 0.5), across = max((int)lrint(size), 1);
    double sums[3] = { 0 };
    int count = 0;
    for (int row = max(from_y, 0); row < from_y + across && row < f->high; row++) for (int k = max(from_x, 0); k < from_x + across && k < f->wide; k++, count++) {
        const uint8_t *two = color + (size_t)(row / 2) * f->wide + k / 2 * 2;
        sums[0] += bright[(size_t)row * f->wide + k];
        sums[1] += two[0];
        sums[2] += two[1];
    }
    if (!count) { to[0] = to[1] = to[2] = 0; return; }
    const double b = (sums[0] / count - DARK) * 255 / LIGHT, blue = sums[1] / count - MIDDLE, red = sums[2] / count - MIDDLE;    /* as BT.709 has it */
    to[0] = (uint8_t)as_byte(b + 1.793 * red);
    to[1] = (uint8_t)as_byte(b - 0.213 * blue - 0.533 * red);
    to[2] = (uint8_t)as_byte(b + 2.112 * blue);
}
