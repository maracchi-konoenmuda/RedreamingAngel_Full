/* by_place.c: the checks that hold where a dancer stands, which way she faces, her legs and her joints against her dancer in the rehearsal video.
 * In:     the scene
 * Out:    what each found, and what it could not look at
 * Test:   tests/6_check/test_place.c
 *
 * All lengths are those of the studio, where the dancers are: ours is made as much smaller as the dance's text says. */
#include "checks.h"
#include "even.h"
#include "held.h"
#include "limits.h"
#include "memory.h"
#include "stretches.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- One dancer in one stretch ---- */

struct all_held { struct held *at; bool *there; float *much; int count; };    /* there: whether the dancer is seen in that frame; much: room for what is measured */

static void free_all(struct all_held *all)
{
    free(all->at);
    free(all->there);
    free(all->much);
}
static bool take_all(const struct scene *s, const struct stretch *t, const struct measured *m, int outfit, int dancer, struct found *found, struct all_held *all)
{
    const char *name = s->text->dancers[dancer].name;
    if (s->is_clip) { nothing_to_compare(t, found, outfit, name, "as the game's own clip is danced there, and the way out of it leads from that into the video"); return false; }
    *all = (struct all_held){ room_for(t->count, sizeof *all->at), room_for(t->count, sizeof *all->there), room_for(t->count, sizeof *all->much), t->count };
    bool any = false;    /* whether some reading of the section can be used */
    for (int i = 0, after; i < t->count; i = after) {    /* reading by reading */
        int which = t->filmed[i].which;
        const char *why = held_not(s, which, dancer);
        for (after = i; after < t->count && t->filmed[after].which == which; after++) all->there[after] = !why && held_take(s, which, dancer, m, t->first + after, &all->at[after]) && t->seen[after];
        if (why) found_not(found, t->first + i, t->first + after - 1, outfit, name, why);
        any |= !why && in_section(s, t, i, after);
    }
    if (!any) free_all(all);
    return any;
}
/* Whether the foot of a dancer who is there is planted. */
static bool is_planted(const struct stretch *t, const struct all_held *all, int i, int side) { return t->filmed[i].reading->feet[side].stands[all->at[i].picture]; }
typedef void (*says)(const void *of, int at, char what[WHO_ROOM]);
static void tell(const struct stretch *t, const struct all_held *all, struct found *found, int outfit, const char *who, says words)
{
    found_where(found, &(struct along){ .much = all->much, .there = all->there, .from = t->first, .count = all->count, .says = words, .of = all, .short_is_nothing = true }, HELD_FOR, outfit, who);
}

/* ---- Where she stands, and which way she faces ---- */

static struct vec stands_off(const struct held *h)
{
    struct vec off = minus(held_feet(h->hers), held_feet(h->theirs));
    off.z = held_nearest(off.z, held_unsure(h));
    return off;
}

static void which_way(const void *of, int at, char what[WHO_ROOM])
{
    const struct held *h = &((const struct all_held *)of)->at[at];
    struct vec off = stands_off(h);
    const char *way = fabs(off.x) > fabs(off.z) ? off.x > 0 ? "to the right of the picture" : "to the left of the picture" : off.z > 0 ? "to the back" : "to the front";
    sprintf_s(what, WHO_ROOM, "%s; how far back the dancer is, is sure to %.0f cm", way, (held_unsure(h).most - held_unsure(h).least) / 2 * 100);
}

static void compare_places(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!take_all(s, t, m, outfit, dancer, found, &all)) return;
    for (int i = 0; i < all.count; i++) {
        struct vec off = stands_off(&all.at[i]);
        all.much[i] = (float)hypot(off.x, off.z);
    }
    tell(t, &all, found, outfit, s->text->dancers[dancer].name, which_way);
    free_all(&all);
}
void look_for_places(const struct scene *s, struct found *found) { by_the_video(s, found, compare_places); }

static void which_faces(const void *of, int at, char what[WHO_ROOM])
{
    const struct held *h = &((const struct all_held *)of)->at[at];
    sprintf_s(what, WHO_ROOM, "the dancer to %.0f, she to %.0f", held_faces(h->theirs), held_faces(h->hers));
}
static void compare_facing(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!take_all(s, t, m, outfit, dancer, found, &all)) return;
    for (int i = 0; i < all.count; i++) all.much[i] = (float)fabs(remainder(held_faces(all.at[i].hers) - held_faces(all.at[i].theirs), 360));
    tell(t, &all, found, outfit, s->text->dancers[dancer].name, which_faces);
    free_all(&all);
}
void look_for_facing(const struct scene *s, struct found *found) { by_the_video(s, found, compare_facing); }

/* ---- Who stands on which side of whom ---- */

