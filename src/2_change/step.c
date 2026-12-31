/* step.c: the two kinds of change that set one foot anew: one single step, by one low arc whatever the foot did in between before; and a planted foot, whose ball stays on one spot.
 * In:     when it lifts and lands, and how far off the straight way it is halfway; or the frame in which its ball is where it is to stay
 * Out:    how the foot goes then, and her leg with it. All but that leg stays as it was
 * Test:   tests/2_change/test_change_step.c
 *
 * An animator sets a step by two key poses, the foot as it lifts and as it lands, and one breakdown between them. The pictures of a dancer do not always show a foot that the other one
 * hides: then what was read of it may touch the floor halfway, and hop. */
#include "kinds.h"
#include "agreed.h"
#include "memory.h"
#include "table.h"
#include <stdlib.h>
#include <string.h>

/* ---- step ---- */

/* So much of how fast it goes at an end as leaves the way from one to the other a single one: who is faster there goes past the other end and comes back. mean: how fast it goes on the whole. */
static struct vec not_past(struct vec fast, struct vec mean)
{
    static const double ALONG = 3, ASIDE = 1;        /* times the mean speed: with up to 3 a curve through two ends never turns back; aside, any of it is a way out and back */
    const double is = long_is(mean);
    if (is == 0) return (struct vec){ 0 };
    const struct vec way = times(mean, 1 / is);
    const double along = inner(fast, way);
    const struct vec aside = minus(fast, times(way, along));
    return plus(times(way, limit(along, 0, ALONG * is)), times(aside, fmin(1, ASIDE * is / fmax(long_is(aside), 1e-12))));
}

/* From one to the other, and at both ends about as fast as it goes there: a and b are where it is, from and to how far it goes from one frame to the next, and takes is how many frames lie between them. */
static struct vec goes_over(struct vec a, struct vec b, struct vec from, struct vec to, double takes, double gone)
{
    const double left = 1 - gone;
    const struct vec mean = times(minus(b, a), 1 / takes);
    return plus(mix_vecs(a, b, gone * gone * (3 - 2 * gone)), times(minus(times(not_past(from, mean), left), times(not_past(to, mean), gone)), takes * gone * left));
}
static struct vec turned_from(struct quat a, struct quat b) { return line_of(near_to(both(b, back(a)), NO_TURN)); }

static void step_with(struct change *c, int side, struct frames of, struct vec by)
{
    const struct skeleton *s = &c->her->s;
    const int foot = s->is[on_side(FOOT, side)], toe = s->is[on_side(TOE, side)], AT[] = { of.first - 1, of.first, of.last, of.last + 1 };
    const double takes = of.last - of.first, stands = s->at[toe].y;
    struct vec *ankle = change_ankles(c, side), ball[4];
    struct quat turn[4];
    struct posed p;
    posed_begin(&p, s);
    for (int k = 0; k < 4; k++) { posed_of(&p, c->was, AT[k]); ball[k] = p.at[toe]; turn[k] = p.round[foot]; }
    for (int k = 1; k <= 2; k++) if (ball[k].y - stands > FOOT_LOW * s->leg)
        change_tell(c, "her %s foot is %.0f cm over the floor at frame %d, where it is said to %s; ", side ? "right" : "left", (ball[k].y - stands) * 100, AT[k] + c->when.all.first, k == 1 ? "lift" : "land");
    const struct vec whole = turned_from(turn[1], turn[2]);
    for (int f = of.first + 1; f < of.last; f++) {
        const double gone = (f - of.first) / takes, over = sin(HALF_ROUND * gone);
        struct vec at = plus_times(goes_over(ball[1], ball[2], minus(ball[1], ball[0]), minus(ball[3], ball[2]), takes, gone), by, over * over);
        struct quat round = unit_quat(both(turn_of(goes_over((struct vec){ 0 }, whole, turned_from(turn[0], turn[1]), turned_from(turn[2], turn[3]), takes, gone)), turn[1]));
        posed_of(&p, c->was, f);
        round = turn_by_share(p.round[foot], round, c->line->by);
        at = mix_vecs(p.at[toe], at, c->line->by);
        ankle[f] = minus(at, turn_vec(round, s->place[toe]));
        p.turn[foot] = unit_quat(both(back(p.round[s->parent[foot]]), round));
        other_store(&p, foot, c->to, f);
    }
    posed_end(&p);
}

