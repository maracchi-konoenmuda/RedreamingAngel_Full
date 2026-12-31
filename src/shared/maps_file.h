/* maps_file.h: gives out what the depth and facing maps of the rehearsal video say: how far from the camera a spot of a frame is, and which way its surface looks.
 * In:     a text file such as data/7_read_again/maps.txt, of which three lines count, with whole paths:
 *             depth maps:     D:\maps\depth\<frame, five digits>.png
 *             facing maps:    D:\maps\facing\<frame, five digits>.png
 *             common scale:   D:\maps\level.npz
 *         the maps, as src/1_maps/maps.py writes them, and their common scale, as src/1_maps/scale.c does
 * Out:    metres and directions, or that there are none, and why
 * Test:   tests/shared/test_maps_file.c
 *
 * There is a map of every second frame. What they are good for: docs/adr/0013-depth-and-facing-maps-outrank-the-body-estimate.md. */
#pragma once
#include "painted.h"
#include "reason.h"
#include <stdint.h>
#include <wchar.h>

/* How a depth map holds its values. v is the logarithm of the distance with a scale and shift of the picture's own, and goes from -1 to 1. */
enum { DEPTH_NOTHING = 0, DEPTH_STEPS = 65534 };             /* 0: outside the cut. Else 1 + DEPTH_STEPS (v + 1.5) / 3 */
static const double DEPTH_RANGE = 3, DEPTH_FROM = -1.5;
static const double DEPTH_ENDS = 0.99;                       /* of v, either way. At 1 the model cuts off, so what is there may be any distance beyond; a hundredth less, as such a surface does not come out quite even */
static inline double depth_value(uint16_t stored) { return (stored - 1.0) / DEPTH_STEPS * DEPTH_RANGE + DEPTH_FROM; }

enum { MAPS_PATH = 512 };                                    /* letters */
struct maps {
    wchar_t depth[2][MAPS_PATH], facing[2][MAPS_PATH];       /* what stands before the number of the frame, and what behind it */
    int count, *frames;                                      /* of the common scale, the earliest first */
    double *a, *b, *off;                                     /* log(metres) = a v + b; off: share of a distance by which the room was off then */
};
bool maps_open(const wchar_t *list, struct maps *m, char why[REASON_ROOM]);
void maps_close(struct maps *m);
bool maps_know(const struct maps *m, int frame);             /* false for a frame between two maps, beyond the last one, or in which the room was not found, as in a black picture */

/* The maps of one frame, in memory: some 12 MB. Many cores may take one each at the same time. */
enum { DEPTH_MAP = 1, FACING_MAP = 2 };                      /* which of them; both by | */
struct map { int frame, wide, high; uint16_t *depth; rgba *facing; double a, b; };
bool map_take(const struct maps *m, int frame, int which, struct map *map, char why[REASON_ROOM]);
void map_free(struct map *map);

/* x, y: pixels of the video from its upper left corner. Only what is in front is in a map: whether that is the part that is meant is for the caller to know. */
enum map_says { MAP_KNOWS, OUTSIDE_THE_CUT, END_OF_RANGE };  /* outside the cut round the dancers, or of the picture, there is nothing; at the end of the range it is only known that it is nearer, or farther, than all else */
enum map_says map_distance(const struct map *map, double x, double y, double *metres);     /* straight ahead from the camera, in metres of the stage; divided by the first number of the line studio-floor in those of the studio */
enum map_says map_facing(const struct map *map, double x, double y, double way[3]);        /* to the right of the picture, up, and towards the camera; 1 long */
