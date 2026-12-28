/* room.h: the room of the rehearsal video as planes, so that it is known how far away a spot of the picture is.
 * In:     3_measures/camera.json, with the mirror; 3_measures/room-points.json: the line of the back wall on the floor, and spots of the floor's edge from there on
 * Out:    how far away what is seen in a pixel is; the second of the video whose picture all that was measured on
 * Test:   tests/1_camera/test_camera.c */
#pragma once
#include "studio.h"

enum { MOST_EDGES = 16, FLOOR = 0, MIRRORS_BOARD = 1, FIRST_WALL = 2, MOST_SURFACES = FIRST_WALL + MOST_EDGES - 1 };
struct room {
    struct studio studio;
    double second;                             /* s of the video */
    double edges[MOST_EDGES][2]; int edge_count;    /* m over the floor, right and ahead: where the walls stand, one after another */
    double mirror_left, mirror_along;          /* m, and radians from straight ahead; 0 wide if there is none */
    bool has_mirror;
};

bool room_open(const wchar_t *camera, const wchar_t *points, struct room *room, char why[REASON_ROOM]);

/* m along the way of sight, as the camera has it ahead of itself; 0 where it is not known: in the mirror, and up where the walls are not plain. surface: FLOOR, MIRRORS_BOARD, or which wall */
double room_away(const struct room *room, double x, double y, int *surface);
