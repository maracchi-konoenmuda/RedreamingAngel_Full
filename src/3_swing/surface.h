/* surface.h: a surface as it is drawn, on which long hair lies: her body with her clothes, or the back of a cape.
 * In:     her file, the bones that carry it, and where all her bones are in a frame
 * Out:    its triangles, where their corners are in that frame, and which way is out there
 * Test:   tests/3_swing/test_hair.c */
#pragma once
#include "dance_text.h"
#include "drawn_body.h"
#include "stage.h"

static const double ONE_SPOT = 1e-5;                 /* m; points nearer to each other than that are at the same spot */

struct surface {
    struct drawn_body body;          /* its points, and only those triangles that count */
    int spot_count, *spot;           /* points at the same place are one spot; of each point which */
    bool *border, *neck;             /* of each spot: it is at the border of the surface; it is of her neck, where her body is open below her head */
};
void surface_choose(struct surface *s, const struct character *her, const struct lies_on_text *on);
void surface_free(struct surface *s);

struct surface_at { struct vector *points; struct vec *out; struct matrix *bones, *joints; };    /* points: of each of them; out: of each spot, 1 long. bones, joints: room to work in */
void surface_room(struct surface_at *at, const struct surface *s, int bones);
void surface_place(const struct surface *s, const struct stage *stage, int f, struct surface_at *at);
struct vec surface_low(const struct surface *s, const struct surface_at *at);    /* the least corner of the box round all its triangles */
void surface_leave(struct surface_at *at);
