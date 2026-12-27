/* say.h: tells all of a matrix to people: the move as it is meant, and beside it what is there.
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
void say_not_keyed(const struct cast *cast, bool is_whole);    /* and who was not measured at all. is_whole: with the names of the things */
