/* sure_feet.c: the kind of change by which feet are sure of what they do: each one stands on one spot, glides along the floor or is in the air, and goes from key pose to key pose in one arc.
 * In:     how she goes in the frames of the line, the soles of her shoes, and how high a rise or a dip on the way of a free foot has to be at least to be a key pose
 * Out:    where her ankles go, and how feet and toes are turned. Her hips, and all above them, stay
 * Test:   tests/2_change/test_change_sure_feet.c
 *
 * What is read from a video has a free foot come down by steps, wait over the floor and waver on its way up, and a standing one hover. An animator sets the key poses of a leg: where it stands, where it is folded or
 * stretched the most, and where its foot is highest. So only these stay as they are, each in its frame. Between them each number of where the foot is, as the hip sees it, goes the way that changes its push the least, and
 * is held to how she went only weakly. As feet that stand are fixed in it too, a foot sets off with an ease and lands with one. All frames are one system of equations; nothing is evened out that is a key pose. */
#include "kinds.h"
#include "agreed.h"
#include "memory.h"
#include "said_words.h"
#include "solve.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double LEAST = 0.005, MOST = 0.3;       /* m; of the number that the line says */
static const double DOWN = 0.01;                     /* m; a sole so low is on the floor */
static const double HOVERS = 0.025, LEVEL = 0.0015;  /* m, and m a frame: one that stays so low, goes up and down no faster, and stands otherwise, is meant to be on it */
static const double SLOW = 0.0035;                   /* m a frame; a ball that goes slower stands. In Drop 1 nine of ten frames of standing feet stay below 0.003 */
enum { GAP = 2, SHORTEST = 4, GLIDE = 6, TAP = 2, TAP_COMES = 5, TAP_NEAR = 4 };    /* frames: a foot that shook; the shortest stand; the shortest glide; a tap is a stand of so many before and after its middle, and of up to so many before it if she came down so early; the middle lies so near to where it was down */
static const double TOUCHES = 0.11, FOLDED = 0.93, RESTS = 0.012, QUICK = 0.018;    /* m; of a leg; m a frame, twice. A foot in the air that comes to rest so low under a folded leg and goes back is meant to touch the floor. Of all stops under a folded leg in Drop 1 and in the game's dance of the three none is lower than 0.137 m, but on the floor; a kick, which stops lower, has a long leg */
enum { ALONE = 7, AROUND = 13 };                     /* frames: nowhere so near is it slower; and it was quick, and will be, within so many, half a beat */
static const double FREE = 0.002, TURNS = 0.01, STANDS = 0.3;    /* how firmly a way is held to how she went, beside how its push changes: a wave of 18, 14 and 8 frames comes out half as high. For where a free foot is, how it is turned, and how a standing one is */
static const double HITS = 0.004;                     /* how much a sudden push counts as the foot lands or leaves the floor, beside one in the air: a landing has weight */
static const double CLEAR = 0.004;                   /* m; so high a free foot is at least, but for the frames next to where it was down */
static const double ROOM = 0.012;                    /* m; so far from stretched a leg stays that was not stretched: where less is left the hips would come down */
static const double FOLDS = 2;                       /* a leg folds and stretches by so many times as much for a key pose as its foot rises */
static const double HEEL_MOST = 12, HEEL_STEP = 0.1;    /* degrees; so far a heel goes up at most where a leg is too short: an ankle right over the ball is as high as it can be */
enum { HEEL_COMES = 12 };                            /* frames, half a beat */
enum { BESIDE = 3, NUMBERS = 4 };                    /* a push changes over four frames; a turn has four numbers */
static const double CHANGE[BESIDE + 1] = { -1, 3, -3, 1 };

enum foot_does { FREE_FOOT, GLIDES, STANDS_THERE };
struct foot_goes_by {                                /* of one foot, of each frame */
    int count;
    struct vec *hip, *ankle, *ball;
    struct quat *foot, *toes;
    double *low;                                     /* of its sole, m */
    enum foot_does *does;
    bool *key;
    bool *touches;                                   /* it rests in the air there, and is to touch the floor */
};

