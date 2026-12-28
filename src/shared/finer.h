/* finer.h: the finer surface of a character: how each triangle of hers is cut, and which way her surface and its edges go there.
 * In:     a character, and what a text says of single places of her (edge_words.h)
 * Out:    for each of her parts the curved patches of round.h, the points on them, and the triangles between these
 * Test:   tests/shared/test_finer.c
 *
 * It is worked out once, from how she is built. What moves is only what round.h is given: the three corners and the ways, each carried by the bones of its corner. */
#pragma once
#include "character.h"
#include "edge_words.h"
#include "round.h"

enum { FINER_CUTS = 4 };             /* each edge into so many: a finger of 6 sides gets 24, and more is not seen in a picture 1440 pixels high */

struct finer_part {                  /* all 0 for a part that is never shown */
    uint32_t cuts;                   /* each edge of this part into so many, and so each triangle into cuts * cuts: 1 where nothing bends */
    uint32_t triangle_count, point_count, corner_count;
    struct round_triangle *triangles;    /* in the order of the file: the one whose corners begin at indices[3 * i] is number i */
    struct round_point *points;      /* of which the triangle says, besides, what kind of thing it is: its first corner has the marks that are not mixed */
    uint32_t *corners;               /* of the finer triangles, three points each, as clockwise as those of the file. What is a stretch of the file's
                                        indices, such as a patch, is a stretch here: cuts * cuts times as far on, and as long */
};

struct finer_spot { uint32_t part, point; };    /* one of the points that lie there; it can say for all of them where that is */

struct finer {
    uint32_t part_count, spot_count;
    struct finer_part *parts;        /* one for each of the character's */
    struct finer_spot *spots;        /* the spots are counted through all parts, as parts touch each other. Those that a part says the place of follow each other */
    uint32_t round_count, line_count, straight_count;    /* of the ends of all edges: how many go how. For the tests, and to be told */
};

/* words: NULL if no text says anything. who: the dancer's name there. */
void finer_make(const struct character *character, const struct edge_words *words, const char *who, struct finer *finer);
void finer_free(struct finer *finer);

/* Where a point is in a pose. to_stage: of each joint of its part, from the mesh to the stage; vertices: those of the part, or as an expression has shifted them.
 * The review room does the same on the graphics card, in surface.hlsl. */
struct f3 finer_place(const struct finer_part *part, const struct vertex *vertices, const struct matrix *to_stage, uint32_t point);
