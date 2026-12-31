/* maps_told.h: tells where our dance and the depth and facing maps of the rehearsal video disagree, to be looked at. None of it is a fault: what each use is worth the owner has not said yet.
 * In:     the scene, with the chosen section
 * Out:    use by use the places, and how much could not be looked at and why
 * Test:   tests/6_check/test_maps_told.c */
#pragma once
#include "scene.h"

void maps_told_say(const struct scene *scene);
