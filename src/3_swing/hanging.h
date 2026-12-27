/* hanging.h: what hangs on a dancer in one outfit: each bone of it with its end, how it hangs as she stands, and what it keeps out of.
 * In:     her file, with the game's settings for what swings; the lines "hangs" and "hangs-too" of the dance's text
 * Out:    the pieces, each after the one that it hangs on; and the spots by which they are kept out of her
 * Test:   tests/3_swing/test_hang.c */
#pragma once
#include "dance_text.h"
#include "exact.h"
#include "tracks.h"

/* What a piece is kept out of: a round body between two places on a bone, as thick at each as is said there. */
struct body { int bone; struct vec from, to; double from_thick, to_thick; };
struct bodies { int first, count; };                 /* of struct hanging */

struct piece {
    int bone, parent;                                /* of her; the parent carries where it begins */
    int above, root;                                 /* pieces: the one it hangs on, or -1, and the first of all those above it, or itself */
    int depth, strip;                                /* how many are above it; pieces of one line have the same strip */
    bool goes_on;                                    /* it begins where the one above ends, and does not branch off */
    const struct hangs_text *how;
    struct bodies bodies;
    struct vec place, tip;                           /* m; where it begins, as the parent sees it, and where it ends, as it sees that itself */
    struct quat rest, leans;                         /* how it is turned as she stands; and how its parent is then, on the stage */
    double length, thick, furthest;                  /* m, m, rad */
    /* How it is at the moment, on the stage: */
    struct vec at, speed, goal;                      /* its end, and where that is drawn to; m, m/s */
    struct quat round, held;                         /* how it is turned, and how it would be if nothing swung */
};

/* A spot on what hangs: between some ends, by a share of each; what is left of 1 goes to where the first of them begins. */
enum { MOST_ENDS = 4 };
struct end { int piece; double share; };
struct spot_on { int of, count; struct end ends[MOST_ENDS]; double lowest, *deep; };    /* lowest: m, over the floor; deep: m, how deep it may be in each of its bodies */

struct hanging {
    const struct character *her;
    int count, body_count, spot_count;
    struct piece *pieces;
    struct body *body;
    struct spot_on *spots;
};

/* Only what her dance in this outfit moves by itself: what it borrows from the default outfit hangs as it does there. used: of each line "hangs", whether something hangs by it. */
bool hanging_begin(struct hanging *h, const struct character *her, struct tracks *dance, const struct dance_text *text, int dancer, bool *used, char why[REASON_ROOM]);
void hanging_end(struct hanging *h);

struct vec piece_begins(const struct piece *p, const struct vec *at, const struct quat *round);    /* at, round: of each of her bones, on the stage */
