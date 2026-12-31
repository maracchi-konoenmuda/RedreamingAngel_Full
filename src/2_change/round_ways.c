/* round_ways.c: the kinds of change by which no elbow and no knee goes from pose to pose by the shortest turn: each way of it that is flatter than was said is bowed, as far as that pays, about a hand or a foot that goes as before.
 * In:     by how much more than the shortest turn a way is to bow at the least, as a share of its straight line
 * Out:    the elbow swung round the line from shoulder to hand, or the knee round the line from hip to ankle: out over the first half of each way, and back over the second. Both ends of a way stay, and a way that is round enough, or that a swing would hardly bow, stays as it is
 * Test:   tests/2_change/test_change_round_ways.c */
#include "kinds.h"
#include "memory.h"
#include "swung.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

static const double MOST = 0.5;                      /* of its straight line: half a circle */

/* Turns the upper bone round the line to the end of the limb, so that this stays; and turns hand or foot back in the room. */
static void swing_joint(struct posed *p, struct limb limb, double by)
{
    const struct quat end = p->round[limb.end];
    body_turn(p, limb.upper, turn_of(times(unit_vec(minus(p->at[limb.end], p->at[limb.upper])), by)));
    p->turn[limb.end] = unit_quat(both(back(p->round[limb.lower]), end));
    posed_follow(p);
}

static void lay_swings(struct change *c, enum swung_joint joint, const struct swung *swung)
{
    const struct skeleton *s = &c->her->s;
    const bool arms = joint == SWUNG_ELBOWS;
    struct when when = c->when;
    double *share = room_for(c->count, sizeof *share);
    if (c->line->comes == NOT_SAID) when.whole.first = when.all.first;    /* a swing begins and ends with its way, so there is nothing that would have to come softly */
    if (c->line->goes == NOT_SAID) when.whole.last = when.all.last;
    when_share(&when, c->line->by, 0, share);
    for (int side = 0; side < SIDES; side++) {
        const struct limb limb = limb_of(s, arms ? UPPER_ARM : THIGH, side);
        if (!swung->by[side]) continue;
        if (arms) change_takes_arm(c, side); else change_takes_leg(c->to, c->small_ones, side);
        if (!arms) change_ankles(c, side);           /* her feet are to be just where they were */
        int f;
#pragma omp parallel
        {
            struct posed p;
            struct quat before[LIMB_JOINTS];
            posed_begin(&p, s);
#pragma omp for schedule(static)
            for (f = 0; f < c->count; f++) {
                const double by = limit(swung->by[side][f] * share[f], -MOST_SWUNG[joint], MOST_SWUNG[joint]);
                if (by == 0) continue;
                posed_of(&p, c->was, f);
                if (!arms) small_joints(c->small_ones, LEGS, side, &p, before);
                swing_joint(&p, limb, by);
                if (arms) { change_follow_arm(c, &p, side, f); continue; }
                small_follow(c->small_ones, LEGS, side, before, &p);
                for (int k = 0, bone; small_is_on(c->small_ones, LEGS, side, k, &bone); k++) other_store(&p, bone, c->to, f);
                const int bones[] = { limb.upper, limb.lower, limb.end };
                for (int k = 0; k < _countof(bones); k++) other_store(&p, bones[k], c->to, f);
            }
            posed_end(&p);
        }
    }
    free(share);
}

static void tell_swings(struct change *c, enum swung_joint joint, const struct swung *swung)
{
    enum { NAMED = 24 };                             /* ways of a joint; what is said of a line has room for no more */
    for (int side = 0; side < SIDES; side++) {
        int all = 0, count[FALLS_SHORT + 1] = { 0 }, stay = 0, named = 0;
        double most = 0, moved = 0;
        if (!swung->by[side]) continue;
        for (int k = 0; k < swung->count; k++) {
            const struct swung_way *w = &swung->ways[k];
            if (w->side != side) continue;
            all++;
            count[w->ends]++;
            stay += w->does_not_pay;
            most = fmax(most, fabs(w->swing));
            moved = fmax(moved, w->moved);
        }
        change_tell(c, "of %d ways of her %s %s %d are bowed now, by up to %.0f degrees and %.1f cm, %d were round already, and %d fall short, %d of which stay, as a swing would not pay",
                    all, side ? "right" : "left", joint == SWUNG_ELBOWS ? "elbow" : "knee", count[IS_BOWED], most * DEGREES, moved * 100, count[WAS_ROUND], count[FALLS_SHORT], stay);
        for (int k = 0; k < swung->count; k++) {
            const struct swung_way *w = &swung->ways[k];
            if (w->side != side || w->ends != FALLS_SHORT) continue;
            if (named < NAMED) change_tell(c, "%s%d-%d", named ? ", " : ": ", w->frames.first, w->frames.last);
            named++;
        }
        change_tell(c, named > NAMED ? " and more; " : "; ");
    }
    if (swung->reach_out) change_tell(c, "%d that go on beyond the line stay; ", swung->reach_out);
}

static void let_go(void *made)
{
    swung_free(made);
    free(made);
}
static bool make_round(struct change *c, enum swung_joint joint, const char *words, char *why)
{
    const int upper = joint == SWUNG_ELBOWS ? CHANGES_LEFT_ARM : CHANGES_LEFT_LEG, end = joint == SWUNG_ELBOWS ? CHANGES_LEFT_HAND : CHANGES_LEFT_FOOT;
    const unsigned may = 3u << upper | 3u << end;    /* of both sides, which stand one after the other */
    double least = 0;
    int read = 0;
    if (sscanf(words, " %lf %n", &least, &read) != 1 || !read || words[read] || !(least > 0 && least <= MOST) || c->line->parts & ~may || !(change_asks(c, upper + LEFT) || change_asks(c, upper + RIGHT))) return refuse(why, "%s needs %s", c->kind->word, c->kind->needs);
    if (!c->kept->made) {
        struct swung *swung = room_for(1, sizeof *swung);
        swung_find(c, joint, least, swung);
        *c->kept = (struct kept){ swung, let_go };
    }
    lay_swings(c, joint, c->kept->made);
    tell_swings(c, joint, c->kept->made);
    return true;
}
static bool make_round_elbows(struct change *c, const char *words, char *why) { return make_round(c, SWUNG_ELBOWS, words, why); }
static bool make_round_knees(struct change *c, const char *words, char *why) { return make_round(c, SWUNG_KNEES, words, why); }

const struct kind KIND_ROUND_ELBOWS = { "round-elbows", "an arm or both and nothing else, and by how much more than the shortest turn each way of an elbow is to bow at the least, as a share of its straight line, up to 0.5, as in: arms round-elbows 0.09",
                                        AT_KEY_POSE, FRAME_BY_FRAME, FEET_KEEP_SPOTS, make_round_elbows, .moves_ends = true };
const struct kind KIND_ROUND_KNEES = { "round-knees", "a leg or both and nothing else, and by how much more than the shortest turn each way of a knee is to bow at the least, as a share of its straight line, up to 0.5, as in: legs round-knees 0.1",
                                       AT_KEY_POSE, FRAME_BY_FRAME, FEET_IN_TIME, make_round_knees };
