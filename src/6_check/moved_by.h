/* moved_by.h: which lines "change" of the dance's text move a part of a dancer in some frames: there whoever mends a fault begins to look.
 * In:     the scene, the dancer, the parts of the body on which it hangs, and frames of the dance
 * Out:    the numbers of these lines, for a person
 * Test:   tests/6_check/test_steadiness.c */
#pragma once
#include "scene.h"

/* What a joint hangs on: a leg or an arm on one side, with its foot or hand and with hips or chest; both legs with the hips; the chest with the hips; the head with the chest. */
enum limb { LIMB_LEG, LIMB_ARM, LIMB_LEGS, LIMB_HIPS, LIMB_CHEST, LIMB_HEAD };
/* what goes on after what stands in it already. Those that come or go in these frames are named first, as a hold that lasts moves nothing. */
void moved_by_lines(const struct scene *scene, int dancer, enum limb limb, int side, struct frames frames, char what[WHO_ROOM]);
