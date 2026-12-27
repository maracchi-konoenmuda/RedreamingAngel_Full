/* arms.c: takes a dancer's arms out of her clothes and body: finds where one is too deep, has shoulder, elbow and wrist give way there, and lays that on her dance
 *         in all her outfits.
 * In:     a dancer in all her outfits, with her dance; where a hand touches something, and where an arm is to be left alone
 * Out:    the same dance with other keys for her arms in those frames; and what was done and what is left
 * Test:   tests/3_clear/test_clear.c */
#include "arms.h"
#include "even.h"
#include "give_way.h"
#include "memory.h"
#include "rounding.h"
#include <stdlib.h>
#include <string.h>

static const double TOO_DEEP = ARM_MAY_BE_IN / 1000.0;       /* m; where an arm begins to give way */
static const double OUT_TO = 0.02;                           /* m; and until where. So much less that what came out once is not touched again */
enum { COMES = 24 };                                         /* frames before and after in which it gives way more and more, and less and less; 0.4 s */
enum { ROUNDS = 8 };                                         /* how often at most one run is worked out: near an elbow the skin does not go as a stiff arm would, and how firmly to push has to be found */
static const double QUICKEST = 0.035;               /* rad, 2 degrees, from one frame to the next, of what gives way: twice the most in Build 1 as the owner accepted it. An arm that would need more is not to jump */
static const double TOUCHES = 0.001;                          /* m; a hand that touches something still does if it is no further from it */
static const double SOFTLY_FIRST[] = { 0.01, 0.1 };           /* so firmly it is pushed before; pushed firmly at once a hand near her middle more often comes out on the longer way */
static const double COMES_OUT = 0.0025;                      /* m from one frame to the next: an arm that is too deep in a frame that is not to change is given so much time to come out */
enum { MOST_TIMES = 20 };                                    /* that all runs of an arm are looked for again */

/* ---- How an arm is before it gives way ---- */

struct arm_keys { float *upper, *fore, *hand, *wrist[PARTS_OF_WRIST]; };    /* turns, 4 for each frame of the dance; NULL if this outfit's dance has none of its own */
struct arm_is { struct quat girdle, upper, fore, hand, wrist[PARTS_OF_WRIST]; };    /* in a frame: girdle in the room, the others as their parents see them */
struct outfit_in {
    struct worn *worn;
    struct arm_keys keys;
    struct arm_is *is;
    struct vec *at, *off, *shoulder, *elbow, *wrist, *hinge, *palm;
    bool *of_hand;
    struct clothes *softer;
};
struct one_arm { struct outfit_in in[OUTFITS]; int outfits, side; struct rounding *rounding; const struct arm_asked *asked; float *noted[OUTFITS]; };

static struct quat quat_of(struct turn t) { return (struct quat){ t.x, t.y, t.z, t.w }; }
static struct vec vec_from(struct vector v, struct vector from) { return (struct vec){ (double)v.x - from.x, (double)v.y - from.y, (double)v.z - from.z }; }

static void open_keys(struct one_arm *arm)
{
    for (int o = 0; o < arm->outfits; o++) {
        struct worn *w = arm->in[o].worn;
        const struct arm_bones *b = &w->arms[arm->side];
        struct arm_keys *k = &arm->in[o].keys;
        k->upper = tracks_keys(&w->tracks, b->upper, TRACK_TURN);
        k->fore = tracks_keys(&w->tracks, b->fore, TRACK_TURN);
        k->hand = tracks_keys(&w->tracks, b->hand, TRACK_TURN);
        for (int i = 0; i < PARTS_OF_WRIST; i++) k->wrist[i] = b->wrist[i] < 0 ? NULL : tracks_keys(&w->tracks, b->wrist[i], TRACK_TURN);
    }
}

static void take_frame(struct outfit_in *in, int side, int nth, int f, struct pose *pose)    /* f: of those that worn counts, the nth of the run */
{
    const struct worn *w = in->worn;
    const struct arm_bones *b = &w->arms[side];
    const struct clip *clip = &w->tracks.dance->clip;
    struct arm_is *is = &in->is[nth];
    pose_take(w->her, clip, (w->first + f) / (double)clip->rate, pose);
    pose_place(w->her, w->mark, pose);
    is->girdle = worn_round(w->her, pose, b->girdle);
    is->upper = quat_of(pose->placed[b->upper].turn);
    is->fore = quat_of(pose->placed[b->fore].turn);
    is->hand = quat_of(pose->placed[b->hand].turn);
    for (int i = 0; i < PARTS_OF_WRIST; i++) is->wrist[i] = b->wrist[i] < 0 ? NO_TURN : quat_of(pose->placed[b->wrist[i]].turn);
    struct quat upper = both(is->girdle, is->upper), hand = both(both(upper, is->fore), is->hand);
    struct vector knuckle = pose->placed[b->knuckle].position;
    in->shoulder[nth] = vec_from(bone_place(&pose->places[b->upper]), w->hips[f]);
    in->elbow[nth] = vec_from(bone_place(&pose->places[b->fore]), w->hips[f]);
    in->wrist[nth] = vec_from(bone_place(&pose->places[b->hand]), w->hips[f]);
    in->hinge[nth] = turn_vec(upper, (struct vec){ 0, 0, 1 });
    in->palm[nth] = plus(in->wrist[nth], turn_vec(hand, touch_palm((struct vec){ knuckle.x, knuckle.y, knuckle.z })));
    clothes_soften(&w->clothes[f], &in->softer[nth]);
}

