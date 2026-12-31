/* read_fingers.c: the kind of change in which her four fingers bend and spread as those of her dancer in the rehearsal video do, frame after frame.
 * In:     the dancers' hands as src/1_hands read them; the text's line "hands-read" names the file
 * Out:    her fingers so; the thumb, the hand itself and all else stay where they were. Where the reading is unsure they are as the lines above have them
 * Test:   tests/2_change/test_change_read_fingers.c */
#include "dancers_hands.h"
#include "kinds.h"
#include <windows.h>
#include <string.h>

static const double SEEN = 0.5;                      /* of the share: less than that is told as unsure */
static const double SPREAD_FROM = 40, SPREAD_TO = 75;    /* degrees at the root: from there on a finger that is bent goes back to where she was built with it, or it would cross its neighbour in a fist */

/* What the dancer does with a finger, as her own bones have it. root_aside: how far aside the root of her middle finger lies from the line her hand runs along, as the reading counts from there. */
static struct finger_bent as_hers(const double seen[BENT_WAYS], double built_aside, double root_aside)
{
    struct finger_bent b = { .is_said = true };
    for (int k = 0; k < JOINTS; k++) b.joints[k] = limit(seen[k], FINGER_BACK, FINGER_BENDS);
    b.spread = (built_aside - seen[ASIDE] - root_aside) * fades(b.joints[ROOT], SPREAD_FROM, SPREAD_TO);
    return b;
}

static double root_aside(const struct skeleton *s, int side)
{
    const struct vec at = s->place[s->is[on_side(FINGER, side)]];
    return atan2(side == LEFT ? at.z : -at.z, -at.x) * DEGREES;
}

static bool make_hand(struct change *c, int dancer, int side)
{
    const struct skeleton *s = &c->her->s;
    struct dancers_hand hand;
    int unsure = 0;
    bool any = false;
    dancers_hand_take(c->hands, dancer, side, c->when.all.first, c->count, &hand);
    for (int f = 0; f < c->count; f++) unsure += hand.share[f] < SEEN;
    for (int i = 0; i < s->count; i++) {
        const int finger = body_finger(s->names[i], side), joint = finger < INDEX ? -1 : finger_joint(s->names[i]);
        if (joint < 0 || !c->was->turned[i]) continue;
        const double built = joint == ROOT ? finger_built_aside(s, i, side) : 0, root = root_aside(s, side);
        any = true;
        for (int f = 0; f < c->count; f++) {
            if (hand.share[f] == 0) continue;
            const struct finger_bent b = as_hers(hand.degrees[f][finger], built, root);
            other_rows(c->to, i)[f].turn = unit_quat(turn_by_share(danced_at(c->was, f)[i].turn, finger_turn(s, i, side, finger, joint, &b), hand.share[f]));
        }
    }
    dancers_hand_free(&hand);
    if (unsure) change_tell(c, "the reading of her dancer's %s hand is unsure in %d of these %d frames, and so her fingers stay as they were there; ", side ? "right" : "left", unsure, c->count);
    return any;
}

static bool make_read_fingers(struct change *c, const char *words, char *why)
{
    bool any = false;
    if (words[strspn(words, " ")] || (!change_asks(c, CHANGES_LEFT_HAND) && !change_asks(c, CHANGES_RIGHT_HAND)) || c->line->by > 1) return refuse(why, "read-fingers needs %s", c->kind->needs);
    if (!c->hands) return refuse(why, "%s", c->hands_why);
    const char *name = c->text->dancers[c->dancer].name;
    const int dancer = hands_whose(c->hands, name);
    if (dancer < 0) return refuse(why, "the reading of the hands has no dancer %s.", name);
    for (int side = 0; side < SIDES; side++) if (change_asks(c, CHANGES_LEFT_HAND + side)) any |= make_hand(c, dancer, side);
    return any || refuse(why, "the dance moves no finger of that hand.");
}
const struct kind KIND_READ_FINGERS = { "read-fingers", "left-hand, right-hand or hands, nothing behind it but by, up to 1, for how much of it is wanted, as in: hands read-fingers by 0.8", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_read_fingers };
