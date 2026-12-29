/* hands.c: brings a dancer's hands out of her clothes: finds the shortest way ahead of her and up on which hand and forearm only rest on her, for all her outfits at once.
 * In:     a dancer in all her outfits, in each frame of a section, with her chest as it gives way; where a hand is to stay
 * Out:    how far each hand comes ahead and up in each frame, laid on these poses, and her chest as it gives way then
 * Test:   tests/3_clear/test_chest.c
 *
 * First many ways are tried in each frame, and from frame to frame the best row of them is taken: a fist that is deep in her has her surface above it and below it, and the
 * nearest way out of there says nothing about the best one. What is left then is little, and goes out the way her surface faces. */
#include "hands.h"
#include "agreed.h"
#include "even.h"
#include "memory.h"
#include "set_arm.h"
#include <stdlib.h>
#include <string.h>

static const double RESTS = 0.002;                           /* m; so deep a hand or forearm may rest in clothes, as soft cloth is; more than her chest is left with, so that this gives way first */
static const double IS_A_WAY = 0.3;                          /* of 1: a way on which an arm comes out by less than that for each metre is no cure, and it stays where the dancer has it */
static const double UP_COSTS = 0.7;                          /* of 1: a hand rather goes up than ahead: lifted along her it still looks laid on her, and pushed away it does not */
static const double TOGETHER = 0.1, APART = 0.25;            /* m between two wrists: up to the first both hands go as one, from the second on each by itself */
enum { OUT_REACH = ARM_GIVES_WAY / 2, OUT_TRIES = 6 };       /* frames on both sides over which it is made as large as it is anywhere, and again over which that comes and goes */

/* The ways that are tried: AHEAD_STEPS by UP_STEPS, STEP apart. */
enum { AHEAD_STEPS = 13, UP_STEPS = 7, WAYS = AHEAD_STEPS * UP_STEPS };
static const double STEP = 0.01;                             /* m; so the furthest is 12 cm ahead, as deep as a fist can be in her, and 6 up; what asks for more lies somewhere else */
static double way_ahead(int way) { return way / UP_STEPS * STEP; }
static double way_up(int way) { return way % UP_STEPS * STEP; }
static double furthest(void) { return hypot(way_ahead(WAYS - 1), way_up(WAYS - 1)); }

/* A frame in which no arm goes otherwise than it already does stays as it is. */
void set_arms(struct wears *w)
{
    int f;
    struct shots *s = &w->s;
#pragma omp parallel
    {
        struct at_work k = work_begin(s);
#pragma omp for schedule(dynamic, 4)
        for (f = 0; f < s->count; f++) {
            struct shot *shot = &s->of[f];
            if (!memcmp(shot->goes, shot->laid, sizeof shot->goes)) continue;
            for (int side = 0; side < SIDES; side++) arm_set(s, shot, &k, side, shot->goes[side]);
            shot_place_arms(s, shot, &k);
            memcpy(shot->laid, shot->goes, sizeof shot->laid);
            press_anew(w->press, f);
        }
        work_end(&k);
    }
}

enum { AHEAD, UP, HAND_WAYS };
struct coming {                                              /* of each hand, in each frame */
    double *needs[SIDES][HAND_WAYS], *most[SIDES][HAND_WAYS], *may[SIDES];    /* m: how far it has to come each way, and how far it may each way and in all */
    double *as_one;                                          /* of 1, how much both hands go as one */
    float (*in)[WAYS];                                       /* m: how deep it is on each way, by frame and side */
};

/* Not at all where it is to stay or the section ends, and near to that no further than it can go in the time. */
static void find_may(const struct shots *s, const struct arm_asked *asked, int first, double *may[SIDES])
{
    static const double COMES = 0.0025;                      /* m from one frame to the next, as an arm comes out of clothes */
    int count = s->count, last = (int)s->w->tracks.dance->clip.frames - 1;
    for (int side = 0; side < SIDES; side++) {
        double left = s->first ? 0 : furthest();
        for (int f = 0; f < count; f++) may[side][f] = left = asked[side].alone[first + f] || asked[side].held[first + f] > 0 || !s->elbow_can[side] ? 0 : fmin(left + COMES, furthest());
        left = s->first + count - 1 < last ? 0 : furthest();
        for (int f = count - 1; f >= 0; f--) may[side][f] = left = fmin(left + COMES, may[side][f]);
    }
}

