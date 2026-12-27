/* body.h: one dancer in one outfit with her dance, as the viewer opens them, and which of her bones are the joints that the checks ask for.
 * In:     the files that the dance's text names, in the data folder
 * Out:    character, dance and joints, or why she cannot be looked at in that outfit
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "dance_file.h"
#include "dance_text.h"

enum { LEFT, RIGHT, SIDES };
/* A joint stands where its bone begins: a calf's is the knee, a hand's the wrist. From THIGH on there is one on each side; those of the right follow. */
enum joint { PELVIS, SPINE1, SPINE2, NECK, HEAD, THIGH, CALF, FOOT, TOE, UPPER_ARM, FOREARM, HAND, FINGER, OF_ONE_SIDE,
             JOINTS = OF_ONE_SIDE + OF_ONE_SIDE - THIGH };
static inline int joint_of(int joint, int side) { return joint + side * (OF_ONE_SIDE - THIGH); }

struct body {
    bool is_there;                   /* if not, why says what is wrong */
    char why[REASON_ROOM];
    struct character character;
    struct dance dance;
    uint32_t joints[JOINTS];         /* which bone each is */
};

/* defaults: NULL, or she in her default outfit, if this is another one. She has to stay open as long. */
void body_open(const wchar_t *data, const wchar_t *file, const wchar_t *dance, const struct body *defaults, struct body *body);
void body_close(struct body *body);

/* What the game calls its bones. */
const char *name_on_body(const char *bone);              /* L Hand for Bip001 L Hand; NULL for what is not a bone of the body itself, such as hair */
bool is_left(const char *bone);
