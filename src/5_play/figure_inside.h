/* figure_inside.h: what a character is on the graphics card, for the files that draw her: figure*.c, and hall_dancers.c, which has rays meet her.
 * In:     nothing
 * Out:    struct figure, and what figure_paint.c does for figure.c
 * Test:   tests/5_play/test_look.c */
#pragma once
#include "cheek.h"
#include "figure.h"
#include "layout.h"

enum { NOT_TAKEN = -1 };                      /* a texture that is not on the graphics card yet */

struct placed_paint { _Alignas(GPU_PLACED_AT) struct paint paint; };

struct worn_paint {                           /* what a material of hers is painted with, for whoever finds textures by their numbers */
    struct paint paint;
    int textures[GPU_TEXTURES];               /* their numbers on the graphics card */
    int cleaned_colors;                       /* the same of the cleaned ones, or of its own where there are none */
};

struct figure {
    const struct character *her;
    struct figure *in_default;                /* NULL, or that whose textures this one shares */
    ID3D12Resource *vertices, *indices;       /* of all parts, one after the other */
    ID3D12Resource *paints;                   /* a placed_paint for each material */
    UINT indices_size;
    struct {
        size_t first_vertex, first_index;
        bool has_shapes, is_there;            /* the second and the next are of this picture */
        D3D12_GPU_VIRTUAL_ADDRESS vertices, joints, head;
        bool has_cheeks;
        struct cheek cheek;
    } *parts;
    int *textures;                            /* of each of her textures, its number on the graphics card */
    int *cleaned;                             /* the same of its cleaned colors, or of its own where there are none */
    int *texture_sets, *clean_sets;           /* of each material that is seen, with the game's own colors and with the cleaned ones */
    struct worn_paint *worn;                  /* of each material that is seen */
};

/* figure_paint.c */
bool figure_shows(const struct character *her, const struct part *part, const struct file_patch *patch);    /* whether it is seen at all */
void figure_paint_start(void);                /* before the first of the next */
void figure_take_materials(struct figure *f);
