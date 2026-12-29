/* shots.h: a dancer's body, chest and arms in each frame of a section, one shot for each frame: how deep an arm is in her as she is drawn, clothes and all.
 * In:     a dancer in one outfit, her own clips, and some frames of her dance
 * Out:    where the points of her body and arms are, which of the arms' are in her and where the way out is; and her chest and arms laid on her dance again
 * Test:   tests/3_clear/test_chest.c */
#pragma once
#include "chest.h"
#include "in_body.h"
#include "worn.h"

enum arm_part { UPPER, HAND, WRIST, FORE = WRIST + PARTS_OF_WRIST, ARM_PARTS };    /* what turns if an elbow goes out; and the forearm by itself, only if the hand comes out */

struct within { int side, point; struct vec place; struct nearest near_by; };
struct arm_goes { double out, ahead, up; };                  /* rad, by which an elbow goes out; and m, by which the hand comes ahead of her and up */
struct shot {                                                /* one frame */
    struct pose pose;
    struct vector *body, *arms;
    struct quat arm_was[SIDES][ARM_PARTS];
    struct arm_goes goes[SIDES], laid[SIDES];                /* how each arm is to go, and how it lies in the pose now */
    struct lag lag[SIDES];
    struct giving giving[SIDES];
    struct giving wished[SIDES], set[SIDES];                 /* with which giving her chest lies in the pose and the body now: as it was asked for, and as far as that may go */
    bool is_set, is_asked;                                   /* whether it lies so at all; whether found is that of this, as long as it does */
    int found_count, found_room;
    struct within *found;                                    /* all points of her arms that are in her; how far, is besides what her chest gives there */
};
struct shots {
    struct worn *w;
    const struct character *her;
    bool has_chest;                                          /* else nothing of her gives way, and only an arm can */
    struct chest chests[SIDES];
    struct drawn_body body;
    double *of_chest;                                        /* of each triangle, how much of 1 the bones of her chest carry */
    double (*by_side)[SIDES];                                /* of each point of the body, how much those of each side do */
    int *loose, loose_count;                                 /* points of the body that go with her chest */
    struct skin arms;
    bool *is_upper;
    int arm_bones[SIDES][ARM_PARTS];                         /* -1 for what she has not */
    bool elbow_can[SIDES];
    int spine;
    struct vec ahead, aside, up, inwards[SIDES];             /* as her spine sees them; inwards: about which line a side turns inwards */
    int first, count;                                        /* frames of the dance */
    struct shot *of;
    struct in_pose *poses;                                   /* room for asking of all frames at once: which they are, */
    int *asked, *triangles;                                  /* of which frame each is, and what is answered */
};
struct at_work { struct matrix *moved; bool *marked; };      /* room for one core */

/* first, count: counted from the first that worn looks at. Her chest lags behind in them already, and does not give way yet. own: NULL for whom no chest goes along. */
bool shots_begin(struct shots *shots, struct worn *worn, const struct own_clips *own, int first, int count, char why[REASON_ROOM]);
void shots_end(struct shots *shots);
struct at_work work_begin(const struct shots *shots);
void work_end(struct at_work *work);

/* m; so far from her surface it is asked what is in her. */
double looks_within(const struct shots *shots);
/* m; how deep an arm is in her there, far from her surface by that triangle, besides what her chest gives way to a forearm or a hand when she is drawn. 0 if it is so far that it is on another side of her. */
double still_in(const struct shots *shots, double far, int triangle, bool is_upper);

struct vec bone_in(const struct pose *pose, int bone);       /* where it is in the room */
void shot_place_again(const struct shots *shots, struct shot *shot, struct at_work *work, int first);    /* the bones that are marked and what hangs on them; first: of these */
void shot_place_arms(const struct shots *shots, struct shot *shot, struct at_work *work);                /* their points, once the bones of her arms have moved */
void shot_set_chest(const struct shots *shots, struct shot *shot, struct at_work *work);                 /* as far as it lags behind and gives way in this shot */
struct ahead_of shot_seen(const struct shots *shots, const struct pose *pose);                           /* which way she looks */
/* All points of her arms that are in her, into found of each frame of which that is wanted; NULL: of all. Of all at once, as the graphics card does very many as fast as a few.
 * A frame in which nothing has moved since is not asked again. */
void shots_find_within(struct shots *shots, const bool *wanted);

static const double IS_BESIDE = 1e-5;        /* rad, or m; what goes out less stays as it is */
static inline double hand_goes(const struct arm_goes *a) { return hypot(a->ahead, a->up); }
/* At both ends it goes over into what is there, but for where the dance itself begins or ends. Only where an elbow goes out or a hand comes out are her arms laid on it too. */
void shots_lay_on_dance(struct shots *shots);