static void begin_outfit(struct outfit_in *in, int side, struct frames of)
{
    struct worn *w = in->worn;
    int f, count = of.last - of.first + 1, points = worn_points(w, side), nth = 0;
    in->is = room_for(count, sizeof *in->is);
    struct vec **const each_frame[] = { &in->shoulder, &in->elbow, &in->wrist, &in->hinge, &in->palm };
    for (int i = 0; i < _countof(each_frame); i++) *each_frame[i] = room_for(count, sizeof **each_frame[i]);
    in->at = room_for((size_t)count * points, sizeof *in->at);
    in->off = room_for((size_t)count * points, sizeof *in->off);
    in->of_hand = room_for(points, sizeof *in->of_hand);
    in->softer = room_for(count, sizeof *in->softer);
    for (int i = 0; i < w->arm_skin.count; i++) if (point_is_of(&w->arm_skin.points[i], side)) in->of_hand[nth++] = w->of_hand[i];
#pragma omp parallel
    {
        struct pose pose;
        if (!pose_create(w->her, &pose)) stop_for_memory();
#pragma omp for schedule(static)
        for (f = 0; f < count; f++) take_frame(in, side, f, of.first + f, &pose);
        pose_free(&pose);
    }
    worn_measure(w, side, of.first, count, in->at);
}
static void end_outfit(struct outfit_in *in)
{
    void *const all[] = { in->is, in->at, in->off, in->shoulder, in->elbow, in->wrist, in->hinge, in->palm, in->of_hand, in->softer };
    for (int i = 0; i < _countof(all); i++) free(all[i]);
}

/* ---- Laid on her dance ---- */

static void put_key(float *keys, int frame, struct quat turn)
{
    if (!keys) return;
    float *key = keys + (size_t)frame * 4;
    struct quat q = near_to(unit_quat(turn), (struct quat){ key[0], key[1], key[2], key[3] });
    key[0] = (float)q.x, key[1] = (float)q.y, key[2] = (float)q.z, key[3] = (float)q.w;
}
static double about_itself(struct quat q) { return 2 * atan2(q.x, q.w); }    /* rad; the bones of an arm lie along x */

/* The wrist's line lies in the room as the arm was before shoulder and elbow gave way: so it is asked of the forearm as it was. */
static void lay_on(const struct outfit_in *in, int nth, int frame, const gives by)
{
    const struct arm_is *is = &in->is[nth];
    struct quat upper = both(is->girdle, is->upper), fore = both(upper, is->fore), hand = both(both(back(fore), both(turn_of(vec_of(by + WRIST)), fore)), is->hand);
    double further = same_round(about_itself(hand) - about_itself(is->hand));
    put_key(in->keys.upper, frame, both(both(back(is->girdle), both(turn_of(vec_of(by + SHOULDER)), is->girdle)), is->upper));
    put_key(in->keys.fore, frame, both(turn_of((struct vec){ 0, 0, by[ELBOW] }), is->fore));
    put_key(in->keys.hand, frame, hand);
    for (int i = 0; i < PARTS_OF_WRIST; i++) put_key(in->keys.wrist[i], frame, both(turn_of((struct vec){ further * GO_ALONG[i], 0, 0 }), is->wrist[i]));
}

/* ---- One run ---- */

static double deepest(const struct one_arm *arm, int f)
{
    double deep = 0;
    for (int o = 0; o < arm->outfits; o++) deep = fmax(deep, arm->in[o].worn->deep[arm->side][f]);
    return deep;
}
static double deepest_of(const struct one_arm *arm, struct frames of)
{
    double deep = 0;
    for (int f = of.first; f <= of.last; f++) deep = fmax(deep, deepest(arm, f));
    return deep;
}

/* How much of 1 it can be asked of a frame that the arm is out: less than all if it is too deep in a frame near by which is not to change, as it would have to jump. Clearing never
 * changes the answer: so whoever begins with what came out asks for the same. */