static void begin(struct foot_goes_by *w, int count)
{
    *w = (struct foot_goes_by){ count, room_for(count, sizeof *w->hip), room_for(count, sizeof *w->ankle), room_for(count, sizeof *w->ball), room_for(count, sizeof *w->foot), room_for(count, sizeof *w->toes),
                                room_for(count, sizeof *w->low), room_for(count, sizeof *w->does), room_for(count, sizeof *w->key), room_for(count, sizeof *w->touches) };
}
static void end(struct foot_goes_by *w) { free(w->hip); free(w->ankle); free(w->ball); free(w->foot); free(w->toes); free(w->low); free(w->does); free(w->key); free(w->touches); }

static void see(const struct change *c, int side, struct foot_goes_by *w)
{
    const struct skeleton *s = &c->her->s;
    const int foot = s->is[on_side(FOOT, side)], toe = s->is[on_side(TOE, side)], hip = s->is[on_side(THIGH, side)];
    for (int f = 0; f < w->count; f++) {
        w->hip[f] = danced_is_at(c->was, f, hip);
        w->ankle[f] = danced_is_at(c->was, f, foot);
        w->ball[f] = danced_is_at(c->was, f, toe);
        w->foot[f] = danced_round(c->was, f, foot);
        w->toes[f] = danced_round(c->was, f, toe);
        w->low[f] = sole_lowest(&change_soles(c)[side], w->ankle[f], w->foot[f], w->ball[f], w->toes[f]);
    }
}

/* ---- What a foot does ---- */

static double *how_fast(const struct foot_goes_by *w)    /* its ball along the floor, m a frame */
{
    double *fast = room_for(w->count, sizeof *fast);
    for (int f = 0; f < w->count; f++) {
        const int from = max(f - 1, 0), to = min(f + 1, w->count - 1);
        fast[f] = hypot(w->ball[to].x - w->ball[from].x, w->ball[to].z - w->ball[from].z) / max(to - from, 1);
    }
    return fast;
}
/* What is so in all of a stretch but for a few frames is so there; and what is so in too few frames is not. */
static void as_stretches(bool *is, int count, int gap, int shortest)
{
    for (int fill = 1; fill >= 0; fill--) for (int f = 0; f < count;) {
        const int from = f;
        while (f < count && is[f] == is[from]) f++;
        if (is[from] == !fill && from > 0 && f < count && f - from < (fill ? gap + 1 : shortest)) for (int k = from; k < f; k++) is[k] = fill;
    }
}

static void tap(struct foot_goes_by *w, const double *fast, int first, int after)    /* it comes down and goes up again, and never stood: it does so where it turns back */
{
    int middle = first;
    for (int f = max(first - TAP_NEAR, 0); f < min(after + TAP_NEAR, w->count); f++) if (fast[f] < fast[middle]) middle = f;
    for (int f = first; f < after; f++) w->does[f] = FREE_FOOT;
    for (int f = max(min(middle - TAP, max(first, middle - TAP_COMES)), 0); f <= min(middle + TAP, w->count - 1); f++) w->does[f] = STANDS_THERE;
}
/* A foot that is drawn in, rests and goes out again, and all in the air: what is read has it some cm too high. */
static bool rests_in_air(const struct foot_goes_by *w, const double *fast, double leg, int f)
{
    struct vec ways[2] = { { 0 } };
    double most[2] = { 0 };
    if (f < AROUND || f >= w->count - AROUND || w->does[f] != FREE_FOOT || w->low[f] > TOUCHES || fast[f] > RESTS || long_is(minus(w->ankle[f], w->hip[f])) > FOLDED * leg) return false;
    for (int k = f - ALONE; k <= f + ALONE; k++) if (fast[k] < fast[f]) return false;
    for (int k = f - AROUND; k < f + AROUND; k++) {
        const int after = k >= f;
        const struct vec way = minus(w->ball[k + 1], w->ball[k]);
        const double goes = hypot(way.x, way.z);
        if (goes > most[after]) { most[after] = goes; ways[after] = way; }
    }
    return most[0] > QUICK && most[1] > QUICK && ways[0].x * ways[1].x + ways[0].z * ways[1].z < 0;
}

