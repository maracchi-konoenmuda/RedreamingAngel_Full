/* onto_her.h: step 3: the movement goes from the stored skeleton onto a dancer's own bones.
 * In:     the movement on the stored skeleton; her bones, and how she stands in the game
 * Out:    how her bones go: steps as long as her legs make them, feet on the floor, hands that meet or are at her face as they are there, wrists that do not go round
 * Test:   tests/2_carry/test_carry.c */
#pragma once
#include "movement.h"
#include "onto_stored.h"
#include "wrists.h"

struct onto {
    const struct skeleton *from, *to;
    int *same;                           /* of each of her bones which one of the stored skeleton it goes like, or -1 */
    int wrists[SIDES][PARTS_OF_WRIST];   /* -1 where she has none */
    bool as_large;                       /* as the stored figure; then she is let down by what her soles are thinner, and no more */
    double larger, larger_hands, higher; /* higher: m, of her hips */
    struct { double high; struct vec up; } theirs[SIDES], own[SIDES];    /* as they stand: how high the ball of a foot is, and which way is up as it sees it */
    struct vec flat[SIDES];              /* which way is up as the stored figure's toes see it when that foot is flat on the floor */
};

/* present: her dance as it is now: what does not move in it is not to begin to. as_flat: a stretch of the movement that tells how feet lie. */
void onto_begin(struct onto *o, const struct stored *stored, const struct on_stage *who, const struct clip *present, const struct movement *movement, struct frames as_flat);
void onto_end(struct onto *o);

/* So many frames of the movement, worked out by themselves, as a dance of the game that goes round. */
void onto_her(const struct onto *o, const struct movement *movement, struct frames of, struct moves *hers);
/* After an arm of hers was bent otherwise: what rounds its joints goes as it does when they are bent so. share: of each frame. */
void onto_her_beside(const struct onto *o, const struct beside *beside, int side, const double *share, struct moves *hers);
