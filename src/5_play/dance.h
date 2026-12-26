/* dance.h: Eldreda on her mark: she stands, and dances to the song. The song's moment alone says how she is.
 * In:     her file, the marks and the song, from the data folder; when to begin, to stop and to go on
 * Out:    her pose
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include "pose.h"

void dance_start(const wchar_t *data);    /* a file that is missing or damaged is told, and she goes on without it */
void dance_stop(void);

void dance_begin(void);                   /* with the song, from the beginning */
void dance_pause_or_go_on(void);
void dance_pass(double seconds);          /* so much time has passed */

const struct character *dance_character(void);    /* NULL without her file */
const struct pose *dance_pose(void);              /* as she is now */
void dance_write_down(void);
