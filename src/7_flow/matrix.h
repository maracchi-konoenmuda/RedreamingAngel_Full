/* matrix.h: what a move is in the dance itself: which part leads, how it goes from key pose to key pose, and how all that hangs answers.
 * In:     the dancers, and a move
 * Out:    the matrix: a column for each dancer in each outfit, a row for each part of the body and each thing that hangs
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "hangs.h"
#include "phases.h"

struct cast {                        /* all who dance in one version of the dance */
    const struct dance_text *text;
    int begins;                      /* the frame of the timeline in which the dance's first one is shown */
    double beat;                     /* frames */
    struct dancer dancers[MOST_DANCERS][OUTFITS];
};
void cast_open(struct cast *cast, const struct dance_text *text, const wchar_t *data);
void cast_close(struct cast *cast);

struct column {
    bool is_there;                   /* if not, why says why */
    char why[REASON_ROOM];
    struct phases body;
    bool is_statue;                  /* the pattern of a fault, as those in body */
    int hang_count;
    struct hang_cell *hangs;
};
struct flow_matrix { struct move_text move; struct column columns[MOST_DANCERS][OUTFITS]; };

void matrix_take(const struct cast *cast, const struct move_text *move, struct flow_matrix *matrix);
void matrix_free(struct flow_matrix *matrix);

/* Only what hangs, over any frames: nothing of the body. */
void matrix_take_hanging(const struct cast *cast, struct frames frames, struct flow_matrix *matrix);
