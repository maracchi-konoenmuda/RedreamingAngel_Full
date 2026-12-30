/* by_steadiness.c: the checks of how she gets from one place to the next, held against her dancer: joints that bend to and fro, head and hands that go to and fro, and hips that brake
 *                  and set off again, where the dancer's do not.
 * In:     the scene
 * Out:    what each found, with the lines of the dance's text that move her there, and what it could not look at
 * Test:   tests/6_check/test_steadiness.c
 *
 * A joint that trembles is where it should be in every single frame, so no check of places sees it. What tells it is how far it goes in a short while beyond the way from where it was to where
 * it is afterwards. The dancer does some of that too, and so does the reading of them: only what she has more than the most of theirs near by counts. */
#include "all_held.h"
#include "checks.h"
#include "even.h"
#include "exact.h"
#include "limits.h"
#include "memory.h"
#include "moved_by.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { AROUND = FRAMES_A_SECOND / 5 };       /* frames before and after; in 0.4 s a joint that goes one way is there, and who trembles has turned back twice. Over a longer while each new move is one to and fro */
enum { NEAR_BY = 9 };                        /* frames, an odd number; so far from hers the dancer's may lie: she may be some frames early or late */
enum { AT_LEAST = 3 };                       /* frames; one or two beyond the limit are its edge */

/* ---- One thing of hers and the same of theirs ---- */

/* Frame by frame; shown: whether it can be told of the dancer; there: whether it can in all frames around. */
struct pair { double *hers, *theirs; bool *shown, *there; };
static struct pair pair_for(int count) { return (struct pair){ room_for(count, sizeof(double)), room_for(count, sizeof(double)), room_for(count, sizeof(bool)), room_for(count, sizeof(bool)) }; }
static void pair_free(struct pair *p)
{
    free(p->hers);
    free(p->theirs);
    free(p->shown);
    free(p->there);
}

static void all_around(const bool *is, int count, bool *there)
{
    int run = 0;    /* how many follow each other up to here */
    for (int i = 0; i < count; i++) {
        run = is[i] ? run + 1 : 0;
        if (i >= AROUND) there[i - AROUND] = run > 2 * AROUND;
    }
}

/* row: so many numbers for each frame. Their way in the frames around, less the straight one from its beginning to its end. */
static double between_rows(const double *row, int each, int a, int b)
{
    double sum = 0;
    for (int k = 0; k < each; k++) sum += (row[a * each + k] - row[b * each + k]) * (row[a * each + k] - row[b * each + k]);
    return sqrt(sum);
}
static void to_and_fro(const double *row, int count, int each, double *much)
{
    double *gone = room_for(count, sizeof *gone);
    for (int i = 1; i < count; i++) gone[i] = gone[i - 1] + between_rows(row, each, i, i - 1);
    for (int i = AROUND; i < count - AROUND; i++) much[i] = fmax(gone[i + AROUND] - gone[i - AROUND] - between_rows(row, each, i + AROUND, i - AROUND), 0);
    free(gone);
}
/* How much slower it is than it was before and will be again, in the frames around. */
static void slows_down(const double *speed, int count, double *much)
{
    for (int i = 0; i < count; i++) {
        double before = speed[i], after = speed[i];
        for (int k = 1; k <= AROUND; k++) { before = fmax(before, speed[max(i - k, 0)]); after = fmax(after, speed[min(i + k, count - 1)]); }
        much[i] = fmin(before, after) - speed[i];
    }
}
/* The dancer is not held to the frame. */
static void most_near_by(double *row, int count)
{
    double *most = room_for(count, sizeof *most);
    largest_near(row, count, NEAR_BY, most);
    memcpy(row, most, count * sizeof *row);
    free(most);
}

/* ---- What is said ---- */