static void see_what_it_does(struct foot_goes_by *w, double leg)
{
    const int count = w->count;
    double *fast = how_fast(w);
    bool *down = room_for(count, sizeof *down), *stands = room_for(count, sizeof *stands);
    for (int f = 0; f < count; f++) {
        const double rises = (w->low[min(f + 1, count - 1)] - w->low[max(f - 1, 0)]) / 2;
        down[f] = w->low[f] < DOWN || (w->low[f] < HOVERS && fabs(rises) < LEVEL && fast[f] < SLOW);
    }
    as_stretches(down, count, GAP, GAP);
    for (int f = 0; f < count; f++) stands[f] = down[f] && fast[f] < SLOW;
    as_stretches(stands, count, GAP, SHORTEST);
    for (int f = 0; f < count; f++) w->does[f] = !down[f] ? FREE_FOOT : stands[f] ? STANDS_THERE : GLIDES;
    for (int f = 0; f < count;) {
        const int from = f;
        bool stood = false;
        while (f < count && down[f] == down[from]) stood |= stands[f++];
        if (down[from] && !stood && from > 0 && f < count && f - from < 2 * GLIDE) tap(w, fast, from, f);
    }
    for (int f = 0; f < count; f++) w->touches[f] = rests_in_air(w, fast, leg, f);
    for (int f = 0; f < count; f++) if (w->touches[f]) for (int k = f - TAP; k <= f + TAP; k++) { w->does[k] = STANDS_THERE; w->low[k] = 0; }
    free(fast);
    free(down);
    free(stands);
}

/* Where a number turns back after it went by more than so much, and will again. */
static void turning_points(const double *is, int first, int after, double most, bool *key)
{
    int at = first, way = 0;
    for (int f = first + 1; f < after; f++) {
        const double by = is[f] - is[at];
        if (way ? by * way >= 0 : fabs(by) >= most) { way = by > 0 ? 1 : by < 0 ? -1 : way; at = f; }
        else if (way && fabs(by) >= most) { key[at] = true; way = -way; at = f; }
    }
}
static void find_keys(struct foot_goes_by *w, double most)
{
    double *high = room_for(w->count, sizeof *high), *far = room_for(w->count, sizeof *far);
    for (int f = 0; f < w->count; f++) { high[f] = w->low[f]; far[f] = long_is(minus(w->ankle[f], w->hip[f])); }
    for (int f = 0; f < w->count;) {
        if (w->does[f] != FREE_FOOT) { f++; continue; }
        const int from = f;
        while (f < w->count && w->does[f] == FREE_FOOT) f++;
        const int first = max(from - 1, 0), after = min(f + 1, w->count);
        turning_points(high, first, after, most, w->key);
        turning_points(far, first, after, FOLDS * most, w->key);
    }
    for (int f = 0; f < w->count; f++) for (int k = f - ALONE; w->touches[f] && k <= f + ALONE; k++) w->key[k] = false;    /* the touch takes the place of the pose in the air */
    free(high);
    free(far);
}

/* ---- The ways ---- */

/* way: one number of each frame; stays: of each, whether it is fixed; holds: how firmly it is held to what it was. meets: NULL, or whether it meets the floor or leaves it with this frame. */
static void least_change(double *way, int count, const bool *stays, const double *holds, const bool *meets)
{
    double *a = room_for((size_t)count * (BESIDE + 1), sizeof *a), *x = room_for(count, sizeof *x);
    for (int f = 0; f < count; f++) { a[f * (BESIDE + 1) + BESIDE] = stays[f] ? 1 : holds[f]; x[f] = way[f] * (stays[f] ? 1 : holds[f]); }
    for (int f = 0; f + BESIDE < count; f++) {
        double counts = 1;
        for (int k = 1; meets && k <= BESIDE; k++) if (meets[f + k]) counts = HITS;
        for (int i = 0; i <= BESIDE; i++) {
            if (stays[f + i]) continue;
            for (int j = 0; j <= BESIDE; j++) {
                const double by = CHANGE[i] * CHANGE[j] * counts;
                if (stays[f + j]) x[f + i] -= by * way[f + j];
                else if (j <= i) a[(f + i) * (BESIDE + 1) + j - i + BESIDE] += by;
            }
        }
    }
    if (solve_take_apart(a, count, BESIDE)) { solve_for(a, count, BESIDE, x); memcpy(way, x, count * sizeof *way); }
    free(a);
    free(x);
}

