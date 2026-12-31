/* timeline.h: the whole song along the bottom of the window: bars, sections, what is accepted, and the moment.
 * In:     a dance's text, the moment of the song, speed and repeat, the camera's lens, and where the mouse is
 * Out:    the timeline, drawn into the picture; the moment that a place on it stands for
 * Test:   tests/5_play/test_timeline.c */
#pragma once
#include "dance_text.h"
#include "gpu.h"
#include "words.h"
#include <stdbool.h>

void timeline_start(const struct dance_text *text, double length);    /* s, as dance_length says */
void timeline_stop(void);

/* Which part of the window a place is in. Only on the bars, the sections and what is accepted does a click go to a moment. */
enum timeline_part { TIMELINE_NOT, TIMELINE_WRITING, TIMELINE_MOMENTS };
enum timeline_part timeline_hit(struct window_size window, POINT place);
double timeline_moment(struct window_size window, int x);         /* never before the song's beginning or beyond the length */

void time_in_words(double at, wchar_t to[16]);                         /* minutes, seconds and hundredths, as 1:23.45 */

int timeline_top(struct window_size window);                      /* pixels from the window's upper edge */

/* speed: in words. mouse: NULL while it is elsewhere. lens: mm */
struct timeline_now { double at; const wchar_t *speed; bool repeats; const POINT *mouse; float lens; };
void timeline_draw(ID3D12GraphicsCommandList *list, struct window_size window, struct timeline_now now);
void timeline_write_down(struct window_size window, double at, const POINT *mouse);
void timeline_write_sections(struct window_size window);          /* a line for each, with how it is drawn */
