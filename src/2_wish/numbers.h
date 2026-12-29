/* numbers.h: finds the numbers of lines "change" that bring a dancer of ours nearest to the one in the video.
 * In:     the dance as it now is, and lines in which "?" stands wherever a number is looked for
 * Out:    the same lines with numbers, how near she is with them and was before, or why there are none
 * Test:   tests/2_wish/test_numbers.c */
#pragma once
#include "at_work.h"

enum { MOST_SOLVED = 64 };
struct numbers {
    char lines[MOST_SOLVED][CHANGE_ROOM + 8];                /* finished, each with the word "change" */
    int count, tried;                                        /* how many ways were tried */
    char says[2 * REASON_ROOM];                              /* how far off she was, and is */
};
/* All of them are for the same dancer, come behind all other lines, and are solved together. Nothing is changed by it. */
bool numbers_find(const struct at_work *w, char *const *lines, int count, struct numbers *found, char why[REASON_ROOM]);
