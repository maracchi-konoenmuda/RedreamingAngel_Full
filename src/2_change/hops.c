/* hops.c: the kind of change that makes a run of hopping steps anew, from one rule: between two pushes of the floor she falls as anything falls.
 * In:     when her hips are at their highest in the frames of the line, and where each foot stands between two such tops; how far she is to bounce, and how far thigh and knee of the free leg go up and fold
 * Out:    her hips on the way of a ball that is caught and thrown up again, and, if the chest is asked too, her pelvis tucked under as she sinks and forward as she goes up; each foot down on its spot before the other one leaves, but for the flight, and beside the other, not in it; the free leg folded under her, on the beat. All above the hips goes along with them, turned as it was
 * Test:   tests/2_change/test_change_hops.c
 *
 * From top to top she is P frames under way. In the air she gets faster downwards by g; the floor has to make good all of g * P, and if she is to come as high again, as much before the middle of the step as after it. It does so in two
 * pushes that go over into each other: a soft and short one that catches her, in which she sinks ever more slowly and gathers (Tame), and a strong and long one that throws her up (Tsume). So she is at her lowest a little after the middle
 * and comes up faster than she went down, fastest shortly before she leaves the floor, on a leg that is all but straight by then. The shorter the floor has her, the deeper she goes and the longer she flies: the bounce alone decides both. */
#include "bounced.h"
#include "agreed.h"
#include "bend.h"
#include "memory.h"
#include "said_words.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double FALLS = 9.81 / (FRAMES_A_SECOND * FRAMES_A_SECOND);    /* m a frame, each frame */
static const double LANDS = 0.5;                     /* of the time in the air, how much comes before she is down: a little more than before the top, as she comes down on a leg that is less straight than the one that threw her */
static const double CATCHES = 0.38, THROWS = 0.84;   /* of the time on the floor: how long the first push is, from its beginning on, and the second one, up to its end. They overlap so far that she never all but falls between the two */
static const double LEAST_DOWN = 0.45;               /* of a step, the shortest time on the floor: below it a shin would have to bear more than five times her weight */
static const double LEAST_DEEP = 0.02, MOST_DEEP = 0.2, MOST_LIFTED = 90, LEAST_FOLDED = 30, MOST_FOLDED = 150;    /* m, and degrees, that may be asked for */
static const double PUSHES_OFF = 0.98, COMES_DOWN_AT = 0.975;    /* of a leg's length, as she leaves the floor and as she comes down on it: what throws her up is a leg that gets straight. At 0.95, a knee bent by 40 degrees, she only bobbed up and down on bent legs. Knees of 23 and 28 degrees; on the floor they seem 2 to 7 more, as the reach is held in every frame */
static const double HEEL_AT_PUSH = 18, HEEL_AT_LANDING = 12;    /* degrees over the ball: she leaves the floor and comes down on it with the ball, and the heel follows */
static const double TRAILS = 0.095, CALF_UP = 0.345, THIGH_UP = 0.28;    /* of its time off the floor: so long a foot only leaves it, until the other one comes down; then how long the knee takes to fold, and the thigh to go up */
static const double REACHES = 0.065, CALF_DOWN = 0.4, THIGH_DOWN = 0.4;    /* and so long before it is down the leg is ready, and goes down with her as she falls; before that, how long the knee takes to open, and the thigh to sink, which lets go sooner. A leg that was ready at 0.12 hung down to the floor already at the top: it was 2 cm over it there, and now it is up to 5 */
static const double RUNS_ON = 6;                     /* frames in which a knee and an ankle go on as they did when the foot left the floor, ever more slowly, and in which they get as fast as they are when it is down: a leg that throws her is the fastest just as it leaves the floor, and an ankle that stopped there by 7 degrees a frame was a jerk */
static const double CLEARS = 0.015, CLEARS_IN = 4;   /* m that a straight leg keeps its shoe over the floor while she is in the air, and the frames in which it gets there */
static const double FASTEST_UP = 0.44, FASTEST_DOWN = 0.4;    /* of those ways of the calf: when it is the fastest, from where it leaves the floor and from where it is back. A knee that folds by 110 degrees on a beat of 23 frames starts and stops by 4.5 degrees a frame each frame so, as fast as the animators' knees do; sooner, it would jerk */
static const double LEVEL = 0.15;                     /* of those ways, how long it stays as fast as it gets: a calf that was so for a moment only got faster by a seventh, and threw the foot about by more than 5 cm a frame each frame */
static const double DRIFTS = 5;                      /* degrees by which the knee goes on folding, and the thigh sinking, through the whole step: a hold that lives */
static const double TIPS = 30;                       /* degrees for each m of the bounce: her pelvis tucks under her as she sinks, and comes forward as she is thrown up. So it goes in the animators' choruses, by 2.4 degrees on a beat, and with the three dancers of the rehearsal, by 1 to 4.5 */
enum { HEEL_RISES = 9, HEEL_FALLS = 5 };             /* frames before she leaves the floor, and after she is down on it */
static const double STRAIGHTEST = 5;                 /* degrees, of a knee in the air */
static const double POINTS = 18;                     /* degrees by which a free foot hangs down at the shin */
enum { APART = 8, MOST_TOPS = 64, COMES_DOWN = 10 }; /* frames that two tops are apart at the least, both ways; frames in which a foot that she had in the air before the run goes over to where the run has it land */
static const double BESIDE = 0.008, SLICE = 0.015;    /* m: between two shoes side by side, as a shoe is a little wider than its sole; and how thick the slices are in which they are held against each other */
enum { SLICES = 40, ROUNDS = 8 };                    /* slices over 0.6 m; how often the stands give way to each other in turn */
static const double STEPS_UP = 0.5;                  /* how high a foot goes over the floor to another spot before the run, in shares of how far */
static const double RISES = 0.012;                   /* m; so far her hips go up to a top at least */

