/* held.c: the kind of change in which a hand is held: it is where it was before any change, and turned so, however the lines above have moved the rest of her.
 * In:     an arm, by the line; how she goes by now, and how she went before any change
 * Out:    how that arm goes then, bent at the elbow, with its shoulder; all but the arm stays as it is
 * Test:   tests/2_change/test_change_held.c
 *
 * A bow that is made deeper takes the arms along, and so a hand out of the one that holds it. What carries a dance over has put both hands together already; this puts hers back there. */
#include "kinds.h"
#include "said_words.h"
#include <string.h>

static bool make_held(struct change *c, const char *words, char *why)
{
    static const double TOLD = 0.01;                 /* m; two hands that are held do not come apart by less */
    const struct skeleton *s = &c->her->s;
    const unsigned arms = 1u << CHANGES_LEFT_ARM | 1u << CHANGES_RIGHT_ARM, hands = 1u << CHANGES_LEFT_HAND | 1u << CHANGES_RIGHT_HAND;    /* an arm is meant with its hand */
    if (words[strspn(words, " ")] || !(c->line->parts & arms) || c->line->parts & ~(arms | hands)) return refuse(why, "held needs %s", c->kind->needs);
    struct moves first;
    struct posed p, before;
    body_take(c->her, c->when.all.first - c->sources[c->dancer].begins, c->count, &first);
    posed_begin(&p, s);
    posed_begin(&before, s);
    for (int side = 0; side < SIDES; side++) {
        if (!change_asks(c, CHANGES_LEFT_ARM + side)) continue;
        const struct limb arm = limb_of(s, UPPER_ARM, side);
        double lacks = 0;
        for (int f = 0; f < c->count; f++) {
            posed_take(&before, &first, f);
            posed_take(&p, c->was, f);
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
    moves_free(&first);
    return true;
}
const struct kind KIND_HELD = { "held", "an arm or both, and nothing behind it, as in: left-arm held", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_held };
