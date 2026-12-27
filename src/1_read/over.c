/* over.c: a reading laid over the video, to be looked at before anybody wears it.
 * In:     the readings and outlines of a stretch, the video and the song
 * Out:    a video of that stretch: each dancer's outline and joints in her color; pale, and with a red mark over her, where the reading is in doubt
 * Test:   tests/1_read/test_read.c */
#include "over.h"
#include "bytes.h"
#include "dance_text.h"
#include "run.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

enum { COLORS = 3, PICTURE_BYTES = PICTURE_WIDE * PICTURE_HIGH * COLORS };
static const uint8_t DANCERS_COLORS[MOST_DANCERS][COLORS] = {    /* far apart from each other, and from skin and walls */
    { 255, 170, 0 }, { 255, 50, 190 }, { 40, 130, 255 }, { 40, 210, 90 }, { 170, 90, 255 }, { 0, 210, 210 }, { 255, 110, 60 }, { 190, 210, 0 },
};
static const uint8_t DOUBTED[COLORS] = { 235, 0, 0 }, DARK[COLORS] = { 0, 0, 0 };
static const double LIMB = 3.5, LIMB_RIM = 5.5, JOINT = 6;    /* px, half of their width; the dark rim lets them be seen on white clothes */
static const double PLAIN = 1, PALE = 0.45, OUTLINE = 0.8;    /* how much of the video they cover */
static const double MARK_ABOVE = 60, MARK = 12;               /* px: the red mark, over the head's joint and out of the face */
static const double NEAREST = 0.1;                            /* m; nothing nearer to the lens can be drawn */

static void blend(uint8_t *pixel, const uint8_t color[COLORS], double much)
{
    for (int k = 0; k < COLORS; k++) pixel[k] = (uint8_t)(pixel[k] + (color[k] - pixel[k]) * much + 0.5);
}

/* A line with round ends, and even at its edges. Both ends at one place: a disc. */
static void draw_line(uint8_t *picture, const double a[2], const double b[2], double half_width, const uint8_t color[COLORS], double much)
{
    double along[2] = { b[0] - a[0], b[1] - a[1] }, length = along[0] * along[0] + along[1] * along[1];
    int left = (int)max(0, min(a[0], b[0]) - half_width - 1), right = (int)min(PICTURE_WIDE - 1, max(a[0], b[0]) + half_width + 1);
    int top = (int)max(0, min(a[1], b[1]) - half_width - 1), bottom = (int)min(PICTURE_HIGH - 1, max(a[1], b[1]) + half_width + 1);
    for (int y = top; y <= bottom; y++)
        for (int x = left; x <= right; x++) {
            double t = length > 0 ? ((x - a[0]) * along[0] + (y - a[1]) * along[1]) / length : 0;
            t = max(0, min(1, t));
            double away = half_width + 0.5 - hypot(x - a[0] - t * along[0], y - a[1] - t * along[1]);
            if (away > 0) blend(picture + ((size_t)y * PICTURE_WIDE + x) * COLORS, color, min(1, away) * much);
        }
}

static void draw_outline(uint8_t *picture, struct runs runs, const uint8_t color[COLORS])
{
    static uint8_t inside[MASK_PIXELS];
    mask_take(runs, inside);
    for (int y = 1; y < MASK_HIGH - 1; y++)
        for (int x = 1; x < MASK_WIDE - 1; x++) {
            const uint8_t *p = inside + y * MASK_WIDE + x;
            if (!*p || (p[-1] && p[1] && p[-MASK_WIDE] && p[MASK_WIDE])) continue;
            for (int k = 0; k < 4; k++) blend(picture + ((size_t)(2 * y + k / 2) * PICTURE_WIDE + 2 * x + k % 2) * COLORS, color, OUTLINE);
        }
}

static bool in_picture(const struct file_reading *lens, const float place[3], double at[2])
{
    if (!(place[2] > NEAREST)) return false;
    at[0] = lens->middle_x + lens->focal * place[0] / place[2];
    at[1] = lens->middle_y + lens->focal * place[1] / place[2];
    return fabs(at[0]) < 2 * PICTURE_WIDE && fabs(at[1]) < 2 * PICTURE_WIDE;    /* beyond, a line would go on for ever */
}

