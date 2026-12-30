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

enum { EACH_CHOSEN = 16, COMMAND_ROOM = 1024 + MOST_FILMED * EACH_CHOSEN };    /* letters: "+eq(n\\,123456)", and a command with all of them */

static struct filmed kept;
static wchar_t kept_choice[MOST_FILMED * EACH_CHOSEN];           /* which of the frames from the first on, as ffmpeg takes it */
static struct { wchar_t command[COMMAND_ROOM], log[MAX_PATH]; bool right; char why[REASON_ROOM]; HANDLE thread; } fetches = { .right = true };

static size_t frame_bytes(const struct filmed *f) { return (size_t)f->wide * f->high * 3 / 2; }

static DWORD WINAPI fetch(void *none)
{
    struct program p;
    (void)none;
    if (!(fetches.right = program_start(&p, fetches.command, fetches.log, FROM_IT, fetches.why))) return 0;
    const size_t wanted = frame_bytes(&kept) * kept.count, got = fread(kept.bytes, 1, wanted, p.pipe);
    fetches.right = program_end(&p, fetches.why) && (got == wanted || refuse(fetches.why, "the video has not all of the %d frames that are wanted from %d on.", kept.count, kept.first));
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

static void begin(const wchar_t *video, const wchar_t *log, int first, int count, const wchar_t *choice, int wide, int high)
{
    const bool runs = fetches.thread != NULL;
    if ((runs || fetches.right) && kept.bytes && kept.first == first && kept.count == count && !wcscmp(kept_choice, choice) && kept.wide == wide && kept.high == high) return;
    if (runs) finish();                                      /* it still writes into what is about to go */
    free(kept.bytes);
    kept = (struct filmed){ first, count, wide, high, NULL };
    kept.bytes = room_for(frame_bytes(&kept) * count, 1);
    wcscpy_s(kept_choice, _countof(kept_choice), choice);
    wcscpy_s(fetches.log, MAX_PATH, log);
    swprintf_s(fetches.command, _countof(fetches.command), L"ffmpeg -v error -nostdin -ss %.6f -i \"%s\" -frames:v %d -vf \"select=%s,scale=%d:%d\" -fps_mode passthrough -f rawvideo -pix_fmt nv12 -",
               fmax(((double)first - 0.25) / FRAMES_A_SECOND, 0), video, count, choice, wide, high);
    fetches.thread = CreateThread(NULL, 0, fetch, NULL, 0, NULL);
    if (!fetches.thread) stop_for_memory();
}

void filmed_begin(const wchar_t *video, const wchar_t *log, int first, int count, int each, int wide, int high)
{
    wchar_t choice[64];
    swprintf_s(choice, _countof(choice), L"not(mod(n\\,%d))", each);
    begin(video, log, first, count, choice, wide, high);
}

void filmed_begin_these(const wchar_t *video, const wchar_t *log, const int *frames, int count, int wide, int high)
{
    static wchar_t choice[_countof(kept_choice)];
    size_t at = 0;
    for (int n = 0; n < count; n++) at += swprintf_s(choice + at, _countof(choice) - at, L"%seq(n\\,%d)", n ? L"+" : L"", frames[n] - frames[0]);
    begin(video, log, frames[0], count, choice, wide, high);
}

const struct filmed *filmed_wait(char *why)
{
    finish();
    if (fetches.right) return &kept;
    refuse(why, "%s", fetches.why);
    return NULL;
}

static double as_byte(double x) { return fmin(fmax(x, 0), 255); }

static const double DARK = 16, LIGHT = 219, MIDDLE = 128;    /* how video keeps brightness and color in a byte */
static void in_colors(double bright, double blue, double red, uint8_t to[3])    /* as BT.709 has it */
{
    const double b = (bright - DARK) * 255 / LIGHT;
    blue -= MIDDLE, red -= MIDDLE;
    to[0] = (uint8_t)as_byte(b + 1.793 * red);
    to[1] = (uint8_t)as_byte(b - 0.213 * blue - 0.533 * red);
    to[2] = (uint8_t)as_byte(b + 2.112 * blue);
}

void filmed_color(const struct filmed *f, int nth, double x, double y, double size, uint8_t to[3])
{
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
    in_colors(sums[0] / count, sums[1] / count, sums[2] / count, to);
}

/* On the smooth curve through four neighbours in a row (Catmull and Rom), which goes through each of them. */
static double on_curve(const double v[4], double t)
{
    return v[1] + t / 2 * (v[2] - v[0] + t * (2 * v[0] - 5 * v[1] + 4 * v[2] - v[3] + t * (3 * (v[1] - v[2]) + v[3] - v[0])));
}
/* The same of a picture of which each has so many bytes, one of them asked for; beyond its edges it goes on as at the edge. */
static double smoothly(const uint8_t *from, int wide, int high, int each, double x, double y)
{
    const int left = (int)floor(x - 0.5), top = (int)floor(y - 0.5);
    double rows[4], row[4];
    for (int j = 0; j < 4; j++) {
        const uint8_t *line = from + (size_t)min(max(top - 1 + j, 0), high - 1) * wide * each;
        for (int i = 0; i < 4; i++) row[i] = line[min(max(left - 1 + i, 0), wide - 1) * each];
        rows[j] = on_curve(row, x - 0.5 - left);
    }
    return on_curve(rows, y - 0.5 - top);
}

void filmed_smooth(const struct filmed *f, int nth, double x, double y, uint8_t to[3])
{
    const uint8_t *bright = f->bytes + frame_bytes(f) * nth, *color = bright + (size_t)f->wide * f->high;
    const int half_wide = f->wide / 2, half_high = f->high / 2;    /* color is kept for two by two pixels */
    in_colors(smoothly(bright, f->wide, f->high, 1, x, y), smoothly(color, half_wide, half_high, 2, x / 2, y / 2), smoothly(color + 1, half_wide, half_high, 2, x / 2, y / 2), to);
}
