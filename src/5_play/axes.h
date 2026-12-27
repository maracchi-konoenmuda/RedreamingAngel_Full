/* axes.h: a ball in the upper right corner with the axes x, y and z, named by their letters.
 * In:     the camera, the picture's size, and how large the screen draws letters
 * Out:    the ball, drawn into the picture
 * Test:   tests/5_play/test_axes.c */
#pragma once
#include "camera.h"
#include "gpu.h"
#include "words.h"

void axes_start(void);
void axes_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, struct window_size window);
void axes_stop(void);