static void turn_evenly(struct quat *turn, const struct foot_goes_by *w, const bool *stays)
{
    double *way = room_for(w->count, sizeof *way), *holds = room_for(w->count, sizeof *holds);
    for (int f = 1; f < w->count; f++) turn[f] = near_to(turn[f], turn[f - 1]);
    for (int f = 0; f < w->count; f++) holds[f] = w->does[f] == FREE_FOOT ? TURNS : STANDS;
    for (int n = 0; n < NUMBERS; n++) {
        for (int f = 0; f < w->count; f++) way[f] = (&turn[f].x)[n];
        least_change(way, w->count, stays, holds, NULL);
        for (int f = 0; f < w->count; f++) (&turn[f].x)[n] = way[f];
    }
    for (int f = 0; f < w->count; f++) turn[f] = unit_quat(turn[f]);
    free(way);
    free(holds);
}

static void one_spot_each(struct foot_goes_by *w)
{
    for (int f = 0; f < w->count;) {
        if (w->does[f] != STANDS_THERE) { f++; continue; }
        const int from = f;
        struct vec sum = { 0 };
        for (; f < w->count && w->does[f] == STANDS_THERE; f++) sum = plus(sum, w->ball[f]);
        const struct vec spot = from == 0 ? w->ball[0] : f == w->count ? w->ball[f - 1] : times(sum, 1.0 / (f - from));    /* one that began before the line, or goes on after it, stays where it was */
        for (int k = from; k < f; k++) { w->ball[k].x = spot.x; w->ball[k].z = spot.z; }
    }
}

static double low_now(const struct change *c, int side, const struct foot_goes_by *w, int f)
{
    return sole_lowest(&change_soles(c)[side], minus(w->ball[f], turn_vec(w->foot[f], c->her->s.place[c->her->s.is[on_side(TOE, side)]])), w->foot[f], w->ball[f], w->toes[f]);
}

static void find_way(const struct change *c, int side, struct foot_goes_by *w)
{
    const int count = w->count;
    bool *stays = room_for(count, sizeof *stays), *meets = room_for(count, sizeof *meets);
    double *way = room_for(count, sizeof *way), *holds = room_for(count, sizeof *holds);
    for (int f = 0; f < count; f++) stays[f] = w->key[f] || f < BESIDE || f >= count - BESIDE;
    turn_evenly(w->foot, w, stays);
    turn_evenly(w->toes, w, stays);
    one_spot_each(w);
    for (int f = 0; f < count; f++) {
        if (w->does[f] != FREE_FOOT) w->ball[f].y -= low_now(c, side, w, f);
        meets[f] = f && (w->does[f] == FREE_FOOT) != (w->does[f - 1] == FREE_FOOT);
        holds[f] = FREE;
    }
    for (int n = 0; n < 3; n++) {
        for (int f = 0; f < count; f++) {
            way[f] = (&w->ball[f].x)[n] - (&w->hip[f].x)[n];
            stays[f] = w->key[f] || f < BESIDE || f >= count - BESIDE || w->does[f] == STANDS_THERE || (n == 1 && w->does[f] == GLIDES);
        }
        least_change(way, count, stays, holds, n == 1 ? meets : NULL);    /* only up and down: along the floor it is eased */
        for (int f = 0; f < count; f++) (&w->ball[f].x)[n] = way[f] + (&w->hip[f].x)[n];
    }
    for (int f = 0; f < count; f++) {
        const bool beside = f == 0 || f == count - 1 || w->does[f - 1] != FREE_FOOT || w->does[f + 1] != FREE_FOOT;
        if (w->does[f] == FREE_FOOT) w->ball[f].y += fmax((beside ? CLEAR / 2 : CLEAR) - low_now(c, side, w, f), 0);
    }
    free(stays);
    free(meets);
    free(way);
    free(holds);
}

