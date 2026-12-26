/* dance.h: the three on their marks: they stand, and dance to the song. The song's moment alone says how they are.
 * In:     their files, the marks and the song, from the data folder; when to begin, to stop and to go on
 * Out:    the pose of each
 * Test:   tests/5_play/test_dance.c */
#pragma once
#include "pose.h"

enum { DANCERS = 3 };                     /* Eldreda, Lindverne, Dracaene */

void dance_start(const wchar_t *data);    /* a file that is missing or damaged is told, and the others go on without it */
void dance_stop(void);

void dance_begin(void);                   /* with the song, from the beginning */
void dance_pause_or_go_on(void);
void dance_pass(double seconds);          /* so much time has passed */

const struct character *dance_character(int dancer);    /* NULL without her file */
const struct pose *dance_pose(int dancer);              /* as she is now; only if her file is there */
void dance_write_down(void);
