/* feet.c: sets the feet down where they stand, keeps them there, and has the hips and the legs go along.
 * In:     where the ankles, the balls of the feet and the hips are as read, which foot stands when, and what the dance's text says of feet that are lifted
 * Out:    where they are to be
 * Test:   tests/2_carry/test_carry.c */
#include "feet.h"
#include "even.h"
#include "footwork.h"
#include "legs.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

/* All these numbers are those of the earlier project, which gives no reason for their size; the accepted sections were made with them. */

/* Frames. A foot that stands so soon after the beginning stands from the beginning on, unless it is on its way there; else it stands there for so long. The larger the first, the more true steps near an end are lost. */
enum { AT_ONCE_THERE = 30, SHORT_STAND = 8 };
/* Frames. A longer stand at an end where the foot is in the air beyond is cut by so many, and so many are left for the air. The first is more than the second, so that something of the stand is left. */
enum { LONG_STAND = 40, LEAVES_AIR = 24, IN_AIR = 4 };
const double FOOT_IS_UP = 0.04;                      /* with less a foot that is hardly lifted beyond an end is given such frames, too */
/* m. A longer way is a step, and lifted at least so much, and so many times its length more, up to that length. With nothing it goes along the floor if it was read so. */
static const double NO_STEP = 0.04, LIFTS = 0.012, LIFTS_MORE = 0.09, LONGEST = 0.6;
enum { LETS_GO = 6 };                                /* frames; a foot counts as standing until it is up to 8 cm up, and is held down until then. So fast it is as high as it was read again: over more it is low for most of a leap, over fewer it snaps up */
/* Frames, and of 1 the last. The less it is evened, the more the hips go with each small thing that a foot is moved by; and by the last a foot counts a little even if both are in the air. */
static const double SET_EVENED = 1.3, STANDS_EVENED = 4, HIPS_EVENED = 7, STANDS_LEAST = 0.04;
/* Frames. Up and down the hips go as they were read, and with the feet only slowly. If the reading has a dancer too near, a foot that stands seems to be in the air, for the camera looks down on it, but the
 * hips do not, which are about as high as the camera. With the foot they would lose half of each bounce, in which the knee goes straight while the foot stands. */
static const double HIPS_UP_EVENED = 20;
static const double LIFT_ROUND = 1.2;                /* the smaller, the longer a lifted foot stays near the top */

/* ---- Set down ---- */

/* Whether a foot is on its way there from where it stands, or to it, and not only lifted a little or turned. */
static bool on_its_way(struct vec there, struct vec stands) { return hypot(there.x - stands.x, there.z - stands.z) > NO_STEP; }

/* The first and the last of what comes out lie at the ends. If the foot is on its way there, in a step that goes on over the end, that is the one frame there. */
static struct stands with_ends(const struct vec *ball, const struct stands *s, struct stretch of, const struct ends *ends, int side)
{
    struct stands to = { room_for((size_t)s->count + 4, sizeof *to.runs) };
    int n = of.count;
    if (!of.free_in && s->count && s->runs[0].first > AT_ONCE_THERE) to.runs[to.count++] = (struct run){ 0, SHORT_STAND + 1 };
    for (int i = 0; i < s->count; i++) to.runs[to.count++] = s->runs[i];
    if (!to.count && !of.free_in) to.runs[to.count++] = (struct run){ 0, SHORT_STAND + 1 };
    if (!to.count) return to;
    struct run *first = &to.runs[0], *last = &to.runs[to.count - 1];
    bool begins = first->first <= AT_ONCE_THERE, ends_there = last->after >= n - AT_ONCE_THERE + 1;
    bool comes = begins && on_its_way(ball[0], ball[first->first]), goes = ends_there && on_its_way(ball[n - 1], ball[last->after - 1]);
    if (begins && !comes) first->first = 0;
    if (ends_there && !goes) last->after = n;
    if (!ends_there && !of.free_out) { to.runs[to.count++] = (struct run){ n - SHORT_STAND - 1, n }; last++; }
    if (goes && !of.free_out) to.runs[to.count++] = (struct run){ n - 1, n };
    else if (!of.free_out && ends->last[side].y > ends->floor + FOOT_IS_UP && last->after - 1 - last->first > LONG_STAND) {
        last->after = n - LEAVES_AIR + 1;
        to.runs[to.count++] = (struct run){ n - IN_AIR, n };
    }
    bool up = !comes && ends->first[side].y > ends->floor + FOOT_IS_UP && first->after - 1 - first->first > LONG_STAND;
    if (!of.free_in && (comes || up)) {
        memmove(to.runs + 1, to.runs, to.count++ * sizeof *to.runs);
        if (up) to.runs[1].first = LEAVES_AIR;
        to.runs[0] = (struct run){ 0, up ? IN_AIR + 1 : 1 };
    }
    return to;
}

