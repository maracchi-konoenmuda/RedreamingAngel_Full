/* laid.h: a dancer of the rehearsal video as she was read, laid on the studio's floor: her joints, how long her limbs are, and what the picture itself shows.
 * In:     what the AI models saw of her, the studio's camera, and when her feet stand
 * Out:    picture by picture: her joints in the studio, where the picture has them, whether it shows them, and where her shoes stand by the picture alone
 * Test:   tests/6_check/test_place.c
 *
 * A camera sees worst how far away somebody is: the reading is up to 25 cm wrong in it. A shoe that stands on the floor tells that better. So both are kept, and
 * nothing counts as wrong between the two. */
#pragma once
#include "body.h"
#include "camera_moves.h"
#include "seen.h"
#include "view.h"

static const double JOINTS_EVENED = 1.6;    /* pictures; as src/2_carry/taken.c evens out her joints against her hips. Whoever compares how a joint moves evens ours by as much, or each quick accent of ours would count */

struct lengths { double shin, thigh, hips, back, neck, shoulder, shoulders, upper_arm, forearm, foot; };    /* m; hips, shoulders: from the left one to the right one; shoulder: from the neck to their middle */

struct laid {
    bool is_there;                       /* if not, why says what is wrong */
    char why[REASON_ROOM];
    int pictures;
    struct studio studio;                /* as if the camera had never moved: all here is as it would have seen it then */
    struct view *views;                  /* picture by picture, where it was: only what is drawn over the video needs that */
    struct vec *joints[JOINTS];          /* m; NULL for those that are not asked for */
    double (*points[JOINTS])[2];         /* pixels; where the picture has it. Where it does not show it: where the reading in space has it */
    bool *shown[JOINTS];                 /* whether the picture shows it */
    double *shoe_x[SIDES], *shoe_z[SIDES];    /* m; where the ball of the foot is, if it stands on the floor, by the picture alone */
    double *further[SIDES];              /* m; so much further away the shoe is than the reading has it. While the foot does not stand, between before and after; 0 if it never does */
    double *faces;                       /* degrees; which way the face looks, seen from above, by both eyes, as view_faces. NULL if the reading has no eyes */
    struct vec *palms[SIDES];            /* the way out of each palm, 1 long. NULL if the reading has not the roots of the fingers */
    struct lengths lengths;
};

/* floor_x, floor_z: where the middle of the toes is by the picture alone; stands: whether the foot does. Each for both feet, picture by picture. */
void laid_take(const struct seen *seen, const struct studio *studio, const struct camera_moves *moves, double *const floor_x[SIDES], double *const floor_z[SIDES], bool *const stands[SIDES], struct laid *laid);
void laid_free(struct laid *laid);

/* The way out of a palm by the wrist and the roots of index and little finger; on our axes and the studio's. On a camera's, of which one points the other way, it is the way into it. */
struct vec palm_out(struct vec wrist, struct vec index, struct vec little, int side);
