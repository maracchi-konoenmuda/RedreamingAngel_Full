/* set_arm.h: sets an arm otherwise in one frame: the hand comes ahead of her and up, the elbow goes out from her, and the hand stays turned in the room as it was.
 * In:     a dancer in one frame, with her arm as the dance has it; how far the hand comes ahead and up, and how far the elbow goes out
 * Out:    the arm's bones in that pose
 * Test:   tests/3_clear/test_set_arm.c */
#pragma once
#include "shots.h"

void arm_set(const struct shots *shots, struct shot *shot, struct at_work *work, int side, struct arm_goes goes);    /* from how the arm was in the dance */
struct vec outwards(const struct shots *shots, const struct pose *pose, int side);    /* the line from the shoulder to the hand, so that turned about it the elbow goes away from her middle */
