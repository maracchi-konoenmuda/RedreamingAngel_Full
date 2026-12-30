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

/* gpu_rays_start came before. Takes over what no pose changes, of every outfit, so that a change of clothes halts nothing. count: at most HALL_MOST_DANCERS. */
void hall_dancers_take(struct figure *const (*figures)[OUTFITS_WORN], int count);
void hall_dancers_free(void);              /* no picture may still be using it */

bool hall_dancers_changed(const struct hall_who *who, const struct camera_values *camera);    /* since it was asked last: another pose, face, outfit, dent or camera, or the other colors */

/* Between gpu_rays_begin and gpu_rays_end. first_root: where HALL_DANCERS_ROOTS begin among HALL_ROOTS. */
void hall_dancers_place(ID3D12GraphicsCommandList *list, int first_root, const struct hall_who *who, const struct camera_values *camera);    /* only if they changed: until then they stay as they are */
int hall_dancers_standing(struct gpu_standing *to);        /* those placed last; room for HALL_MOST_DANCERS * HERS_ALL. Gives back how many it wrote */
void hall_dancers_hand_over(ID3D12GraphicsCommandList *list, int first_root, const struct camera_values *camera);      /* to what sends the rays */
