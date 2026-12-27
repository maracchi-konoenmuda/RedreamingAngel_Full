/* mask.h: an outline: which pixels of a picture belong to somebody.
 * In:     pixels, or the lengths of runs of them, as they lie in our files
 * Out:    the other of the two
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "bytes.h"
#include <stdbool.h>
#include <stdint.h>

enum { MASK_WIDE = 960, MASK_HIGH = 540, MASK_PIXELS = MASK_WIDE * MASK_HIGH };    /* half of the video's size each way: the edge of an outline is no surer */
enum { PICTURE_WIDE = 2 * MASK_WIDE, PICTURE_HIGH = 2 * MASK_HIGH };

/* As in a file: how many runs, and their lengths. The first is of pixels outside and may be 0; outside and inside take turns. */
struct runs { uint32_t count; const uint32_t *lengths; };

bool mask_take(struct runs runs, uint8_t *pixels);                 /* 1 inside, 0 outside, row by row. False if the runs do not fill a mask */
bool mask_put(struct bytes *to, const uint8_t *pixels);            /* count and lengths. False if there is no memory */
int mask_area(struct runs runs);                                   /* pixels inside */
void mask_mirror(uint8_t *pixels);                                 /* left and right change places */