struct told { const struct scene *scene; const struct pair *pair; int dancer, side, first; enum limb limb; const char *form; double units; };    /* first: the stretch's first frame; form: how hers and the dancer's are said */
static void tell_both(const void *of, int at, char what[WHO_ROOM])
{
    const struct told *t = of;
    sprintf_s(what, WHO_ROOM, t->form, t->pair->hers[at] * t->units, t->pair->theirs[at] * t->units);
    moved_by_lines(t->scene, t->dancer, t->limb, t->side, (struct frames){ t->first + at - AROUND, t->first + at + AROUND }, what);
}
static void tell_more(const struct stretch *t, const struct told *told, const struct all_held *all, struct found *found, int outfit, const char *who)
{
    const struct pair *p = told->pair;
    const int count = all->count;
    float *more = room_for(count, sizeof *more);
    bool any = false;
    for (int i = 0; i < count; i++) { more[i] = (float)fmax(p->hers[i] - p->theirs[i], 0); any |= p->there[i] && in_section(told->scene, t, i, i + 1); }
    found_where(found, &(struct along){ .much = more, .there = p->there, .from = t->first, .count = count, .says = tell_both, .of = told, .short_is_nothing = true }, AT_LEAST, outfit, who);
    if (!any) nothing_to_compare(t, found, outfit, who, "as the dancer is never seen there for long enough");
    else all_held_hidden(told->scene, t, all, p->shown, found, outfit, who);
    free(more);
}

/* ---- Joints that bend to and fro ---- */

static const struct { const char *name; int from, at, to; enum limb limb; } BENDS[] = {    /* the angle at a joint between two others. Of the hands no reading is good enough for a wrist */
    { "knee", THIGH, CALF, FOOT, LIMB_LEG }, { "elbow", UPPER_ARM, FOREARM, HAND, LIMB_ARM }, { "ankle", CALF, FOOT, TOE, LIMB_LEG },
};
enum { BEND_COUNT = sizeof BENDS / sizeof *BENDS };

static void take_bends(const struct stretch *t, const struct all_held *all, int bend, int side, bool flat, struct pair *p)
{
    const struct bent joints = { joint_of(BENDS[bend].from, side), joint_of(BENDS[bend].at, side), joint_of(BENDS[bend].to, side) };
    double *hers = room_for(all->count, sizeof *hers), *theirs = room_for(all->count, sizeof *theirs);
    all_held_bends(all, t, joints, flat, hers, theirs, p->shown);
    all_around(p->shown, all->count, p->there);
    to_and_fro(hers, all->count, 1, p->hers);
    to_and_fro(theirs, all->count, 1, p->theirs);
    most_near_by(p->theirs, all->count);
    free(hers);
    free(theirs);
}

static void compare_bends(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!all_held_take(s, t, m, outfit, dancer, found, &all)) return;
    for (int bend = 0; bend < BEND_COUNT; bend++) for (int side = 0; side < SIDES; side++) {
        char who[WHO_ROOM];
        struct pair space = pair_for(all.count), flat = pair_for(all.count);
        take_bends(t, &all, bend, side, false, &space);
        take_bends(t, &all, bend, side, true, &flat);
        for (int i = 0; i < all.count; i++)    /* the picture has a vote too, where it shows it */
            if (flat.there[i] && flat.hers[i] - flat.theirs[i] < space.hers[i] - space.theirs[i]) { space.hers[i] = flat.hers[i]; space.theirs[i] = flat.theirs[i]; }
        scene_whose(s, dancer, side, BENDS[bend].name, who);
        tell_more(t, &(struct told){ s, &space, dancer, side, t->first, BENDS[bend].limb, "%.0f to and fro, the dancer's %.0f", 1 }, &all, found, outfit, who);
        pair_free(&space);
        pair_free(&flat);
    }
    all_held_free(&all);
}
void look_for_trembling_joints(const struct scene *s, struct found *found) { by_the_video(s, found, compare_bends); }

/* ---- Head and hands that go to and fro ---- */

static const struct { const char *name; int joint; enum limb limb; } GOES[] = { { "head", HEAD, LIMB_HEAD }, { "wrist", HAND, LIMB_ARM } };
enum { GOES_COUNT = sizeof GOES / sizeof *GOES };