/* ---- The steps, as she goes ---- */

struct step { double top, next; int stands, flattest; };    /* from top to top, frames; which foot she stands on, and the frame in which that lies flattest on the floor */
struct run { int count; struct step steps[MOST_TOPS]; };
static void forget(void *made) { free(made); }

static double low_at(const struct change *c, int side, int f)
{
    const int foot = c->her->s.is[on_side(FOOT, side)], toe = c->her->s.is[on_side(TOE, side)];
    return sole_lowest(&change_soles(c)[side], danced_is_at(c->was, f, foot), danced_round(c->was, f, foot), danced_is_at(c->was, f, toe), danced_round(c->was, f, toe));
}
static int find_tops(const struct change *c, double *tops)
{
    const int hips = c->her->s.is[HIPS], first = max(c->when.whole.first - c->when.all.first - APART, 1), last = min(c->when.whole.last - c->when.all.first, c->count - 2);
    int count = 0;
#define HIGH(f_) danced_is_at(c->was, (f_), hips).y
    for (int f = first; f <= last && count < MOST_TOPS - 1; f++) {
        bool is_top = true;
        double least = HIGH(f);
        for (int k = max(f - APART, 0); k <= min(f + APART, c->count - 1); k++) { is_top &= k < f ? HIGH(k) < HIGH(f) : HIGH(k) <= HIGH(f); if (k > f) least = fmin(least, HIGH(k)); }
        if (!is_top || HIGH(f) - least < RISES) continue;
        const double before = HIGH(f - 1), after = HIGH(f + 1), bends = before - 2 * HIGH(f) + after;
        tops[count++] = f + (bends < 0 ? limit((before - after) / (2 * bends), -0.5, 0.5) : 0);
    }
#undef HIGH
    return count;
}
static void stands_in(const struct change *c, struct step *s)    /* of both feet the one that is lower in the middle of the step */
{
    const int from = (int)limit(ceil(s->top + (s->next - s->top) / 3), 0, c->count - 1), to = (int)limit(floor(s->next - (s->next - s->top) / 3), from, c->count - 1);
    double low[SIDES] = { 0 };
    for (int side = 0; side < SIDES; side++) for (int f = from; f <= to; f++) low[side] += low_at(c, side, f);
    s->stands = low[RIGHT] < low[LEFT] ? RIGHT : LEFT;
}
static void flattest_in(const struct change *c, struct step *s)
{
    const int ankle = c->her->s.is[on_side(FOOT, s->stands)];
    double least = HUGE_VAL;
    for (int f = (int)fmax(floor(s->top), 0); f <= fmin(ceil(s->next), c->count - 1); f++) {
        const double high = danced_is_at(c->was, f, ankle).y + fmax(low_at(c, s->stands, f), 0);
        if (high < least) { least = high; s->flattest = f; }
    }
}
/* One step more at either end, in which the run goes over into what she does there. */
static bool find_run(const struct change *c, struct run *r, char *why)
{
    double tops[MOST_TOPS];
    const int count = find_tops(c, tops);
    if (count < 3) return refuse(why, "hops needs a run of steps: her hips come to a top %d times there, and not 3 times or more.", count);
    r->count = count + 1;
    for (int i = 0; i < r->count; i++) {
        r->steps[i].top = i ? tops[i - 1] : tops[0] - (tops[1] - tops[0]);
        r->steps[i].next = i < count ? tops[i] : tops[count - 1] + (tops[count - 1] - tops[count - 2]);
        if (i) stands_in(c, &r->steps[i]);
        if (i > 1 && r->steps[i].stands == r->steps[i - 1].stands) return refuse(why, "hops needs steps from foot to foot: she stands on the same one before and after frame %.0f.", r->steps[i].top + c->when.all.first);
    }
    r->steps[0].stands = !r->steps[1].stands;
    for (int i = 0; i < r->count; i++) flattest_in(c, &r->steps[i]);
    return true;
}

