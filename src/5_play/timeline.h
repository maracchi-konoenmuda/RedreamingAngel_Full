/* timeline.h: the whole song along the bottom of the window: bars, sections, what is accepted, and the moment.
 * In:     a dance's text, the moment of the song, and where the mouse is
 * Out:    the timeline, drawn into the picture; the moment that a place on it stands for
 * Test:   tests/5_play/test_timeline.c */
#pragma once
#include "dance_text.h"
#include "gpu.h"

struct timeline_window { int width, height; UINT dots_per_inch; };

void timeline_start(const struct dance_text *text, double length);    /* s, as dance_length says */
void timeline_stop(void);

/* Which part of the window a place is in. Only on the bars, the sections and what is accepted does a click go to a moment. */
enum timeline_part { TIMELINE_NOT, TIMELINE_WRITING, TIMELINE_MOMENTS };
enum timeline_part timeline_hit(struct timeline_window window, POINT place);
double timeline_moment(struct timeline_window window, int x);         /* never before the song's beginning or beyond the length */

/* mouse: NULL while it is elsewhere */
void timeline_draw(ID3D12GraphicsCommandList *list, struct timeline_window window, double at, const POINT *mouse);
void timeline_write_down(struct timeline_window window, double at, const POINT *mouse);
void timeline_write_sections(struct timeline_window window);          /* a line for each, with how it is drawn */
