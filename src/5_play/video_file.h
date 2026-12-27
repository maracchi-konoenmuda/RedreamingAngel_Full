/* video_file.h: the frames of a video by their numbers. A thread of its own decodes them ahead of time, so that most are there when they are wanted.
 * In:     a video file, which frame is wanted now, and what is repeated
 * Out:    that frame, as brightness and color
 * Test:   tests/5_play/test_video.c
 *
 * A frame is its brightness, a byte for each pixel, row after row; behind that its color, two bytes (blue, red) for every 2 by 2 pixels.
 * Every row takes the same number of bytes. The file's sound is never read. */
#pragma once
#include "report.h"
#include <stdbool.h>
#include <stdint.h>

struct video_about { int width, height; size_t row; double rate; };    /* pixels, both even; bytes; frames a second */

/* From this frame to that, again and again; none if both are 0. */
struct video_repeated { int first, last; };

bool video_file_open(const wchar_t *path, struct video_about *about, char why[REASON_ROOM]);    /* false: it cannot be used, and why */
void video_file_close(void);    /* also if it was not opened */

/* What is there for a frame's number; beyond the last frame it is the last one. It stays until the next time this is asked. */
struct video_frame { const uint8_t *bytes; int number; bool waited; };    /* bytes: NULL if it cannot be decoded, and why. waited: it was not there yet */
struct video_frame video_file_take(int number, struct video_repeated repeated, char why[REASON_ROOM]);
void video_file_rest(void);     /* until the next one is taken nothing is decoded */
