/* follow.c: finds where in the picture each dancer of the rehearsal video and her hands are, and how fast the hands go.
 * In:     the lines "reading" of the dance's text, and the files that they name, of both kinds
 * Out:    that, frame by frame of a section, for each dancer; or why it cannot be used
 * Test:   tests/1_poses/test_poses.c
 *
 * All is taken from the picture itself: how far away from the camera something is, the reading knows worst. */
#include "follow.h"
#include "even.h"
#include "memory.h"
#include "result.h"
#include "seen.h"
#include "view.h"
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

enum { SHAKES = 5 };                         /* pictures; what is wrong in one or two of them alone goes */
static const double EYES_EVENED = 2;         /* pictures; the same for the eyes, which lie so close together that the line between them shakes more than a joint does */
static const double EVENED = 2;              /* pictures; the sigma of a bell curve that takes the shaking of a wrist, and leaves a stop of a fifth of a second */

/* The wrists go against her neck: whoever walks while her arms stay as they are holds her pose. */
enum { HIPS_THERE, NECK_THERE, WRIST_LEFT, WRIST_RIGHT, NEEDED };
static const char *const JOINTS[NEEDED] = { "Hips", "Neck1", "LeftHand", "RightHand" };
static const char *const KNUCKLES[SIDES] = { "LeftHandMiddle1", "RightHandMiddle1" };    /* the middle of a hand; if they were not read, the wrist has to do */

static double point_of(const struct seen *s, int picture, int joint, int axis)    /* the middle one of the ways in which she was read */
{
    double those[WAYS_SEEN];
    int count = 0;
    for (int way = 0; way < WAYS_SEEN; way++) if (s->ways[way].points) those[count++] = s->ways[way].points[(size_t)picture * s->joints + joint][axis];
    return middle_of(those, count);
}

static void take_speed(const struct seen *s, int wrist, int neck, const double *a_metre, double *faster)
{
    double *raw = room_for(s->pictures, sizeof *raw), *calm = room_for(s->pictures, sizeof *calm), *way[2];
    for (int axis = 0; axis < 2; axis++) {
        way[axis] = room_for(s->pictures, sizeof *way[axis]);
        for (int p = 0; p < s->pictures; p++) raw[p] = point_of(s, p, wrist, axis) - point_of(s, p, neck, axis);
        even_shakes(raw, s->pictures, SHAKES, calm);
        even_softly(calm, s->pictures, EVENED, way[axis]);
    }
    for (int p = 0; p < s->pictures; p++) {
        const int before = max(p - 1, 0), after = min(p + 1, s->pictures - 1);
        if (after > before) faster[p] = fmax(faster[p], hypot(way[0][after] - way[0][before], way[1][after] - way[1][before]) / (after - before) / a_metre[p] * FRAMES_A_SECOND);
    }
    free(raw);
    free(calm);
    free(way[0]);
    free(way[1]);
}

static void take_frame(const struct seen *s, int p, const int hands[SIDES], struct sighted *at)
{
    at->is_read = true;
    at->hidden = s->hidden[p];
    for (int side = 0; side < SIDES; side++) {
        for (int axis = 0; axis < 2; axis++) at->hands[side][axis] = point_of(s, p, hands[side], axis);
        at->sure[side] = point_of(s, p, hands[side], 2);
    }
    for (int axis = 0; axis < 2; axis++) {
        at->around[0][axis] = INFINITY, at->around[1][axis] = -INFINITY;
        for (int joint = 0; joint < s->joints; joint++) {
            const double is = point_of(s, p, joint, axis);
            at->around[0][axis] = fmin(at->around[0][axis], is);
            at->around[1][axis] = fmax(at->around[1][axis], is);
        }
    }
}

static struct vec *take_eye(const struct seen *s, const struct studio *studio, int joint)
{
    struct vec *raw = room_for(s->pictures, sizeof *raw), *even = room_for(s->pictures, sizeof *even);
    for (int p = 0; p < s->pictures; p++) raw[p] = view_from_camera(studio, s->one.places[(size_t)p * s->joints + joint]);
    even_columns(&raw->x, s->pictures, 3, EYES_EVENED, false, &even->x);
    free(raw);
    return even;
}

