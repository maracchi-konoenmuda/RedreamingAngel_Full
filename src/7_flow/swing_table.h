/* swing_table.h: tells in one small table how all that hangs on the dancers swings over a whole section.
 * In:     the matrix of what hangs over the section, and those of its moves
 * Out:    the table on the console, the dancers beside each other
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "overview.h"

void say_swing(const struct cast *cast, const struct overview_row *rows, int count, const struct flow_matrix *hanging);