/* Where a foot stands goes by the ball of the dancer's foot: they turn on it, and then it stays while the ankle swings round it. A foot of ours is another length seen from above,
 * with its heel up, so ours would seem to go to and fro and come to stand beside the spot. */
static struct stood stood_begin(const struct vec *read, const struct stands *own, const struct ends *ends, int side, struct stretch of)
{
    struct stood foot = { with_ends(read, own, of, ends, side) };
    int count = foot.stands.count;
    foot.spots = room_for(count, sizeof *foot.spots);
    foot.settled = room_for(count, sizeof *foot.settled);
    for (int i = 0; i < count; i++) foot.spots[i].y = ends->floor;
    if (count && !of.free_out) { foot.spots[count - 1] = ends->last[side]; foot.settled[count - 1] = true; }
    if (count && !of.free_in) { foot.spots[0] = ends->first[side]; foot.settled[0] = true; }
    return foot;
}
static void stood_end(struct stood *foot) { free(foot->stands.runs); free(foot->spots); free(foot->settled); }

/* From one stand to the next what is added goes over evenly, and a step is lifted at least a little, but not if the foot drags. rest_from, rest_to: how far up it is moved in the middle of each of both
 * stands; at their ends it is held down although it lifts already, and by that much no step is to be lower. */
static void step_over(const struct vec *ball, struct vec *by, int w, int u, double rest_from, double rest_to, double floor_is, bool drags)
{
    struct vec from = by[w], to = by[u];
    double way = max(u - w, 1), up = -INFINITY, lets_go = fmin(LETS_GO, way / 2);
    for (int f = w; f <= u; f++) {
        double gone = eased((f - w) / way);
        by[f] = plus_times(from, minus(to, from), gone);
        by[f].y = rest_from + (rest_to - rest_from) * gone + (from.y - rest_from) * (1 - eased((f - w) / lets_go)) + (to.y - rest_to) * (1 - eased((u - f) / lets_go));
        up = fmax(up, ball[f].y + by[f].y - floor_is);
    }
    double far = long_is(minus(plus(ball[u], by[u]), plus(ball[w], by[w]))), needed = far > NO_STEP && !drags ? LIFTS + LIFTS_MORE * fmin(far, LONGEST) : 0;
    for (int f = w; f <= u && up < needed; f++) by[f].y += (needed - fmax(up, 0)) * pow(sin(HALF_ROUND * (f - w) / way), 2);
}

/* How far up a foot is moved in the middle of a stand. */
static double at_rest(const struct vec *by, struct run r)
{
    double *up = room_for(r.after - r.first, sizeof *up);
    for (int f = r.first; f < r.after; f++) up[f - r.first] = by[f].y;
    double rest = middle_of(up, r.after - r.first);
    free(up);
    return rest;
}

/* Whether the dance's text has a foot drag along the floor in one of these frames. */
static bool said_to_drag(const struct said_of_feet *said, int side, int first, int last)
{
    for (int i = 0; i < said->count; i++) if (said->lines[i].side == side && said->lines[i].is == FOOT_DRAGS && said->lines[i].frames.first - said->of.first <= last && said->lines[i].frames.last - said->of.first >= first) return true;
    return false;
}

/* How far the ball of a foot of ours is to be moved in each frame; and how much it stands. */
static void set_foot_down(const struct vec *ball, const struct stood *foot, const struct ends *ends, int side, const struct said_of_feet *said,
                          struct vec *by, double *stands)
{
    struct stretch of = said->of;
    int n = of.count;
    struct stands all = foot->stands;
    struct vec *raw = room_for(n, sizeof *raw);
    double *on = room_for(n, sizeof *on);
    for (int i = 0; i < all.count; i++) {
        struct run r = all.runs[i];
        for (int f = r.first; f < r.after; f++) { raw[f] = minus(foot->spots[i], ball[f]); on[f] = 1; }
        if (i) step_over(ball, raw, all.runs[i - 1].after - 1, r.first, at_rest(raw, all.runs[i - 1]), at_rest(raw, r), ends->floor, said_to_drag(said, side, all.runs[i - 1].after, r.first - 1));
    }
    if (all.count) {
        struct run first = all.runs[0], last = all.runs[all.count - 1];
        for (int f = 0; f < first.first; f++) raw[f] = raw[first.first];
        for (int f = last.after; f < n; f++) raw[f] = raw[last.after - 1];
    }
    for (int f = 0; f < n; f++) if (said_to_drag(said, side, f, f)) raw[f].y = ends->floor - ball[f].y;
    for (int i = 0; i < said->count; i++) {
        const struct foot_text *line = &said->lines[i];
        int first = max(line->frames.first - of.first, 0), last = min(line->frames.last - of.first, n - 1);
        if (line->side != side || line->is != FOOT_LIFTED) continue;
        for (int f = first; f <= last; f++) {
            double goal = ends->floor + line->high * pow(sin(HALF_ROUND * (f - first) / max(last - first, 1)), LIFT_ROUND);
            raw[f].y += fmax(goal - (ball[f].y + raw[f].y), 0);
        }
    }
    even_columns(&raw->x, n, 3, SET_EVENED, false, &by->x);
    even_softly(on, n, STANDS_EVENED, stands);
    for (int f = 0; f < n; f++) stands[f] += STANDS_LEAST;
    free(raw);
    free(on);
}