/* The frames of one line "reading" that belong to the section. */
static bool take_reading(const struct seen *s, const struct reading_text *r, const struct studio *studio, struct followed *to, char *why)
{
    int needed[NEEDED], hands[SIDES];
    for (int i = 0; i < NEEDED; i++) if ((needed[i] = seen_joint(s, JOINTS[i])) < 0) return refuse(why, "it has no joint \"%s\".", JOINTS[i]);
    for (int side = 0; side < SIDES; side++) if ((hands[side] = seen_joint(s, KNUCKLES[side])) < 0) hands[side] = needed[WRIST_LEFT + side];
    const int begins = (int)lround(r->begins * FRAMES_A_SECOND);
    double *a_metre = room_for(s->pictures, sizeof *a_metre), *faster = room_for(s->pictures, sizeof *faster);
    for (int p = 0; p < s->pictures; p++) a_metre[p] = studio->focal / s->ways[0].places[(size_t)p * s->joints + needed[HIPS_THERE]][2];
    for (int side = 0; side < SIDES; side++) take_speed(s, needed[WRIST_LEFT + side], needed[NECK_THERE], a_metre, faster);
    const int first = max(max(r->frames.first, to->of.first), begins), last = min(min(r->frames.last, to->of.last), begins + s->pictures - 1);
    for (int f = first; f <= last; f++) {
        struct sighted *at = &to->at[f - to->of.first];
        take_frame(s, f - begins, hands, at);
        at->a_metre = a_metre[f - begins];
        at->faster = faster[f - begins];
    }
    const int eyes[SIDES] = { seen_joint(s, "LeftEye"), seen_joint(s, "RightEye") };
    if (eyes[LEFT] >= 0 && eyes[RIGHT] >= 0) {
        struct vec *left = take_eye(s, studio, eyes[LEFT]), *right = take_eye(s, studio, eyes[RIGHT]);
        for (int f = first; f <= last; f++) {
            struct sighted *at = &to->at[f - to->of.first];
            at->has_face = true;
            at->faces = view_faces(left[f - begins], right[f - begins]);
        }
        free(left);
        free(right);
    }
    free(a_metre);
    free(faster);
    return true;
}

static bool open_reading(const struct dance_text *text, const struct reading_text *r, const wchar_t *data, const struct studio *studio, struct followed *to, char *why)
{
    wchar_t folder[PATH_ROOM], path[PATH_ROOM + FILE_ROOM];
    struct seen_outlines outlines = { 0 };
    const bool of_read = seen_is_of_read(r->outlines);
    char wrong[REASON_ROOM];
    swprintf_s(folder, _countof(folder), L"%s/%s", data, r->folder);
    swprintf_s(path, _countof(path), L"%s/%s", folder, r->outlines);
    if (!of_read && !seen_outlines_open(path, &outlines, wrong)) return refuse(why, "%ls cannot be used: %s", path, wrong);
    bool right = true;
    for (int i = 0; right && i < text->dancer_count; i++) {
        const struct dancer_text *who = &text->dancers[i];
        struct seen seen;
        right = of_read ? seen_open_of_read(folder, who->name, r->begins, &seen, wrong) : seen_open_earlier(folder, who->name, r->begins, &outlines, who->outline, studio, false, &seen, wrong);
        if (right) { right = take_reading(&seen, r, studio, &to[i], wrong); seen_free(&seen); }
        if (!right) refuse(why, "%ls cannot be used for %s: %s", folder, who->name, wrong);
    }
    seen_outlines_free(&outlines);
    return right;
}

bool follow(const struct dance_text *text, const wchar_t *data, struct frames of, struct followed *followed, int size[2], char why[REASON_ROOM])
{
    wchar_t path[PATH_ROOM];
    struct studio studio;
    int last = NO_FRAME;
    if (!text->studio[0]) return refuse(why, "the dance's text has no line \"studio\", which names the video's camera.");
    swprintf_s(path, _countof(path), L"%s/%s", data, text->studio);
    if (!studio_open(path, &studio, why)) return false;
    for (int k = 0; k < 2; k++) size[k] = (int)studio.size[k];
    for (int k = 0; k < text->reading_count; k++) if (text->readings[k].frames.first <= of.last && text->readings[k].frames.last >= of.first) last = max(last, text->readings[k].frames.last);
    if (last == NO_FRAME) return refuse(why, "nothing was read of these frames, so nobody knows where the hands are.");
    if (of.last == INT_MAX) of.last = last;                  /* the last section goes on to the end of the dance */
    for (int i = 0; i < text->dancer_count; i++) followed[i] = (struct followed){ of, room_for((size_t)of.last - of.first + 1, sizeof *followed[i].at) };
    for (int k = 0; k < text->reading_count; k++) {
        const struct reading_text *r = &text->readings[k];
        if (r->frames.first <= of.last && r->frames.last >= of.first && !open_reading(text, r, data, &studio, followed, why)) return false;
    }
    return true;
}

void follow_free(struct followed *followed, int count)
{
    for (int i = 0; i < count; i++) free(followed[i].at);
}
