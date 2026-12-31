/* rounds.h: works on the depth maps of all frames at once, by the spots that show the room: asks the graphics card, or does it on some cores.
 * In:     of each frame the value of its map at each spot, NAN where a dancer is, or nothing
 * Out:    lines that take these values to targets, the picture that most frames agree on, and how far the room moves from frame to frame
 * Test:   tests/1_maps/test_scale.c */
#pragma once
#include "line_fit.h"

void rounds_begin(const float *seen, int frames, int spots);
void rounds_fit(int first, int count, const float *targets, struct line_fit *to);    /* of so many frames; targets: of each its own at every spot; NULL: what rounds_agree found, for all of them */
void rounds_agree(const int *frames, int count, const struct line_fit *by, int least);    /* at each spot the middle of what these frames say by their lines; nothing where fewer than least say something */
void rounds_apart(const struct line_fit *by, float *to);    /* of each frame but the last: by how much half of the room has moved in the next one */
void rounds_end(void);
