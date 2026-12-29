/* beside.c: how far a dancer of ours is from the one in the rehearsal video whose steps she takes, by the same yardstick as the check.
 * In:     the readings of the video, and where her joints are on the stage
 * Out:    for each joint that is held against the dancer's, how far off it is
 * Test:   tests/2_wish/test_numbers.c
 *
 * The check has names of its own for joints and bodies, so nothing else of it is seen outside of this file. */
#include "beside.h"
#include "../6_check/held_against.h"
#include "../6_check/stands.h"
#include "even.h"
#include "memory.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

const char *const BESIDE_NAMES[BESIDE_JOINTS] = { "head", "left shoulder", "right shoulder", "left elbow", "right elbow", "left wrist", "right wrist", "left hip", "right hip", "left knee", "right knee", "left ankle", "right ankle", "left toes", "right toes", "whole body" };
enum { SHOULDERS = 1, ARMS = 3, LEGS = 7, KNEES = 9, ANKLES = 11, TOES = 13, WHOLE = 15 };    /* where these begin among them, left and right by turns */
enum { WANDERS = 45 };                                       /* frames on both sides: what is as long as both comes and goes, such as a swing of the hips from beat to beat, is no wandering */
static bool is_of_arm(int k) { return k >= ARMS && k < LEGS; }
static bool is_of_leg(int k) { return k >= KNEES && k < WHOLE; }
static int joint_nth(int k)
{
    static const int OF_SIDES[] = { UPPER_ARM, FOREARM, HAND, THIGH, CALF, FOOT, TOE };
    return k ? joint_of(OF_SIDES[(k - 1) / 2], (k - 1) % 2) : HEAD;
}
static_assert(JOINTS == ALL_JOINTS && THIGH == MIDDLE_JOINTS, "the joints of the check");

struct beside { struct scene scene; int dancer, first, count, inner, inner_count, *which; struct measured as; struct vec by; double *wanders, *wanders_back; struct off_by usual[BESIDE_JOINTS]; };    /* first: of the dance, and of all frames around; inner: which of these is the first that is asked for; which: of each frame, the reading that has it, or -1; as: as she was built, and how her feet stand; by: she is moved by so much; wanders: besides, in each frame, m to the right and further away; usual: how far off each joint is on the whole */

struct beside *beside_open(const struct dance_text *text, const wchar_t *data, int dancer, struct frames of, struct frames around, const struct vec built[ALL_JOINTS], char *why)
{
    struct beside *b = room_for(1, sizeof *b);
    b->scene.text = text;
    b->dancer = dancer;
    b->first = around.first - dance_text_frame(text->begins);
    b->count = around.last - around.first + 1;
    b->inner = of.first - around.first;
    b->inner_count = of.last - of.first + 1;
    b->which = room_for(b->count, sizeof *b->which);
    b->wanders = room_for(b->count, sizeof *b->wanders);
    b->wanders_back = room_for(b->count, sizeof *b->wanders_back);
    for (int j = 0; j < JOINTS; j++) b->as.built[j] = (struct vector){ (float)built[j].x, (float)built[j].y, (float)built[j].z };
    for (int f = 0; f < b->count; f++) {
        int i = 0;
        while (i < text->reading_count && (around.first + f < text->readings[i].frames.first || around.first + f > text->readings[i].frames.last)) i++;
        const char *not = i == text->reading_count ? "as nothing was read of the video there" : NULL;
        if (!not && !b->scene.is_read[i]) { readings_open(text, &text->readings[i], data, b->scene.readings[i]); b->scene.is_read[i] = true; }
        if (!not) not = held_not(&b->scene, i, dancer);
        if (not && f >= b->inner && f < b->inner + b->inner_count) { refuse(why, "frame %d cannot be held against the dancer in the video, %s.", around.first + f, not); beside_close(b); return NULL; }
        b->which[f] = not ? -1 : i;
    }
    return b;
}

