/* figure.h: the characters on the stage: bodies, hair, clothes, faces and eyes in the drawn look.
 * In:     characters, the pose of each and the camera
 * Out:    the characters, drawn into the picture
 * Test:   tests/5_play/test_look.c */
#pragma once
#include "camera.h"
#include "gpu.h"
#include "pose.h"
#include "dent.h"

struct figure;                /* one character on the graphics card */

void figure_start(void);      /* what they share, before the first is made */
void figure_stop(void);

/* She must stay open as long as her figure. in_default: NULL, or the figure of her default outfit if this is another one: they share textures. */
struct figure *figure_create(const struct character *character, struct figure *in_default);
/* What of them is drawn; in which order, picture.c says. */
enum figure_layer {
    SHADOW_THROWN, /* all that keeps the light away, as the light sees it */
    DEPTH,         /* how far away all is that hides what is behind it, but for bangs */
    HAIR_SHADE,    /* where hair shades a face */
    FACES,
    EYES,
    BANGS_DEPTH,
    SOLID,         /* bodies, clothes and hair; bangs only where nothing shows through them */
    SEE_THROUGH,   /* bangs where something does */
    OUTLINES,
    LAID_OVER,
};
/* One layer of all of them, as light runs along the edge of one where she stands before another. A figure may be NULL: then her pose is not looked at.
 * They are placed once for each picture, before the first layer. dents: of each how her chest gives way in this picture, or NULL. */
void figures_place(int count, struct figure *const *figures, const struct pose *const *poses, const struct dent *const *dents);
void figures_draw(ID3D12GraphicsCommandList *list, enum figure_layer layer, int count, struct figure *const *figures,
                  const struct camera *camera, struct picture_size picture);
struct vector figures_light(const float *forward);                   /* the way to the light that they are drawn in, for a camera that looks along forward */
void figure_free(struct figure *figure);                            /* NULL: nothing to do */
