/* body.c: a dancer as one of the three ways has read her.
 * In:     a file of GEM-X
 * Out:    where her joints are and how they are turned, in each frame; turned back if she was read mirrored
 * Test:   tests/1_read/test_read.c */
#include "body.h"
#include "mask.h"
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const double REBUILT_WITHIN = 0.005;    /* m, on the mean of a stretch. The earlier readings were within 0.001: the model bends a little at the joints. Above it bones.c is wrong */

void body_free(struct body *b)
{
    free(b->still);
    free(b->points);
    free(b->places);
    free(b->turned);
    *b = (struct body){ 0 };
}

bool body_room(struct body *b, int frames)
{
    size_t joints = b->bones.count, all = joints * frames;
    b->frames = frames;
    b->still = malloc(joints * sizeof *b->still);
    b->points = malloc(all * sizeof *b->points);
    b->places = malloc(all * sizeof *b->places);
    b->turned = malloc(all * sizeof *b->turned);
    return b->still && b->points && b->places && b->turned;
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
bool body_turn_back(struct body *b)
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
    bool right = places && turned && points;
    free(places);
    free(turned);
    free(points);
    return right;
}

static bool all_finite(const float *numbers, size_t count)
{
    for (size_t i = 0; i < count; i++) if (!isfinite(numbers[i])) return false;
    return true;
}

bool body_open(const wchar_t *path, enum way way, int frames, struct body *b, char why[REASON_ROOM])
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
        right = body_room(b, frames) || refuse(why, "there is no memory for it.");
    }
    if (right) {
        memcpy(b->still, still, joints * sizeof *still);
        memcpy(b->points, points, all * sizeof *points);
        for (size_t i = 0; i < all; i++) for (int k = 0; k < 3; k++) b->places[i][k] = places[i][k];
        for (int f = 0; f < frames; f++) bones_turn(&b->bones, against + f * joints, b->turned + f * joints);
        right = turns_fit(b, places, why) && (way != MIRRORED || body_turn_back(b) || refuse(why, "there is no memory for it."));
    }
    file_close(file);
    return right;
}