/* ---- How she is caught and thrown ---- */

enum { IN_A_STEP = 200, HALVINGS = 30 };            /* places in which her lowest is looked for: to a tenth of a millimetre; and to a millionth of a frame */

struct push { double from, frames, makes_good; };    /* frames after the top; frames; of how much of her fall, in frames of it */
struct ball { double top, next; struct push catches, throws; };    /* frames from top to top */
static double has_lifted(const struct push *p, double t)    /* by how much it has, t frames after the top, in m: twice the integral of 1 - cos */
{
    const double in = t - p->from, turn = 2 * HALF_ROUND / p->frames;
    if (in <= 0) return 0;
    return FALLS * p->makes_good * (in < p->frames ? (in * in / 2 - (1 - cos(turn * in)) / (turn * turn)) / p->frames : in - p->frames / 2);
}
static double below_top(const struct ball *b, double f)    /* m */
{
    const double t = f - b->top;
    return FALLS * t * t / 2 - has_lifted(&b->catches, t) - has_lifted(&b->throws, t);
}
static double lands_after(const struct ball *b) { return b->catches.from; }                                                      /* frames after the top */
static double leaves_before(const struct ball *b) { return b->next - b->top - b->throws.from - b->throws.frames; }               /* frames before the next one */
static double in_the_air(const struct ball *b) { return lands_after(b) + leaves_before(b); }
static struct ball pushed_for(const struct step *s, double down)    /* frames on the floor */
{
    const double all = s->next - s->top, lands = (all - down) * LANDS;
    struct ball b = { s->top, s->next, { lands, CATCHES * down }, { lands + (1 - THROWS) * down, THROWS * down } };
    const double first = b.catches.from + b.catches.frames / 2, second = b.throws.from + b.throws.frames / 2;
    b.catches.makes_good = all * (second - all / 2) / (second - first);
    b.throws.makes_good = all - b.catches.makes_good;
    return b;
}
static double deepest(const struct ball *b)          /* m */
{
    double most = 0;
    for (int i = 1; i < IN_A_STEP; i++) most = fmax(most, below_top(b, b->top + (b->next - b->top) * i / IN_A_STEP));
    return most;
}
/* The longer the floor has her, the flatter she bounces. Flatter than a push from top to top makes it she cannot hop on this beat, nor deeper than her shins bear. */
static bool ball_of(const struct step *s, double deep, struct ball *b)
{
    const double all = s->next - s->top;
    double least = LEAST_DOWN * all, most = all;
    const struct ball deepest_of_all = pushed_for(s, least), flattest = pushed_for(s, most);
    if (deep > deepest(&deepest_of_all) || deep < deepest(&flattest)) return false;
    for (int i = 0; i < HALVINGS; i++) {
        const double down = (least + most) / 2;
        *b = pushed_for(s, down);
        if (deepest(b) > deep) least = down; else most = down;
    }
    return true;
}

/* ---- The run ---- */

struct stand { struct vec ankle, ball; struct quat foot, toes; double faces; int lands, leaves; };    /* her foot flat on its spot; the first and the last frame on the floor */
struct hopping {
    struct change *c;
    const struct run *run;
    struct ball balls[MOST_TOPS];
    struct stand stands[MOST_TOPS];
    double *up, *tips, deep, lifted, folded;         /* of each frame, by how much her hips go up, m, and her pelvis tips forward, or NULL; radians */
    struct posed p, bent;                            /* she with the hips where they will be; and with a leg bent */
};
struct foot_at { struct vec ankle; struct quat foot, toes; };

