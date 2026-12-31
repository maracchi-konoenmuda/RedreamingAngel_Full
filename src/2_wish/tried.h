/* tried.h: wishes in code that are only tried, or in which numbers are looked for: they come as words of a call, and are put into a small file that is compiled like any other stretch of the dance.
 * In:     calls such as "turn(SOMEBODY, LEFT_ARM, frames(330, 400), about(LEFT, 10));", in which a ? may stand for a number; the text that is worked on, whose files with code know the names of the dancers
 * Out:    a line "code" that names the small file; what these calls say as lines, with "?0", "?1" and so on for the numbers; the calls with numbers in them
 * Test:   tests/2_wish/test_wish_in_code.c */
#pragma once
#include "numbers.h"
#include "dance_code.h"

enum { TRIED_ROOM = 1024 };                                  /* letters of what one --line or --solve says */
bool tried_is_code(const char *words);                       /* whether that is a call, and not a line of the text */
/* The file with these calls. A ? becomes a number from LOOKED_FOR on, and looked_for counts them. to: a line "code" with its end, which names it. */
bool tried_put(const wchar_t *text, char (*calls)[TRIED_ROOM], int count, bool solves, char to[FILE_ROOM + 8], int *looked_for, char why[REASON_ROOM]);
bool tried_lines(const struct dance_text *text, bool solves, char (*lines)[CHANGE_ROOM], int most, int *count, char why[REASON_ROOM]);    /* how the text would say the calls of that file */
void tried_fill(const char *call, char (*numbers)[LONGEST_NUMBER], int *next, char *to, size_t room);    /* the call with the next numbers instead of each ? */
void tried_end(void);                                        /* deletes the files */
