/* checks.c: which checks there are, in the order in which they are told, and the limit of each.
 * In:     nothing
 * Out:    their list
 * Test:   tests/6_check/test_check.c */
#include "checks.h"
#include "limits.h"
#include <stdlib.h>

static bool gives_way(const struct dance_text *text)
{
    for (int i = 0; i < text->dancer_count; i++) if (text->dancers[i].chest_gives > 0) return true;
    return false;
}

const struct check CHECKS[] = {
    { &ARM_IN_CLOTHES, look_for_arms_in_clothes },
    { &STILL_IN_CHEST, look_for_arms_in_chest, gives_way },
    { &SOLE_IN_FLOOR, look_for_soles_in_floor },
    { &STEP_ALONG_FLOOR, look_for_missing_steps },
    { &FOOT_SLIDES, look_for_sliding_feet },
    { &HEAD_SWAYS, look_for_swaying_heads },
    { &FOOT_BENT, look_for_bent_feet },
    { &SHOULDER_LOW, look_for_low_shoulders },
    { &ROOM_BETWEEN, look_for_room },
    { &ARM_IN_ANOTHER, look_for_arms_in_another },
    { &TURN_JUMPS, look_for_jumps_of_turn },
    { &PLACE_JUMPS, look_for_jumps_of_place },
    { &FOOT_JUMPS, look_for_jumps_of_feet },
    { &STANDS_ELSEWHERE, look_for_places },
    { &FACES_ELSEWHERE, look_for_facing },
    { &WRONG_SIDE, look_for_sides },
    { &WRONG_LEG, look_for_wrong_legs },
    { &STANCE_OFF, look_for_stances },
    { &STEP_SHORTER, look_for_short_steps },
    { &JOINT_OFF, look_for_joints },
    { &TREMBLES, look_for_trembling_joints },
    { &TWITCHES, look_for_twitches },
    { &HIPS_BRAKE, look_for_braking_hips },
    { &STANDS_BENT, look_for_standing_knees },
    { &HIPS_ELSEWHERE, look_for_height_of_hips },
    { &BODY_OFF_FEET, look_for_body_over_feet },
    { &LEGS_APART, look_for_legs_apart },
    { &BOUNCE_KEPT, look_for_little_bounce },
    { &HOP_MISSING, look_for_missing_hops },
    { &FACE_TURNED, look_for_faces_turned },
    { &EYES_ASIDE, look_for_eyes_aside },
    { &HAND_QUICK, look_for_quick_hands },
};
const int CHECK_COUNT = _countof(CHECKS);
