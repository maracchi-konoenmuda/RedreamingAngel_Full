/* notice.h: a few words in the window's corner that go away by themselves.
 * In:     what is to be said
 * Out:    the words, for as long as it takes to read them
 * Test:   tests/5_play/test_screenshot.c */
#pragma once
#include "words.h"
#include <stdbool.h>

void notice_say(const wchar_t *what, struct window_size window);    /* in place of what was said before; a hidden run writes it down too */
const struct words *notice_words(void);    /* NULL once that has been said long enough */
void notice_end(void);                     /* it goes with the next notice_pass */
void notice_pass(double seconds);
void notice_stop(void);

struct words notice_in_corner(const wchar_t *what, struct window_size window);       /* the same words for one's own use; free them */
void notice_write_down(const char *as, const wchar_t *what, const char *between);    /* all its lines as one, behind the word as */
