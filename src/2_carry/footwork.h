/* footwork.h: how far feet and hips are to be moved so that a foot that stands neither slides nor floats: the best fit over all frames at once, so nothing snaps.
 * In:     where the soles of both feet and the hips are, frame by frame
 * Out:    how far each is to be moved
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "exact.h"

enum under_sole { SPOT_BALL, SPOT_HEEL, SPOTS };    /* of a sole, what is on the floor under these */
enum { MOVED_LEFT, MOVED_RIGHT, MOVED_HIPS, MOVED };

/* soles: of each foot and spot, frame by frame; in_air: where a foot does not stand however low and slow it is; moved: room for as many frames. */
void footwork_solve(struct vec *const soles[2][SPOTS], const struct vec *hips, int count, bool *const in_air[2], struct vec *const moved[MOVED]);
