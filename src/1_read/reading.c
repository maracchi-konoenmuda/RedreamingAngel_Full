/* reading.c: a dancer as she was read: three ways, and those made one.
 * In:     the three files of GEM-X; or a .reading
 * Out:    a .reading; or what is in it
 * Test:   tests/1_read/test_read.c */
#include "reading.h"
#include "doubts.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const double REBUILT_WITHIN = 0.005;    /* m, on the mean of a stretch. The earlier readings were within 0.001: the model bends a little at the joints. Above it bones.c is wrong */

struct body {                                  /* one way, turned back if it was mirrored */
    int frames;
    struct bones bones;
    float (*still)[3], (*points)[3];
    double (*places)[3], (*turned)[4];
};

static void body_free(struct body *b)
{
    free(b->still);
    free(b->points);
    free(b->places);
    free(b->turned);
    *b = (struct body){ 0 };
}

/* The turns put together have to lead to where the model has the joints. */
static bool turns_fit(const struct body *b, const float (*places)[3], char *why)
{
    int joints = b->bones.count;
    for (int j = 1; j < joints; j++) {
        int parent = b->bones.parent[j];
        double off = 0, bone[3], there[3];
        for (int k = 0; k < 3; k++) bone[k] = (double)b->still[j][k] - b->still[parent][k];
        for (int f = 0; f < b->frames; f++) {
            const float (*p)[3] = places + (size_t)f * joints;
            double sum = 0;
            turn_place(b->turned[(size_t)f * joints + parent], bone, there);
            for (int k = 0; k < 3; k++) { double d = p[parent][k] + there[k] - p[j][k]; sum += d * d; }
            off += sqrt(sum) / b->frames;
        }
        if (!(off <= REBUILT_WITHIN)) return refuse(why, "its turns do not lead to its joints: %s is off by %.1f mm.", b->bones.names[j], off * 1000);
    }
    return true;
}

/* In a mirror left is right, and what turns one way turns the other. */
static void turn_back(struct body *b)
{
    int joints = b->bones.count;
    double (*places)[3] = malloc(joints * sizeof *places), (*turned)[4] = malloc(joints * sizeof *turned);
    float (*points)[3] = malloc(joints * sizeof *points);
    for (int f = 0; places && turned && points && f < b->frames; f++) {
        size_t at = (size_t)f * joints;
        memcpy(places, b->places + at, joints * sizeof *places);
        memcpy(turned, b->turned + at, joints * sizeof *turned);
        memcpy(points, b->points + at, joints * sizeof *points);
        for (int j = 0; j < joints; j++) {
            int other = b->bones.other[j];
            for (int k = 0; k < 3; k++) b->places[at + j][k] = k ? places[other][k] : -places[other][k];
            for (int k = 0; k < 4; k++) b->turned[at + j][k] = k == 1 || k == 2 ? -turned[other][k] : turned[other][k];
            for (int k = 0; k < 3; k++) b->points[at + j][k] = k ? points[other][k] : PICTURE_WIDE - 1 - points[other][k];
        }
    }
    free(places);
    free(turned);
    free(points);
}

static bool all_finite(const float *numbers, size_t count)
{
    for (size_t i = 0; i < count; i++) if (!isfinite(numbers[i])) return false;
    return true;
}

