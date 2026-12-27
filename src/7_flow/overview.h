/* overview.h: tells all moves of a section as one matrix on a screen or two: a row for each move, a column for each word.
 * In:     the matrices of the moves, and of what hangs over the whole section
 * Out:    the matrix, what the key poses tell, how all that hangs swings, and what there is to look at, on the console
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "matrix.h"

struct overview_row {
    struct flow_matrix move, like, against;    /* like: of the move that this one is to go like; against: of the same move in the other dance */
    bool has_like, has_against;
};
/* is_written: the moves stand in the text, which is then held against the dance. other, and hanging_there of it: NULL if there is no other dance. */
void say_overview(const struct cast *cast, const struct overview_row *rows, int count, const struct flow_matrix *hanging, const struct cast *other, const struct flow_matrix *hanging_there, bool is_written);
