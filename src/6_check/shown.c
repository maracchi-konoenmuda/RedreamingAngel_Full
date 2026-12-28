/* shown.c: draws one moment twice: the floor of the studio from above, and our joints over the picture of the video.
 * In:     all dancers, each held against hers in that moment; the video, of which ffmpeg takes the picture
 * Out:    two .png files
 * Test:   tests/6_check/test_place.c */
#include "shown.h"
#include "canvas.h"
#include "limits.h"
#include "run.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static const struct color PAPER = { 255, 255, 255 }, INK = { 25, 25, 25 }, PALE_INK = { 110, 110, 110 }, GRID = { 226, 226, 226 }, DARK = { 0, 0, 0 }, WHITE = { 255, 255, 255 };
static const struct color HERS[] = { { 37, 125, 224 }, { 244, 114, 48 }, { 0, 184, 148 }, { 190, 80, 200 } };    /* one for each dancer, over and over */
static const struct color SIDE_COLORS[SIDES] = { { 244, 124, 40 }, { 60, 150, 255 } }, MIDDLE_COLOR = { 240, 210, 60 };    /* her left is orange and her right blue */

void shown_off(const struct held *h, int joint, double off[2])
{
    const double *theirs = h->laid->points[joint][h->picture];
    if (!view_in_picture(&h->laid->studio, h->worn[joint], off)) { off[0] = off[1] = NAN; return; }
    for (int k = 0; k < 2; k++) off[k] -= theirs[k];
}

/* ---- The floor from above ---- */

enum { FLOOR_WIDE = 1500, FLOOR_HIGH = 1100, ABOVE = 130, MARGIN = 60 };    /* pixels; above: for the words there */
static const double ON_FLOOR_BELOW = 0.07;    /* m; the ball of a foot that stands is half as high */
static const double ROUND_THEM = 0.45, FACES_FAR = 0.3;                     /* m: so much of the floor round all feet, and how long an arrow is */
struct plan { double left, front, scale; };                                 /* m, m, and pixels of a metre. The camera is below */

static void on_plan(const struct plan *p, struct vec v, double at[2])
{
    at[0] = MARGIN + (v.x - p->left) * p->scale;
    at[1] = FLOOR_HIGH - MARGIN - (v.z - p->front) * p->scale;
}

static struct plan plan_of(const struct moment *m, int dancers)
{
    double low[2] = { INFINITY, INFINITY }, high[2] = { -INFINITY, -INFINITY };
    for (int i = 0; i < dancers; i++) for (int whose = 0; whose < 2 && m->there[i]; whose++) for (int side = 0; side < SIDES; side++) {
        struct vec v = held_foot(whose ? m->held[i].hers : m->held[i].theirs, side);
        low[0] = fmin(low[0], v.x); high[0] = fmax(high[0], v.x);
        low[1] = fmin(low[1], v.z); high[1] = fmax(high[1], v.z);
    }
    if (low[0] > high[0]) low[0] = low[1] = high[0] = high[1] = 0;
    double wide = high[0] - low[0] + 2 * ROUND_THEM, deep = high[1] - low[1] + 2 * ROUND_THEM;
    double scale = fmin((FLOOR_WIDE - 2 * MARGIN) / wide, (FLOOR_HIGH - ABOVE - 2 * MARGIN) / deep);
    return (struct plan){ (low[0] + high[0] - (FLOOR_WIDE - 2 * MARGIN) / scale) / 2, (low[1] + high[1] - (FLOOR_HIGH - ABOVE - 2 * MARGIN) / scale) / 2, scale };
}