static double can_be_asked(const struct one_arm *arm, int f)
{
    const bool *alone = arm->asked->alone;
    int count = arm->in[0].worn->count;
    double share = 1;
    for (int step = -1; step <= 1; step += 2) {
        int k = f;
        while (k >= 0 && k < count && !alone[k]) k += step;
        double too_deep = k >= 0 && k < count ? deepest(arm, k) - TOO_DEEP : 0;
        if (too_deep > 0) share = fmin(share, abs(k - f) * COMES_OUT / too_deep);
    }
    return alone[f] ? 0 : share;
}
static bool out_of_reach(const struct one_arm *arm, int f) { return can_be_asked(arm, f) < 1; }

static void lay_run_on(struct one_arm *arm, struct frames of, const struct arm_run *run, const gives *by)
{
    int count = run->frames;
    for (int o = 0; o < arm->outfits; o++) for (int f = 0; f < count; f++) lay_on(&arm->in[o], f, arm->in[o].worn->first + of.first + f, by[f]);
    rounding_follow(arm->rounding, arm->in[0].worn->first + of.first, count);
    for (int o = 0; o < arm->outfits; o++) {
        struct outfit_in *in = &arm->in[o];
        int points = run->in[o].points;
        worn_measure(in->worn, arm->side, of.first, count, in->off);
        for (int f = 0; f < count; f++) for (int i = 0; i < points; i++) {
            size_t k = (size_t)f * points + i;
            in->off[k] = minus(in->off[k], gives_place(&run->in[o], f, by[f], in->at[k], in->of_hand[i]));
        }
    }
}

/* m; how far at most a hand that touches something goes from it, but for the way that is free. */
static double palm_off(const struct arm_run *run, const gives *by)
{
    double most = 0;
    for (int f = 0; f < run->frames; f++) for (int o = 0; o < run->outfits && run->held[f] >= 1; o++) {
        struct vec off = minus(gives_place(&run->in[o], f, by[f], run->in[o].palm[f], true), run->in[o].palm[f]);
        if (inner(off, run->free[f]) > 0) off = without(off, run->free[f]);
        most = fmax(most, long_is(off));
    }
    return most;
}

/* By how much the arm is deeper than it may be, summed over the frames of which it can be asked; goal: so deep it may be where it was too deep. */
static double left_in(const struct one_arm *arm, struct frames of, const double *was, double goal)
{
    double sum = 0;
    for (int f = of.first; f <= of.last; f++) if (!out_of_reach(arm, f)) sum += fmax(deepest(arm, f) - (was[f - of.first] > TOO_DEEP ? goal : TOO_DEEP), 0);
    return sum;
}

/* What it does, lays it on, and measures it at the skin as it is drawn; until the arm is out, or that was done often enough. Pushed more firmly it comes out further, but quicker,
 * and a hand leaves what it touches: so between what was not enough and what was too much it is looked for. What then lies on the dance is the best that jumps not and still touches.
 * False if that is not out. */
static bool work_out(struct one_arm *arm, struct frames of, const double *was, struct arm_run *run, gives *by)
{
    gives *best = room_for(run->frames, sizeof *best);
    double slow = 0, quick = 0, least = INFINITY;            /* so firmly pushed it was well, and so firmly it was not; 0 if neither is known */
    for (int i = 0; i < _countof(SOFTLY_FIRST); i++) { run->push = SOFTLY_FIRST[i]; give_way(run, by); }
    run->push = 1;
    for (int round = 0; round < ROUNDS && least > 0; round++) {
        give_way(run, by);
        lay_run_on(arm, of, run, by);
        if (gives_quickest(run, by) > QUICKEST || palm_off(run, by) > TOUCHES) quick = run->push;
        else {
            double left = left_in(arm, of, was, OUT_TO);
            slow = run->push;
            if (left < least) { least = left; memcpy(best, by, run->frames * sizeof *best); }
        }
        run->push = !quick ? 2 * run->push : !slow ? run->push / 4 : sqrt(slow * quick);
    }
    memcpy(by, best, run->frames * sizeof *best);
    free(best);
    lay_run_on(arm, of, run, by);
    return slow > 0 && left_in(arm, of, was, TOO_DEEP) <= 0;
}

static struct gave tell(const struct one_arm *arm, struct frames of, const struct arm_run *run, const gives *by, double was_deep)
{
    struct gave g = { .of = of, .was_deep = was_deep, .is_deep = deepest_of(arm, of), .quickest = gives_quickest(run, by), .palm_off = palm_off(run, by) };
    for (int f = 0; f < run->frames; f++) {
        g.shoulder = fmax(g.shoulder, long_is(vec_of(by[f] + SHOULDER)));
        g.elbow = fmax(g.elbow, fabs(by[f][ELBOW]));
        g.wrist = fmax(g.wrist, long_is(vec_of(by[f] + WRIST)));
    }
    return g;
}

