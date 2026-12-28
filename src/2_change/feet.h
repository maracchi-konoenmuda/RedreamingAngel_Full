/* feet.h: where feet go when she is changed: a foot that stands never slides, whatever the rest of her does.
 * In:     how a foot goes as it was, and how it would go if all of the change were there; how much of it is there
 * Out:    where its ankle is to be in each frame, and how the foot is turned
 * Test:   tests/2_change/test_change.c */
#pragma once
#include "kinds.h"

struct foot_way { struct vec *ankle, *ball; struct quat *turn; };    /* frame by frame, in the room */
void foot_way_begin(struct foot_way *w, int count);
void foot_way_end(struct foot_way *w);
double foot_slides(const struct foot_way *w, const struct foot_way *was, int count);    /* m; how far at most it goes over the floor while it is as low as when it stands. was: how it went before, which says how low that is */

struct footing {                     /* of one dancer */
    int count;
    double leg, ball_stands;         /* m: from hip to ankle; how high the ball of a foot is that stands */
    const double *share;
    struct frames whole;             /* counted from 0 */
    enum feet_do feet;
    bool from_the_first;             /* the change begins with the dance: no foot was anywhere before, and so none has to stay there */
    bool ends_too;                   /* a stand that reaches over the change's ends goes elsewhere too; else it stays */
};
struct foot_said {
    double kept_back;                /* m; how far at most a foot that stands is from where the change alone would have it */
    int steps;                       /* how many of her own she takes to go over */
    double kept_up;                  /* m; so much deeper more than all of another movement would have it */
};

/* taken: NULL if no foot goes over; of each frame, whether the other foot already goes over by a step of its own there; this foot's are added. */
struct foot_said foot_goes(const struct footing *of, const struct foot_way *was, const struct foot_way *would, bool *taken, struct foot_way *goes);
