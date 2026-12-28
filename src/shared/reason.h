/* reason.h: why a file cannot be used, in plain words.
 * In:     words and values, as printf takes them
 * Out:    one sentence
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include <stdbool.h>

enum { REASON_ROOM = 1024 };    /* letters: three of the longest paths of Windows, and what is wrong with them */

const char *with_number(const char *format, int number);         /* for a reason that names a limit, as in "%d are the most". It stays until the next one */
bool refuse(char why[REASON_ROOM], const char *format, ...);    /* always gives back false. What is too long is cut off */
