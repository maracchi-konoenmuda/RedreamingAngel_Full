/* differs.h: says where text and dance do not say the same of a move, and which patterns there are to look at.
 * In:     a matrix, and what stands before each line
 * Out:    lines on the console, never that one of them is wrong
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "matrix.h"

enum apart { LEAD_APART = 1, KEY_POSE_APART = 2, HOLD_APART = 4 };
int what_is_apart(const struct cast *cast, const struct move_text *move, const struct column *column);    /* any of them together */

/* Both give back how many lines there are. before: what each begins with; NULL if they are only to be counted. */
int say_apart(const struct cast *cast, const struct flow_matrix *matrix, const char *before);
int say_patterns(const struct cast *cast, const struct flow_matrix *matrix, const char *before);
