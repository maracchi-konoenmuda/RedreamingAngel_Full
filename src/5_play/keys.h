/* keys.h: the list of keys and mouse moves: does what a key is for, and shows them all.
 * In:     a table with one line for each, and the keys that are pressed
 * Out:    what the table says is done; the list, drawn into the picture
 * Test:   tests/5_play/test_review.c */
#pragma once
#include "gpu.h"
#include "words.h"
#include <stdbool.h>

enum {
    KEY_ALONE = 1,         /* only without Shift; with neither of the two, Shift does not matter */
    KEY_WITH_SHIFT = 2,
    KEY_GOES_ON = 4,       /* does it again and again while it is held */
};
/* pressed, what: as the list says it; it leaves out what says nothing. key and does: nothing for what is seen to elsewhere, as the mouse and what is held. */
struct key { const wchar_t *pressed, *what; WPARAM key; void (*does)(void); int how; };

void keys_start(const struct key *table, int count);
void keys_stop(void);
void keys_press(WPARAM key, bool with_shift, bool again);    /* again: it is held, and Windows repeats it */

void keys_show_or_not(void);                                 /* at first the list is not shown */
bool keys_shown(void);
/* height: of the room for the list, from the window's upper edge. Its letters are smaller where they would not fit. */
void keys_draw(ID3D12GraphicsCommandList *list, struct window_size window, int height);
void keys_write_down(void);                                  /* a line for each */