static void draw_grid(struct canvas *c, const struct plan *p)
{
    static const double EACH = 0.2;    /* m */
    double right = p->left + (FLOOR_WIDE - 2 * MARGIN) / p->scale, back = p->front + (FLOOR_HIGH - ABOVE - 2 * MARGIN) / p->scale, a[2], b[2];
    char words[32];
    for (int k = (int)ceil(p->left / EACH); k * EACH <= right; k++) {
        on_plan(p, (struct vec){ k * EACH, 0, p->front }, a);
        on_plan(p, (struct vec){ k * EACH, 0, back }, b);
        canvas_line(c, a, b, k ? 1 : 3, GRID);    /* the thick one goes straight away from the camera */
        sprintf_s(words, sizeof words, "%.1f", k * EACH);
        canvas_words(c, a[0], a[1] + 18, 18, ROUND_THERE, PALE_INK, words);
    }
    for (int k = (int)ceil(p->front / EACH); k * EACH <= back; k++) {
        on_plan(p, (struct vec){ p->left, 0, k * EACH }, a);
        on_plan(p, (struct vec){ right, 0, k * EACH }, b);
        canvas_line(c, a, b, 1, GRID);
        sprintf_s(words, sizeof words, "%.1f", k * EACH);
        canvas_words(c, a[0] - 28, a[1], 18, ROUND_THERE, PALE_INK, words);
    }
}

static double draw_facing(struct canvas *c, const struct plan *p, const struct vec joints[JOINTS], double wide, struct color color)
{
    struct vec hips = mix_vecs(joints[joint_of(THIGH, LEFT)], joints[joint_of(THIGH, RIGHT)], 0.5);
    double faces = held_faces(joints) / DEGREES, from[2], to[2];
    on_plan(p, hips, from);
    on_plan(p, plus(hips, (struct vec){ sin(faces) * FACES_FAR, 0, -cos(faces) * FACES_FAR }), to);
    canvas_arrow(c, from, to, wide, color);
    return to[1];
}

static void draw_on_floor(struct canvas *c, const struct plan *p, const struct held *h, const char *name, struct color color)
{
    static const char *const LETTERS[SIDES] = { "L", "R" };
    double at[2], lowest = 0, middle[2];
    for (int side = 0; side < SIDES; side++) {
        on_plan(p, held_foot(h->theirs, side), at);
        canvas_ring(c, at, 21, 3, INK);
        canvas_words(c, at[0], at[1], 20, ROUND_THERE, INK, LETTERS[side]);
        lowest = fmax(lowest, at[1]);
    }
    for (int side = 0; side < SIDES; side++) {
        const double *x = h->laid->shoe_x[side], *z = h->laid->shoe_z[side];
        struct vec shoe = { x[h->picture], 0, z[h->picture] }, back = times(minus(h->theirs[joint_of(FOOT, side)], h->theirs[joint_of(TOE, side)]), 0.5);
        if (h->laid->shown[joint_of(TOE, side)][h->picture] && h->theirs[joint_of(TOE, side)].y < ON_FLOOR_BELOW) {    /* only of a foot on the floor the picture tells where it is */
            on_plan(p, plus(shoe, back), at);
            for (int way = -1; way <= 1; way += 2) canvas_line(c, (double[]){ at[0] - 8, at[1] - 8 * way }, (double[]){ at[0] + 8, at[1] + 8 * way }, 3, INK);
        }
        on_plan(p, held_foot(h->hers, side), at);
        canvas_line(c, at, at, 34, color);
        canvas_words(c, at[0], at[1], 20, ROUND_THERE, WHITE, LETTERS[side]);
        lowest = fmax(lowest, at[1]);
    }
    lowest = fmax(lowest, draw_facing(c, p, h->theirs, 3, INK));    /* her name stands below all of it */
    lowest = fmax(lowest, draw_facing(c, p, h->hers, 5, color));
    on_plan(p, held_feet(h->hers), middle);
    canvas_words(c, middle[0], fmin(lowest + 40, FLOOR_HIGH - MARGIN - 12), 24, ROUND_THERE, color, name);
}

