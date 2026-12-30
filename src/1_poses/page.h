/* page.h: how a pose is laid out: who and when, all of her, her two hands large, and what is written of it.
 * In:     the poses, where her hands are, and the frames of the video
 * Out:    one picture for each pose, without words; or numbered pages with pictures and words, as wide as a telephone shows them
 * Test:   tests/1_poses/test_poses.c */
#pragma once
#include "filmed.h"
#include "poses.h"

struct shown {                               /* all that is needed to draw them */
    const struct dance_text *text;
    const char *section;
    const struct followed *followed;
    const struct filmed *film;
    const int *frames;                       /* which frame of the timeline each of the film's is */
};

bool page_cut(const struct shown *shown, const struct pose *pose, const wchar_t *path, char why[REASON_ROOM]);
bool pages_lay(const struct shown *shown, const struct pose *poses, int count, const wchar_t *folder, int *pages, char why[REASON_ROOM]);    /* "poses 1.png" and so on */