static struct stand stand_of(const struct change *c, const struct step *s, const struct ball *b)
{
    const struct skeleton *k = &c->her->s;
    const int foot = k->is[on_side(FOOT, s->stands)], toe = k->is[on_side(TOE, s->stands)];
    struct stand at = { danced_is_at(c->was, s->flattest, foot), danced_is_at(c->was, s->flattest, toe), danced_round(c->was, s->flattest, foot), danced_round(c->was, s->flattest, toe) };
    const double low = low_at(c, s->stands, s->flattest);
    at.ankle.y -= low;
    at.ball.y -= low;
    at.faces = body_faces(k, at.foot, foot);
    at.lands = (int)ceil(s->top + lands_after(b));
    at.leaves = (int)floor(s->next - leaves_before(b));
    return at;
}
static double face_both(const struct stand *a, const struct stand *b) { return a->faces + remainder(b->faces - a->faces, 2 * HALF_ROUND) / 2; }    /* radians: as her feet do on the whole */
/* Her feet change in the air, so for some frames both are down: no shoe may stand in the other. How far the left one of two stands would have to go to her left, and no further, m. */
static double too_near(const struct change *c, const struct stand *left, const struct stand *right)
{
    const double faces = face_both(left, right);
    const struct vec ahead = { sin(faces), 0, cos(faces) }, aside = { -cos(faces), 0, sin(faces) };
    double inner_edge[SLICES], outer_edge[SLICES], most = 0;    /* of the left and the right shoe, in slices from heel to toes */
    for (int i = 0; i < SLICES; i++) inner_edge[i] = HUGE_VAL, outer_edge[i] = -HUGE_VAL;
    for (int side = 0; side < SIDES; side++) {
        const struct stand *s = side == RIGHT ? right : left;
        const struct sole *sole = &change_soles(c)[side];
        for (int i = 0; i < sole->count; i++) {
            const struct under *u = &sole->points[i];
            const struct vec at = mix_vecs(plus(s->ankle, turn_vec(s->foot, u->of_foot)), plus(s->ball, turn_vec(s->toes, u->of_toes)), u->toes);
            const int slice = (int)floor(inner(minus(at, left->ankle), ahead) / SLICE) + SLICES / 2;
            if (slice < 0 || slice >= SLICES) continue;
            if (side == RIGHT) outer_edge[slice] = fmax(outer_edge[slice], inner(minus(at, left->ankle), aside));
            else inner_edge[slice] = fmin(inner_edge[slice], inner(minus(at, left->ankle), aside));
        }
    }
    for (int i = 0; i < SLICES; i++) if (inner_edge[i] < HUGE_VAL && outer_edge[i] > -HUGE_VAL) most = fmax(most, outer_edge[i] - inner_edge[i] + BESIDE);
    return most;
}
/* The first and the last stand are hers, as she goes on from there. Of the others each gives way by half. */
static void set_apart(const struct change *c, const struct run *r, struct stand *stands)
{
    for (int round = 0; round < ROUNDS; round++) for (int i = 0; i + 1 < r->count; i++) {
        const int l = r->steps[i].stands == LEFT ? i : i + 1, other = 2 * i + 1 - l;
        const double goes = too_near(c, &stands[l], &stands[other]), faces = face_both(&stands[l], &stands[other]);
        for (int k = i; k <= i + 1; k++) {
            const int beside = 2 * i + 1 - k;
            if (k == 0 || k == r->count - 1) continue;
            const double by = goes * (beside == 0 || beside == r->count - 1 ? 1 : 0.5) * (k == l ? 1 : -1);
            const struct vec way = { -by * cos(faces), 0, by * sin(faces) };
            stands[k].ankle = plus(stands[k].ankle, way);
            stands[k].ball = plus(stands[k].ball, way);
        }
    }
}
static bool is_last(const struct hopping *h, int step) { return step == h->run->count - 1; }

/* A foot that stands: down over the ball, flat, and up over it again. */
static struct foot_at standing(struct hopping *h, int step, int f)
{
    const struct stand *s = &h->stands[step];
    const int side = h->run->steps[step].stands, foot = h->p.s->is[on_side(FOOT, side)], toe = h->p.s->is[on_side(TOE, side)];
    const double rises = step && is_last(h, step) ? 0 : eased(1 - (double)(s->leaves - f) / HEEL_RISES), falls = step ? 1 - eased((double)(f - s->lands) / HEEL_FALLS) : 0;
    const struct quat round = heel_up(s->foot, s->faces, HEEL_AT_PUSH * rises + HEEL_AT_LANDING * falls);
    h->p.at[foot] = s->ankle, h->p.at[toe] = s->ball, h->p.round[foot] = s->foot, h->p.round[toe] = s->toes;
    const struct vec ankle = sole_over_ball(&change_soles(h->c)[side], &h->p, side, round, s->toes);
    return (struct foot_at){ ankle, round, s->toes };
}

