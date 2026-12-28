/* alike.h: says what is the same in two columns of a matrix, so that it is told once, and how her name and her sides are written.
 * In:     columns of one matrix or of two
 * Out:    whether they are the same to the eye, and which column stands beside which
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "matrix.h"

enum { HER_NAME_ROOM = 2 * TEXT_ROOM };  /* letters: her name, and that it is Moonlit */

bool same_body(const struct column *a, const struct column *b);
const struct hang_cell *thing_called(const struct column *c, const char *name);    /* NULL if she has none */
bool same_hanging(const struct column *c, const struct column *defaults, int i);    /* whether thing i of the one is in the other too, and does the same */
const struct column *same_dancer(const struct cast *cast, int dancer, int outfit, const struct cast *other, const struct flow_matrix *that);    /* hers in the other one; NULL if she is not there */
bool is_told(const struct cast *cast, const struct flow_matrix *m, int dancer, int outfit);    /* Moonlit only if her body goes otherwise in it */
void name_her(const struct cast *cast, int dancer, int outfit, char name[HER_NAME_ROOM]);
const char *side_of(int part, int side);    /* what stands behind a part of which there are two */
