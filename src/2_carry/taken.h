/* taken.h: what was read of one dancer, made ready to be carried over: laid on the studio's floor, evened out, and all parts of the video joined.
 * In:     the readings of a stretch of the video, one after another, that overlap a little; the studio's camera
 * Out:    in each frame of the dance how her bones are turned and where hips and legs are, on our stage's axes; and how fast her feet go in the picture
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "dance_text.h"
#include "read_figure.h"
#include "seen.h"
#include "skeleton.h"

enum { MOST_LOST = 8 };
/* Where a stretch lies in the movement. free_in, free_out: nothing is there before it, or after it. */
struct stretch { int first, count; bool free_in, free_out; };

/* On each side, but for the hips: hip joint, ankle, ball of the foot, tips of the toes. */
enum leg_joint { AT_HIPS, AT_LEG, AT_ANKLE, AT_BALL, AT_TIPS, LEG_JOINTS_OF_ONE, LEG_JOINTS = 1 + 2 * (LEG_JOINTS_OF_ONE - 1) };
static inline int leg_on(enum leg_joint joint, int side) { return joint + side * (LEG_JOINTS_OF_ONE - 1); }

struct taken {
    int count;                               /* of frames */
    struct quat *turns[PARTS_OF_BODY];       /* against how she stands with her arms held out; NULL for what is not read */
    struct vec *joints[LEG_JOINTS];          /* x to her left's other side as on our stage, y up from the floor, z ahead; m, as if her leg were READ_LEG long */
    double *fast[SIDES];                     /* m/s; the ball of a foot, as it goes in the picture */
    double *soles[SIDES];                    /* where the middle of a shoe is ahead, on the same axis and as long, by the line of its sole in the picture; NAN where that is not seen, NULL if nobody asked */
    double eye;                              /* m; how high the camera is, on the same axes and as long: it stands over 0, 0 */
    double legs, feet;                       /* how long her own legs are, and how large her feet are then; 1 is the figure of the AI model */
    double legs_rounded;                     /* the same to a thousandth: by that she is laid on the stage */
};

/* begins: s of the song, the first frame of the movement. lost: frames of the timeline in which she cannot be seen at all. */
bool taken_make(const struct seen *parts, int part_count, const struct studio *studio, double begins, struct stretch of, const struct frames *lost, int lost_count,
                struct taken *t, char why[REASON_ROOM]);
void taken_soles(struct taken *t, const double *const away[SIDES], int pictures, double first_seen, double begins, struct stretch of);    /* once for each part that was read; away: m ahead of the camera, picture by picture; first_seen: s of the song */
void taken_free(struct taken *t);
