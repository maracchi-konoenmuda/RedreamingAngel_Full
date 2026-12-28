/* finer_inside.h: what the files finer*.c share, and nobody else needs.
 * In:     nothing
 * Out:    nothing
 * Test:   tests/shared/test_finer.c */
#pragma once
#include "finer.h"

enum { NONE = -1 };
enum state { ROUND_EDGE, SHARP_EDGE, OPEN_EDGE, KEPT_EDGE, FLAT_EDGE };    /* kept: straight at both ends, as the text calls a place sharp. flat: straight too, but the surface goes on evenly beyond it */

/* One triangle, of any part. corner: numbers of vertices, counted through all parts. bone: the one that carries most of it. flat: it must not be bent, as something else lies close over it */
struct piece { uint32_t part, corner[3], bone, material; struct vector out; double size[3]; bool kept, flat; enum edges_are are; enum { NO_FACE, FACE_SKIN, FACE_BROW } on_face; };
/* One side of a triangle. low, high: its two spots; from_low: it runs from the one to the other */
struct side { uint32_t low, high, piece; uint8_t at; bool from_low; enum state state; int other; int curve; };

struct finer_work {
    const struct character *her;
    struct finer *to;
    const uint32_t *first, *first_piece;    /* of each part, its first vertex and its first triangle */
    uint32_t *space;                 /* of each part: those that have the same one lie together as they are built */
    uint32_t vertices, pieces, sides, spots;
    const struct vertex **vertex;
    uint32_t *part_of, *spot;        /* of each vertex */
    struct vector *place;            /* of each spot */
    struct piece *piece;
    struct side *side;               /* ordered by their spots */
    uint32_t *side_of;               /* of each triangle its three sides: which of the ordered ones each is */
    int *fan;                        /* of each corner of each triangle, a corner that stands for its fan */
    struct vector *out;              /* of each such corner that stands for one */
    uint32_t curves;
};

static inline uint32_t bone_at(const struct finer_work *w, uint32_t v, int k) { return w->her->parts[w->part_of[v]].joints[w->vertex[v]->joints.of[k]].bone; }
static inline float weight_at(const struct finer_work *w, uint32_t v, int k) { return (&w->vertex[v]->weights.x)[k]; }
static inline float weight_of(const struct finer_work *w, uint32_t v, uint32_t bone)
{
    float sum = 0;
    for (int k = 0; k < 4; k++) if (bone_at(w, v, k) == bone) sum += weight_at(w, v, k);
    return sum;
}
static inline uint32_t corner_at(const struct finer_work *w, const struct side *s, bool low) { return w->piece[s->piece].corner[(s->at + (s->from_low == low ? 0 : 1)) % 3]; }

static inline uint32_t end_of_group(const struct finer_work *w, uint32_t i)
{
    uint32_t end = i + 1;
    while (end < w->sides && w->side[end].low == w->side[i].low && w->side[end].high == w->side[i].high) end++;
    return end;
}

struct line { int count; uint32_t to[2]; bool kept, ridged; };    /* of the sharp and open edges at a spot: how many, and where the first two lead */

/* finer_edges.c */
void finer_find_edges(struct finer_work *work, const struct edge_words *words, const char *who);    /* once the spots are known; fills pieces, sides and fans, and the ends of all triangles */
void finer_find_ends(struct finer_work *work);                                                       /* once more, when more triangles have to be flat */
struct line *finer_find_lines(const struct finer_work *work);
struct edge_end finer_end_at(struct finer_work *work, const struct line *lines, const struct side *side, bool low);    /* how that side leaves its one or its other spot */

/* finer_layers.c */
void finer_keep_layers(struct finer_work *work);                                                     /* once the ends are known */

/* finer_points.c */
void finer_cut_all(struct finer_work *work);                                                         /* last: points, spots and the finer triangles */
