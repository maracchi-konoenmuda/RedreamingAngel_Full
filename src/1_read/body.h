/* body.h: a dancer as one of the three ways has read her.
 * In:     a file of GEM-X
 * Out:    where her joints are and how they are turned, in each frame; turned back if she was read mirrored
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "bones.h"
#include "files.h"

struct body {
    int frames;
    struct bones bones;
    float (*still)[3], (*points)[3];          /* where each joint is when she stands upright; and where in the picture it was seen, frame by frame: x, y, how sure */
    double (*places)[3], (*turned)[4];        /* frame by frame, joint by joint */
};

bool body_open(const wchar_t *path, enum way way, int frames, struct body *b, char why[REASON_ROOM]);
bool body_room(struct body *b, int frames);   /* its bones are known already. False if there is no memory */
bool body_turn_back(struct body *b);          /* in a mirror left is right, and what turns one way turns the other. False if there is no memory */
void body_free(struct body *b);
