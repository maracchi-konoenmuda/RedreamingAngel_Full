/* weights.h: puts right what is wrong with how the dancers carry their weight, around each fault; and does the same again for some frames of a dance that was weighed as a whole.
 * In:     what is known of the dancers, and which of their frames may change
 * Out:    the numbers that put it right, and what is still wrong then
 * Test:   tests/2_weigh/test_weigh.c
 *         That some frames alone come out as with the whole dance is tested by tests/2_wish/test_wish.c. */
#pragma once
#include "rounds.h"

enum { WEIGHED_TIMES = 2 };                                  /* what is still wrong once she goes otherwise, with feet, flights and reach seen anew, is worked at a second time */
enum { WEIGHED_BESIDE = 90, WEIGHED_AROUND = 40 };           /* frames: so many before and after are looked at, and stay; and so many around a fault may change, in which a correction comes and goes */

/* What came out of each time: the numbers, and by how much each foot's spot went elsewhere as a whole. Of each frame of each dancer. */
struct weighed_times { double *is[WEIGHED_TIMES]; struct vec *spots[WEIGHED_TIMES]; bool by_cores; };    /* spots: two for each, left and right; by_cores: few frames, for which the thousands of stages are not worth asking the graphics card */
void weighed_times_begin(struct weighed_times *t, int all);
void weighed_times_leave(struct weighed_times *t);

struct weights { double *is; struct w_pulls *pulls; int free_count, rounds; double took; bool by_card; };    /* is: of all times together, or NULL if nothing was wrong; both to be freed */
/* counts: of each frame of each dancer, whether what is wrong there is to be put right; may: whether she may change there for it. pulls: what is wrong before (rounds_look); given up.
 * times: NULL, or what came out before for these frames: work goes on from there, and where nobody may change it stays as it was then. It gets what comes out now. */
void weights_work(struct known *k, const bool *counts, const bool *may, struct w_pulls *pulls, struct weighed_times *times, struct weights *out);