static bool body_open(const wchar_t *path, enum way way, int frames, struct body *b, char *why)
{
    struct reader r = { .why = why };
    const uint8_t *file = file_open(path, &BODY_FILE, &r);
    const int32_t *head = file ? take(&r, 2, sizeof *head, "its beginning") : NULL;
    bool right = head && (head[0] == frames || refuse(why, "it has %d frames, and %d are needed.", head[0], frames))
              && ((head[1] > 0 && head[1] <= MOST_JOINTS) || refuse(why, "it has %d joints.", head[1]));
    size_t joints = right ? head[1] : 0, all = joints * frames;
    const void *names = right ? take(&r, joints, NAME_ROOM, "the names") : NULL;
    const float (*still)[3] = names ? take(&r, joints, sizeof *still, "how she stands") : NULL, (*places)[3] = still ? take(&r, all, sizeof *places, "the joints") : NULL;
    const float (*against)[3] = places ? take(&r, all, sizeof *against, "the turns") : NULL, (*points)[3] = against ? take(&r, all, sizeof *points, "the places in the picture") : NULL;
    right = points && bones_know(&b->bones, names, (int)joints, why)
         && ((all_finite(*still, joints * 3) && all_finite(*places, 3 * 3 * all)) || refuse(why, "it holds something that is no number."));
    if (right) {
        *b = (struct body){ frames, b->bones, malloc(joints * sizeof *b->still), malloc(all * sizeof *b->points), malloc(all * sizeof *b->places), malloc(all * sizeof *b->turned) };
        right = (b->still && b->points && b->places && b->turned) || refuse(why, "there is no memory for it.");
    }
    if (right) {
        memcpy(b->still, still, joints * sizeof *still);
        memcpy(b->points, points, all * sizeof *points);
        for (size_t i = 0; i < all; i++) for (int k = 0; k < 3; k++) b->places[i][k] = places[i][k];
        for (int f = 0; f < frames; f++) bones_turn(&b->bones, against + f * joints, b->turned + f * joints);
        right = turns_fit(b, places, why);
        if (right && way == MIRRORED) turn_back(b);
    }
    file_close(file);
    return right;
}

static double middle_of_three(double a, double b, double c) { return max(min(a, b), min(max(a, b), c)); }

/* Where the hips are is taken from the middle one of the three, as one may be far off: how far away somebody is, one camera sees worst. So it is done in the picture and
 * in depth, each by itself. The other joints are taken against the hips, and are the mean of all three, and so are the turns. */
static void make_one(const struct body ways[WAYS], size_t at, double (*place)[3], double (*turn)[4])
{
    double hips[3];
    for (int k = 0; k < 3; k++) {
        double of[WAYS];
        for (int w = 0; w < WAYS; w++) of[w] = ways[w].places[at][k] / (k < 2 ? ways[w].places[at][2] : 1);
        hips[k] = middle_of_three(of[AS_FILMED], of[MIRRORED], of[WIDER]);
    }
    for (int k = 0; k < 2; k++) hips[k] *= hips[2];
    for (int j = 0; j < ways->bones.count; j++) {
        const double *first = ways[AS_FILMED].turned[at + j];
        double sum[4] = { 0 }, length = 0;
        for (int k = 0; k < 3; k++) place[j][k] = hips[k];
        for (int w = 0; w < WAYS; w++) {
            const double *t = ways[w].turned[at + j];
            double same = first[0] * t[0] + first[1] * t[1] + first[2] * t[2] + first[3] * t[3] < 0 ? -1 : 1;    /* a turn has two quaternions */
            for (int k = 0; k < 4; k++) sum[k] += same * t[k];
            for (int k = 0; k < 3; k++) place[j][k] += (ways[w].places[at + j][k] - ways[w].places[at][k]) / WAYS;
        }
        for (int k = 0; k < 4; k++) length += sum[k] * sum[k];
        for (int k = 0; k < 4; k++) turn[j][k] = sum[k] / sqrt(length);
    }
}

static bool put_numbers(struct bytes *b, const double *from, size_t count)
{
    bool right = true;
    for (size_t i = 0; right && i < count; i++) {
        float number = (float)from[i];
        right = bytes_put(b, &number, sizeof number);
    }
    return right;
}

