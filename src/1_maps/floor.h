/* floor.h: how far away the floor of the studio is in a picture of the video, as the camera is known: by it a depth map learns its metres.
 * In:     the camera's file and how it moved, and where the walls stand
 * Out:    at each spot of the picture the logarithm of the distance; and between which frames the camera slipped
 * Test:   tests/1_maps/test_scale.c */
#pragma once
#include "camera_moves.h"
#include "outlines.h"
#include "room.h"

struct floor_seen { struct room room; struct camera_moves moves; double larger; };    /* larger: metres of the stage in one of the studio */
bool floor_open(const wchar_t *camera, const wchar_t *room, double larger, struct floor_seen *f, char why[REASON_ROOM]);
void floor_free(struct floor_seen *f);
void floor_targets(const struct floor_seen *f, int frame, float to[SPOTS]);    /* log(metres of the stage), straight ahead from the camera; NAN where no floor is */
int floor_next_slip(const struct floor_seen *f, int from, int until);    /* the first frame after from, before until, from which on the camera stood elsewhere; until if it did not slip */