/* All of a stand comes nearer by as much, as nothing may slide. */
static void spots_nearer(struct stood *foot, const struct vec *nearer)
{
    for (int i = 0; i < foot->stands.count; i++) {
        struct run r = foot->stands.runs[i];
        struct vec all = { 0 };
        for (int f = r.first; f < r.after; f++) all = plus(all, nearer[f]);
        if (!foot->settled[i]) foot->spots[i] = plus_times(foot->spots[i], all, 1.0 / (r.after - r.first));
    }
}

/* balls: where the dancer's are; nearer: how far each foot of ours is nearer to her than the dancer's. */
static struct stance_off set_down_once(const struct skeleton *s, struct legs_at *l, struct vec *const nearer[SIDES], struct quat *const feet[SIDES], double *const fast[SIDES], const struct stands stands[SIDES],
                                       const struct ends *ends, const struct said_of_feet *said)
{
    int n = said->of.count;
    struct vec *by[SIDES], *ball = room_for(n, sizeof *ball), *raw = room_for(n, sizeof *raw), *along = room_for(n, sizeof *along);
    double *on[SIDES], *up = room_for(n, sizeof *up), *high = room_for(n, sizeof *high);
    struct stood stood[SIDES];
    for (int side = 0; side < SIDES; side++) stood[side] = stood_begin(l->balls[side], &stands[side], ends, side, said->of);
    struct stance_off off = stances_find(l->balls, stood);
    for (int side = 0; side < SIDES; side++) {
        struct vec *ankle = l->ankles[side];
        stands_from_touch(&stood[side].stands, fast[side], l->balls[side], said, side);
        spots_nearer(&stood[side], nearer[side]);
        by[side] = room_for(n, sizeof *by[side]);
        on[side] = room_for(n, sizeof *on[side]);
        for (int f = 0; f < n; f++) ankle[f] = plus(ankle[f], nearer[side][f]);
        for (int f = 0; f < n; f++) ball[f] = plus(ankle[f], turn_vec(feet[side][f], s->place[s->is[on_side(TOE, side)]]));
        set_foot_down(ball, &stood[side], ends, side, said, by[side], on[side]);
        stood_end(&stood[side]);
    }
    for (int f = 0; f < n; f++) raw[f] = times(plus(times(by[LEFT][f], on[LEFT][f]), times(by[RIGHT][f], on[RIGHT][f])), 1 / (on[LEFT][f] + on[RIGHT][f]));
    even_columns(&raw->x, n, 3, HIPS_EVENED, false, &along->x);
    for (int f = 0; f < n; f++) up[f] = raw[f].y;
    even_softly(up, n, HIPS_UP_EVENED, high);
    for (int f = 0; f < n; f++) {
        l->hips[f] = plus(l->hips[f], (struct vec){ along[f].x, high[f], along[f].z });
        for (int side = 0; side < SIDES; side++) l->ankles[side][f] = plus(l->ankles[side][f], by[side][f]);
    }
    for (int side = 0; side < SIDES; side++) { free(by[side]); free(on[side]); }
    free(ball);
    free(raw);
    free(along);
    free(up);
    free(high);
    return off;
}

/* ---- Strides ---- */

/* The dancer's ankle comes up high over the ball of a flat shoe as the heel does, and in high heels, which have it up already, ours hardly. So over the same stride a leg of ours has to be longer. The hips would
 * be drawn down by it, and she would sit in the other knee where the dancer stands tall. So the foot comes nearer until its leg is stretched no further than the dancer's. */
