/* rounds.h: works out, round by round, by which numbers the pulls on the dancers become as weak as they can be: on the graphics card if there is one, and otherwise in C.
 * In:     what is known of the dancers, and which of their frames are free
 * Out:    their numbers, the same to the last bit either way; and what is still wrong
 * Test:   tests/2_weigh/test_weigh.c */
#pragma once
#include "known.h"

struct worked_out { double *is; int rounds; double was, now, took; bool by_card; };    /* is: NUMBERS for each frame of each dancer, to be freed; was, now: all that pulls, as one number; took: s */
/* start: NULL, or the numbers with which it begins: who may not change keeps hers. by_cores: without the graphics card. */
void rounds_work(const struct known *k, const double *start, bool by_cores, struct worked_out *out);

/* These numbers after those, as one; both are given up. first: NULL if there are none yet. */
double *rounds_together(const struct known *k, double *first, double *then);

/* What is wrong if the numbers are these; NULL: as she was. Of each frame of each dancer, to be freed. */
struct vec *rounds_spots(const struct known *k, const double *is);    /* by how much each stand goes elsewhere then, to be freed */
struct w_pulls *rounds_look(const struct known *k, const struct w_limits *limits, const double *is);
