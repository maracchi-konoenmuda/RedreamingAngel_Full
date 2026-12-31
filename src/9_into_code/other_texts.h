/* other_texts.h: the texts beside a dance's own as code: its faces, the look of its clothes, its reference sheet, and what an outfit is made of.
 * In:     the command: which of the four, and its file
 * Out:    a file with code; or whether two of them say the same
 * Test:   tests/shared/test_text_code.c */
#pragma once
#include <stdbool.h>
#include <wchar.h>

bool other_texts_asked(int count, wchar_t **word, int *ends_with);    /* false if the command is about the dance's own text; else it is done, and the program ends with this */
void other_texts_help(void);
