/* give_way.h: how shoulder, elbow and wrist of one arm turn so that it comes out of clothes and body: by as little as it takes, evenly over time, and by the same
 *             in all outfits at once.
 * In:     a run of frames: the points and joints of the arm in each outfit, how far out clothes and body are, and where the palm is to stay
 * Out:    by how much each joint turns in each frame
 * Test:   tests/3_clear/test_clear.c */
#pragma once
#include "clothes.h"
#include "dance_text.h"

/* By how much an arm gives way in a frame: the shoulder as a line in the room (rad), the elbow about its hinge (rad), and the wrist as a line in the room again. */
enum { SHOULDER = 0, ELBOW = 3, WRIST = 4, GIVES = 7 };
typedef double gives[GIVES];

struct arm_in {                              /* one outfit; all places in m from her hips, in the room */
    int points;
    const bool *of_hand;                     /* of each point */
    const struct vec *at, *off;              /* of frame f the points from f * points on: where they are if nothing gives way, and by how much more they move than a stiff arm would */
    const struct vec *shoulder, *elbow, *wrist, *hinge, *palm;    /* of each frame; hinge: about which the elbow bends */
    const struct clothes *clothes;           /* of each frame, softened */
};
struct arm_run {
    int frames, outfits;
    struct arm_in in[OUTFITS];
    const double *bend;                      /* rad; of each frame, how far the elbow is bent */
    const double *held;                      /* of each frame, how much of 1 the palm is to stay where it is */
    const struct vec *free;                  /* which way it may go all the same; 0 long if none */
    const double *asked;                     /* for each frame, how much of 1 it is asked that the arm is out */
    double push;                             /* how firmly it is pushed out; 1 at first */
    bool begins, ends;                       /* the dance itself begins or ends with this run, so that nothing has to go over into what is there */
};

void give_way(const struct arm_run *run, gives *by);    /* by: of each frame; goes on from what is in it. Before the run and after it nothing gives way */
double gives_quickest(const struct arm_run *run, const gives *by);    /* rad from one frame to the next, of shoulder or elbow */

/* Where a point then is, if the arm is stiff. */
struct vec gives_place(const struct arm_in *in, int frame, const gives by, struct vec at, bool of_hand);
