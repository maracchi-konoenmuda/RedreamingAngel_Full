/* outlines.h: where the dancers are in the pictures of the video, by outlines that SAM 2.1 drew before.
 * In:     a folder of .npz files, each of some stretch of the video: frames, and logits: of each frame and dancer 256 by 256 whole numbers from -127 to 127, eight times
 *         what the model said; over 0 is dancer. They cover the window of the picture that is told below
 * Out:    of each frame the box round all dancers; and of spots all over the picture, whether a dancer is on or near them
 * Test:   tests/1_maps/test_make_maps.c */
#pragma once
#include "reason.h"
#include <stdbool.h>
#include <stdint.h>

enum { VIDEO_WIDE = 1920, VIDEO_HIGH = 1080, EACH_FRAME = 2 };    /* pixels. There is an outline and a map of every second frame: 30 a second show all that a body does */

/* Spots, so many pixels apart, by which the room is known again; the first one in the middle of the first such square. */
enum { SPOT = 8, SPOTS_WIDE = VIDEO_WIDE / SPOT, SPOTS_HIGH = VIDEO_HIGH / SPOT, SPOTS = SPOTS_WIDE * SPOTS_HIGH };

struct box { double left, top, right, bottom; };             /* pixels of the video */
struct outlines {
    int first, count;                                        /* frames, EACH_FRAME apart */
    bool *there, *any;                                       /* of each: whether there is an outline, and whether anybody is in it */
    struct box *boxes;
    bool (*covered)[SPOTS];                                  /* on or near a dancer; NULL if nobody asked */
};
bool outlines_open(const wchar_t *folder, int first, int last, bool with_spots, struct outlines *o, char why[REASON_ROOM]);    /* false also if a frame has none */
void outlines_free(struct outlines *o);