struct coming *hands_begin(const struct shots *s, const struct arm_asked *asked, int first)
{
    struct coming *new = room_for(1, sizeof *new), c = { .as_one = room_for(s->count, sizeof(double)), .in = room_for((size_t)s->count * SIDES, sizeof *c.in) };
    for (int side = 0; side < SIDES; side++) {
        c.may[side] = room_for(s->count, sizeof(double));
        for (int way = 0; way < HAND_WAYS; way++) { c.needs[side][way] = room_for(s->count, sizeof(double)); c.most[side][way] = room_for(s->count, sizeof(double)); }
    }
    find_may(s, asked, first, c.may);
    for (int f = 0; f < s->count; f++)
        c.as_one[f] = fades(long_is(minus(bone_in(&s->of[f].pose, s->w->arms[LEFT].hand), bone_in(&s->of[f].pose, s->w->arms[RIGHT].hand))), TOGETHER, APART);
    *new = c;
    return new;
}
const double *hands_as_one(const struct coming *c) { return c->as_one; }
void hands_end(struct coming *c)
{
    for (int side = 0; side < SIDES; side++) { free(c->may[side]); for (int way = 0; way < HAND_WAYS; way++) { free(c->needs[side][way]); free(c->most[side][way]); } }
    free(c->as_one);
    free(c->in);
    free(c);
}

/* ---- All ways are tried ---- */

/* Both arms on all ways in one frame, one after another; the pose is as before afterwards. Only the points that are named: of forearms and hands. */
static void place_on_ways(const struct shots *s, struct shot *shot, struct at_work *k, const int *points, int count, struct vector *all, struct vector *places)
{
    for (int way = 0; way < WAYS; way++) {
        for (int side = 0; side < SIDES; side++) arm_set(s, shot, k, side, (struct arm_goes){ shot->goes[side].out, way_ahead(way), way_up(way) });
        skin_place_these(&s->arms, shot->pose.places, points, count, k->moved, all);
        for (int i = 0; i < count; i++) places[way * count + i] = all[points[i]];
    }
    for (int side = 0; side < SIDES; side++) arm_set(s, shot, k, side, shot->goes[side]);
}

static void try_ways(struct shots *s, struct coming *c)
{
    enum { AT_ONCE = 64, EACH = 2 };                         /* frames that are asked at once, or it would need much room; and every other point tells enough of how deep an arm is */
    int f, count = 0, *points = room_for(s->arms.count, sizeof *points);
    for (int i = 0; i < s->arms.count; i++) if (!s->is_upper[i] && i % EACH == 0) points[count++] = i;
    int each = count * WAYS, *triangles = room_for((size_t)AT_ONCE * each, sizeof *triangles);
    struct vector *places = room_for((size_t)AT_ONCE * each, sizeof *places);
    struct in_pose poses[AT_ONCE];
    for (int from = 0; from < s->count; from += AT_ONCE) {
        int now = min(AT_ONCE, s->count - from);
#pragma omp parallel
        {
            struct at_work k = work_begin(s);
            struct vector *all = room_for(s->arms.count, sizeof *all);
#pragma omp for schedule(dynamic, 1)
            for (f = 0; f < now; f++) {
                struct shot *shot = &s->of[from + f];
                place_on_ways(s, shot, &k, points, count, all, &places[(size_t)f * each]);
                poses[f] = (struct in_pose){ shot->body, &places[(size_t)f * each], shot_seen(s, &shot->pose) };
            }
            free(all);
            work_end(&k);
        }
        in_body_ask(&s->body, each, looks_within(s), poses, now, triangles);
#pragma omp parallel for schedule(dynamic, 1)
        for (f = 0; f < now; f++) for (int i = 0; i < each; i++) {
            size_t at = (size_t)f * each + i;
            if (triangles[at] == NOT_IN_HER) continue;
            float *in = &c->in[(size_t)(from + f) * SIDES + (point_is_of(&s->arms.points[points[i % count]], LEFT) ? LEFT : RIGHT)][i / count];
            *in = fmaxf(*in, (float)still_in(s, in_body_nearest(&s->body, poses[f].body, exactly(places[at]), triangles[at]).far, triangles[at], false));
        }
    }
    free(points);
    free(places);
    free(triangles);
}

