/* by_bearing.c: the checks of how she holds herself, against her dancer: the leg she stands on, how high her hips are, whether her body is over her feet, how far apart her legs are, and which
 *               way her face looks.
 * In:     the scene
 * Out:    what each found, with the lines of the dance's text that move her there, and what it could not look at
 * Test:   tests/6_check/test_bearing.c
 *
 * The checks of places and joints let each of these pass: a knee that is bent 25 degrees too far moves no joint by 15 cm. What is told lasts a fifth of a second or longer. */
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

enum { HOLDS_FOR = FRAMES_A_SECOND / 5 };              /* frames; in less nobody sees how she holds herself, and she may be a little early or late */

/* What is measured of both in each frame. says: how it is said, for the frame that is worst. */
struct bearing;
typedef void (*words)(const struct bearing *b, int at, char what[WHO_ROOM]);
struct bearing { const struct scene *scene; const struct stretch *stretch; const struct all_held *all; const double *hers, *theirs; int dancer, side; enum limb limb; words says; };
static void say_bearing(const void *of, int at, char what[WHO_ROOM])
{
    const struct bearing *b = of;
    const int frame = b->stretch->first + at;
    b->says(b, at, what);
    moved_by_lines(b->scene, b->dancer, b->limb, b->side, (struct frames){ frame, frame }, what);
}
static void tell_bearing(const struct bearing *b, const float *much, const bool *there, struct found *found, int outfit, const char *who)
{
    const struct along a = { .much = much, .there = there, .from = b->stretch->first, .count = b->all->count, .says = say_bearing, .of = b, .short_is_nothing = true };
    found_where(found, &a, HOLDS_FOR, outfit, who);
}

static struct vec middle(const struct vec j[JOINTS], int joint) { return mix_vecs(j[joint_of(joint, LEFT)], j[joint_of(joint, RIGHT)], 0.5); }

/* A row of numbers of each: room for one that the checks fill frame by frame. */
struct rows { double *hers, *theirs, *even; float *much; bool *there; int count; };
static struct rows rows_for(int count)
{
    return (struct rows){ room_for(count, sizeof(double)), room_for(count, sizeof(double)), room_for(count, sizeof(double)), room_for(count, sizeof(float)), room_for(count, sizeof(bool)), count };
}
static void rows_free(struct rows *r)
{
    free(r->hers);
    free(r->theirs);
    free(r->even);
    free(r->much);
    free(r->there);
}
static void even_hers(const struct all_held *all, struct rows *r)
{
    all_held_whole(all, NULL, 1, r->hers);
    even_softly(r->hers, r->count, JOINTS_EVENED, r->even);
    memcpy(r->hers, r->even, r->count * sizeof *r->hers);
}

/* ---- The leg she stands on ---- */

static void say_knee(const struct bearing *b, int at, char what[WHO_ROOM]) { sprintf_s(what, WHO_ROOM, "bent by %.0f, the dancer's by %.0f", HALF_ROUND * DEGREES - b->hers[at], HALF_ROUND * DEGREES - b->theirs[at]); }

/* Whether the dancer stands on that leg: its foot is planted, and it is the lower one if both are. */
static bool bears(const struct stretch *t, const struct all_held *all, int i, int side)
{
    const struct vec *j = all->at[i].theirs;
    return all_held_planted(t, all, i, side) && (!all_held_planted(t, all, i, !side) || j[joint_of(FOOT, side)].y <= j[joint_of(FOOT, !side)].y);
}