/* Share: of 1, by how much they go there. A pelvis that tips does so about the lowest joint of her back: all above it stays turned as it was. */
static void put_hips(const struct hopping *h, struct posed *p, int f, double share)
{
    const int hips = p->s->is[HIPS], back_begins = p->s->is[SPINE];
    posed_of(p, h->c->was, f);
    struct vec at = plus(p->at[hips], (struct vec){ 0, h->up[f] * share, 0 });
    if (h->tips) {
        const double faces = body_faces(p->s, p->round[hips], hips), by = h->tips[f] * share;
        const struct quat tip = turn_of((struct vec){ by * cos(faces), 0, -by * sin(faces) });
        const struct vec hangs = minus(p->at[hips], p->at[back_begins]);
        at = plus(at, minus(turn_vec(tip, hangs), hangs));
        body_turn(p, hips, tip);
        body_turn(p, back_begins, back(tip));
    }
    body_put_place(p, hips, at);
    posed_follow(p);
}
static void hips_at(const struct hopping *h, struct posed *p, int f) { put_hips(h, p, (int)limit(f, 0, h->c->count - 1), 1); }

static int step_at(const struct run *r, int f) { int i = 0; while (i < r->count - 1 && f > r->steps[i].next) i++; return i; }
static double *find_tips(const struct hopping *h)    /* forward where she is high and under her where she is low, and as far to either side */
{
    double *tips = room_for(h->c->count, sizeof *tips);
    for (int f = 0; f < h->c->count; f++) {
        const int i = step_at(h->run, f);
        tips[f] = TIPS / DEGREES * (h->deep / 2 - below_top(&h->balls[i], limit(f, h->run->steps[i].top, h->run->steps[i].next)));
    }
    return tips;
}

/* How high each top is: the highest from which the legs reach the floor in every frame in which they are to, never straighter than they come down or push off. */
static void find_heights(struct hopping *h)
{
    const struct change *c = h->c;
    const int hips = c->her->s.is[HIPS];
    double tops[MOST_TOPS + 1];
    for (int i = 0; i <= h->run->count; i++) tops[i] = HUGE_VAL;
    for (int i = 0; i < h->run->count; i++) {
        const int side = h->run->steps[i].stands, hip = c->her->s.is[on_side(THIGH, side)];
        const double leg = leg_long(&c->her->s, side), middle = (h->run->steps[i].top + h->run->steps[i].next) / 2;
        for (int f = max(h->stands[i].lands, 0); f <= min(h->stands[i].leaves, c->count - 1); f++) {
            const struct vec ankle = standing(h, i, f).ankle;
            hips_at(h, &h->bent, f);                 /* not yet up, but tipped */
            const struct vec at = h->bent.at[hip];
            const double reach = leg * (f > middle ? PUSHES_OFF : COMES_DOWN_AT), aside = hypot(at.x - ankle.x, at.z - ankle.z), most = ankle.y + sqrt(fmax(reach * reach - aside * aside, 0)) - (at.y - danced_is_at(c->was, f, hips).y) + below_top(&h->balls[i], f);
            double *top = &tops[i + (f > middle)];
            *top = fmin(*top, most);
        }
    }
    for (int i = 1; i <= h->run->count; i++) if (tops[i] == HUGE_VAL) tops[i] = tops[i - 1];
    for (int i = h->run->count - 1; i >= 0; i--) if (tops[i] == HUGE_VAL) tops[i] = tops[i + 1];
    for (int f = 0; f < c->count; f++) {
        const int i = step_at(h->run, f);
        const struct step *s = &h->run->steps[i];
        const double way = eased((f - s->top) / (s->next - s->top));
        h->up[f] = tops[i] + (tops[i + 1] - tops[i]) * way - below_top(&h->balls[i], limit(f, s->top, s->next)) - danced_is_at(c->was, f, hips).y;
    }
}

/* ---- The free leg ---- */

