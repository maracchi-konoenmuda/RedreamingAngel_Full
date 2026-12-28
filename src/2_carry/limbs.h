/* limbs.h: what a reading has wrong of shoulders, elbows and wrists, put right by how the game's animators have them.
 * In:     how the bones are turned in the room, frame by frame
 * Out:    the same, with shoulders that go up with the arms, collarbones that do not twist, and elbows that bend one way only. The arms keep their directions
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "skeleton.h"

/* All: world: of each part of the body how it is turned in the room, so many frames; NULL for one that goes by what it hangs on. */
void shoulders_raise(const struct skeleton *s, struct quat *const world[PARTS_OF_BODY], const double *share, double higher, int count);    /* share: of 1, how much the reading counts; higher: degrees */
void collarbones_limit(const struct skeleton *s, struct quat *const world[PARTS_OF_BODY], int count);
void elbows_as_hinges(const struct skeleton *s, struct quat *const world[PARTS_OF_BODY], int count);

/* A bone without its small jerks where it rests or goes slowly, as they are seen there. Where it goes fast it stays as it is: a quick move and the stop it ends in keep their snap. */
void turns_calm(struct quat *turns, int count, double seconds);
void turns_same_way_round(struct quat *turns, int count);    /* none of them written down the other way than the one before it */
