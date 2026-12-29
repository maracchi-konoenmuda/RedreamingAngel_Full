/* film.h: what a hidden run that films the dance asks for besides the camera: the stage's color, light and dust, and a lens that blurs.
 * In:     the words of a script
 * Out:    what floor.c, effects.c and main.c are to draw; without these words everything is drawn as ever
 * Test:   tests/5_play/test_film.c */
#pragma once
#include "areas.h"
#include <windows.h>

void film_stage(const float color[3]);          /* the stage and what lies around it have this color */
const float *film_stage_color(void);            /* NULL without one */

struct film_look {
    float strength;           /* of beams, dust and petals; 0 is none */
    float aperture, focus;    /* m: how wide the lens is open, and how far away everything is sharp */
    int samples;              /* so many pictures from all over the lens make one; 1 blurs nothing */
};
void film_look(struct film_look look);
const struct film_look *film_now(void);

void film_only(unsigned dancers);               /* a bit for each who is on the stage, the first the lowest; 0 is all of them */
bool film_leaves_out(int dancer);

/* One picture out of many, each from another point of the lens; draw draws one. */
void film_picture(struct window_size size, const wchar_t *path, void (*draw)(struct window_size size));