/* How far both ways are on opposite sides of 0: the shorter of them; 0 if they are on the same. */
static double opposite(double one, double other) { return one * other < 0 ? fmin(fabs(one), fabs(other)) : 0; }
/* The same of a way to the front or back that is unsure: it has to be so with the least and the most. */
static double surely_opposite(double hers, double theirs, struct unsure further) { return fmin(opposite(hers, theirs + further.least), opposite(hers, theirs + further.most)); }

static void compare_sides(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!take_all(s, t, m, outfit, dancer, found, &all)) return;
    bool *both = room_for(all.count, sizeof *both), *own = all.there;
    float *beside = room_for(all.count, sizeof *beside), *before = room_for(all.count, sizeof *before);
    all.there = both;
    for (int other = dancer + 1; other < s->text->dancer_count; other++) {    /* what cannot be seen of the other is told where the other is looked at */
        const struct measured *hers = &s->measured[other][outfit];
        if (!s->bodies[other][outfit].is_there) continue;
        for (int i = 0; i < all.count; i++) {
            struct held h;
            int which = t->filmed[i].which;
            both[i] = own[i] && !held_not(s, which, other) && held_take(s, which, other, hers, t->first + i, &h) && !s->readings[which][other].hidden[h.picture];
            if (!both[i]) continue;
            struct vec ours = minus(held_feet(h.hers), held_feet(all.at[i].hers)), theirs = minus(held_feet(h.theirs), held_feet(all.at[i].theirs));
            beside[i] = (float)opposite(ours.x, theirs.x);
            struct unsure its = held_unsure(&h), own_unsure = held_unsure(&all.at[i]);
            before[i] = (float)surely_opposite(ours.z, theirs.z, (struct unsure){ its.least - own_unsure.most, its.most - own_unsure.least });
        }
        char who[WHO_ROOM];
        struct all_held row = all;
        for (int back = 0; back < 2; back++) {
            sprintf_s(who, WHO_ROOM, "%.40s and %.40s, %s", s->text->dancers[dancer].name, s->text->dancers[other].name, back ? "front and back" : "left and right");
            row.much = back ? before : beside;
            tell(t, &row, found, outfit, who, NULL);
        }
    }
    all.there = own;
    free(both);
    free(beside);
    free(before);
    free_all(&all);
}
void look_for_sides(const struct scene *s, struct found *found) { by_the_video(s, found, compare_sides); }

/* ---- Her legs ---- */

/* From the right foot to the left one as she herself has it: x to her left, z to her front. as_long: of legs that are so many times as long.
 * further: so much further away the left foot is than it is said to be, against the right one. */
static struct vec between_feet(const struct vec j[JOINTS], double as_long, double further)
{
    struct vec to_left = minus(j[joint_of(THIGH, LEFT)], j[joint_of(THIGH, RIGHT)]), way = minus(held_foot(j, LEFT), held_foot(j, RIGHT));
    to_left = unit_vec((struct vec){ to_left.x, 0, to_left.z });
    way.z += further;
    return times((struct vec){ inner(way, to_left), 0, way.x * to_left.z - way.z * to_left.x }, as_long);
}

static void compare_legs(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!take_all(s, t, m, outfit, dancer, found, &all)) return;
    for (int front = 0; front < 2; front++) {
        char who[WHO_ROOM];
        for (int i = 0; i < all.count; i++) {
            const struct held *h = &all.at[i];
            struct unsure further = held_feet_unsure(h);
            struct vec hers = between_feet(h->hers, h->as_long, 0), least = between_feet(h->theirs, 1, further.least), most = between_feet(h->theirs, 1, further.most);
            all.much[i] = (float)(front ? fmin(opposite(hers.z, least.z), opposite(hers.z, most.z)) : fmin(opposite(hers.x, least.x), opposite(hers.x, most.x)));
        }
        sprintf_s(who, WHO_ROOM, "%.80s, %s", s->text->dancers[dancer].name, front ? "the other leg in front" : "legs crossed otherwise");
        tell(t, &all, found, outfit, who, NULL);
    }
    free_all(&all);
}
void look_for_wrong_legs(const struct scene *s, struct found *found) { by_the_video(s, found, compare_legs); }