struct leg { double folds, swings, aside; };         /* radians: the knee; the line from hip to ankle to her front, and to her left */
static struct leg leg_to(const struct posed *p, int side, struct vec ankle)
{
    const struct limb l = limb_of(p->s, THIGH, side);
    const double upper = long_is(minus(p->at[l.lower], p->at[l.upper])), lower = long_is(minus(p->at[l.end], p->at[l.lower])), faces = body_faces(p->s, p->round[p->s->is[HIPS]], p->s->is[HIPS]);
    const struct vec way = minus(ankle, p->at[l.upper]), ahead = { sin(faces), 0, cos(faces) }, left = { -cos(faces), 0, sin(faces) };
    const double far = long_is(way);
    return (struct leg){ acos(limit((far * far - upper * upper - lower * lower) / (2 * upper * lower), -1, 1)), atan2(inner(way, ahead), -way.y), asin(limit(inner(way, left) / far, -1, 1)) };
}
static struct vec ankle_of(const struct posed *p, int side, struct leg g)
{
    const struct limb l = limb_of(p->s, THIGH, side);
    const double upper = long_is(minus(p->at[l.lower], p->at[l.upper])), lower = long_is(minus(p->at[l.end], p->at[l.lower])), faces = body_faces(p->s, p->round[p->s->is[HIPS]], p->s->is[HIPS]);
    const double far = sqrt(upper * upper + lower * lower + 2 * upper * lower * cos(g.folds)), flat = far * cos(g.aside);
    const struct vec ahead = { sin(faces), 0, cos(faces) }, left = { -cos(faces), 0, sin(faces) };
    return plus(plus(p->at[l.upper], (struct vec){ 0, -flat * cos(g.swings), 0 }), plus(times(ahead, flat * sin(g.swings)), times(left, far * sin(g.aside))));
}
/* From the floor to where it is folded the most, 0 to 1: ever faster, by the same each frame, then level for a while, and from there ever more slowly to a rest. */
static double snaps(double x, double fastest)
{
    const double first = fastest * (1 - LEVEL), last = (1 - fastest) * (1 - LEVEL), speed = 2 / (1 + LEVEL);
    x = limit(x, 0, 1);
    return x < first ? speed * x * x / (2 * first) : x < 1 - last ? speed * (x - first / 2) : 1 - speed * (1 - x) * (1 - x) / (2 * last);
}

struct end_of_way { struct leg leg; struct quat foot, toes; int at; double folds; struct vec points; };    /* foot as the shin sees it, toes as the foot does; folds, points: by how much the knee and the foot at the shin do in a frame there, while the foot is down, radians */
static struct end_of_way stood_at(struct hopping *h, int step, int at)
{
    const int side = h->run->steps[step].stands;
    const struct limb l = limb_of(h->p.s, THIGH, side);
    const struct foot_at is = standing(h, step, at);
    struct end_of_way e = { .at = at };
    hips_at(h, &h->bent, at);
    e.leg = leg_to(&h->bent, side, is.ankle);
    limb_put(&h->bent, l, is.ankle);
    e.foot = both(back(h->bent.round[l.lower]), is.foot);
    e.toes = both(back(is.foot), is.toes);
    return e;
}
static struct end_of_way end_of_way(struct hopping *h, int step, int at, bool lands)
{
    struct end_of_way e = stood_at(h, step, at);
    const struct end_of_way near = stood_at(h, step, lands ? at + 1 : at - 1), *first = lands ? &e : &near, *then = lands ? &near : &e;
    e.folds = then->leg.folds - first->leg.folds;
    e.points = line_of(both(back(first->foot), then->foot));
    return e;
}

static double runs_on(double frames) { return frames < RUNS_ON ? frames * (1 - frames / RUNS_ON) * (1 - frames / RUNS_ON) : 0; }    /* as many frames further */
static struct foot_at in_the_air_at(struct hopping *h, int side, const struct end_of_way *from, const struct end_of_way *to, int f)
{
    const struct skeleton *s = h->p.s;
    const struct limb l = limb_of(s, THIGH, side);
    const int toe = s->is[on_side(TOE, side)];
    const double all = to->at - from->at, goes = (f - from->at) / all;
    const double since = goes - TRAILS, left = 1 - REACHES - goes;
    const bool up = since / CALF_UP < 1, rises = since / THIGH_UP < 1;
    const struct end_of_way *e = up ? from : to, *swung = rises ? from : to;
    const double share = up ? snaps(since / CALF_UP, FASTEST_UP) : snaps(left / CALF_DOWN, FASTEST_DOWN), swings = eased(rises ? since / THIGH_UP : left / THIGH_DOWN);
    const double drift = DRIFTS / DEGREES * (goes - 0.5), folded = h->folded + drift, upper = long_is(s->place[l.lower]), lower = long_is(s->place[l.end]);
    const double behind = atan2(lower * sin(folded), upper + lower * cos(folded));    /* by which angle the ankle hangs behind the line of the thigh */
    const struct leg top = { folded, h->lifted - drift - behind, (from->leg.aside + to->leg.aside) / 2 };
    const double knee = e->leg.folds + (top.folds - e->leg.folds) * share + from->folds * runs_on(f - from->at) - to->folds * runs_on(to->at - f);
    const struct leg g = { fmax(knee, STRAIGHTEST / DEGREES), swung->leg.swings + (top.swings - swung->leg.swings) * swings, swung->leg.aside + (top.aside - swung->leg.aside) * swings };
    hips_at(h, &h->bent, f);
    struct foot_at at = { ankle_of(&h->bent, side, g) };
    limb_put(&h->bent, l, at.ankle);
    const struct quat built = both(back(s->round[l.lower]), s->round[l.end]), hangs = both(both(back(s->round[l.lower]), both(turn_of((struct vec){ POINTS / DEGREES, 0, 0 }), s->round[l.lower])), built);
    const struct quat ankle = turn_of(minus(times(from->points, runs_on(f - from->at)), times(to->points, runs_on(to->at - f))));
    at.foot = unit_quat(both(both(h->bent.round[l.lower], mix_quats(e->foot, hangs, share)), ankle));
    at.toes = unit_quat(both(at.foot, mix_quats(e->toes, both(back(s->round[l.end]), s->round[toe]), share)));
    return at;
}