void beside_close(struct beside *b)
{
    if (!b) return;
    for (int i = 0; i < MOST_READINGS; i++) if (b->scene.is_read[i]) readings_close(b->scene.readings[i], b->scene.text->dancer_count);
    free(b->which);
    free(b->wanders);
    free(b->wanders_back);
    free(b);
}

static void take_joints(const struct vec *joints, int count, struct measured *m)
{
    for (int j = 0; j < JOINTS; j++) for (int f = 0; f < count; f++) { const struct vec v = joints[(size_t)j * count + f]; m->joints[j][f] = (struct vector){ (float)v.x, (float)v.y, (float)v.z }; }
}

void beside_stands(struct beside *b, const struct vec *joints, int count)
{
    struct vector *all = room_for((size_t)JOINTS * count, sizeof *all);
    b->as.frames = count;
    for (int j = 0; j < JOINTS; j++) b->as.joints[j] = all + (size_t)j * count;
    take_joints(joints, count, &b->as);
    for (int side = 0; side < SIDES; side++) stands_take(&b->as, side);
    memset(b->as.joints, 0, sizeof b->as.joints);
    free(all);
}

/* So many frames from the one of those around on, each held against its picture. there: false if the dancer is hidden in it, or it has no picture. */
static struct held *hold_all(const struct beside *b, const struct vec *joints, int from, int count, bool *there)
{
    struct held *all_held = room_for(count, sizeof *all_held);
    struct measured m = b->as;
    const int first = b->first + from, all = first + count;                     /* the check asks by frames of the dance */
    struct vector *room = room_for((size_t)JOINTS * all, sizeof *room);
    m.frames = all;
    for (int j = 0; j < JOINTS; j++) m.joints[j] = room + (size_t)j * all + first;
    take_joints(joints, count, &m);
    for (int j = 0; j < JOINTS; j++) { if (first) m.joints[j][-1] = m.joints[j][0]; m.joints[j] -= first; }    /* a picture lies between two frames, and the first one's other frame is not asked for */
    for (int f = 0; f < count; f++) {
        struct held *h = &all_held[f];
        const int which = b->which[from + f];
        there[f] = which >= 0 && held_take(&b->scene, which, b->dancer, &m, first + f, h) && !b->scene.readings[which][b->dancer].hidden[h->picture];
    }
    free(room);
    return all_held;
}

static void off_in(const struct beside *b, const struct vec *joints, int from, int count_of, struct off_by *off)
{
    bool *there = room_for(count_of, sizeof *there);
    struct held *all = hold_all(b, joints, from, count_of, there);
    for (int f = 0; f < count_of; f++) {
        const struct held *h = &all[f];
        for (int k = 0; k < WHOLE; k++) {
            struct off_by *o = &off[f * BESIDE_JOINTS + k];
            *o = (struct off_by){ 0 };
            if (!there[f]) continue;
            const int joint = joint_nth(k);
            const struct vec off_by = held_joint_moved(h, joint, b->by);
            *o = (struct off_by){ h->laid->shown[joint][h->picture], off_by.x, off_by.y, h->worn[joint].z + b->by.z - h->theirs[joint].z };
        }
        struct off_by *of = &off[f * BESIDE_JOINTS];
        for (int k = ARMS; k < TOES; k++) {                  /* before what they go by is changed itself: a knee by its hip and its toes, an ankle by its toes, an arm by its shoulder */
            if (!is_of_arm(k) && !is_of_leg(k)) continue;
            const int side = (k - ARMS) % 2;
            const struct off_by *a = &of[(is_of_arm(k) ? SHOULDERS : TOES) + side], *other = k < ANKLES && k >= KNEES ? &of[LEGS + side] : a;
            of[k].right -= (a->right + other->right) / 2, of[k].down -= (a->down + other->down) / 2, of[k].back -= (a->back + other->back) / 2;
            of[k].is_shown = of[k].is_shown && a->is_shown && other->is_shown;
        }
        struct off_by whole = { 0 };
        int count = 0;
        for (int k = 0; k < ARMS; k++) if (of[k].is_shown) { whole.right += of[k].right; whole.back += of[k].back; count++; }
        if (count) whole = (struct off_by){ true, whole.right / count, 0, whole.back / count };
        for (int k = 0; k < WHOLE; k++) if (!is_of_arm(k) && !is_of_leg(k)) { of[k].right -= whole.right; of[k].back -= whole.back; of[k].is_shown = of[k].is_shown && count; }
        whole.right -= b->wanders[from + f], whole.back -= b->wanders_back[from + f];
        for (int k = TOES; k < WHOLE; k++) of[k].right -= b->wanders[from + f], of[k].back -= b->wanders_back[from + f];
        of[WHOLE] = whole;
        for (int k = 0; k < BESIDE_JOINTS; k++) of[k].right -= b->usual[k].right, of[k].down -= b->usual[k].down, of[k].back -= b->usual[k].back;
    }
    free(there);
    free(all);
}

