/* floor.h: the stage's floor with its dots.
 * In:     the camera
 * Out:    the floor, drawn into the picture
 * Test:   tests/5_play/test_floor.c */
#pragma once
#include "camera.h"
#include "gpu.h"

extern const float FLOOR_BACKGROUND[4];    /* the color around it */

void floor_start(void);
void floor_draw(ID3D12GraphicsCommandList *list, const struct camera *camera, struct picture_size picture);
void floor_stop(void);
