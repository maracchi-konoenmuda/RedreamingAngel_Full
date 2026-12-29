/* sheet_asks.h: what the graphics card is given to draw a dancer in many frames and from several places at once, as many small tiles.
 * In:     her points, triangles, colors and bones, as they lie in her file; how her bones go in each frame; and for each tile a frame and a camera
 * Out:    nothing; card_asks.h has the questions
 * Test:   tests/2_wish/test_pictures.c
 *
 * Read by C and by CUDA. Places are m on the stage; y is up. */
#pragma once
#include <stdint.h>

typedef float sheet_matrix[3][4];            /* each row times (x, y, z, 1) */

struct sheet_point { float at[3], faces[3], uv[2], back_uv[2], weights[4]; int32_t joints[4]; uint32_t tint; };    /* as she was built. tint: of eyes, which of the 16 by 16 colors */
struct sheet_shift { int32_t shape; float by[3]; };                                                            /* a face shape moves a point */
struct sheet_triangle { int32_t corners[3], material; };
struct sheet_material { int32_t colors, tints, cut, has_back; float color[4], piece[4]; };    /* colors, tints: textures, -1 for none. cut: is only there where its alpha is over a half; has_back: other colors from behind */
struct sheet_texture { const uint8_t *bytes; int32_t packed, by_eye, wide, high, sizes; };      /* packed: 16 bytes for 4 by 4 pixels, otherwise 4 a pixel; by_eye: sRGB; sizes: each half of the one before, one behind the other */

struct sheet_figure {
    int points, triangles, materials, textures, joints, shapes;
    const struct sheet_point *point;
    const struct sheet_triangle *triangle;
    const struct sheet_material *material;
    const struct sheet_texture *texture;
    const int *first_shift;                  /* of each point, and one more: where its shifts begin */
    const struct sheet_shift *shift;
};
struct sheet_poses { const sheet_matrix *joints; const float *shapes; };    /* of one pose after another: where each joint takes its points to, and how much there is of each face shape */

struct sheet_tile { int pose; sheet_matrix camera; float eye[3]; };         /* camera: gives across and down, in pixels of the tile, both times how far away it is, and how far away */
struct sheet_asked { int figures, poses, tiles, wide, high; const struct sheet_poses *of; const struct sheet_tile *tile; };    /* wide, high: of each tile, pixels; of: of each figure */
