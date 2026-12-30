/* words.h: the text in which somebody writes down what each pose shows, poses.txt.
 * In:     the poses; or that text, filled in
 * Out:    the text, with empty lines to be filled in; or the poses with their words, or which line of it is wrong
 * Test:   tests/1_poses/test_poses.c */
#pragma once
#include "poses.h"

void words_when(const struct dance_text *text, int frame, char *to, size_t room);    /* the time as the timeline shows it, with bar and beat */

bool words_write(const wchar_t *path, const struct dance_text *text, const char *section, const struct followed *followed, const struct pose *poses, int count, char why[REASON_ROOM]);
/* Only what stands there counts: poses may be taken out, put in, or shown in another frame. of: frames in which each has to be. */
bool words_read(const wchar_t *path, const struct dance_text *text, struct frames of, struct pose *poses, int *count, char why[REASON_ROOM]);