bool shown_floor(const struct dance_text *t, const struct moment *m, const wchar_t *path, char why[REASON_ROOM])
{
    struct canvas c;
    struct plan p = plan_of(m, t->dancer_count);
    char words[256];
    canvas_open(FLOOR_WIDE, FLOOR_HIGH, PAPER, &c);
    draw_grid(&c, &p);
    for (int i = 0; i < t->dancer_count; i++) if (m->there[i]) draw_on_floor(&c, &p, &m->held[i], t->dancers[i].name, HERS[i % _countof(HERS)]);
    sprintf_s(words, sizeof words, "The studio's floor from above, frame %d. The camera is below; metres to its right and away from it", m->frame);
    canvas_words(&c, MARGIN, 34, 24, FROM_THERE, INK, words);
    canvas_words(&c, MARGIN, 68, 20, FROM_THERE, INK, "Rings: the dancers' feet as they were read. Crosses: their shoes by the picture alone. In color: ours");
    canvas_words(&c, MARGIN, 98, 20, FROM_THERE, INK, "L, R: left and right. Arrows: which way the hips face");
    bool right = canvas_save(&c, path, why);
    canvas_close(&c);
    return right;
}

/* ---- Over the video ---- */

static const struct { int from, to; } LIMBS[] = { { THIGH, CALF }, { CALF, FOOT }, { FOOT, TOE }, { UPPER_ARM, FOREARM }, { FOREARM, HAND } };
enum { LINE_HIGH = 26, BELOW = LINE_HIGH * (HELD_JOINT_COUNT * SIDES + 3) };    /* pixels; the numbers stand below the picture, so that they hide nothing */
static const double VIDEO_LIGHT = 0.8;                                            /* of its own, so that the lines are seen on white clothes */

struct drawn { double at[JOINTS][2]; bool there[JOINTS]; };
static void draw_bone(struct canvas *c, const struct drawn *d, int a, int b, double wide, struct color color) { if (d->there[a] && d->there[b]) canvas_line(c, d->at[a], d->at[b], wide, color); }

static void draw_body(struct canvas *c, const struct drawn *d, bool ours)
{
    double middle[2];
    for (int k = 0; k < 2; k++) middle[k] = (d->at[joint_of(THIGH, LEFT)][k] + d->at[joint_of(THIGH, RIGHT)][k]) / 2;
    for (int rim = 1; rim >= 0; rim--) {
        double wide = (ours ? 4 : 2) + 3 * rim;
        struct color one = rim ? DARK : ours ? MIDDLE_COLOR : WHITE;
        draw_bone(c, d, joint_of(THIGH, LEFT), joint_of(THIGH, RIGHT), wide, one);
        draw_bone(c, d, joint_of(UPPER_ARM, LEFT), joint_of(UPPER_ARM, RIGHT), wide, one);
        draw_bone(c, d, NECK, HEAD, wide, one);
        if (d->there[NECK] && d->there[THIGH]) canvas_line(c, middle, d->at[NECK], wide, one);
        for (int side = 0; side < SIDES; side++) for (int i = 0; i < _countof(LIMBS); i++)
            draw_bone(c, d, joint_of(LIMBS[i].from, side), joint_of(LIMBS[i].to, side), wide, rim ? DARK : ours ? SIDE_COLORS[side] : WHITE);
        for (int j = 0; j < JOINTS; j++) if (d->there[j]) canvas_line(c, d->at[j], d->at[j], 2 * wide, rim || !ours || j < THIGH ? one : SIDE_COLORS[j >= OF_ONE_SIDE]);
    }
}

/* One line for each joint: how far off it is, and whether the picture shows it. */
static void write_offs(struct canvas *c, const struct held *h, const char *name, double x, double y)
{
    char words[128];
    canvas_words(c, x, y, 20, FROM_THERE, WHITE, name);
    for (int k = 0, line = 1; k < HELD_JOINT_COUNT; k++) for (int side = 0; side < (HELD_JOINTS[k].joint < THIGH ? 1 : SIDES); side++, line++) {
        int joint = joint_of(HELD_JOINTS[k].joint, side);
        bool one = HELD_JOINTS[k].joint < THIGH;
        double off[2];
        shown_off(h, joint, off);
        sprintf_s(words, sizeof words, "%-5s %-6s %+5.0f %+5.0f%s", one ? "" : side ? "right" : "left", HELD_JOINTS[k].name, off[0], off[1], h->laid->shown[joint][h->picture] ? "" : "  hidden: a guess");
        canvas_words(c, x, y + line * LINE_HIGH, 20, FROM_THERE, one ? MIDDLE_COLOR : SIDE_COLORS[side], words);
    }
}

