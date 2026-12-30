/* face.c: which way a face looks, how far it is tipped back, and how far its eyes are aside in it.
 * In:     how head and eyes have turned since she was built
 * Out:    the way to her own left through her head, and two angles
 * Test:   tests/6_check/test_bearing.c */
#include "face.h"
#include <math.h>

struct face face_of(struct vec built_left, struct quat head, const struct quat *eyes)
{
    const struct vec ahead = across(UPWARDS, built_left);
    struct vec both_look = { 0 };    /* which way both look on the whole, as the head has it */
    for (int side = 0; side < SIDES && eyes; side++) both_look = plus(both_look, turn_vec(both(back(head), eyes[side]), ahead));
    return (struct face){ turn_vec(head, built_left), asin(limit(turn_vec(head, ahead).y, -1, 1)) * DEGREES, eyes ? atan2(inner(both_look, built_left), inner(both_look, ahead)) * DEGREES : 0 };
}
