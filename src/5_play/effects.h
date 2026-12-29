/* effects.h: beams of light behind the dancers, and dust and petals in the air. Only a film has them.
 * In:     the camera, and what film.c keeps
 * Out:    light over the stage
 * Test:   tests/5_play/test_film.c */
#pragma once
#include "camera.h"
#include "gpu.h"

void effects_start(void);
void effects_beams(ID3D12GraphicsCommandList *list, const struct camera *camera, struct picture_size picture);
void effects_motes(ID3D12GraphicsCommandList *list, const struct camera *camera, struct picture_size picture);
void effects_stop(void);