/* ---- Onto her ---- */

/* What one of her outfits has shown, for the others: what the foot does is the same in each. */
struct does { enum foot_does *does[SIDES]; bool *key[SIDES]; };
static void forget(void *made) { struct does *d = made; for (int side = 0; side < SIDES; side++) { free(d->does[side]); free(d->key[side]); } free(d); }

struct at_share { struct vec ankle, ball; struct quat foot, toes; };
static struct at_share go_by_share(const struct foot_goes_by *was, const struct foot_goes_by *goes, int f, double share, struct vec toe)
{
    const struct quat foot = turn_by_share(was->foot[f], near_to(goes->foot[f], was->foot[f]), share), toes = turn_by_share(was->toes[f], near_to(goes->toes[f], was->toes[f]), share);
    const struct vec ball = mix_vecs(was->ball[f], goes->ball[f], share);
    return (struct at_share){ minus(ball, turn_vec(foot, toe)), ball, foot, toes };
}
static double may_reach(const struct foot_goes_by *was, int f, double reach) { return fmax(reach - ROOM, long_is(minus(was->ankle[f], was->hip[f]))); }
/* Where the toes point as she stands, radians. A free foot folded up behind her points nowhere along the floor: it is held to where it points in the nearest frame in which it is down. */
static double *where_feet_face(const struct skeleton *s, int side, const struct foot_goes_by *goes)
{
    double *faces = room_for(goes->count, sizeof *faces);
    int *far = room_for(goes->count, sizeof *far);                 /* frames to that one */
    for (int f = 0; f < goes->count; f++) {
        const bool down = goes->does[f] != FREE_FOOT;
        far[f] = down ? 0 : f ? far[f - 1] + 1 : goes->count;
        faces[f] = down || !f ? body_faces(s, goes->foot[f], s->is[on_side(FOOT, side)]) : faces[f - 1];
    }
    for (int f = goes->count - 2; f >= 0; f--) if (far[f + 1] + 1 < far[f]) { far[f] = far[f + 1] + 1; faces[f] = faces[f + 1]; }
    free(far);
    return faces;
}
/* Where a leg is too short for a foot on the floor its heel goes up, and not the whole foot; before and after that it does so by and by. How far each goes up, degrees. */
static double *heels_for_reach(const struct skeleton *s, int side, const struct foot_goes_by *was, const struct foot_goes_by *goes, const double *faces, const double *share, double reach)
{
    const int toe = s->is[on_side(TOE, side)];
    double *up = room_for(was->count, sizeof *up);
    for (int f = 0; f < was->count; f++) {
        if (share[f] == 0 || goes->does[f] == FREE_FOOT) continue;
        const struct at_share g = go_by_share(was, goes, f, share[f], s->place[toe]);
        const double may = may_reach(was, f, reach);
        double needs = 0;
        while (needs < HEEL_MOST && long_is(minus(minus(g.ball, turn_vec(heel_up(g.foot, faces[f], needs), s->place[toe])), was->hip[f])) > may) needs += HEEL_STEP;
        for (int k = max(f - HEEL_COMES, 0); needs > 0 && k <= min(f + HEEL_COMES, was->count - 1); k++) up[k] = fmax(up[k], needs * fades(abs(k - f), 0, HEEL_COMES));
    }
    return up;
}