/* From frame to frame the row of ways that costs least: how far the hand goes, how deep it is even so, and how much it goes to and fro. */
static void best_ways(struct coming *c, int side, int count)
{
    static const double CHANGES = 12;                        /* times what going so far costs in one frame: a hand does not come out for a few frames, or change its way for them */
    double (*cost)[WAYS] = room_for(count, sizeof *cost), (*apart)[WAYS] = room_for(WAYS, sizeof *apart);
    short (*from)[WAYS] = room_for(count, sizeof *from);
    for (int a = 0; a < WAYS; a++) for (int b = 0; b < WAYS; b++) apart[a][b] = CHANGES * hypot(way_ahead(a) - way_ahead(b), UP_COSTS * (way_up(a) - way_up(b)));
    for (int f = 0; f < count; f++) for (int way = 0; way < WAYS; way++) {
        const float *in = c->in[(size_t)f * SIDES + side], *other = c->in[(size_t)f * SIDES + 1 - side];
        double deep = fmax(in[way] - RESTS, 0) + c->as_one[f] * fmax(other[way] - RESTS, 0), best = 0;
        if (f) {
            best = INFINITY;
            for (int was = 0; was < WAYS; was++) if (cost[f - 1][was] + apart[was][way] < best) { best = cost[f - 1][was] + apart[was][way]; from[f][way] = (short)was; }
        }
        cost[f][way] = best + deep / IS_A_WAY + hypot(way_ahead(way), UP_COSTS * way_up(way));
        if (way && hypot(way_ahead(way), way_up(way)) > c->may[side][f] + STEP) cost[f][way] = INFINITY;
    }
    int way = 0;
    for (int a = 1; a < WAYS; a++) if (cost[count - 1][a] < cost[count - 1][way]) way = a;
    for (int f = count - 1; f >= 0; way = from[f--][way]) { c->needs[side][AHEAD][f] = way_ahead(way); c->needs[side][UP][f] = way_up(way); }
    free(cost);
    free(apart);
    free(from);
}

/* ---- What is left ---- */

/* The shortest way ahead and up that takes all points of an arm out: each says how much further that has to go the way it is out of her from there. */
struct way_out { double ahead, up, much; };
static struct way_out shortest_out(const struct way_out *all, int count)
{
    enum { ROUNDS = 60 };
    static const double SURE = 1e-6;                         /* m */
    const double up_gains = 1 / (UP_COSTS * UP_COSTS);
    struct way_out to = { 0 };
    double *pull = room_for(count, sizeof *pull);            /* of each, how hard it pulls: never away from its own way (Hildreth's method for the nearest point of such a region) */
    for (int round = 0; round < ROUNDS; round++) {
        double most = 0;
        for (int i = 0; i < count; i++) {
            const struct way_out *a = &all[i];
            double lacks = a->much - to.ahead * a->ahead - to.up * a->up, by = fmax(lacks / (a->ahead * a->ahead + up_gains * a->up * a->up), -pull[i]);
            pull[i] += by;
            to.ahead += by * a->ahead;
            to.up += by * a->up * up_gains;
            most = fmax(most, fabs(by));
        }
        if (most < SURE) break;
    }
    free(pull);
    return to;
}

/* m, by which each hand has to come further out in a frame. */
static void ask_hands(const struct shots *s, const struct shot *shot, struct way_out further[SIDES])
{
    struct ahead_of of = shot_seen(s, &shot->pose);
    struct way_out *all = room_for((size_t)shot->found_count + 1, sizeof *all);
    for (int side = 0; side < SIDES; side++) {
        int count = 0;
        double most = 0;
        for (int i = 0; i < shot->found_count; i++) {
            const struct within *p = &shot->found[i];
            struct way_out a = { inner(p->near_by.way, of.ahead), inner(p->near_by.way, of.up), p->near_by.far - RESTS };
            if (p->side != side || s->is_upper[p->point] || a.ahead < 0 || fmax(a.ahead, a.up) < IS_A_WAY) continue;
            all[count++] = a;                                /* those that lie on her too, so that none of them is pushed in */
            most = fmax(most, a.much);
        }
        if (most <= 0) continue;
        struct way_out to = shortest_out(all, count);
        if (hypot(to.ahead, to.up) * IS_A_WAY <= most) further[side] = to;    /* else some lead up and some down, and none of these is a way */
    }
    free(all);
}

