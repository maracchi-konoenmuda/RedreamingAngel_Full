/* finger_turn.c: how the bones of a finger or a thumb are turned if it is to be bent by so many degrees.
 * In:     her bones as she was built, and degrees
 * Out:    the turn of one bone as the hand, or the bone before it, sees it
 * Test:   tests/2_change/test_change_fingers.c */
#include "finger_turn.h"
#include <string.h>

int finger_joint(const char *name)
{
    const char last = name[strlen("L Finger0")];     /* L Finger1, L Finger11 and L Finger12 */
    const int joint = last ? last - '0' : ROOT;
    return joint >= ROOT && joint <= TIP ? joint : -1;
}

static struct quat about(double x, double y, double z) { return turn_of((struct vec){ x / DEGREES, y / DEGREES, z / DEGREES }); }
static struct quat as_left(struct quat q, int side) { return side == LEFT ? q : (struct quat){ -q.x, -q.y, q.z, q.w }; }    /* the right hand is the left one's mirror picture */

/* How a finger lies as she was built: aside in the hand, bent, and rolled about its own length, in this order from the hand on. In all hands x runs back along a finger, and it is bent about z. */
struct finger_lies { double aside, back, rolls; };
static struct finger_lies lies_so(struct quat q)
{
    const struct vec x = turn_vec(q, (struct vec){ 1, 0, 0 });
    struct finger_lies l = { .aside = atan2(-x.z, x.x) * DEGREES, .back = asin(limit(x.y, -1, 1)) * DEGREES };
    const struct quat rest = both(back(both(about(0, l.aside, 0), about(0, 0, l.back))), q);
    l.rolls = same_round(2 * atan2(rest.x, rest.w)) * DEGREES;
    return l;
}

struct quat finger_turn(const struct skeleton *s, int bone, int side, int finger, int joint, const struct finger_bent *b)
{
    /* How far a thumb is rolled goes with where it lies: measured in the dance of the three, in which their hands are those of the game's clips. */
    static const double ROLLS = 104, ROLLS_ASIDE = -0.6, ROLLS_ACROSS = -0.4;
    const struct finger_lies built = lies_so(as_left(s->turn[bone], side));
    if (joint != ROOT) return as_left(about(0, 0, -b->joints[joint]), side);
    if (finger != THUMB) return as_left(both(both(about(0, built.aside - b->spread, 0), about(0, 0, -b->joints[ROOT])), about(built.rolls, 0, 0)), side);
    const double rolls = b->rolls == ROLLS_BY_ITSELF ? ROLLS + ROLLS_ASIDE * b->aside + ROLLS_ACROSS * b->across : b->rolls;
    return as_left(both(both(about(0, -b->aside, 0), about(0, 0, -b->across)), about(rolls, 0, 0)), side);
}

double finger_built_aside(const struct skeleton *s, int bone, int side) { return lies_so(as_left(s->turn[bone], side)).aside; }
