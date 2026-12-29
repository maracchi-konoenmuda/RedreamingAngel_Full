/* arms_in.h: how deep a dancer's own arms are in her as she is drawn, clothes and all, in very many poses at once.
 * In:     a character, and poses of her
 * Out:    of each pose and each arm how much deeper it is than an arm may be
 * Test:   tests/2_wish/test_numbers.c */
#pragma once
#include "drawn_body.h"
#include "in_body.h"
#include "pose.h"

struct arms_in {
    const struct character *her;
    struct drawn_body body;
    struct skin arms;                        /* some points of them, spread evenly */
    bool *is_upper;                          /* of each point */
    double *of_chest;                        /* of each triangle, how much of 1 goes with her chest */
    double chest_gives;                      /* m */
    int spine, moved_room;
    struct vec ahead, aside, up;             /* as her spine sees them */
};
struct in_pose_of { struct vector *body, *arms; struct ahead_of of; };

/* False, and why, if she has no spine or no feet, by which it is seen where ahead is. */
bool arms_in_open(struct arms_in *a, const struct character *her, double chest_gives, char why[REASON_ROOM]);
void arms_in_close(struct arms_in *a);
/* Takes a pose that was placed. Several cores may do so at once. */
struct in_pose_of arms_in_take(const struct arms_in *a, const struct pose *pose);
void arms_in_leave(struct in_pose_of *p);
/* All poses at once; deep: of each pose, of each side, m; 0 if that arm lies as an arm may. */
void arms_in_ask(const struct arms_in *a, const struct in_pose_of *poses, int count, double (*deep)[SIDES]);