static const double LONG_LEG = 0.985, LONGEST_LEG = 0.996;    /* of its length; no leg shorter than the first draws anybody down, and none is longer than the second */
static const double NEARER = 0.12, NEARER_EVENED = 3;    /* m at most, and frames */
static const double UPRIGHT_LEG = 0.15;              /* so little does a foot help that is nearly under its hip: the larger, the less it is moved there */
enum { NEARER_TIMES = 4 };                           /* the feet are set down anew each time, as where one stands hangs on all of its stand and on the other foot */

static double leg_reach(struct vec hips, struct vec off, struct vec ankle) { return long_is(minus(ankle, plus(hips, off))); }

/* How far each foot comes nearer. read: how long each leg is as the dancer has it, in each frame. */
static void come_nearer(const struct skeleton *s, const struct vec *hips, struct vec *const offs[SIDES], struct vec *const ankles[SIDES], double *const read[SIDES], int count, struct vec *const nearer[SIDES])
{
    struct vec *more = room_for(count, sizeof *more), *even = room_for(count, sizeof *even);
    for (int side = 0; side < SIDES; side++) {
        double leg = leg_long(s, side);
        for (int f = 0; f < count; f++) {
            struct vec way = minus(plus(hips[f], offs[side][f]), ankles[side][f]);
            double reach = long_is(way), far = hypot(way.x, way.z) / reach, lacks = fmax(reach - limit(read[side][f], leg * LONG_LEG, leg * LONGEST_LEG), 0);
            more[f] = times((struct vec){ way.x, 0, way.z }, lacks / reach / (far * far + UPRIGHT_LEG));
        }
        even_columns(&more->x, count, 3, NEARER_EVENED, false, &even->x);
        for (int f = 0; f < count; f++) {
            struct vec now = plus(nearer[side][f], even[f]);
            nearer[side][f] = times(now, fmin(NEARER / fmax(long_is(now), 1e-9), 1));
        }
    }
    free(more);
    free(even);
}

struct stance_off feet_set_down(const struct skeleton *s, struct legs_at *l, struct quat *const feet[SIDES], double *const fast[SIDES], const struct stands stands[SIDES], const struct ends *ends,
                                const struct said_of_feet *said)
{
    int n = said->of.count;
    size_t size = n * sizeof(struct vec);
    struct vec *hips = room_for(n, sizeof *hips), *ankles[SIDES], *nearer[SIDES];
    double *read[SIDES];
    struct stance_off off;
    memcpy(hips, l->hips, size);
    for (int side = 0; side < SIDES; side++) {
        ankles[side] = room_for(n, sizeof *ankles[side]);
        nearer[side] = room_for(n, sizeof *nearer[side]);
        read[side] = room_for(n, sizeof *read[side]);
        memcpy(ankles[side], l->ankles[side], size);
        for (int f = 0; f < n; f++) read[side][f] = leg_reach(hips[f], l->offs[side][f], ankles[side][f]);
    }
    for (int time = 0;; time++) {
        memcpy(l->hips, hips, size);
        for (int side = 0; side < SIDES; side++) memcpy(l->ankles[side], ankles[side], size);
        off = set_down_once(s, l, nearer, feet, fast, stands, ends, said);
        if (time == NEARER_TIMES) break;
        come_nearer(s, l->hips, l->offs, l->ankles, read, n, nearer);
    }
    for (int side = 0; side < SIDES; side++) { free(ankles[side]); free(nearer[side]); free(read[side]); }
    free(hips);
    return off;
}

/* ---- Hips over the feet ---- */

void hips_over_feet(const struct skeleton *s, struct vec *hips, struct vec *const offs[SIDES], struct vec *const ankles[SIDES], int count)
{
    enum { TIMES = 90 };
    static const double STRETCHED = 0.996, OVER = 0.9, UP = 0.25;    /* of a leg's length; how much of what is missing they go each time, over the floor and up */
    static const double PUSH_EVENED = 4, WAY_EVENED = 3;             /* frames */
    struct vec *go = room_for(count, sizeof *go), *push = room_for(count, sizeof *push), *even = room_for(count, sizeof *even);
    double legs[SIDES];
    for (int side = 0; side < SIDES; side++) legs[side] = leg_long(s, side);
    for (int time = 0; time < TIMES; time++) {
        for (int f = 0; f < count; f++) {
            push[f] = (struct vec){ 0 };
            for (int side = 0; side < SIDES; side++) {
                struct vec way = minus(ankles[side][f], plus(plus(hips[f], go[f]), offs[side][f]));
                double far = long_is(way), lacks = fmax(far - legs[side] * STRETCHED, 0) / far;
                push[f] = plus(push[f], (struct vec){ way.x * lacks * OVER, way.y * lacks * UP, way.z * lacks * OVER });
            }
        }
        even_columns(&push->x, count, 3, PUSH_EVENED, false, &even->x);
        for (int f = 0; f < count; f++) go[f] = plus(go[f], even[f]);
    }
    even_columns(&go->x, count, 3, WAY_EVENED, false, &even->x);
    for (int f = 0; f < count; f++) hips[f] = plus(hips[f], even[f]);
    free(go);
    free(push);
    free(even);
}