static void compare_standing(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!all_held_take(s, t, m, outfit, dancer, found, &all)) return;
    for (int side = 0; side < SIDES; side++) {
        const struct bent joints = { joint_of(THIGH, side), joint_of(CALF, side), joint_of(FOOT, side) };
        struct rows space = rows_for(all.count), flat = rows_for(all.count);
        char who[WHO_ROOM];
        all_held_bends(&all, NULL, joints, false, space.hers, space.theirs, space.there);
        all_held_bends(&all, NULL, joints, true, flat.hers, flat.theirs, flat.there);
        for (int i = 0; i < all.count; i++) {
            const double more = space.hers[i] - space.theirs[i], seen = flat.hers[i] - flat.theirs[i];
            space.there[i] = space.there[i] && bears(t, &all, i, side);
            space.much[i] = (float)(!flat.there[i] ? fabs(more) : more * seen > 0 ? fmin(fabs(more), fabs(seen)) : 0);    /* the picture has a vote too, where it shows it */
        }
        scene_whose(s, dancer, side, "knee, which she stands on", who);
        tell_bearing(&(struct bearing){ s, t, &all, space.hers, space.theirs, dancer, side, LIMB_LEG, say_knee }, space.much, space.there, found, outfit, who);
        rows_free(&space);
        rows_free(&flat);
    }
    all_held_free(&all);
}
void look_for_standing_knees(const struct scene *s, struct found *found) { by_the_video(s, found, compare_standing); }

/* ---- Her hips and her chest over her feet ---- */

/* On a body like the dancer's, or long legs would count as standing tall. */
static double hips_high(const struct vec j[JOINTS]) { return middle(j, THIGH).y - fmin(j[joint_of(FOOT, LEFT)].y, j[joint_of(FOOT, RIGHT)].y); }
static void say_height(const struct bearing *b, int at, char what[WHO_ROOM])
{
    const double by = b->hers[at] - b->theirs[at];
    sprintf_s(what, WHO_ROOM, "%s over the lower foot than the dancer's", by < 0 ? "lower" : "higher");
}
static void compare_height(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!all_held_take(s, t, m, outfit, dancer, found, &all)) return;
    struct rows r = rows_for(all.count);
    char who[WHO_ROOM];
    for (int i = 0; i < all.count; i++) if (all.at[i].laid) { r.hers[i] = hips_high(all.at[i].worn); r.theirs[i] = hips_high(all.at[i].theirs); }
    even_hers(&all, &r);
    for (int i = 0; i < all.count; i++) r.much[i] = (float)fabs(r.hers[i] - r.theirs[i]);
    sprintf_s(who, WHO_ROOM, "%.80s's hips", s->text->dancers[dancer].name);
    tell_bearing(&(struct bearing){ s, t, &all, r.hers, r.theirs, dancer, LEFT, LIMB_HIPS, say_height }, r.much, all.there, found, outfit, who);
    rows_free(&r);
    all_held_free(&all);
}
void look_for_height_of_hips(const struct scene *s, struct found *found) { by_the_video(s, found, compare_height); }

/* How far hers is off the dancer's, each from between the feet. How far away it is, is unsure by as much as a shoe is. */
static struct vec off_feet(const struct held *h, int joint)
{
    static const double DEPTH_UNSURE = 0.08;           /* m; as held_unsure has it at the least */
    struct vec off = minus(minus(middle(h->worn, joint), middle(h->worn, FOOT)), minus(middle(h->theirs, joint), middle(h->theirs, FOOT)));
    return (struct vec){ off.x, 0, held_nearest(off.z, (struct unsure){ -DEPTH_UNSURE, DEPTH_UNSURE }) };
}
static void say_off_feet(const struct bearing *b, int at, char what[WHO_ROOM])
{
    const struct vec off = off_feet(&b->all->at[at], b->limb == LIMB_HIPS ? THIGH : UPPER_ARM);
    sprintf_s(what, WHO_ROOM, "further to the %s over the feet than the dancer's", fabs(off.x) >= fabs(off.z) ? off.x > 0 ? "right of the picture" : "left of the picture" : off.z > 0 ? "back" : "front");
}
static void compare_over_feet(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    static const struct { const char *name; int joint; enum limb limb; } PARTS[] = { { "hips", THIGH, LIMB_HIPS }, { "chest", UPPER_ARM, LIMB_CHEST } };
    struct all_held all;
    if (!all_held_take(s, t, m, outfit, dancer, found, &all)) return;
    for (int k = 0; k < _countof(PARTS); k++) {
        char who[WHO_ROOM];
        for (int i = 0; i < all.count; i++) all.much[i] = all.at[i].laid ? (float)long_is(off_feet(&all.at[i], PARTS[k].joint)) : 0;
        sprintf_s(who, WHO_ROOM, "%.80s's %s", s->text->dancers[dancer].name, PARTS[k].name);
        tell_bearing(&(struct bearing){ s, t, &all, NULL, NULL, dancer, LEFT, PARTS[k].limb, say_off_feet }, all.much, all.there, found, outfit, who);
    }
    all_held_free(&all);
}
void look_for_body_over_feet(const struct scene *s, struct found *found) { by_the_video(s, found, compare_over_feet); }

