/* earlier_form.h: how a clip begins in a character's file of the earlier project. src/0_separate/earlier.h says what else is different there.
 * In:     nothing
 * Out:    the structure that lies in the file
 * Test:   tests/0_separate/test_separate.c */
#pragma once
#include "form.h"

enum { BUTTON_ROOM = 64, WHY_NOT_ROOM = 128 };
struct file_earlier_clip {
    char name[CLIP_NAME_ROOM], plain[NAME_ROOM], group[NAME_ROOM], button[BUTTON_ROOM];
    char why_not[WHY_NOT_ROOM];      /* why it cannot be played: it holds no movement, or it is made for another outfit; empty if it can */
    uint32_t use, goes_round;
    int32_t then;
    uint32_t frames, tracks;
    float rate, length;
    uint32_t leaves_outfit;
    char becomes[NAME_ROOM];         /* whom she turns into, and when; no other dancer does */
    float gone_at;
    uint32_t fights, shows_cat;
};