/* How far head and shoulders are off in each frame, evened over so long that only what she wanders is left. */
static void take_wandering(struct beside *b, const struct off_by *off)
{
    double *sum = room_for(((size_t)b->count + 1) * 3, sizeof *sum);    /* up to each frame: how many, to the right, back */
    for (int f = 0; f < b->count; f++) {
        const struct off_by *o = &off[f * BESIDE_JOINTS + WHOLE];
        const double is[3] = { o->is_shown, o->right, o->back };
        for (int i = 0; i < 3; i++) sum[(f + 1) * 3 + i] = sum[f * 3 + i] + is[i];
    }
    for (int f = 0; f < b->count; f++) {
        const double *from = sum + (size_t)max(f - WANDERS, 0) * 3, *to = sum + ((size_t)min(f + WANDERS, b->count - 1) + 1) * 3, there = fmax(to[0] - from[0], 1);
        b->wanders[f] = (to[1] - from[1]) / there;
        b->wanders_back[f] = (to[2] - from[2]) / there;
    }
    free(sum);
}

void beside_place(struct beside *b, const struct vec *joints)
{
    bool *there = room_for(b->count, sizeof *there);
    struct held *h = hold_all(b, joints, 0, b->count, there);
    double *x = room_for(b->count, sizeof *x), *z = room_for(b->count, sizeof *z);
    int count = 0;
    for (int f = 0; f < b->count; f++) if (there[f]) { const struct vec by = minus(held_feet(h[f].theirs), held_feet(h[f].worn)); x[count] = by.x; z[count++] = by.z; }
    b->by = count ? (struct vec){ middle_of(x, count), 0, middle_of(z, count) } : (struct vec){ 0 };
    free(there);
    free(h);
    memset(b->usual, 0, sizeof b->usual);
    struct off_by *off = room_for((size_t)b->count * BESIDE_JOINTS, sizeof *off);
    double *y = room_for(b->count, sizeof *y);
    memset(b->wanders, 0, b->count * sizeof *b->wanders);
    memset(b->wanders_back, 0, b->count * sizeof *b->wanders_back);
    off_in(b, joints, 0, b->count, off);
    take_wandering(b, off);
    off_in(b, joints, 0, b->count, off);
    for (int k = 0; k < BESIDE_JOINTS; k++) {
        count = 0;
        for (int f = 0; f < b->count; f++) { const struct off_by *o = &off[f * BESIDE_JOINTS + k]; if (o->is_shown) { x[count] = o->right; y[count] = o->down; z[count++] = o->back; } }
        if (count && !is_of_arm(k)) b->usual[k] = (struct off_by){ true, middle_of(x, count), middle_of(y, count), middle_of(z, count) };
    }
    free(off);
    free(x);
    free(y);
    free(z);
}

void beside_off(const struct beside *b, const struct vec *joints, struct off_by *off) { off_in(b, joints, b->inner, b->inner_count, off); }
