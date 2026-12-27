/* shutter.h: takes a screenshot when F12 is pressed, and says for a moment where it is.
 * In:     that F12 is pressed, and how to draw what is seen
 * Out:    the screenshot, with words in its corner; a notice for the window
 * Test:   tests/5_play/test_screenshot.c */
#pragma once
#include "camera.h"
#include "dance_text.h"
#include "words.h"

void shutter_start(const struct dance_text *text, const wchar_t *folder);    /* both have to stay */
void shutter_stop(void);

void shutter_press(void);                    /* the picture that is seen now is wanted */
/* If so, has it drawn once more with the corner's words, saves that, and does not show it in the window. */
void shutter_take(struct window_size window, const struct camera *camera, bool bare, void (*draw)(struct window_size window, const struct words *corner));

const struct words *shutter_notice(void);    /* where it was saved; NULL once that has been said long enough */
void shutter_end_notice(void);               /* it goes with the next shutter_pass */
void shutter_pass(double seconds);
