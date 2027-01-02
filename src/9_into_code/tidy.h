/* tidy.h: lays the wishes of a dance's code in columns, as a table: what, who, which part, when, and then the rest.
 * In:     the words of the command: --tidy, and a folder with a dance's code or one file with wishes
 * Out:    the same files with other blanks; or, with --check, only which of them are not tidy
 * Test:   tests/shared/test_tidy.c */
#pragma once
#include <stdbool.h>
#include <wchar.h>

bool tidy_is_asked(const wchar_t *option);                   /* whether a command that begins so is for here */
int tidy_command(int count, wchar_t **word);                 /* and carries it out. What the program ends with */
