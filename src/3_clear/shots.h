/* shots.h: a dancer's body, chest and arms in each frame of a section, one shot for each frame: how deep an arm is in her as she is drawn, clothes and all.
 * In:     a dancer in one outfit, her own clips, and some frames of her dance
 * Out:    where the points of her body and arms are, which of the arms' are in her and where the way out is; and her chest and arms laid on her dance again
 * Test:   tests/3_clear/test_chest.c */
#pragma once
#include "chest.h"
#include "drawn_body.h"
#include "worn.h"

enum arm_part { UPPER, HAND, WRIST, ARM_PARTS = WRIST + PARTS_OF_WRIST };    /* what turns if an elbow goes out; the forearm goes along */

struct shot {                                                /* one frame */
    struct pose pose;
    struct vector *body, *arms;
    struct quat arm_was[SIDES][ARM_PARTS];
    struct lag lag[SIDES];
    struct giving giving[SIDES];
};
struct shots {
    struct worn *w;
    const struct character *her;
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
};
struct at_work { struct look_ahead *look; struct matrix *moved; bool *marked; struct within *found; };    /* room for one core */
struct within { int side, point; struct vec place; struct nearest near_by; };

/* first, count: counted from the first that worn looks at. Her chest lags behind in them already, and does not give way yet. */
bool shots_begin(struct shots *shots, struct worn *worn, const struct own_clips *own, int first, int count, char why[REASON_ROOM]);
void shots_end(struct shots *shots);
struct at_work work_begin(const struct shots *shots);
void work_end(struct at_work *work);

struct vec bone_in(const struct pose *pose, int bone);       /* where it is in the room */
void shot_place_again(const struct shots *shots, struct shot *shot, struct at_work *work, int first);    /* the bones that are marked and what hangs on them; first: of these */
void shot_set_chest(const struct shots *shots, struct shot *shot, struct at_work *work);                 /* as far as it lags behind and gives way in this shot */
struct ahead_of shot_seen(const struct shots *shots, const struct pose *pose);                           /* which way she looks */
int shot_find_within(const struct shots *shots, const struct shot *shot, const struct ahead_of *of, struct at_work *work);    /* all points of her arms that are in her, into work->found */

static const double IS_BESIDE = 1e-5;        /* rad; what goes out less stays as it is */
/* At both ends it goes over into what is there, but for where the dance itself begins or ends. goes_out: rad; only where an elbow goes out are her arms laid on it too. */
void shots_lay_on_dance(struct shots *shots, double *goes_out[SIDES]);