/* ---- On her feet ---- */

void stand_on_feet(const struct skeleton *s, struct moves *m, const struct soles *soles, const struct said_of_feet *said)
{
    int n = m->frames;
    struct vec *at = room_for(s->count, sizeof *at), *hips = room_for(n, sizeof *hips), *spots[SIDES][SPOTS], *ankles[SIDES], *offs[SIDES], *moved[MOVED], *hip = room_for(n, sizeof *hip);
    struct quat *round = room_for(s->count, sizeof *round), *pelvis = room_for(n, sizeof *pelvis), *thighs[SIDES], *feet[SIDES];
    bool *in_air[SIDES];
    for (int k = 0; k < MOVED; k++) moved[k] = room_for(n, sizeof *moved[k]);
    for (int side = 0; side < SIDES; side++) {
        for (int spot = 0; spot < SPOTS; spot++) spots[side][spot] = room_for(n, sizeof(struct vec));
        ankles[side] = room_for(n, sizeof *ankles[side]);
        offs[side] = room_for(n, sizeof *offs[side]);
        thighs[side] = room_for(n, sizeof *thighs[side]);
        feet[side] = room_for(n, sizeof *feet[side]);
    }
    for (int f = 0; f < n; f++) {
        skeleton_pose(s, m, f, at, round);
        hips[f] = at[s->is[PELVIS]];
        pelvis[f] = round[s->is[PELVIS]];
        for (int side = 0; side < SIDES; side++) {
            int foot = s->is[on_side(FOOT, side)], thigh = s->is[on_side(THIGH, side)];
            ankles[side][f] = at[foot];
            feet[side][f] = round[foot];
            thighs[side][f] = round[thigh];
            offs[side][f] = minus(at[thigh], hips[f]);
            for (int spot = 0; spot < SPOTS; spot++) spots[side][spot][f] = plus(at[foot], turn_vec(round[foot], soles->spots[side][spot]));
        }
    }
    for (int side = 0; side < SIDES; side++) in_air[side] = room_for(n, sizeof *in_air[side]);
    for (int i = 0; i < said->count; i++) {
        const struct foot_text *line = &said->lines[i];
        for (int f = max(line->frames.first - said->of.first, 0); f <= min(line->frames.last - said->of.first, n - 1); f++) in_air[line->side][f] = line->is != FOOT_STANDS;
    }
    footwork_solve(spots, hips, n, in_air, moved);
    for (int side = 0; side < SIDES; side++) free(in_air[side]);
    for (int f = 0; f < n; f++) {
        hips[f] = plus(hips[f], moved[MOVED_HIPS][f]);
        for (int side = 0; side < SIDES; side++) ankles[side][f] = plus(ankles[side][f], moved[side][f]);
    }
    hips_within_reach(s, hips, offs, ankles, n);
    for (int side = 0; side < SIDES; side++) {
        for (int f = 0; f < n; f++) hip[f] = plus(hips[f], offs[side][f]);
        knee_soften(s, side, hip, ankles[side], n);
        struct quat *thigh = moves_turn(m, s, s->is[on_side(THIGH, side)]), *calf = moves_turn(m, s, s->is[on_side(CALF, side)]), *foot = moves_turn(m, s, s->is[on_side(FOOT, side)]);
        for (int f = 0; f < n; f++) {
            struct quat upper = thighs[side][f], lower;
            leg_bend(s, side, &upper, &lower, hip[f], ankles[side][f]);
            thigh[f] = unit_quat(both(back(pelvis[f]), upper));
            calf[f] = unit_quat(both(back(upper), lower));
            foot[f] = unit_quat(both(back(lower), feet[side][f]));
        }
    }
    struct vec *to = moves_place(m, s, s->is[HIPS]);
    for (int f = 0; f < n; f++) to[f] = hips[f];
    for (int side = 0; side < SIDES; side++) {
        for (int spot = 0; spot < SPOTS; spot++) free(spots[side][spot]);
        free(ankles[side]);
        free(offs[side]);
        free(thighs[side]);
        free(feet[side]);
    }
    for (int k = 0; k < MOVED; k++) free(moved[k]);
    free(at);
    free(hips);
    free(hip);
    free(round);
    free(pelvis);
}
