/* picture.h: one picture of the stage, step by step.
 * In:     who is on the stage, how each stands, and the camera
 * Out:    the picture, ready to be shown
 * Test:   tests/5_play/test_smooth.c */
#pragma once
#include "figure.h"
#include "hall_crowd.h"
#include "marks.h"

struct picture {
    struct window_size window;
    struct areas areas;                    /* of that window */
    const struct camera *camera;
    int dancers;
    struct figure *const *figures;         /* as many as dancers; NULL where nobody is */
    const struct pose *const *poses;
    const struct dent *const *dents;    /* how the chest of each gives way to her arms; NULL where it does not */
    bool in_hall;                          /* on the ray-traced stage, and not on the plain floor; hall.h says whether that is there */
    struct hall_beat beat;                 /* what the crowd there moves to */
    bool with_marks;                       /* on the plain floor alone */
    bool only_dancers;                     /* nothing else, and no glow round them; write is not asked then */
    void (*write)(ID3D12GraphicsCommandList *list, const void *with);    /* what lies over the stage */
    const void *with;
};

void picture_draw(const struct picture *p);    /* between this and gpu_end nothing more is drawn */