/* ---- Onto her ---- */

static struct vec ball_at(const struct hopping *h, int side, const struct foot_at *g) { return plus(g->ankle, turn_vec(g->foot, h->p.s->place[h->p.s->is[on_side(TOE, side)]])); }
static struct foot_at as_she_was(const struct change *c, int side, int f)
{
    const int foot = c->her->s.is[on_side(FOOT, side)], toe = c->her->s.is[on_side(TOE, side)];
    return (struct foot_at){ danced_is_at(c->was, f, foot), danced_round(c->was, f, foot), danced_round(c->was, f, toe) };
}
static struct foot_at mix_feet(const struct foot_at *a, const struct foot_at *b, double share) { return (struct foot_at){ mix_vecs(a->ankle, b->ankle, share), mix_quats(a->foot, b->foot, share), mix_quats(a->toes, b->toes, share) }; }

static void make_foot(struct hopping *h, int side, struct foot_at *goes)
{
    const struct change *c = h->c;
    const struct run *r = h->run;
    for (int i = r->steps[0].stands == side ? 0 : 1; i < r->count; i += 2) {
        const struct stand *s = &h->stands[i];
        const bool ends = i + 1 >= r->count, next_is = i + 2 < r->count;
        for (int f = max(s->lands, 0); f < c->count && (ends || f <= s->leaves); f++) goes[f] = standing(h, i, f);
        if (i < 2) {                                 /* the first stand of this foot: before it she goes as she did, and comes down there */
            if (i) {
                const struct foot_at is = standing(h, i, s->lands);
                for (int f = 0; f < s->lands; f++) {
                    const double share = eased(1 - (double)(s->lands - f) / COMES_DOWN);
                    const struct foot_at now = as_she_was(c, side, f);
                    const struct vec way = minus(is.ankle, now.ankle);
                    const struct vec over = { way.x * share, way.y * share + STEPS_UP * hypot(way.x, way.z) * 4 * share * (1 - share), way.z * share };    /* if it stood all the time she makes a small step of it */
                    goes[f] = (struct foot_at){ plus(now.ankle, over), mix_quats(now.foot, is.foot, share), mix_quats(now.toes, is.toes, share) };
                }
            } else for (int f = 0; f < s->lands; f++) goes[f] = standing(h, i, f);
        }
        if (ends) continue;
        /* And from there through the air, folded while she stands on the other one. After the last stand it comes down as she has it. */
        const struct end_of_way from = end_of_way(h, i, s->leaves, false);
        const double middle = (r->steps[i + 1].top + r->steps[i + 1].next) / 2;
        struct end_of_way to = from;
        int lands = 0;
        if (next_is) { lands = h->stands[i + 2].lands; to = end_of_way(h, i + 2, lands, true); }
        else { lands = (int)ceil(2 * middle) - s->leaves; to.at = lands; to.folds = 0; to.points = (struct vec){ 0 }; }
        for (int f = s->leaves + 1; f < min(lands, c->count); f++) {
            goes[f] = in_the_air_at(h, side, &from, &to, f);
            const double clears = CLEARS * eased(min(f - s->leaves, lands - f) / CLEARS_IN), low = sole_lowest(&change_soles(c)[side], goes[f].ankle, goes[f].foot, ball_at(h, side, &goes[f]), goes[f].toes);
            goes[f].ankle.y += (sqrt(low * low + 4 * clears * clears) - low) / 2;    /* so much at the floor, ever less over it */
            const struct foot_at was = as_she_was(c, side, f);
            if (!next_is) goes[f] = mix_feet(&goes[f], &was, eased((f - middle) / (lands - middle)));
        }
        if (!next_is) for (int f = max(lands, 0); f < c->count; f++) goes[f] = as_she_was(c, side, f);
    }
}