/* The one leg that is asked for; -1 if it is not one alone. */
static int one_leg(const struct change *c)
{
    bool left = change_asks(c, CHANGES_LEFT_LEG), right = change_asks(c, CHANGES_RIGHT_LEG);
    return left == right || change_asks(c, CHANGES_HIPS) ? -1 : right ? RIGHT : LEFT;
}

static bool make_step(struct change *c, const char *words, char *why)
{
    struct frames of;
    struct vec by;
    int end;
    const int side = one_leg(c);
    if (side < 0 || !change_moments(c, words, &of, &end) || of.first == of.last) return refuse(why, "step needs %s", c->kind->needs);
    if (of.first <= c->when.all.first || of.last >= c->when.all.last)
        return refuse(why, "frames %d and %d, in which the foot lifts and lands, have to lie between the ends of the change, %d and %d, which stay.", of.first, of.last, c->when.all.first, c->when.all.last);
    if (!change_ways(c, words + end, &by, why)) return false;
    step_with(c, side, (struct frames){ of.first - c->when.all.first, of.last - c->when.all.first }, by);
    return true;
}
const struct kind KIND_STEP = { "step", "one leg, left-leg or right-leg; in which frames its foot lifts and lands; and how far off the straight way it is halfway, as in: right-leg step 620-641 up 0.03 left 0.02",
                                AT_KEY_POSE, BY_ITSELF, FEET_IN_TIME, make_step };

/* ---- planted ---- */

static bool make_planted(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    const int side = one_leg(c);
    struct frames at;
    struct posed p;
    int end;
    if (side < 0 || !change_moments(c, words, &at, &end) || at.first != at.last || words[end + strspn(words + end, " ")]) return refuse(why, "planted needs %s", c->kind->needs);
    const int toe = s->is[on_side(TOE, side)];
    double *share = room_for(c->count, sizeof *share);
    struct vec *ankle = change_ankles(c, side);
    when_share(&c->when, c->line->by, 0, share);     /* lay.c takes feet that go in time as they come from here */
    posed_begin(&p, s);
    change_pose_at(c, at.first, &p);
    const struct vec spot = p.at[toe];
    for (int f = 0; f < c->count; f++) {
        posed_of(&p, c->was, f);
        struct vec off = minus(spot, p.at[toe]);
        off.y = 0;
        ankle[f] = plus_times(ankle[f], off, share[f]);
    }
    posed_end(&p);
    free(share);
    return true;
}
const struct kind KIND_PLANTED = { "planted", "one leg, left-leg or right-leg, and the frame in which its ball is where it is to stay, as in: left-leg planted 641", AT_KEY_POSE, SOFTLY, FEET_IN_TIME, make_planted };

/* ---- footwork ---- */

enum { WHERE = 9 };                                  /* hips, left foot, right foot: x y z each */

static bool make_footwork(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    if (!change_asks(c, CHANGES_HIPS) || !change_asks(c, CHANGES_LEFT_LEG) || !change_asks(c, CHANGES_RIGHT_LEG)) return refuse(why, "footwork needs %s", c->kind->needs);
    int rows;
    double *table = table_open(c, words, WHERE, &rows, why);
    if (!table) return false;
    double (*by)[WHERE] = room_for(c->count, sizeof *by);    /* 0 where the table says nothing, and at both ends, which stay */
    for (int i = 0; i < rows; i++) {
        const double *row = &table[i * (1 + WHERE)];
        if (row[0] > c->when.all.first && row[0] < c->when.all.last) memcpy(by[(int)row[0] - c->when.all.first], row + 1, sizeof *by);
    }
    free(table);
    struct vec *ankles[SIDES] = { change_ankles(c, LEFT), change_ankles(c, RIGHT) };
    struct posed p;
    const int hips = s->is[HIPS];
    posed_begin(&p, s);
    for (int f = 0; f < c->count; f++) {
        for (int side = 0; side < SIDES; side++) ankles[side][f] = plus(ankles[side][f], vec_is(by[f][3 + 3 * side], by[f][4 + 3 * side], by[f][5 + 3 * side]));
        if (!c->was->placed[hips]) continue;
        posed_of(&p, c->was, f);
        body_put_place(&p, hips, plus(p.at[hips], vec_is(by[f][0], by[f][1], by[f][2])));
        other_rows(c->to, hips)[f].place = p.place[hips];
    }
    posed_end(&p);
    free(by);
    return true;
}
const struct kind KIND_FOOTWORK = { "footwork", "body or hips,legs, and a table in data/ with a row for each frame: the frame, and by how many m hips, left foot and right foot are elsewhere, x y z each", AT_KEY_POSE, BY_ITSELF, FEET_IN_TIME, make_footwork };