/* False if the arm did not come out by it, or would jump; then all is as it was. */
static bool clear_run(struct one_arm *arm, struct frames of, struct gave *gave)
{
    const struct worn *w = arm->in[0].worn;
    int count = of.last - of.first + 1;
    gives *by = room_for(count, sizeof *by);
    double *was = room_for(count, sizeof *was), *bend = room_for(count, sizeof *bend), *asked = room_for(count, sizeof *asked), was_deep = deepest_of(arm, of);
    struct vec *free_way = room_for(count, sizeof *free_way);
    struct arm_run run = { .frames = count, .outfits = arm->outfits, .bend = bend, .asked = asked, .held = arm->asked->held + of.first, .free = free_way, .push = 1,
                           .begins = !(w->first + of.first), .ends = w->first + of.last + 1 == (int)w->tracks.dance->clip.frames };
    for (int f = 0; f < count; f++) { was[f] = deepest(arm, of.first + f); asked[f] = can_be_asked(arm, of.first + f); }
    for (int o = 0; o < arm->outfits; o++) {
        struct outfit_in *in = &arm->in[o];
        begin_outfit(in, arm->side, of);
        tracks_note(&in->worn->tracks, w->first + of.first, count, &arm->noted[o]);
        run.in[o] = (struct arm_in){ worn_points(in->worn, arm->side), in->of_hand, in->at, in->off, in->shoulder, in->elbow, in->wrist, in->hinge, in->palm, in->softer };
    }
    rounding_note(arm->rounding, w->first + of.first, count);

    /* An elbow bends about z. Out at her hip hangs on how her pelvis is turned. */
    struct pose pose;
    if (!pose_create(w->her, &pose)) stop_for_memory();
    for (int f = 0; f < count; f++) {
        struct quat fore = arm->in[0].is[f].fore;
        struct vec out = arm->asked->free[of.first + f];
        bend[f] = same_round(2 * atan2(fore.z, fore.w));
        if (long_is(out) <= 0) continue;
        pose_take(w->her, &w->tracks.dance->clip, (w->first + of.first + f) / (double)w->tracks.dance->clip.rate, &pose);
        free_way[f] = turn_vec(worn_round(w->her, &pose, w->pelvis), out);
    }
    pose_free(&pose);

    bool better = work_out(arm, of, was, &run, by);
    if (better) *gave = tell(arm, of, &run, by, was_deep);
    for (int o = 0; o < arm->outfits; o++) {
        if (!better) { tracks_put_back(&arm->in[o].worn->tracks, w->first + of.first, count, arm->noted[o]); worn_measure(arm->in[o].worn, arm->side, of.first, count, NULL); }
        end_outfit(&arm->in[o]);
    }
    free(by);
    free(was);
    free(bend);
    free(asked);
    free(free_way);
    return better;
}

/* ---- All of an arm ---- */

/* Where it is too deep, all of that, and what is around it, but never what is to be left alone. */
static void mark_runs(const struct one_arm *arm, int count, bool *there)
{
    const bool *alone = arm->asked->alone;
    memset(there, 0, count * sizeof *there);
    for (int f = 0; f < count; f++) {
        if (deepest(arm, f) <= TOO_DEEP || out_of_reach(arm, f)) continue;
        for (int step = -1; step <= 1; step += 2) for (int k = f, last = f; k >= 0 && k < count && !alone[k] && abs(k - last) <= COMES; k += step) {
            if (deepest(arm, k) > TOO_DEEP) last = k;
            there[k] = true;
        }
    }
}

int arms_clear(struct worn *worn, int outfits, int side, const struct arm_asked *asked, struct gave **gave)
{
    struct one_arm arm = { .outfits = outfits, .side = side, .asked = asked };
    int count = worn[0].count, runs = 0;
    bool *there = room_for(count, sizeof *there), better = true;
    for (int o = 0; o < outfits; o++) arm.in[o].worn = &worn[o];
    *gave = NULL;
    open_keys(&arm);
    /* Again and again from how it then is, until nothing gets better: so whoever begins with what comes out finds nothing to do. */
    for (int time = 0; time < MOST_TIMES && better; time++) {
        struct run run = { 0 };
        better = false;
        mark_runs(&arm, count, there);
        if (!next_run(there, count, &run)) break;
        arm.rounding = rounding_learn(&worn[0], side);
        do {
            struct gave g;
            if (!clear_run(&arm, (struct frames){ run.first, run.after - 1 }, &g)) continue;
            better = true;
            *gave = more_room(*gave, runs, sizeof **gave);
            (*gave)[runs++] = g;
        } while (next_run(there, count, &run));
        rounding_free(arm.rounding);
    }
    for (int o = 0; o < outfits; o++) free(arm.noted[o]);
    free(there);
    return runs;
}