static void lay_foot(struct hopping *h, int side, const struct foot_at *goes, const double *share)
{
    struct change *c = h->c;
    const int foot = h->p.s->is[on_side(FOOT, side)], toe = h->p.s->is[on_side(TOE, side)], shin = h->p.s->parent[foot];
    struct vec *ankle = change_ankles(c, side);
    for (int f = 0; f < c->count; f++) {
        if (share[f] == 0) continue;
        const struct foot_at was = as_she_was(c, side, f);
        struct foot_at is = mix_feet(&was, &goes[f], share[f]);
        is.ankle.y += fmax(-sole_lowest(&change_soles(c)[side], is.ankle, is.foot, ball_at(h, side, &is), is.toes), 0);
        put_hips(h, &h->p, f, share[f]);
        h->p.turn[foot] = unit_quat(both(back(h->p.round[shin]), is.foot));
        h->p.turn[toe] = unit_quat(both(back(is.foot), is.toes));
        ankle[f] = is.ankle;
        other_store(&h->p, foot, c->to, f);
        other_store(&h->p, toe, c->to, f);
    }
}

static bool make_hops(struct change *c, const char *words, char *why)
{
    const int hips = c->her->s.is[HIPS];
    double deep = 0, lifted = 0, folded = 0, air = 0;
    int end = 0;
    if (sscanf(words, " %lf %lf %lf %n", &deep, &lifted, &folded, &end) != 3 || !end || words[end] || !(deep >= LEAST_DEEP && deep <= MOST_DEEP) || !(lifted > 0 && lifted <= MOST_LIFTED) || !(folded >= LEAST_FOLDED && folded <= MOST_FOLDED)
        || !change_asks(c, CHANGES_HIPS) || !change_asks(c, CHANGES_LEFT_LEG) || !change_asks(c, CHANGES_RIGHT_LEG)) return refuse(why, "hops needs %s", c->kind->needs);
    if (!c->was->placed[hips]) return refuse(why, "the dance does not move her hips.");
    if (!c->kept->made) {                            /* the steps are the same in each of her outfits */
        struct run *r = room_for(1, sizeof *r);
        if (!find_run(c, r, why)) { free(r); return false; }
        c->kept->let_go = forget;
        c->kept->made = r;
    }
    const struct run *r = c->kept->made;
    struct ball balls[MOST_TOPS];
    for (int i = 0; i < r->count; i++) if (!ball_of(&r->steps[i], deep, &balls[i])) return refuse(why, "a bounce of %.3f m cannot be hopped in the %.1f frames of the step after frame %.0f: the floor would have her all the time, or too briefly.", deep, r->steps[i].next - r->steps[i].top, r->steps[i].top + c->when.all.first);
    struct hopping *h = room_for(1, sizeof *h);
    *h = (struct hopping){ .c = c, .run = r, .up = room_for(c->count, sizeof *h->up), .deep = deep, .lifted = lifted / DEGREES, .folded = folded / DEGREES };
    double *share = room_for(c->count, sizeof *share);
    when_share(&c->when, c->line->by, 0, share);
    memcpy(h->balls, balls, sizeof balls);
    posed_begin(&h->p, &c->her->s);
    posed_begin(&h->bent, &c->her->s);
    posed_of(&h->p, c->was, 0);                      /* how far her toes are from her ankles is the same in all frames */
    for (int i = 0; i < r->count; i++) {
        h->stands[i] = stand_of(c, &r->steps[i], &h->balls[i]);
        air = fmax(air, in_the_air(&h->balls[i]));
    }
    set_apart(c, r, h->stands);
    if (change_asks(c, CHANGES_CHEST)) h->tips = find_tips(h);
    find_heights(h);
    for (int side = 0; side < SIDES; side++) {
        struct foot_at *goes = room_for(c->count, sizeof *goes);
        for (int f = 0; f < c->count; f++) goes[f] = as_she_was(c, side, f);
        make_foot(h, side, goes);
        lay_foot(h, side, goes, share);
        free(goes);
    }
    for (int f = 0; f < c->count; f++) {
        if (share[f] == 0) continue;
        put_hips(h, &h->p, f, share[f]);
        other_rows(c->to, hips)[f].place = h->p.place[hips];
        if (h->tips) for (int part = HIPS; part <= SPINE; part += SPINE - HIPS) other_store(&h->p, c->her->s.is[part], c->to, f);
    }
    posed_end(&h->p);
    posed_end(&h->bent);
    free(h->up);
    free(h->tips);
    free(h);
    free(share);
    change_tell(c, "she hops over %d steps, and is in the air for up to %.1f frames between two; ", r->count - 1, air);
    return true;
}
const struct kind KIND_HOPS = { "hops", "hips,legs, by how many m her hips go down and up in each step, 0.02 to 0.2, and how many degrees the thigh of the free leg is lifted, up to 90, and its knee folded, 30 to 150, as in: hips,legs hops 0.09 60 138; with hips,chest,legs her pelvis swings along",
                               AT_KEY_POSE, FRAME_BY_FRAME, FEET_IN_TIME, make_hops };
