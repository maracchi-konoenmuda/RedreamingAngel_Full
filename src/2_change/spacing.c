/* spacing.c: the kinds of change by which an arm goes its own way at other times, so that the way has a tsume, or a tame before it. The way itself stays, and so do its ends: she is in every key pose when she was.
 * In:     how fast a tsume is to be at the least, as its fastest speed over the mean one; or how many beats a tame lasts, and which share of the way's length she creeps in it
 * Out:    shoulder, arm, hand, fingers and what hangs on them as they are at another moment of the same way
 * Test:   tests/2_change/test_change_spacing.c */
#include "kinds.h"
#include "memory.h"
#include "respaced.h"
#include "warp.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

static const double MOST_PACE = 2, MOST_SHARE = 0.2;    /* Drop 1 has nine of ten ways below 2.03; and with more than a fifth of the way gone nothing is left to build up to */
static const double MOST_BEATS = 1;                     /* as in 7_ways: who is slow for longer stands, and does not build up to a tsume */

static void lay_moments(struct change *c, const struct respaced *r)
{
    for (int side = 0; side < SIDES; side++) {
        const double *seen = r->seen[side];
        if (!seen) continue;
        for (int i = 0; i < c->her->s.count; i++) {
            const int part = c->her->part[i];
            if (part != CHANGES_LEFT_ARM + side && part != CHANGES_LEFT_HAND + side) continue;
            for (int f = 0; f < c->count; f++) {
                if (seen[f] == f) continue;             /* to the last bit as it was */
                if (c->was->placed[i]) other_rows(c->to, i)[f].place = place_seen(c->was, i, seen[f]);
                if (c->was->turned[i]) other_rows(c->to, i)[f].turn = turn_seen(c->was, i, seen[f]);
            }
        }
    }
}

static void tell_ways(struct change *c, enum spaced for_a, const struct respaced *r)
{
    enum { NAMED = 24 };                             /* ways of an arm; what is said of a line has room for no more */
    for (int side = 0; side < SIDES; side++) {
        int all = 0, count[IS_SHORT_OF_IT + 1] = { 0 }, named = 0;
        if (!r->seen[side]) continue;
        for (int k = 0; k < r->count; k++) if (r->ways[k].side == side) { all++; count[r->ways[k].ends]++; }
        change_tell(c, "of %d ways of her %s arm %d have a %s now, %d %s, and %d fall short", all, side ? "right" : "left", count[IS_SPACED], for_a == SPACED_TSUME ? "faster tsume" : "tame",
                    count[STAYS_AS_IT_IS], for_a == SPACED_TSUME ? "were fast enough" : "have no freeze before them", count[IS_SHORT_OF_IT]);
        for (int k = 0; k < r->count; k++) {
            const struct spaced_way *w = &r->ways[k];
            if (w->side != side || w->ends != IS_SHORT_OF_IT) continue;
            if (named < NAMED) change_tell(c, "%s%d-%d", named ? ", " : ": ", w->frames.first, w->frames.last);
            named++;
        }
        change_tell(c, named > NAMED ? " and more; " : "; ");
    }
    if (r->rest) change_tell(c, "%d in which the hand rests on her stay; ", r->rest);
    if (r->reach_out) change_tell(c, "%d that go on beyond the line stay; ", r->reach_out);
}

static void let_go(void *made)
{
    respaced_free(made);
    free(made);
}
static bool make_spaced(struct change *c, struct spacing asked)
{
    if (!c->kept->made) {
        struct respaced *r = room_for(1, sizeof *r);
        respaced_find(c, asked, r);
        *c->kept = (struct kept){ r, let_go };
    }
    lay_moments(c, c->kept->made);
    tell_ways(c, asked.for_a, c->kept->made);
    return true;
}

static bool arms_alone(const struct change *c)
{
    const unsigned may = 3u << CHANGES_LEFT_ARM | 3u << CHANGES_LEFT_HAND;    /* of both sides, which stand one after the other */
    return !(c->line->parts & ~may) && (change_asks(c, CHANGES_LEFT_ARM) || change_asks(c, CHANGES_RIGHT_ARM));
}
static bool make_tsume(struct change *c, const char *words, char *why)
{
    struct spacing asked = { SPACED_TSUME };
    int read = 0;
    if (sscanf(words, " %lf %n", &asked.pace, &read) != 1 || !read || words[read] || !(asked.pace > 1 && asked.pace <= MOST_PACE) || !arms_alone(c)) return refuse(why, "tsume needs %s", c->kind->needs);
    return make_spaced(c, asked);
}
static bool make_tame(struct change *c, const char *words, char *why)
{
    struct spacing asked = { SPACED_TAME };
    int read = 0;
    if (sscanf(words, " %lf %lf %n", &asked.beats, &asked.share, &read) != 2 || !read || words[read] || !(asked.beats >= 0.25 && asked.beats <= MOST_BEATS) || !(asked.share > 0 && asked.share <= MOST_SHARE) || !arms_alone(c)) return refuse(why, "tame needs %s", c->kind->needs);
    return make_spaced(c, asked);
}

const struct kind KIND_TSUME = { "tsume", "an arm or both and nothing else, and how fast each way of an arm is to be at its fastest, as so many times its mean speed, above 1 and up to 2, as in: arms tsume 1.45",
                                 AT_KEY_POSE, BY_ITSELF, FEET_KEEP_SPOTS, make_tsume, .moves_ends = true };
const struct kind KIND_TAME = { "tame", "an arm or both and nothing else, how many beats she creeps before a way instead of freezing, from 0.25 to 1, and which share of the way's length that takes, up to 0.2, as in: arms tame 0.4 0.05",
                                AT_KEY_POSE, BY_ITSELF, FEET_KEEP_SPOTS, make_tame, .moves_ends = true };
