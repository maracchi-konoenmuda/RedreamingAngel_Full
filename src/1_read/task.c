/* task.c: what GEM-X is given of one dancer: where she is in each picture, and what has to be painted over so that she is alone in it.
 * In:     the outlines of all dancers, the lens, and one of the three ways to read
 * Out:    a file with the task
 * Test:   tests/1_read/test_read.c */
#include "task.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* These four are as in the earlier readings, so that the same outlines give the same reading. */
static const double HARDLY_SEEN = 0.12;    /* of her usual size: then the box would be that of an arm, and is taken from the frames beside it */
static const double A_SPECK = 0.03;        /* of what is seen of her: smaller pieces are mistakes of the outline, and would make the box larger */
enum { HER_EDGE = 1, OTHERS_EDGE = 2 };    /* pixels of an outline: so much round her is never painted over, and so much round the others is, for no outline is exact */
static const float WIDER_CROP = 1.14f;     /* times the usual one: she is seen a little smaller, so the model has to read her anew */

bool lens_open(const wchar_t *path, struct lens *lens, char why[REASON_ROOM])
{
    char text[4096];
    FILE *in = _wfopen(path, L"rb");
    if (!in) return refuse(why, "%ls cannot be opened. It says how the video's camera sees.", path);
    text[fread(text, 1, sizeof text - 1, in)] = 0;
    fclose(in);
    const char *focal = strstr(text, "\"focal\""), *middle = strstr(text, "\"middle\"");
    if (!focal || !middle || sscanf(focal, "\"focal\" : %f", &lens->focal) != 1 || sscanf(middle, "\"middle\" : [ %f , %f", &lens->middle_x, &lens->middle_y) != 2 || !(lens->focal > 0))
        return refuse(why, "%ls has to say \"focal\" and \"middle\", in pixels.", path);
    return true;
}

struct box { double side[4]; };    /* left, top, right, bottom, in pixels of the outline */

/* Grows a piece from one of its pixels, corners too. Its pixels become 0. waits has room for all pixels. */
static int take_piece(uint8_t *pixels, int from, int *waits, struct box *box)
{
    int count = 0, area = 0;
    pixels[waits[count++] = from] = 0;
    *box = (struct box){ { MASK_WIDE, MASK_HIGH, 0, 0 } };
    while (count) {
        int at = waits[--count], x = at % MASK_WIDE, y = at / MASK_WIDE;
        area++;
        box->side[0] = min(box->side[0], x);
        box->side[1] = min(box->side[1], y);
        box->side[2] = max(box->side[2], x + 1);
        box->side[3] = max(box->side[3], y + 1);
        for (int down = max(y - 1, 0); down <= min(y + 1, MASK_HIGH - 1); down++)
            for (int right = max(x - 1, 0); right <= min(x + 1, MASK_WIDE - 1); right++)
                if (pixels[down * MASK_WIDE + right]) pixels[waits[count++] = down * MASK_WIDE + right] = 0;
    }
    return area;
}

static struct box box_of(uint8_t *pixels, int area, int *waits)
{
    struct box all = { { MASK_WIDE, MASK_HIGH, 0, 0 } };
    for (int i = 0; i < MASK_PIXELS; i++) {
        struct box one;
        if (!pixels[i] || take_piece(pixels, i, waits, &one) <= area * A_SPECK) continue;
        for (int k = 0; k < 2; k++) {
            all.side[k] = min(all.side[k], one.side[k]);
            all.side[k + 2] = max(all.side[k + 2], one.side[k + 2]);
        }
    }
    return all;
}

/* Every pixel within so many of one that is set, to all sides, becomes set. */
static void widen(const uint8_t *from, int by, uint8_t *to)
{
    memset(to, 0, MASK_PIXELS);
    for (int y = 0; y < MASK_HIGH; y++)
        for (int x = 0; x < MASK_WIDE; x++) {
            if (!from[y * MASK_WIDE + x]) continue;
            int left = max(x - by, 0), right = min(x + by, MASK_WIDE - 1);
            for (int down = max(y - by, 0); down <= min(y + by, MASK_HIGH - 1); down++) memset(to + down * MASK_WIDE + left, 1, (size_t)right - left + 1);
        }
}

