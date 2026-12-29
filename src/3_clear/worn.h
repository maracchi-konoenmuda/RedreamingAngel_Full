/* worn.h: a dancer in one outfit, with her dance as it is changed meanwhile: how deep her arms are in clothes and body, by the check's own measure.
 * In:     her file and her dance, which are open; some frames of it
 * Out:    how deep each arm is; how her arms' bones lie in the room; how far out her clothes are round her hips
 * Test:   tests/3_clear/test_clear.c */
#pragma once
#include "clothes.h"
#include "dance_text.h"
#include "pose.h"
#include "touch.h"
#include "tracks.h"

struct arm_bones { int girdle, upper, fore, hand, knuckle, wrist[PARTS_OF_WRIST]; };    /* -1 for what she has not */

struct worn {
    const struct character *her;
    struct tracks tracks;
    struct spot mark;
    int first, count;                        /* of the dance: the frames that are looked at */
    int pelvis;
    double chest_gives;                      /* m; so deep a forearm or a hand may press into her chest: the review room shows it pressed in there */
    struct arm_bones arms[SIDES];
    struct skin arm_skin, clothes_skin;
    bool *of_hand;                           /* of each point of arm_skin */
    struct clothes *clothes;                 /* of each frame */
    struct vector *hips;
    double *deep[SIDES];                     /* m; of each frame */
};

/* False if she has no arm or no clothes to be looked at; why then says what is missing. */
bool worn_begin(struct worn *w, const struct character *her, struct dance *dance, struct dance *borrows, struct spot mark, struct frames of, char why[REASON_ROOM]);
void worn_end(struct worn *w);

/* Anew how deep one arm is in some frames, as they are counted from first on. at: NULL, or room for all points of that arm in each of them, m from her hips. */
void worn_measure(struct worn *w, int side, int from, int count, struct vec *at);
int worn_points(const struct worn *w, int side);

struct quat worn_round(const struct character *her, const struct pose *pose, int bone);    /* how it is turned in the room */