static void which_stance(const void *of, int at, char what[WHO_ROOM])
{
    const struct held *h = &((const struct all_held *)of)->at[at];
    sprintf_s(what, WHO_ROOM, "feet %.0f cm apart, the dancer's %.0f", long_is(between_feet(h->hers, h->as_long, 0)) * 100, long_is(between_feet(h->theirs, 1, 0)) * 100);
}
static void compare_stances(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!take_all(s, t, m, outfit, dancer, found, &all)) return;
    bool any = false;
    for (int i = 0; i < all.count; i++) {
        const struct held *h = &all.at[i];
        all.there[i] = all.there[i] && is_planted(t, &all, i, LEFT) && is_planted(t, &all, i, RIGHT);
        any |= all.there[i] && in_section(s, t, i, i + 1);
        struct vec hers = between_feet(h->hers, h->as_long, 0), least = between_feet(h->theirs, 1, held_feet_unsure(h).least), most = between_feet(h->theirs, 1, held_feet_unsure(h).most);
        struct vec line = minus(most, least);    /* somewhere on it the dancer's foot is: what counts is the nearest */
        all.much[i] = (float)long_is(minus(hers, plus_times(least, line, limit(inner(minus(hers, least), line) / inner(line, line), 0, 1))));
    }
    tell(t, &all, found, outfit, s->text->dancers[dancer].name, which_stance);
    if (!any) nothing_to_compare(t, found, outfit, s->text->dancers[dancer].name, "as the dancer never stands on both feet there");
    free_all(&all);
}
void look_for_stances(const struct scene *s, struct found *found) { by_the_video(s, found, compare_stances); }

/* ---- Steps ---- */

struct spot_of { double x, z; };
static struct spot_of middle_spot(const double *x, const double *z, struct run r) { return (struct spot_of){ middle_of(x + r.first, r.after - r.first), middle_of(z + r.first, r.after - r.first) }; }
static struct spot_of goes(struct spot_of from, struct spot_of to) { return (struct spot_of){ to.x - from.x, to.z - from.z }; }
/* What share of a way another one goes, and what goes aside does not count. */
static double share_gone(struct spot_of hers, struct spot_of theirs) { return (hers.x * theirs.x + hers.z * theirs.z) / fmax(theirs.x * theirs.x + theirs.z * theirs.z, 1e-9); }

static bool any_of(const bool *these, struct run r)
{
    bool any = false;
    for (int i = r.first; i < r.after; i++) any |= these[i];
    return any;
}

/* A step is looked at from one stand to the next. So where the picture does not show one, the steps to it and from it are not looked at; nor is a foot that goes, but has no two stands. */
static void tell_lost_steps(const struct scene *s, const struct stretch *t, const struct all_held *all, int side, const bool *shown, int outfit, const char *who, struct found *found)
{
    bool *stands = room_for(all->count, sizeof *stands), *lost = room_for(all->count, sizeof *lost), goes = false, any = false;
    int seen_well = 0, gone = 0;    /* gone: when the stand before ended */
    for (int i = 0; i < all->count; i++) {
        stands[i] = all->there[i] && is_planted(t, all, i, side);
        goes |= all->there[i] && !stands[i] && in_section(s, t, i, i + 1);
    }
    for (struct run r = { 0 }; next_run(shown, all->count, &r);) seen_well++;
    for (struct run r = { 0 }; next_run(stands, all->count, &r); gone = r.after) {
        struct run next = r;
        if (any_of(shown, r)) continue;
        any = true;
        for (int i = gone, after = next_run(stands, all->count, &next) ? next.first : all->count; i < after; i++) lost[i] = true;
    }
    for (int i = 0; seen_well < 2 && goes && !any && i < all->count; i++) lost[i] = true;
    for (struct run r = { 0 }; next_run(lost, all->count, &r);)
        found_not(found, t->first + r.first, t->first + r.after - 1, outfit, who, "as the picture does not show where the dancer's foot stands before and after a step");
    free(stands);
    free(lost);
}