/* Only aside and up: how far away something is, shakes most in the reading. */
static void compare_ways(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!all_held_take(s, t, m, outfit, dancer, found, &all)) return;
    double *hers = room_for(2 * (size_t)all.count, sizeof *hers), *theirs = room_for(2 * (size_t)all.count, sizeof *theirs), *even = room_for(2 * (size_t)all.count, sizeof *even);
    for (int k = 0; k < GOES_COUNT; k++) for (int side = 0; side < sides_of(GOES[k].joint); side++) {
        const int joint = joint_of(GOES[k].joint, side);
        char who[WHO_ROOM];
        struct pair p = pair_for(all.count);
        for (int i = 0; i < all.count; i++) {
            const struct held *h = &all.at[i];
            p.shown[i] = all.there[i] && h->laid->shown[joint][h->picture];
            hers[2 * i] = h->hers[joint].x;
            hers[2 * i + 1] = h->hers[joint].y;
            theirs[2 * i] = h->theirs[joint].x;
            theirs[2 * i + 1] = h->theirs[joint].y;
        }
        all_around(p.shown, all.count, p.there);
        all_held_whole(&all, t, 2, hers);
        all_held_whole(&all, t, 2, theirs);
        even_columns(hers, all.count, 2, JOINTS_EVENED, false, even);
        to_and_fro(even, all.count, 2, p.hers);
        to_and_fro(theirs, all.count, 2, p.theirs);
        most_near_by(p.theirs, all.count);
        if (GOES[k].joint < THIGH) sprintf_s(who, WHO_ROOM, "%.80s's %s", s->text->dancers[dancer].name, GOES[k].name);
        else scene_whose(s, dancer, side, GOES[k].name, who);
        tell_more(t, &(struct told){ s, &p, dancer, side, t->first, GOES[k].limb, "%.0f cm to and fro, the dancer's %.0f", 100 }, &all, found, outfit, who);
        pair_free(&p);
    }
    free(hers);
    free(theirs);
    free(even);
    all_held_free(&all);
}
void look_for_twitches(const struct scene *s, struct found *found) { by_the_video(s, found, compare_ways); }

/* ---- Hips that brake and set off again ---- */

static double hips_x(const struct vec j[JOINTS]) { return (j[joint_of(THIGH, LEFT)].x + j[joint_of(THIGH, RIGHT)].x) / 2; }
static void speed_aside(const double *x, int count, double *speed) { for (int i = 1; i < count - 1; i++) speed[i] = fabs(x[i + 1] - x[i - 1]) / 2 * FRAMES_A_SECOND; }

static void compare_hips(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!all_held_take(s, t, m, outfit, dancer, found, &all)) return;
    double *x = room_for(all.count, sizeof *x), *even = room_for(all.count, sizeof *even), *speed = room_for(all.count, sizeof *speed);
    struct pair p = pair_for(all.count);
    for (int theirs = 0; theirs < 2; theirs++) {
        for (int i = 0; i < all.count; i++) x[i] = hips_x(theirs ? all.at[i].theirs : all.at[i].hers);
        all_held_whole(&all, t, 1, x);
        even_softly(x, all.count, JOINTS_EVENED, even);
        speed_aside(even, all.count, speed);
        slows_down(speed, all.count, theirs ? p.theirs : p.hers);
    }
    most_near_by(p.theirs, all.count);
    memcpy(p.shown, all.there, all.count * sizeof *p.shown);
    all_around(p.shown, all.count, p.there);
    char who[WHO_ROOM];
    sprintf_s(who, WHO_ROOM, "%.80s's hips", s->text->dancers[dancer].name);
    tell_more(t, &(struct told){ s, &p, dancer, LEFT, t->first, LIMB_HIPS, "%.0f cm/s slower for a moment, the dancer's %.0f", 100 }, &all, found, outfit, who);
    pair_free(&p);
    free(x);
    free(even);
    free(speed);
    all_held_free(&all);
}
void look_for_braking_hips(const struct scene *s, struct found *found) { by_the_video(s, found, compare_hips); }
