/* song.h: the song, and with it the one clock that all else goes by: the moment of it that is heard.
 * In:     a .wav file, and the time that passes
 * Out:    sound, and the moment of the song
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include "report.h"

enum song_state { SONG_STILL, SONG_PLAYS, SONG_PAUSED };

bool song_open(const wchar_t *path, char why[REASON_ROOM]);    /* without a song, a timer is the clock */
void song_close(void);

void song_begin(void);           /* from its beginning */
void song_pause(void);
void song_go_on(void);
void song_stop(void);

/* To a moment: on from there if it plays, and else paused there. holds: silent at that moment until song_let_go, as while one drags. */
void song_go_to(double seconds, bool holds);
void song_let_go(void);

void song_pass(double seconds);  /* so much time has passed: looks anew which moment is heard */
double song_at(void);            /* that moment, in seconds; it stays the same until time passes again */
enum song_state song_state(void);
double song_length(void);        /* 0 without a song */

void song_write_down(void);      /* what is heard right now, asked anew, and by which clock */
