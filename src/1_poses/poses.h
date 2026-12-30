/* poses.h: which poses of a section are looked at: where a dancer holds one, and one for each second of a longer stretch between.
 * In:     where her hands are and how fast they go, frame by frame
 * Out:    the poses, one after the other as they are danced
 * Test:   tests/1_poses/test_poses.c */
#pragma once
#include "follow.h"

enum { MOST_POSES = 256, WORD_ROOM = 400 };  /* a section of a minute has some 150; letters of one line, with the closing 0 */
enum told_of { TELLS_LEFT, TELLS_RIGHT, TELLS_GAZE, TELLS_MEANING, TOLD };    /* what is written of each pose */
extern const char *const TOLD_WORDS[TOLD];
#define HIDDEN_WORD "hidden"                 /* what is written begins with it where nothing can be seen; there is no picture on the page then */

struct pose {
    int number, dancer;                      /* from 1 on; which of dance_text.dancers */
    bool held;                               /* a moving hold; if not, a move goes on through these frames */
    struct frames frames;                    /* of the timeline */
    int shown;                               /* the frame of which the pictures are */
    char told[TOLD][WORD_ROOM];              /* empty as long as nobody has filled it in */
};

/* What the reading takes for hidden in a frame; whoever fills in the words sees whether it is right. */
bool is_out_of_sight(const struct followed *followed, int frame);
bool is_hand_hidden(const struct followed *followed, int frame, int side);

bool says_hidden(const char *told);           /* whether somebody has written that it cannot be seen */

/* poses: room for MOST_POSES. False if there are more. */
bool poses_find(const struct followed *followed, int dancers, struct pose *poses, int *count, char why[REASON_ROOM]);
