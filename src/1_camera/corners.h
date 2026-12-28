/* corners.h: spots of the room that can be found again in another picture of the video: corners, and pieces of edges.
 * In:     the picture on which the room was measured, and others, a byte for each pixel; the room
 * Out:    the spots; where each is in another picture, as nearly as was expected
 * Test:   tests/1_camera/test_camera.c */
#pragma once
#include "room.h"
#include <stdint.h>

enum { WIDE = 1920, HIGH = 1080, PATCH = 12, PATCH_WIDE = 2 * PATCH + 1, MOST_CORNERS = 1200 };    /* PATCH: pixels to each side of a spot by which it is known again */

struct corner {
    int x, y;
    double away;                               /* m */
    int surface;                               /* of the room, that it is on */
    double sure[3];                            /* xx, xy, yy: how much an error to a side counts; along an edge not at all, as nothing is to be seen of it there */
    double counts;                             /* less where many are near each other */
    bool stays;                                /* false for what turned out to be no part of the room, as a shadow */
    uint8_t patch[PATCH_WIDE * PATCH_WIDE];
};

int corners_pick(const uint8_t *picture, const struct room *room, struct corner *corners);    /* gives back how many */

/* near_by: where it is expected; reach: pixels to each side that are searched. False if it is hidden there or out of the picture. */
bool corner_find(const struct corner *corner, const uint8_t *picture, const double near_by[2], int reach, double found[2]);
