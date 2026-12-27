/* into.h: writes the matrices for other programs: one value a line, with a name for all that it belongs to.
 * In:     matrices, and the text they were taken by
 * Out:    a file with tabs between the columns; README.md says what each holds
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "bytes.h"
#include "matrix.h"

void into_begin(struct bytes *b);
/* beside: empty for a move itself, or what the matrix stands beside that move for: "like", "against". */
void into_put(struct bytes *b, const char *section, const char *move, const char *beside, const struct cast *cast, const struct flow_matrix *matrix);
