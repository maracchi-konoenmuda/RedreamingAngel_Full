/* say.h: tells a matrix to people: the move as it is meant, and beside it what is there.
 * In:     matrices, and the text they were taken by
 * Out:    tables and sentences on the console
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "matrix.h"

void say_move(const struct cast *cast, const struct flow_matrix *matrix, bool is_written);    /* is_written: it stands in the text, which is then held against the dance */
/* The same rows of two, and how they differ. that: another move of this dance, or the same one in another dance. */
void say_beside(const struct cast *cast, const struct flow_matrix *matrix, const struct cast *other, const struct flow_matrix *that, const char *what);
void say_hanging(const struct cast *cast, const struct flow_matrix *matrix);
void say_as_line(const struct move_text *move);          /* as the dance's text has it */
void say_not_keyed(const struct cast *cast);

const struct column *same_dancer(const struct cast *cast, int dancer, int outfit, const struct cast *other, const struct flow_matrix *that);    /* hers in the other one; NULL if she is not there */
bool same_body(const struct column *a, const struct column *b);
bool same_hanging(const struct column *column, const struct column *defaults, int i);    /* whether thing i of the one is in the other too, and does the same */
