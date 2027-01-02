/* hall_dancers.h: puts the dancers on the ray-traced stage: the same joints and vertices as on the plain floor, as shapes that a ray can meet.
 * In:     the figures of all of them in every outfit, how each who is there stands in this picture, and the camera, by which outlines are as wide as they are
 * Out:    what stands there, and what the shaders read of them
 * Test:   tests/5_play/test_hall_dancers.c */
#pragma once
#include "figure.h"
#include "dance_text.h"
#include "gpu_rays.h"
#include "layout.h"

struct hall_who {                          /* one picture's, as in picture.h */
    int count;
    struct figure *const *figures;
    const struct pose *const *poses;
    const struct dent *const *dents;
};

/* gpu_rays_start came before. Takes over what no pose changes, of every outfit, so that a change of clothes halts nothing. count: at most HALL_MOST_DANCERS. gpu_had_all tells whether the card had room for it. */
void hall_dancers_take(struct figure *const (*figures)[OUTFITS_WORN], int count);
void hall_dancers_free(void);              /* no picture may still be using it */

/* Since it was asked last. DANCERS_MOVED: another pose, face, dent or camera, by which their outlines go: each of their triangles can be found in the picture before. DANCERS_CHANGED: another outfit, the other colors, or somebody came or went. */
enum hall_dancers_since { DANCERS_THE_SAME, DANCERS_MOVED, DANCERS_CHANGED };
enum hall_dancers_since hall_dancers_since_last(const struct hall_who *who, const struct camera_values *camera);

/* Between gpu_rays_begin and gpu_rays_end. first_root: where HALL_DANCERS_ROOTS begin among HALL_ROOTS. */
void hall_dancers_place(ID3D12GraphicsCommandList *list, int first_root, const struct hall_who *who, const struct camera_values *camera, bool from_elsewhere);    /* only if they changed: until then they stay as they are. from_elsewhere: no picture showed them near where they are now */
int hall_dancers_standing(struct gpu_standing *to);        /* those placed last; room for HALL_MOST_DANCERS * HERS_ALL. Gives back how many it wrote */
D3D12_GPU_VIRTUAL_ADDRESS hall_dancers_before(void);       /* their finished vertices in the picture before: after hall_dancers_place, if it was called for this picture. Once for each picture */
void hall_dancers_hand_over(ID3D12GraphicsCommandList *list, int first_root, const struct camera_values *camera);      /* to what sends the rays */
