/* steps.h: the two things that this step can do: have the maps made, and put the depth maps on one scale.
 * In:     where everything lies
 * Out:    the maps; their common scale
 * Test:   tests/1_maps/test_make_maps.c */
#pragma once
#include "files.h"
#include "reason.h"

struct made_from { const wchar_t *model, *video, *outlines, *into; enum map_kind kind; int first, last; const wchar_t *only; };    /* only: NULL, or some of the frames, as in 2664,8000: for a trial */
bool make_maps(const struct made_from *from, char why[REASON_ROOM]);

struct scaled_from { const wchar_t *depth, *outlines, *camera, *room, *into; double studio_larger; int first, last; };    /* depth: the folder of the maps; camera, room: camera.json and room-points.json; studio_larger: metres of the stage in one of the studio */
bool scale_maps(const struct scaled_from *from, char why[REASON_ROOM]);