/* ---- How far apart her legs are ---- */

/* As the camera sees it: on her own body, as the owner sees that, and by the length of the leg, as they are not equally tall. */
static double apart(const struct vec j[JOINTS], int joint, double leg) { const struct vec by = minus(j[joint_of(joint, LEFT)], j[joint_of(joint, RIGHT)]); return hypot(by.x, by.y) / leg; }
static void say_apart(const struct bearing *b, int at, char what[WHO_ROOM]) { sprintf_s(what, WHO_ROOM, "%.0f %% of a leg apart, the dancer's %.0f", b->hers[at] * 100, b->theirs[at] * 100); }
static void compare_apart(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    static const struct { const char *name; int joint; } PAIRS[] = { { "knees", CALF }, { "feet", FOOT } };
    struct all_held all;
    if (!all_held_take(s, t, m, outfit, dancer, found, &all)) return;
    for (int k = 0; k < _countof(PAIRS); k++) {
        struct rows r = rows_for(all.count);
        char who[WHO_ROOM];
        for (int i = 0; i < all.count; i++) {
            const struct held *h = &all.at[i];
            if (!h->laid) continue;
            const double leg = h->laid->lengths.shin + h->laid->lengths.thigh;
            r.hers[i] = apart(h->hers, PAIRS[k].joint, leg / h->as_long);
            r.theirs[i] = apart(h->theirs, PAIRS[k].joint, leg);
        }
        even_hers(&all, &r);
        for (int i = 0; i < all.count; i++) r.much[i] = (float)fmax(r.hers[i] - r.theirs[i], 0);    /* closer together never looked wrong */
        sprintf_s(who, WHO_ROOM, "%.80s's %s", s->text->dancers[dancer].name, PAIRS[k].name);
        tell_bearing(&(struct bearing){ s, t, &all, r.hers, r.theirs, dancer, LEFT, LIMB_LEGS, say_apart }, r.much, all.there, found, outfit, who);
        rows_free(&r);
    }
    all_held_free(&all);
}
void look_for_legs_apart(const struct scene *s, struct found *found) { by_the_video(s, found, compare_apart); }

/* ---- Which way her face looks ---- */

static void say_face(const struct bearing *b, int at, char what[WHO_ROOM]) { sprintf_s(what, WHO_ROOM, "the dancer to %d, she to %d", (int)lround(b->all->at[at].their_face), (int)lround(b->all->at[at].her_face)); }
static void compare_faces(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!all_held_take(s, t, m, outfit, dancer, found, &all)) return;
    const char *name = s->text->dancers[dancer].name;
    bool *blind = room_for(all.count, sizeof *blind);
    for (int i = 0; i < all.count; i++) {
        const struct held *h = &all.at[i];
        blind[i] = all.there[i] && !h->knows_faces;
        all.there[i] = all.there[i] && h->knows_faces;
        all.much[i] = (float)fabs(remainder(h->her_face - h->their_face, 360));
    }
    for (struct run r = { 0 }; next_run(blind, all.count, &r);) found_not(found, t->first + r.first, t->first + r.after - 1, outfit, name, "as the reading has no eyes");
    free(blind);
    tell_bearing(&(struct bearing){ s, t, &all, NULL, NULL, dancer, LEFT, LIMB_HEAD, say_face }, all.much, all.there, found, outfit, name);
    all_held_free(&all);
}
void look_for_faces_turned(const struct scene *s, struct found *found) { by_the_video(s, found, compare_faces); }