static double lay_foot(struct change *c, int side, double most, const double *share)    /* how far its ball goes at most, m */
{
    const struct skeleton *s = &c->her->s;
    const int foot = s->is[on_side(FOOT, side)], toe = s->is[on_side(TOE, side)];
    const double reach = leg_long(s, side) * STRETCHED;
    struct vec *ankle = change_ankles(c, side);
    struct foot_goes_by was, goes;
    begin(&was, c->count);
    begin(&goes, c->count);
    see(c, side, &was);
    see(c, side, &goes);
    struct does *known = c->kept->made ? c->kept->made : (c->kept->let_go = forget, c->kept->made = room_for(1, sizeof *known));
    if (!known->does[side]) {
        see_what_it_does(&goes, leg_long(s, side));
        find_keys(&goes, most);
        known->does[side] = room_for(c->count, sizeof **known->does);
        known->key[side] = room_for(c->count, sizeof **known->key);
        memcpy(known->does[side], goes.does, c->count * sizeof *goes.does);
        memcpy(known->key[side], goes.key, c->count * sizeof *goes.key);
    }
    memcpy(goes.does, known->does[side], c->count * sizeof *goes.does);
    memcpy(goes.key, known->key[side], c->count * sizeof *goes.key);
    find_way(c, side, &goes);
    double furthest = 0, *faces = where_feet_face(s, side, &goes), *heel = heels_for_reach(s, side, &was, &goes, faces, share, reach);
    struct posed p;
    posed_begin(&p, s);
    for (int f = 0; f < c->count; f++) {
        if (share[f] == 0) continue;
        posed_of(&p, c->was, f);
        const struct at_share g = go_by_share(&was, &goes, f, share[f], s->place[toe]);
        p.at[foot] = g.ankle;
        p.at[toe] = g.ball;
        p.round[foot] = g.foot;
        p.round[toe] = g.toes;
        struct quat round = g.foot;
        struct vec at = g.ankle;
        if (heel[f] > 0) {                           /* over the ball, and the toes stay flat */
            round = heel_up(g.foot, faces[f], heel[f]);
            at = sole_over_ball(&change_soles(c)[side], &p, side, round, g.toes);
        }
        p.turn[foot] = unit_quat(both(back(p.round[s->parent[foot]]), round));
        p.turn[toe] = unit_quat(both(back(round), g.toes));
        const double far = long_is(minus(at, was.hip[f])), may = may_reach(&was, f, reach);
        if (far > may) at = mix_vecs(was.hip[f], at, may / far);
        ankle[f] = at;
        other_store(&p, foot, c->to, f);
        other_store(&p, toe, c->to, f);
        furthest = fmax(furthest, long_is(minus(g.ball, was.ball[f])));
    }
    free(heel);
    free(faces);
    posed_end(&p);
    end(&was);
    end(&goes);
    return furthest;
}

static bool make_sure_feet(struct change *c, const char *words, char *why)
{
    const unsigned legs = 1u << CHANGES_LEFT_LEG | 1u << CHANGES_RIGHT_LEG | 1u << CHANGES_LEFT_FOOT | 1u << CHANGES_RIGHT_FOOT;
    double most = 0, furthest = 0;
    int last = 0;
    if (sscanf(words, " %lf %n", &most, &last) != 1 || !last || words[last] || !(most >= LEAST && most <= MOST) || (c->line->parts & ~legs) || !(change_asks(c, CHANGES_LEFT_LEG) || change_asks(c, CHANGES_RIGHT_LEG)))
        return refuse(why, "sure-feet needs %s", c->kind->needs);
    double *share = room_for(c->count, sizeof *share);
    when_share(&c->when, c->line->by, 0, share);
    for (int side = 0; side < SIDES; side++) if (change_asks(c, CHANGES_LEFT_LEG + side)) furthest = fmax(furthest, lay_foot(c, side, most, share));
    free(share);
    change_tell(c, "her feet go by up to %.1f cm to stand, glide or go in one arc; ", furthest * 100);
    return true;
}
const struct kind KIND_SURE_FEET = { "sure-feet", "a leg or both, and by how many m at least a free foot rises, or a leg folds, for a key pose, from 0.005 to 0.3, as in: legs sure-feet 0.03",
                                     AT_KEY_POSE, FRAME_BY_FRAME, FEET_IN_TIME, make_sure_feet };