static bool take_picture(const struct scene *s, int frame, const wchar_t *folder, struct canvas *c, int high, char *why)
{
    wchar_t command[4 * MAX_PATH], log[2 * MAX_PATH];
    struct program p;
    size_t bytes = (size_t)c->wide * high * 4;
    swprintf_s(log, _countof(log), L"%s\\ffmpeg.log", folder);
    if (_snwprintf_s(command, _countof(command), _TRUNCATE, L"ffmpeg -v error -nostdin -ss %.6f -i \"%s\\%s\" -frames:v 1 -vf scale=%d:%d -f rawvideo -pix_fmt rgba -",
                     (double)frame / FRAMES_A_SECOND, s->data, s->text->video, c->wide, high) < 0) return refuse(why, "the path of the video is too long.");
    if (!program_start(&p, command, log, FROM_IT, why)) return false;
    bool whole = fread(c->pixels, 1, bytes, p.pipe) == bytes;
    if (!program_end(&p, why)) return false;
    WIN32_FILE_ATTRIBUTE_DATA about;
    if (GetFileAttributesExW(log, GetFileExInfoStandard, &about) && !about.nFileSizeLow && !about.nFileSizeHigh) DeleteFileW(log);    /* it said nothing */
    return whole || refuse(why, "the video has no picture of frame %d.", frame);
}

bool shown_over(const struct scene *s, const struct moment *m, const wchar_t *folder, const wchar_t *path, char why[REASON_ROOM])
{
    const struct studio *studio = NULL;
    const struct dance_text *t = s->text;
    for (int i = 0; i < t->dancer_count; i++) if (m->there[i]) studio = &m->held[i].laid->studio;
    if (!studio) return refuse(why, "nobody can be shown there.");
    int wide = (int)studio->size[0], high = (int)studio->size[1];
    struct canvas c;
    canvas_open(wide, high + BELOW, DARK, &c);
    bool right = take_picture(s, m->frame, folder, &c, high, why);
    if (right) {
        canvas_darken(&c, 0, high, VIDEO_LIGHT);
        for (int i = 0; i < t->dancer_count; i++) {
            if (!m->there[i]) continue;
            const struct held *h = &m->held[i];
            struct drawn theirs = { 0 }, hers = { 0 };
            for (int j = 0; j < JOINTS; j++) {
                if (!h->laid->joints[j]) continue;
                double off[2];
                shown_off(h, j, off);
                hers.there[j] = theirs.there[j] = view_in_video(&h->laid->views[h->picture], h->worn[j], hers.at[j]) && !isnan(off[0]);
                for (int k = 0; k < 2; k++) theirs.at[j][k] = hers.at[j][k] - off[k];
            }
            draw_body(&c, &theirs, false);
            draw_body(&c, &hers, true);
        }
        for (int row = 0; row < BELOW; row++) for (int x = 0; x < wide * 4; x++) c.pixels[((size_t)(high + row) * wide) * 4 + x] = 0;    /* what was drawn too far down */
        char words[256];
        sprintf_s(words, sizeof words, "Frame %d. White: the dancer. Ours on a body like the dancer's: her left side orange, her right side blue. Numbers: pixels that ours is off, to the right and down", m->frame);
        canvas_words(&c, 20, high + LINE_HIGH * 0.7, 20, FROM_THERE, WHITE, words);
        for (int i = 0; i < t->dancer_count; i++) if (m->there[i]) write_offs(&c, &m->held[i], t->dancers[i].name, 20 + (double)i * wide / t->dancer_count, high + LINE_HIGH * 1.8);
        right = canvas_save(&c, path, why);
    }
    canvas_close(&c);
    return right;
}
