/* studio.h: the camera of the rehearsal video, as it stood when it was measured (how it moved since is in camera_moves.h), and where on the studio's floor a spot of its picture is.
 * In:     its file, such as camera.json: size [across, down], focal, middle [x, y] in pixels; height in m; pitch, less than 0 as it looks up, and roll in degrees
 * Out:    m, with y up from the floor
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "reason.h"
#include <wchar.h>

struct studio { double size[2], focal, middle[2], height, turn[3][3]; };    /* turn: its lines are the camera's right, down and away, as the studio sees them */

bool studio_open(const wchar_t *path, struct studio *studio, char why[REASON_ROOM]);
double studio_up(const struct studio *studio, const double seen[3]);    /* how far up a way goes that the camera sees so */
void studio_floor(const struct studio *studio, double x, double y, double over_floor, double *floor_x, double *floor_z);    /* where the line of sight through a spot, in pixels, is so high */
