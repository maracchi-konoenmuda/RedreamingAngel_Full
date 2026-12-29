/* pictures.h: one sheet of pictures of the frames that are worked on: the dancer in the video, ours from the same place, and ours from another side.
 * In:     the dance as it now is, which frames, who, and from which side
 * Out:    a .png, without a window
 * Test:   tests/2_wish/test_pictures.c */
#pragma once
#include "at_work.h"

enum seen_from { FROM_FRONT, FROM_LEFT, FROM_RIGHT, FROM_BACK, FROM_TOP, SIDES_SEEN };
struct pictures_asked {
    const wchar_t *path;
    struct frames of;                        /* of the timeline; first is NO_FRAME if it is not said */
    uint32_t who;                            /* a bit for each dancer; 0 if it is not said */
    int each;                                /* so-manieth frame; 0 if it is not said */
    enum seen_from side;
};
bool pictures_side(const wchar_t *word, enum seen_from *side);    /* false if there is no such side */

/* Before the lines are carried out: has the video begin to be fetched, as far as it is known which frames are wanted. */
void pictures_begin(const struct at_work *w, const struct pictures_asked *asked);
/* Afterwards. What is not said goes by what goes otherwise now. says: a line about what is on it. */
bool pictures_make(const struct at_work *w, const struct pictures_asked *asked, char says[REASON_ROOM], char why[REASON_ROOM]);
