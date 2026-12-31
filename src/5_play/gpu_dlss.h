/* gpu_dlss.h: NVIDIA's DLSS: makes a large, clean picture of a small, grainy one and of those before it.
 * In:     the pictures HANDED_LIGHT and so on of hall_layout.h, which programs of gpu_rays.h write; NVIDIA's kit, if the viewer was built with it
 * Out:    the large picture, as light; or in plain words why there is none
 * Test:   tests/5_play/test_hall_dlss.c */
#pragma once
#include "gpu_rays.h"
#include "layout.h"

/* Who takes the grain out of the ray-traced stage, in the order in which F9 goes through them. */
enum dlss_way {
    DLSS_NOT,             /* our own cleaning, at full size */
    DLSS_RAYS_FAST,       /* Ray Reconstruction: cleans and enlarges at once, from half as wide and high */
    DLSS_RAYS_MORE,       /* the same, with more samples in each pixel, so that it takes about as long as our own cleaning */
    DLSS_RAYS_FINE,       /* Ray Reconstruction from two thirds as wide and high */
    DLSS_LARGER_FAST,     /* Super Resolution: only enlarges what our own cleaning has made, from half as wide and high */
    DLSS_WAYS
};
bool dlss_is_built_in(void);              /* the viewer was built with NVIDIA's kit; if not, there is only DLSS_NOT */
const wchar_t *dlss_name(enum dlss_way way);
bool dlss_cleans(enum dlss_way way);      /* it takes the grain out itself */

/* Makes ready what that way needs for pictures as large as that; nothing to do if it is. In a picture's list, between gpu_rays_begin and gpu_rays_end. first: the number of the first of the pictures, for the programs; the large one comes after the last of them.
 * False: DLSS cannot be used, and why. */
bool dlss_ready(ID3D12GraphicsCommandList *list, enum dlss_way way, UINT width, UINT height, int first, char why[REASON_ROOM]);
struct dlss_size { UINT width, height; } dlss_size(void);    /* of the pictures that it is given */
float2 dlss_aside(unsigned picture);      /* how far beside the middle of its pixel each sample of that picture lies, in pixels to the right and down */

/* After the programs have written the pictures. aside: as dlss_aside gave it for this picture; anew: takes nothing from the pictures before. The large picture is there for the programs that come after. */
bool dlss_enlarge(ID3D12GraphicsCommandList *list, float2 aside, bool anew, char why[REASON_ROOM]);
void dlss_stop(void);                     /* no picture may still be using it */
