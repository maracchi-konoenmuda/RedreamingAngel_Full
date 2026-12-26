/* figure.h: a character on the stage, in the colors of her textures. The drawn look is still to come (issue 5).
 * In:     a character, her pose and the camera
 * Out:    the character, drawn into the picture
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include "camera.h"
#include "gpu.h"
#include "pose.h"

void figure_start(const struct character *character);
void figure_draw(ID3D12GraphicsCommandList *list, const struct pose *pose, const struct camera *camera, float width_by_height);
void figure_stop(void);
