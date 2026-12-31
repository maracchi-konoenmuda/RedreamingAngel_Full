/* cuts.h: which part of each picture the model is shown: all dancers with some room round them, as few pixels as can be, and held still over a stretch, as a cut that moves makes the maps flicker.
 * In:     the box round the dancers in each frame
 * Out:    a cut for each frame
 * Test:   tests/1_maps/test_make_maps.c */
#pragma once
#include "files.h"
#include "outlines.h"

/* All frames count, also those whose maps are there or not asked for: the cut of a frame hangs on those beside it. */
bool plan_cuts(struct outlines *o, struct file_cut *cuts, char why[REASON_ROOM]);
