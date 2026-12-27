/* bend.h: how somebody is posed in one frame, and how a leg or an arm of theirs is bent so that its end comes somewhere.
 * In:     a skeleton, and how its bones are turned as their parents see them
 * Out:    the same with the limb bent; and where all bones are in the room
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "skeleton.h"

struct posed { const struct skeleton *s; struct vec *place, *at; struct quat *turn, *round; };    /* place, turn: as the parent sees it; at, round: in the room, of the needed bones */

void posed_begin(struct posed *p, const struct skeleton *s);
void posed_end(struct posed *p);
void posed_take(struct posed *p, const struct moves *m, int frame);
void posed_follow(struct posed *p);    /* works out where the bones are, after place or turn has changed */

/* Three bones: thigh, calf and foot, or upper arm, forearm and hand. The last is turned in the room as before, and the joint bends in the plane in which it was bent. */
struct limb { int upper, lower, end; };
struct limb limb_of(const struct skeleton *s, enum part_of_body first, int side);    /* THIGH or UPPER_ARM */
void limb_bend(struct posed *p, struct limb limb, struct vec to);      /* softly: where that stretches it, the end stays a little behind */
double limb_reach(struct posed *p, struct limb limb, struct vec to);   /* there, but softly where the limb is all but straight, for a hand that is moved; gives back by how much it falls short, m */
double limb_put(struct posed *p, struct limb limb, struct vec to);     /* exactly there, for a foot that stands; gives back by how much the limb is too short, m */