/* The dancer's foot stands, goes, and stands elsewhere: hers has to go as far in that time. Where the dancer's is, the picture and the reading each say; the shorter step of the two counts. */
static void look_at_foot(const struct scene *s, const struct stretch *t, const struct all_held *all, int side, int outfit, const char *who, struct found *found)
{
    enum { HERS, SHOE, READ, OF_THEM };
    double *x[OF_THEM], *z[OF_THEM];
    bool *stands = room_for(all->count, sizeof *stands);
    int ball = joint_of(TOE, side);
    for (int k = 0; k < OF_THEM; k++) { x[k] = room_for(all->count, sizeof *x[k]); z[k] = room_for(all->count, sizeof *z[k]); }
    for (int i = 0; i < all->count; i++) {
        const struct held *h = &all->at[i];
        if (!h->laid) continue;
        x[HERS][i] = h->hers[ball].x;
        z[HERS][i] = h->hers[ball].z;
        x[SHOE][i] = h->laid->shoe_x[side][h->picture];
        z[SHOE][i] = h->laid->shoe_z[side][h->picture];
        x[READ][i] = h->theirs[ball].x;
        z[READ][i] = h->theirs[ball].z;
        stands[i] = all->there[i] && is_planted(t, all, i, side) && h->laid->shown[ball][h->picture];
    }
    tell_lost_steps(s, t, all, side, stands, outfit, who, found);
    struct run before = { 0 }, r = { 0 };
    for (bool first = true; next_run(stands, all->count, &r); first = false, before = r) {
        if (first || !in_section(s, t, before.after, r.first)) continue;
        struct spot_of way[OF_THEM];
        for (int k = 0; k < OF_THEM; k++) way[k] = goes(middle_spot(x[k], z[k], before), middle_spot(x[k], z[k], r));
        double by_shoe = hypot(way[SHOE].x, way[SHOE].z), by_reading = hypot(way[READ].x, way[READ].z);
        if (fmin(by_shoe, by_reading) < STEP_AT_LEAST) continue;
        struct spot_of theirs = by_shoe < by_reading ? way[SHOE] : way[READ];
        char what[WHO_ROOM];
        double share = fmax(share_gone(way[HERS], way[SHOE]), share_gone(way[HERS], way[READ]));
        sprintf_s(what, WHO_ROOM, "%.0f cm, the dancer's %.0f", hypot(way[HERS].x, way[HERS].z) * 100, hypot(theirs.x, theirs.z) * 100);
        found_add(found, share, t->first + before.after, t->first + r.first - 1, outfit, who, what);
    }
    for (int k = 0; k < OF_THEM; k++) { free(x[k]); free(z[k]); }
    free(stands);
}
static void compare_steps(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!take_all(s, t, m, outfit, dancer, found, &all)) return;
    for (int side = 0; side < SIDES; side++) {
        char who[WHO_ROOM];
        scene_whose(s, dancer, side, "foot", who);
        look_at_foot(s, t, &all, side, outfit, who, found);
    }
    free_all(&all);
}
void look_for_short_steps(const struct scene *s, struct found *found) { by_the_video(s, found, compare_steps); }

/* ---- Her joints in the picture ---- */

/* How far a joint of hers is from where the picture has the dancer's, m at the dancer's distance; she is moved to where the dancer stands first, as that is looked at by itself. */
static struct vec joint_off(const struct held *h, int joint)
{
    double at[2] = { 0 };
    struct vec by = minus(held_feet(h->theirs), held_feet(h->worn));
    struct vec place = plus(h->worn[joint], (struct vec){ by.x, 0, by.z });
    if (!view_in_picture(&h->laid->studio, place, at)) return (struct vec){ 0 };
    const double *point = h->laid->points[joint][h->picture];
    double pixel = h->theirs[joint].z / h->laid->studio.focal;
    return (struct vec){ (at[0] - point[0]) * pixel, (at[1] - point[1]) * pixel, 0 };
}

struct of_joint { const struct all_held *all; int joint; };
static void which_off(const void *of, int at, char what[WHO_ROOM])
{
    const struct of_joint *it = of;
    struct vec off = joint_off(&it->all->at[at], it->joint);
    sprintf_s(what, WHO_ROOM, "%.0f to the %s and %.0f %s", fabs(off.x) * 100, off.x > 0 ? "right" : "left", fabs(off.y) * 100, off.y > 0 ? "down" : "up");
}

static void compare_joints(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    struct all_held all;
    if (!take_all(s, t, m, outfit, dancer, found, &all)) return;
    bool *shown = room_for(all.count, sizeof *shown);
    for (int k = 0; k < HELD_JOINT_COUNT; k++) for (int side = 0; side < sides_of(HELD_JOINTS[k].joint); side++) {
        int joint = joint_of(HELD_JOINTS[k].joint, side), hidden = 0, first = all.count, last = 0;
        char who[WHO_ROOM], why[WHO_ROOM];
        for (int i = 0; i < all.count; i++) {
            shown[i] = all.there[i] && all.at[i].laid->shown[joint][all.at[i].picture];
            if (shown[i]) { struct vec off = joint_off(&all.at[i], joint); all.much[i] = (float)hypot(off.x, off.y); }
            if (!all.there[i] || shown[i] || !in_section(s, t, i, i + 1)) continue;
            hidden++;
            first = min(first, i);
            last = i;
        }
        if (HELD_JOINTS[k].joint < THIGH) sprintf_s(who, WHO_ROOM, "%.80s's %s", s->text->dancers[dancer].name, HELD_JOINTS[k].name);
        else scene_whose(s, dancer, side, HELD_JOINTS[k].name, who);
        found_where(found, &(struct along){ .much = all.much, .there = shown, .from = t->first, .count = all.count, .says = which_off, .of = &(struct of_joint){ &all, joint }, .short_is_nothing = true }, HELD_FOR, outfit, who);
        if (!hidden) continue;
        sprintf_s(why, WHO_ROOM, "%.100s, in %d frames", who, hidden);
        found_not(found, t->first + first, t->first + last, outfit, why, "as the picture does not show it surely");
    }
    free(shown);
    free_all(&all);
}
void look_for_joints(const struct scene *s, struct found *found) { by_the_video(s, found, compare_joints); }