static int by_size(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

static double middle_one(const int *areas, int count, int *room)
{
    memcpy(room, areas, count * sizeof *room);
    qsort(room, count, sizeof *room, by_size);
    return (room[(count - 1) / 2] + room[count / 2]) / 2.0;
}

/* Where she is hardly seen, the box goes evenly from the last good one to the next. */
static void bridge(struct box *boxes, const bool *good, int frames)
{
    int before = -1;
    for (int f = 0; f <= frames; f++) {
        if (f < frames && !good[f]) continue;
        for (int g = before + 1; g < f; g++)
            for (int k = 0; k < 4; k++) {
                if (before < 0) boxes[g].side[k] = boxes[f].side[k];
                else if (f == frames) boxes[g].side[k] = boxes[before].side[k];
                else boxes[g].side[k] = boxes[before].side[k] + (boxes[f].side[k] - boxes[before].side[k]) / (f - before) * (g - before);
            }
        before = f;
    }
}

struct room { uint8_t *hers, *others, *near_her, *near_others; int *waits, *areas, *sorted; struct box *boxes; bool *good; };

static void take_hers(const struct outlines *o, int frame, int dancer, bool mirrored, uint8_t *pixels)
{
    mask_take(outline_of(o, frame, dancer), pixels);
    if (mirrored) mask_mirror(pixels);
}

static bool find_boxes(const struct outlines *o, int dancer, bool mirrored, struct room *m, char *why)
{
    int frames = o->head.frames;
    for (int f = 0; f < frames; f++) m->areas[f] = mask_area(outline_of(o, f, dancer));
    double usual = middle_one(m->areas, frames, m->sorted);
    if (usual <= 0) return refuse(why, "%s is not seen in most of these frames.", o->names[dancer]);
    for (int f = 0; f < frames; f++) {
        m->good[f] = m->areas[f] >= usual * HARDLY_SEEN;
        if (!m->good[f]) continue;
        take_hers(o, f, dancer, mirrored, m->hers);
        m->boxes[f] = box_of(m->hers, m->areas[f], m->waits);
        for (int k = 0; k < 4; k++) m->boxes[f].side[k] *= 2;
    }
    bridge(m->boxes, m->good, frames);
    return true;
}

/* What of the others has to go, and not of her. */
static void find_others(const struct outlines *o, int frame, int dancer, bool mirrored, struct room *m)
{
    memset(m->others, 0, MASK_PIXELS);
    for (int i = 0; i < o->head.dancers; i++) {
        if (i == dancer) continue;
        take_hers(o, frame, i, mirrored, m->hers);
        for (int k = 0; k < MASK_PIXELS; k++) m->others[k] |= m->hers[k];
    }
    take_hers(o, frame, dancer, mirrored, m->hers);
    widen(m->hers, HER_EDGE, m->near_her);
    for (int k = 0; k < MASK_PIXELS; k++) m->others[k] &= !m->near_her[k];
    widen(m->others, OTHERS_EDGE, m->near_others);
    for (int k = 0; k < MASK_PIXELS; k++) m->others[k] = m->near_others[k] && !m->hers[k];
}

static bool put_task(const struct outlines *o, int dancer, enum way way, const struct lens *lens, struct room *m, struct bytes *b)
{
    bool mirrored = way == MIRRORED;
    const struct file_task head = { o->head.frames, mirrored, lens->focal, mirrored ? PICTURE_WIDE - 1 - lens->middle_x : lens->middle_x, lens->middle_y,
                                    way == WIDER ? WIDER_CROP : 1 };
    bool right = bytes_begin(b) && bytes_put(b, &head, sizeof head);
    for (int f = 0; right && f < o->head.frames; f++)
        for (int k = 0; right && k < 4; k++) {
            float side = (float)m->boxes[f].side[k];
            right = bytes_put(b, &side, sizeof side);
        }
    for (int f = 0; right && f < o->head.frames; f++) {
        find_others(o, f, dancer, mirrored, m);
        right = mask_put(b, m->others);
    }
    return right;
}

bool task_make(const struct outlines *o, int dancer, enum way way, const struct lens *lens, struct bytes *made, char why[REASON_ROOM])
{
    size_t frames = o->head.frames;
    struct room m = { malloc(MASK_PIXELS), malloc(MASK_PIXELS), malloc(MASK_PIXELS), malloc(MASK_PIXELS), malloc(MASK_PIXELS * sizeof(int)),
                      malloc(frames * sizeof(int)), malloc(frames * sizeof(int)), calloc(frames, sizeof(struct box)), calloc(frames, sizeof(bool)) };
    bool room = m.hers && m.others && m.near_her && m.near_others && m.waits && m.areas && m.sorted && m.boxes && m.good;
    bool right = !room ? refuse(why, "there is no memory for the task.")
               : find_boxes(o, dancer, way == MIRRORED, &m, why) && (put_task(o, dancer, way, lens, &m, made) || refuse(why, "there is no memory for the task."));
    void *all[] = { m.hers, m.others, m.near_her, m.near_others, m.waits, m.areas, m.sorted, m.boxes, m.good };
    for (int i = 0; i < _countof(all); i++) free(all[i]);
    return right;
}
