/* cleaned.h: the colors of the clothes that build\tools\clean.exe has cleaned, and whether they are seen or the game's own.
 * In:     the folder that the dance's text names, and the texture that is asked for
 * Out:    its cleaned colors, if there are any; a word that changes between the two
 * Test:   tests/9_clean/test_clean.c */
#pragma once
#include "colors_file.h"
#include "dance_text.h"

void cleaned_start(const struct dance_text *text, const wchar_t *data);    /* without a folder in the text nothing is cleaned */
bool cleaned_open(const struct texture *of, struct clean_colors *to);      /* false if this one was not cleaned; one that cannot be used is told */
bool cleaned_shown(void);                                                  /* false: the game's own */
void cleaned_show_or_not(void);
void cleaned_write_down(void);
