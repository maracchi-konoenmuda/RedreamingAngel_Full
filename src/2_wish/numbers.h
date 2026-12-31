/* numbers.h: finds the numbers of lines "change" that bring a dancer of ours nearest to the one in the video.
 * In:     the dance as it now is, and lines in which "?" stands wherever a number is looked for, or "?0", "?1" and so on in any order
 * Out:    the same lines with numbers, how near she is with them and was before, or why there are none
 * Test:   tests/2_wish/test_numbers.c */
#pragma once
#include "at_work.h"

enum { MOST_SOLVED = 64, MOST_WANTED = 64, LONGEST_NUMBER = 12 };    /* lines; numbers in all of them; letters, with the closing 0 */
struct numbers {
    char lines[MOST_SOLVED][CHANGE_ROOM + 8];                /* finished, each with the word "change" */
    char numbers[MOST_WANTED][LONGEST_NUMBER];               /* the same numbers alone: the first "?", the second and so on */
    int count, number_count, tried;                          /* tried: how many ways were */
    char says[2 * REASON_ROOM];                              /* how far off she was, and is */
};
/* All of them are for the same dancer, come behind all other lines, and are solved together. Nothing is changed by it. */
bool numbers_find(const struct at_work *w, char *const *lines, int count, struct numbers *found, char why[REASON_ROOM]);
