/* dancer.h: one of the three, in each of her outfits: she stands and dances by the moment alone, or is driven, and hair and clothes swing on her while she does not dance.
 * In:     her files; the moment, or what she is asked for and how much time passes
 * Out:    her pose
 * Test:   tests/5_play/test_swing.c */
#pragma once
#include "dance_file.h"
#include "dance_text.h"
#include "drive.h"
#include "swing.h"

struct dressed {                         /* she in one of her outfits */
    bool is_there;
    struct character character;
    struct dance dance;
    int chest;                           /* which of chests.h it is, if hers gives way in this outfit; or NO_CHEST */
    double given_for;                    /* s; so long it has been worked out: she gives way softly from then on */
    struct pose now, other, after;       /* after: only while she is driven, as her clips have her at the last step */
    struct swing_state *hangs;           /* what swings on her, at the last step */
};

/* Where she is driven is worked out in the steps of swing.h too, so that it does not hang on the picture rate either. */
struct dancer {
    struct dressed in[OUTFITS_WORN];         /* without her default outfit she is not there */
    enum outfit wears;
    bool swings;                         /* hangs holds something to go on from: while she stands or is driven */
    struct driven driven, before;        /* at the last step, and at the one before it: what is seen lies between the two */
    struct driven shown;                 /* at the moment, between those */
    double driven_for;                   /* s */
    int64_t steps;                       /* since she is driven */
};

/* As the song has all three. */
struct when {
    double danced;                       /* s since her dance began */
    double stood;                        /* s that they stand for, if above 0. When their dance has just ended she comes to stand meanwhile */
    bool only_stands;                    /* there was no dance before that */
};
extern const double COMES_TO_STAND;      /* s from the dance's end until they stand. Who is driven leaves the dance as softly */

bool dressed_make_room(struct dressed *d);    /* for its poses, once character is there; false if there is no memory */
void dressed_free_room(struct dressed *d);

bool dancer_far_from(const struct dancer *d, const struct when *when);                            /* whether what swings has to be worked out from long before, as after a jump: some 30 ms on one core for each outfit */
void dancer_go_on(struct dancer *d, const struct when *when, struct spot mark, double seconds);    /* so much time has passed, and it is now that moment */
void dancer_ask(struct dancer *d, const struct when *when, struct spot mark, struct asked asked);  /* she is driven from then on, unless she is asked for nothing */
float dancer_dances_by(const struct dancer *d, const struct when *when);                           /* by how much of 1 she is in her dance: less and less as she comes to stand, or is driven out of it */
void dancer_let_go(struct dancer *d);                                                              /* back to where the moment has her */

/* As she is now, in what she wears. */
const struct pose *dancer_pose(struct dancer *d, const struct when *when, struct spot mark);
