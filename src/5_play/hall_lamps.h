/* hall_lamps.h: the lamps of the hall.
 * In:     those that the game has
 * Out:    these, and ours beside them
 * Test:   tests/5_play/test_hall_files.c */
#pragma once
#include "hall_list.h"
#include "hall_rig.h"

/* The accepted colors of lamps and strips: ours, but for the game's own spots. */
#define HALL_PINK { 1, 0.16f, 0.5f }
#define HALL_CYAN { 0.1f, 0.75f, 1 }
#define HALL_VIOLET { 0.42f, 0.16f, 1 }

void hall_lamps_put(struct hall_list *lamps, const struct hall_rig *rig);    /* struct hall_lamp each */
