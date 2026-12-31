/* hall.h: the ray-traced stage beside the plain floor: which of the two is seen, and why there is no ray-traced one.
 * In:     the dance's text, the stage's files, the dancers, and that F8 is pressed
 * Out:    whether it is shown; words for the window if it cannot be
 * Test:   tests/5_play/test_hall.c */
#pragma once
#include "dance_text.h"
#include "figure.h"
#include "words.h"

void hall_start(const struct dance_text *text, const wchar_t *data, struct figure *const (*figures)[OUTFITS_WORN]);    /* all have to stay. figures: of each dancer in each outfit, or NULL; made before the first hall_pass. Nothing is read before it is asked for */
void hall_stop(void);                      /* no picture may still be using it */

void hall_show_or_not(void);
void hall_clean_otherwise(void);           /* F9: the next of the ways in gpu_dlss.h to take the grain out. Only once F8 has asked for it */
void hall_pass(struct window_size window, bool waits);    /* once for each picture: goes on with what is still to be read. waits: until it is there */
bool hall_shown(void);
bool hall_fits(struct window_size window, struct picture_size picture);    /* before each picture: whether it is shown in it, with all of that size made ready. If the card has no memory for that, all of the stage is let go, and the plain floor is shown */
const char *hall_why_not(void);            /* why it could not be shown when it was asked for last; NULL if it could */
void hall_for_film(bool is);               /* from the next picture on it is drawn for a film, or for the window again */
void hall_write_down(void);
