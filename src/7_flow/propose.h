/* propose.h: proposes the moves of a section for which none are written: from key pose to key pose, and what leads.
 * In:     the dancers, and the section's frames
 * Out:    moves in which it is left open what she does and what the key pose tells: somebody has to see that
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "matrix.h"

int propose(const struct cast *cast, struct frames section, struct move_text moves[MOST_MOVES]);    /* how many; 0 if nobody can be measured, or nobody moves */