/* What the hands need in one outfit is added to what they needed so far. False if none has to go further. */
static bool hands_need(struct shots *s, struct coming *c)
{
    int f;
    bool any = false;
    shots_find_within(s, NULL);
#pragma omp parallel for schedule(dynamic, 4) reduction(|| : any)
    for (f = 0; f < s->count; f++) {
        struct way_out more[SIDES] = { 0 };
        ask_hands(s, &s->of[f], more);
        for (int side = 0; side < SIDES; side++) {
            const struct arm_goes *a = &s->of[f].goes[side];
            if ((more[side].ahead <= 0 && more[side].up <= 0) || hand_goes(a) >= c->may[side][f] - IS_BESIDE) continue;
            double ahead = fmin(a->ahead + more[side].ahead, c->most[side][AHEAD][f]), up = fmin(a->up + more[side].up, c->most[side][UP][f]);
            if (ahead <= c->needs[side][AHEAD][f] && up <= c->needs[side][UP][f]) continue;
            c->needs[side][AHEAD][f] = fmax(c->needs[side][AHEAD][f], ahead);
            c->needs[side][UP][f] = fmax(c->needs[side][UP][f], up);
            any = true;
        }
    }
    return any;
}

/* ---- All of it ---- */

/* As far as they have to, softly. Hands that are together stay so: what one of them needs, the other goes along with. */
static void lay_hands(struct wears *all, int outfits, const struct coming *c)
{
    int count = all[0].s.count;
    double *with = room_for(count, sizeof *with), *wide = room_for(count, sizeof *wide), *now[HAND_WAYS], weights[2 * OUT_REACH + 1];
    bell(OUT_REACH, weights);
    for (int way = 0; way < HAND_WAYS; way++) now[way] = room_for(count, sizeof(double));
    for (int side = 0; side < SIDES; side++) {
        for (int way = 0; way < HAND_WAYS; way++) {
            for (int f = 0; f < count; f++) with[f] = fmax(c->needs[side][way][f], c->as_one[f] * c->needs[1 - side][way][f]);
            largest_near(with, count, 2 * OUT_REACH + 1, wide);
            even_by(wide, count, 1, weights, OUT_REACH, true, now[way]);
        }
        for (int f = 0; f < count; f++) {
            double far = hypot(now[AHEAD][f], now[UP][f]), share = far > c->may[side][f] ? c->may[side][f] / far : 1;
            for (int o = 0; o < outfits; o++) { struct arm_goes *a = &all[o].s.of[f].goes[side]; a->ahead = now[AHEAD][f] * share; a->up = now[UP][f] * share; }
        }
    }
    for (int o = 0; o < outfits; o++) { set_arms(&all[o]); press_all(&all[o].s, all[o].press, PRESS_TRIES); }
    for (int way = 0; way < HAND_WAYS; way++) free(now[way]);
    free(with);
    free(wide);
}

void hands_find_way(struct wears *all, int outfits, struct coming *c)
{
    for (int o = 0; o < outfits; o++) try_ways(&all[o].s, c);
    for (int side = 0; side < SIDES; side++) best_ways(c, side, all[0].s.count);
    lay_hands(all, outfits, c);
    for (int f = 0; f < all[0].s.count; f++) for (int side = 0; side < SIDES; side++) {
        const struct arm_goes *a = &all[0].s.of[f].goes[side];
        c->most[side][AHEAD][f] = a->ahead + STEP;           /* what is left is less than from one way to the next. If it is more, that way was no cure, and going on makes it worse */
        c->most[side][UP][f] = a->up + STEP;
    }
}

void hands_rest(struct wears *all, int outfits, struct coming *c)
{
    for (int time = 0; time < OUT_TRIES; time++) {
        bool any = false;
        for (int o = 0; o < outfits; o++) any = hands_need(&all[o].s, c) || any;
        if (!any) break;
        lay_hands(all, outfits, c);
    }
    for (int o = 0; o < outfits; o++) press_all(&all[o].s, all[o].press, PRESS_AT_LAST);
}
