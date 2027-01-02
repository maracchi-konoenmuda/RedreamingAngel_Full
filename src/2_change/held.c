/* held.c: the kind of change in which a hand or her chest is held: a hand is where it was before any change, and both are turned so, however the lines above have moved the rest of her.
 * In:     an arm or the chest, by the line; how she goes by now, and how she went before any change
 * Out:    how that arm goes then, bent at the elbow, with its shoulder, and all but the arm stays as it is; or how her back turns, and what hangs on it goes along
 * Test:   tests/2_change/test_change_held.c
 *
 * A bow that is made deeper takes the arms along, and so a hand out of the one that holds it. What carries a dance over has put both hands together already; this puts hers back there.
 * Hips that are taken from elsewhere turn the chest along, and with it an arm that points at the audience. Held, it faces where it did, and only goes up, down and aside with the hips. */
#include "kinds.h"
#include "said_words.h"
#include <stdlib.h>
#include <string.h>

/* What the chest is turned by is shared evenly by the three bones of the back, all about one line, so that the last of them is turned as it was. */
static void hold_chest(struct change *c, const struct danced *first, struct posed *p, struct posed *before)
{
    const struct skeleton *s = &c->her->s;
    const int back_bones[] = { s->is[SPINE], s->is[SPINE1], s->is[SPINE2] }, chest = s->is[SPINE2];
    double most = 0;
    for (int f = 0; f < c->count; f++) {
        posed_anew(before, first, f);
        posed_of(p, c->was, f);
        const struct vec line = line_of(both(before->round[chest], back(p->round[chest])));
        for (int k = 0; k < _countof(back_bones); k++) { body_turn(p, back_bones[k], turn_of(times(line, 1.0 / _countof(back_bones)))); other_store(p, back_bones[k], c->to, f); }
        most = fmax(most, long_is(line));
    }
    change_tell(c, "her back turns by up to %.0f degrees for a chest that is held; ", most * DEGREES);
}

static bool make_held(struct change *c, const char *words, char *why)
{
    static const double TOLD = 0.01;                 /* m; two hands that are held do not come apart by less */
    const struct skeleton *s = &c->her->s;
    const unsigned arms = 1u << CHANGES_LEFT_ARM | 1u << CHANGES_RIGHT_ARM, hands = 1u << CHANGES_LEFT_HAND | 1u << CHANGES_RIGHT_HAND;    /* an arm is meant with its hand */
    const bool is_chest = c->line->parts == 1u << CHANGES_CHEST;
    if (words[strspn(words, " ")] || (!is_chest && (!(c->line->parts & arms) || c->line->parts & ~(arms | hands)))) return refuse(why, "held needs %s", c->kind->needs);
    struct danced first;
    struct posed p, before;
    body_take(c->her, c->when.all.first - c->sources[c->dancer].begins, c->count, &first);
    posed_begin(&p, s);
    posed_begin(&before, s);
    if (is_chest) hold_chest(c, &first, &p, &before);
    for (int side = 0; side < SIDES; side++) {
        if (!change_asks(c, CHANGES_LEFT_ARM + side)) continue;
        const struct limb arm = limb_of(s, UPPER_ARM, side);
        double lacks = 0;
        for (int f = 0; f < c->count; f++) {
            posed_anew(&before, &first, f);
            posed_of(&p, c->was, f);
            const struct vec to = before.at[arm.end];
            const double lifted = change_arm_lifted(&p, side);
            limb_reach(&p, arm, to);
            change_lift_shoulder(&p, side, lifted);
            limb_reach(&p, arm, to);
            p.turn[arm.end] = unit_quat(both(back(p.round[arm.lower]), before.round[arm.end]));
            posed_follow(&p);
            lacks = fmax(lacks, long_is(minus(to, p.at[arm.end])));
            change_follow_arm(c, &p, side, f);
        }
        if (lacks > TOLD) change_tell(c, "HER %s HAND " SAYS_TOO_SHORT " by up to %.0f cm, as her arm is too short; ", side ? "RIGHT" : "LEFT", lacks * 100);
    }
    posed_end(&p);
    posed_end(&before);
    danced_free(&first);
    return true;
}
const struct kind KIND_HELD = { "held", "an arm or both, or the chest alone, and nothing behind it, as in: left-arm held", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_held };