static bool put_reading(const struct body ways[WAYS], const struct outlines *o, int dancer, const struct lens *lens, struct bytes *b)
{
    size_t joints = ways->bones.count, frames = o->head.frames, all = joints * frames;
    double (*places)[3] = malloc(all * sizeof *places), (*turns)[4] = malloc(all * sizeof *turns);
    uint32_t *doubts = malloc(frames * sizeof *doubts);
    int32_t *areas = malloc(frames * sizeof *areas);
    bool right = places && turns && doubts && areas;
    if (right) {
        for (int f = 0; f < o->head.frames; f++) {
            make_one(ways, f * joints, places + f * joints, turns + f * joints);
            areas[f] = mask_area(outline_of(o, f, dancer));
        }
        const double (*const read[WAYS])[3] = { ways[0].places, ways[1].places, ways[2].places };
        right = doubts_find(&ways->bones, o->head.frames, areas, read, doubts);
    }
    struct file_reading head = { .first = o->head.first, .frames = o->head.frames, .joints = (int32_t)joints, .focal = lens->focal, .middle_x = lens->middle_x, .middle_y = lens->middle_y };
    memcpy(head.dancer, o->names[dancer], sizeof head.dancer);
    right = right && bytes_begin(b) && bytes_put(b, &head, sizeof head) && bytes_put(b, ways->bones.names, joints * NAME_ROOM) && bytes_put(b, ways->still, joints * sizeof *ways->still)
         && put_numbers(b, *places, 3 * all) && put_numbers(b, *turns, 4 * all) && bytes_put(b, doubts, frames * sizeof *doubts) && bytes_put(b, areas, frames * sizeof *areas);
    for (int w = 0; right && w < WAYS; w++)
        right = put_numbers(b, *ways[w].places, 3 * all) && put_numbers(b, *ways[w].turned, 4 * all) && bytes_put(b, ways[w].points, all * sizeof *ways[w].points);
    free(places);
    free(turns);
    free(doubts);
    free(areas);
    return right;
}

bool reading_make(const wchar_t *const bodies[WAYS], const struct outlines *o, int dancer, const struct lens *lens, struct bytes *made, char why[REASON_ROOM])
{
    struct body ways[WAYS] = { 0 };
    bool right = true;
    char because[REASON_ROOM];
    for (int w = 0; right && w < WAYS; w++) {
        right = body_open(bodies[w], (enum way)w, o->head.frames, &ways[w], because) || refuse(why, "%ls: %s", bodies[w], because);
        right = right && (!memcmp(ways[w].bones.names, ways->bones.names, sizeof ways->bones.names) || refuse(why, "%ls: its joints are not those of the others.", bodies[w]));
    }
    right = right && (put_reading(ways, o, dancer, lens, made) || refuse(why, "there is no memory for the reading."));
    for (int w = 0; w < WAYS; w++) body_free(&ways[w]);
    return right;
}

static bool take_joints(struct reader *from, size_t all, struct joints *j)
{
    j->places = take(from, all, sizeof *j->places, "the joints");
    j->turns = j->places ? take(from, all, sizeof *j->turns, "the turns") : NULL;
    return j->turns != NULL;
}

bool reading_open(const wchar_t *path, struct reading *r, char why[REASON_ROOM])
{
    struct reader from = { .why = why };
    *r = (struct reading){ .file = file_open(path, &READING_FILE, &from) };
    const struct file_reading *h = r->head = r->file ? take(&from, 1, sizeof *r->head, "its beginning") : NULL;
    bool right = h && ((h->frames > 0 && h->joints > 0 && h->joints <= MOST_JOINTS && h->first >= 0 && ends(h->dancer, NAME_ROOM)) || refuse(why, "its numbers make no sense."));
    const void *names = right ? take(&from, h->joints, NAME_ROOM, "the names") : NULL;
    size_t frames = right ? h->frames : 0, all = right ? frames * h->joints : 0;
    right = names && bones_know(&r->bones, names, h->joints, why) && (r->still = take(&from, h->joints, sizeof *r->still, "how she stands")) != NULL
         && take_joints(&from, all, &r->one) && (r->doubts = take(&from, frames, sizeof *r->doubts, "the doubts")) != NULL
         && (r->areas = take(&from, frames, sizeof *r->areas, "how much is seen")) != NULL;
    for (int w = 0; right && w < WAYS; w++)
        right = take_joints(&from, all, &r->ways[w]) && (r->points[w] = take(&from, all, sizeof **r->points, "the places in the picture")) != NULL;
    if (!right) reading_close(r);
    return right;
}

void reading_close(struct reading *r)
{
    file_close(r->file);
    *r = (struct reading){ 0 };
}
