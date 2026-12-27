/* marks.h: tells where everything is on the stage: distances in metres from the center, the center line, the front edge, and the back wall's grid.
 * In:     the camera, and the picture's size
 * Out:    lines and numbers, drawn into the picture before the dancers, so that they never hide one, wherever the camera is
 * Test:   tests/5_play/test_marks.c */
#pragma once
#include "camera.h"
#include "gpu.h"

struct marks_window { int width, height; UINT dots_per_inch; };

void marks_start(void);
void marks_stop(void);
void marks_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, struct marks_window window);
void marks_write_down(const struct camera *camera, struct marks_window window);    /* a line for each number that is seen, with where it is */