static void draw_joints(uint8_t *picture, const struct reading *r, int frame, const uint8_t color[COLORS])
{
    const float (*places)[3] = r->one.places + (size_t)frame * r->head->joints;
    double much = r->doubts[frame] ? PALE : PLAIN, from[2], to[2];
    for (int rim = 1; rim >= 0; rim--)
        for (int j = 1; j < r->head->joints; j++)
            if (r->bones.of_body[j] && in_picture(r->head, places[r->bones.parent[j]], from) && in_picture(r->head, places[j], to))
                draw_line(picture, from, to, rim ? LIMB_RIM : LIMB, rim ? DARK : color, much);
    for (int j = 0; j < r->head->joints; j++)
        if (r->bones.of_body[j] && in_picture(r->head, places[j], to)) draw_line(picture, to, to, JOINT, color, much);
    int head = bones_find(&r->bones, "Head");
    if (!r->doubts[frame] || head < 0 || !in_picture(r->head, places[head], to)) return;
    to[1] = max(MARK, to[1] - MARK_ABOVE);
    draw_line(picture, to, to, MARK, DOUBTED, PLAIN);
}

/* The names in their colors, and the second of the song, by ffmpeg. It takes \ : ' and % for its own, so names are written without them. */
static void words_over(const struct over *o, double begins, wchar_t *words, size_t room)
{
    static const wchar_t FONT[] = L"fontfile='C\\:/Windows/Fonts/segoeui.ttf':fontsize=36:borderw=3:bordercolor=black:y=1020";    /* pixels, as below: a line at the lower edge */
    enum { SECONDS_AT = 40, NAMES_AT = 320, EACH_NAME = 200 };    /* so that eight names fit into 1920 */
    _snwprintf_s(words, room, _TRUNCATE, L"drawtext=%s:x=%d:fontcolor=white:text='%%{pts\\:flt\\:%.3f} s'", FONT, SECONDS_AT, begins);
    for (int i = 0; i < o->outlines->head.dancers; i++) {
        const uint8_t *c = DANCERS_COLORS[i];
        char name[NAME_ROOM];
        size_t used = 0;
        for (const char *from = o->outlines->names[i]; *from && used < sizeof name - 1; from++) if (!strchr("\\:'%\"", *from)) name[used++] = *from;
        name[used] = 0;
        size_t length = wcslen(words);
        _snwprintf_s(words + length, room - length, _TRUNCATE, L",drawtext=%s:x=%d:fontcolor=0x%02X%02X%02X:text='%hs'", FONT, NAMES_AT + EACH_NAME * i, c[0], c[1], c[2], name);
    }
}

static bool start_both(const struct over *o, const wchar_t *part, struct program *shows, struct program *takes, char *why)
{
    wchar_t command[8192], words[4096];
    double begins = (double)o->outlines->head.first / FRAMES_A_SECOND;
    int frames = o->outlines->head.frames;
    swprintf_s(command, _countof(command), L"ffmpeg -v error -nostdin -ss %.6f -i \"%s\" -frames:v %d -f rawvideo -pix_fmt rgb24 -", begins, o->video, frames);
    if (!program_start(shows, command, o->log, FROM_IT, why)) return false;
    words_over(o, begins, words, _countof(words));
    swprintf_s(command, _countof(command), L"ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s %dx%d -r %d -i - -ss %.6f -t %.6f -i \"%s\" -map 0:v -map 1:a -vf \"%s\" "
               L"-c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -c:a aac -b:a 192k -movflags +faststart -f mp4 \"%s\"",
               PICTURE_WIDE, PICTURE_HIGH, FRAMES_A_SECOND, begins, (double)frames / FRAMES_A_SECOND, o->song, words, part);
    if (program_start(takes, command, o->log, TO_IT, why)) return true;
    char ignored[REASON_ROOM];
    program_end(shows, ignored);    /* why says already what was wrong first */
    return false;
}

bool over_make(const struct over *o, char why[REASON_ROOM])
{
    wchar_t part[2 * MAX_PATH];
    struct program shows, takes;
    uint8_t *picture = malloc(PICTURE_BYTES);
    swprintf_s(part, _countof(part), L"%s.part", o->into);
    if (!picture) return refuse(why, "there is no memory for a picture.");
    if (!start_both(o, part, &shows, &takes, why)) { free(picture); return false; }
    int frame = 0;
    for (; frame < o->outlines->head.frames && fread(picture, 1, PICTURE_BYTES, shows.pipe) == PICTURE_BYTES; frame++) {
        for (int i = 0; i < o->outlines->head.dancers; i++) draw_outline(picture, outline_of(o->outlines, frame, i), DANCERS_COLORS[i]);
        for (int i = 0; i < o->outlines->head.dancers; i++) draw_joints(picture, &o->readings[i], frame, DANCERS_COLORS[i]);
        if (fwrite(picture, 1, PICTURE_BYTES, takes.pipe) != PICTURE_BYTES) break;
    }
    free(picture);
    bool shown = program_end(&shows, why), taken = program_end(&takes, why);
    if (!shown || !taken) return false;
    if (frame < o->outlines->head.frames) return refuse(why, "the video ended after %d of %d frames.", frame, o->outlines->head.frames);
    return file_name_it(part, o->into, why);
}
