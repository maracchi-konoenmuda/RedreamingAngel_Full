/* news.h: says at each wish what the check would find of how the three move and hold themselves, and that it did not find when the dance was opened.
 * In:     the readings of the video; where the joints of all three are on the stage, and which way their faces look
 * Out:    in plain words what is new against then, and what is gone
 * Test:   tests/2_wish/test_news.c */
#pragma once
#include "beside.h"

/* One dancer in all frames that are known: rows as on_stage.h has them. */
struct on_view { int count; const struct vec *joints, *left; const double *aside; };

struct news;                                               /* what is open goes with the program */
/* first: the first frame of the dance that is known. of: frames of the timeline of which it tells. The three are as they were built, one after another, ALL_JOINTS each. */
struct news *news_open(const struct dance_text *text, const wchar_t *data, int first, struct frames of, const struct vec (*built)[ALL_JOINTS]);
void news_take(struct news *s, int dancer, const struct on_view *as);
/* text: with the lines as they are now, which it names. The first time it keeps what it finds, and says how much that is. */
void news_tell(struct news *s, const struct dance_text *text, char *says, size_t room);
