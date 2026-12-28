/* wardrobe.h: the color textures of the clothes that the dancers wear, and which of their pixels are clothes.
 * In:     the characters' files, in both outfits
 * Out:    of each texture its pixels, cut up into the pieces that hang together, without skin, hair, faces and eyes; and where on whom a pixel is seen
 * Test:   tests/9_clean/test_clean.c */
#pragma once
#include "character.h"
#include "dance_text.h"
#include "on_pixels.h"

struct worn { int dancer; enum outfit outfit; };    /* by whom */
struct garment {                             /* one color texture */
    const char *name;                        /* in the game */
    const struct texture *texture;
    struct worn worn;                        /* by whom first; the default outfit's may be seen in the other too */
    bool in_both;
    int wide, high;                          /* of its largest size */
};

struct wardrobe {
    const struct dance_text *text;
    struct character characters[MOST_DANCERS][OUTFITS];
    struct garment *garments;
    int count;
};
bool wardrobe_open(const struct dance_text *text, const wchar_t *data, struct wardrobe *to, char why[REASON_ROOM]);    /* data: the folder that the text's files lie in */
void wardrobe_close(struct wardrobe *w);
int wardrobe_find(const struct wardrobe *w, const char *name);                 /* -1 if nobody wears such a texture */

/* A triangle of hers as it lies on the texture. */
struct seen_triangle { const struct part *part; const uint32_t *corners; float mm; };    /* corners: three indices; mm: how large a pixel of the texture is on her */

/* A garment laid out on the table, with all that is known of its pixels. */
struct cloth_table {
    const struct garment *of;
    const struct character *her;
    rgba *colors;                            /* wide by high */
    uint16_t *pieces;                        /* as painted.h has them: 0 for all that is no cloth, or that must be left */
    uint8_t *drawn;                          /* 1 where a triangle lies: elsewhere is a gap, whose color goes on only so that no seam shows from afar */
    uint8_t *skin_in_gap;                    /* 1 where a gap has the color of skin: it goes with the cloth beside it, but is shown to nobody */
    int *first;                              /* the triangle that lies there, or NOBODY */
    int *how_many;                           /* triangles there */
    uint8_t *turned;                         /* TURNS_RIGHT, TURNS_LEFT: as painted, and mirrored */
    struct seen_triangle *triangles;
    int triangle_count, piece_count;
};
void cloth_lay_out(const struct wardrobe *w, int garment, struct cloth_table *to);
void cloth_leave(struct cloth_table *table, int x, int y, int wide, int high);    /* takes a rectangle out of what may be touched */
bool cloth_leave_piece(struct cloth_table *table, int x, int y);                    /* or the whole piece that this pixel is of; false if it is of none */
void cloth_put_away(struct cloth_table *table);
struct how_used { bool shared, mirrored; };     /* the same pixels are seen in several places of hers; and in one of them mirrored */
struct how_used cloth_how_used(const struct cloth_table *table, int x, int y, int wide, int high);    /* most of this rectangle */
const char *cloth_used_words(struct how_used how);                                /* "", or what follows its name: ", used twice, once mirrored" */
int cloth_piece_in(const struct cloth_table *table, int x, int y, int wide, int high);    /* the piece that takes up most of this rectangle; 0 if there is none */
struct painted cloth_painted(const struct cloth_table *table);
const char *cloth_place(const struct cloth_table *table, int x, int y);           /* the bone of the body that this pixel moves with most, such as L Calf; NULL where no triangle lies */
