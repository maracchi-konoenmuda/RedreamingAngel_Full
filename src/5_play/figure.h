/* figure.h: the characters on the stage, in the colors of their textures. The drawn look is still to come (issue 5).
 * In:     characters, the pose of each and the camera
 * Out:    the characters, drawn into the picture
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include "camera.h"
#include "gpu.h"
#include "pose.h"

struct figure;                /* one character on the graphics card */

void figure_start(void);      /* what they share, before the first is made */
void figure_stop(void);

struct figure *figure_create(const struct character *character);    /* she must stay open as long as her figure */
void figure_draw(ID3D12GraphicsCommandList *list, struct figure *figure, const struct pose *pose, const struct camera *camera, float width_by_height);
void figure_free(struct figure *figure);                            /* NULL: nothing to do */
