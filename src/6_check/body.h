/* body.h: one dancer in one outfit with her dance, as the viewer opens them, and which of her bones are the joints that the checks ask for.
 * In:     the files that the dance's text names, in the data folder
 * Out:    character, dance and joints, or why she cannot be looked at in that outfit
 * Test:   tests/6_check/test_check.c */
#pragma once
#include "bone_name.h"
#include "dance_file.h"
#include "dance_text.h"

/* A joint stands where its bone begins: a calf's is the knee, a hand's the wrist. From THIGH on there is one on each side; those of the right follow. */
enum joint { PELVIS, SPINE1, SPINE2, NECK, HEAD, THIGH, CALF, FOOT, TOE, UPPER_ARM, FOREARM, HAND, FINGER, OF_ONE_SIDE,
             JOINTS = OF_ONE_SIDE + OF_ONE_SIDE - THIGH };
static inline int joint_of(int joint, int side) { return joint + side * (OF_ONE_SIDE - THIGH); }
static inline int sides_of(int joint) { return joint < THIGH ? 1 : SIDES; }    /* how many of it there are */

enum { FINGERS = 4, FINGER_JOINTS = 3 };    /* of a hand without its thumb, which goes its own ways */

struct body {
    bool is_there;                   /* if not, why says what is wrong */
    char why[REASON_ROOM];
    struct character character;
    struct dance dance;
    uint32_t joints[JOINTS];         /* which bone each is */
    bool has_eyes;                   /* that turn */
    uint32_t eyes[SIDES];
    bool has_fingers[SIDES];
    uint32_t fingers[SIDES][FINGERS][FINGER_JOINTS];    /* from the root on */
};

/* takes_off: which parts of her default outfit she dances without, or empty. defaults: NULL, or she in her default outfit, if this is another one. She has to stay open as long.
 * dance: NULL if the outfit has none of its own: then she dances as in her default outfit. */
void body_open(const wchar_t *data, const wchar_t *file, const wchar_t *dance, const char *takes_off, const struct body *defaults, struct body *body);
void body_close(struct body *body);
