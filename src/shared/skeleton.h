/* skeleton.h: somebody's bones in doubles: on which each hangs and how it was built, by names that are the same for everybody.
 * In:     a character
 * Out:    her bones; and where they are in a frame of a movement
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "bone_name.h"
#include "character.h"
#include "exact.h"

/* From THIGH on there is one on each side; those of the right follow. A joint stands where its bone begins: a calf's is the knee. */
enum part_of_body { HIPS, PELVIS, SPINE, SPINE1, SPINE2, NECK, HEAD, THIGH, CALF, FOOT, TOE, CLAVICLE, UPPER_ARM, FOREARM, HAND, FINGER, KNUCKLE, EYE, OF_ONE_SIDE,
                    PARTS_OF_BODY = OF_ONE_SIDE + OF_ONE_SIDE - THIGH };
static inline int on_side(int part, int side) { return part + side * (OF_ONE_SIDE - THIGH); }

struct skeleton {
    int count;
    char (*names)[NAME_ROOM];                /* L Thigh for Bip001 L Thigh; Bip for the one at her hips; and what another figure calls it, if that is given */
    int *parent;
    struct vec *place, *at;                  /* m, as built: as its parent sees it, and from the middle of the figure */
    struct quat *turn, *round;               /* the same of how it is turned */
    int *needed, needed_count;               /* the bones of the body and all on which they hang: a parent before its children */
    int *nth, *on;                           /* of each bone, which of the needed ones it is, or -1; and of each needed one, on which of them it hangs, or -1 */
    int is[PARTS_OF_BODY];                   /* which bone each is */
    double leg;                              /* m, from hip to ankle along the bones; the mean of both */
};

/* like: NULL, or whose names are to be used where hers are the same but for a word that marks whose they are. */
bool skeleton_open(const struct character *c, const struct skeleton *like, struct skeleton *s, char why[REASON_ROOM]);
void skeleton_free(struct skeleton *s);
double leg_long(const struct skeleton *s, int side);               /* m, from hip to ankle along the bones */
int skeleton_find(const struct skeleton *s, const char *name);    /* -1 if there is none */

/* Of each bone that moves, where it is and how it is turned in each frame, as its parent sees it. NULL for one that stays as it was built. */
struct moves { int frames, bones; struct vec **places; struct quat **turns; };
void moves_begin(struct moves *m, const struct skeleton *s, int frames);
struct vec *moves_place(struct moves *m, const struct skeleton *s, int bone);    /* to be written to; as it was built if it did not move yet */
struct quat *moves_turn(struct moves *m, const struct skeleton *s, int bone);
void moves_free(struct moves *m);

struct vec place_of(const struct skeleton *s, const struct moves *m, int bone, int frame);
struct quat turn_in(const struct skeleton *s, const struct moves *m, int bone, int frame);

/* Where the needed bones are in a frame, seen from the middle of the figure, and how they are turned. at, round: room for all bones. */
void skeleton_pose(const struct skeleton *s, const struct moves *m, int frame, struct vec *at, struct quat *round);
void skeleton_follow(const struct skeleton *s, const struct vec *places, const struct quat *turns, struct vec *at, struct quat *round);    /* the same of one pose */
