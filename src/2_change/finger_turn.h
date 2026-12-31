/* finger_turn.h: how the bones of a finger or a thumb are turned if it is to be bent by so many degrees.
 * In:     her bones as she was built, and degrees
 * Out:    the turn of one bone as the hand, or the bone before it, sees it
 * Test:   tests/2_change/test_change_fingers.c */
#pragma once
#include "skeleton.h"

enum { THUMB, INDEX, MIDDLE, RING, LITTLE, FINGERS };
enum { ROOT, FURTHER, TIP, JOINTS };
static const double FINGER_BENDS = 110, FINGER_BACK = -40;    /* degrees; no finger can do more */
static const double ROLLS_BY_ITSELF = 1000;                   /* instead of degrees: the thumb is rolled as far as goes with where it lies */

/* Degrees. A finger: how far each joint is bent, 0 is straight on and below 0 back; and how far it is spread, to the thumb's side. The thumb: aside is how far it stands off the side of the hand, across how far it lies before the palm;
 * rolls is how far it is turned about its own length, or ROLLS_BY_ITSELF. */
struct finger_bent { bool is_said; double joints[JOINTS], spread, aside, across, rolls; };

int finger_joint(const char *name);                           /* ROOT, FURTHER or TIP, of a bone of a finger; -1 if it is another */
struct quat finger_turn(const struct skeleton *s, int bone, int side, int finger, int joint, const struct finger_bent *b);
double finger_built_aside(const struct skeleton *s, int bone, int side);    /* degrees; how far she was built with this finger spread, to the little finger's side */
