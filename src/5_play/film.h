/* film.h: saves a section of the dance with its song as a video, picture after picture, however long each takes.
 * In:     the dance's text, which section or from when to when, and what is seen
 * Out:    an .mp4 where a hidden run's screenshots go, and lines in shown.txt
 * Test:   tests/5_play/test_film.c */
#pragma once
#include "dance_text.h"
#include <windows.h>

void film_start(const struct dance_text *text, const wchar_t *folder);    /* both have to stay */

/* The dance goes to where the section begins, and is stopped there: film_roll has it go on, once the first picture is ready to be taken. what: a section's name, or two moments of the song in seconds. If it cannot be, the program stops and says why. */
void film_begin(const char *what, int width, int height);
void film_roll(void);
bool film_runs(void);
void film_take(const unsigned char *pixels, int width, int height, UINT row_bytes);    /* what is seen now, as gpu_end_unseen hands it over; the last one ends the film */
