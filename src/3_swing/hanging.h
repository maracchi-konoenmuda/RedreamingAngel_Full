/* hanging.h: what hangs on a dancer in one outfit: each bone of it with its end, how it hangs as she stands, and what it keeps out of.
 * In:     her file, with the game's settings for what swings; the lines "hangs", "hangs-too" and "kept-off" of the dance's text
 * Out:    the pieces, each after the one that it hangs on; and the spots by which they are kept out of her
 * Test:   tests/3_swing/test_hang.c */
#pragma once
#include "dance_text.h"
#include "exact.h"
#include "held_off.h"
#include "tracks.h"

static const double A_POINT = 1e-10;                 /* m2; a body that is no longer is a ball */

/* What a piece is kept out of: a round body between two places on a bone, as thick at each as is said there. */
struct body { int bone; struct vec from, to; double from_thick, to_thick; };
struct bodies { int first, count; };                 /* of struct hanging */

struct piece {
    int bone, parent;                                /* of her; the parent carries where it begins */
    int above, root;                                 /* pieces: the one it hangs on, or -1, and the first of all those above it, or itself */
    int depth, strip;                                /* how many are above it by the same settings; pieces of one line have the same strip */
    int down;                                        /* how many are above it in all */
    bool goes_on;                                    /* it begins where the one above ends, and does not branch off */
    const struct hangs_text *how;
    bool kept;                                       /* a line "kept-off" adds to what it is kept out of */
    double shares;                                   /* 1/s; how fast it takes on the speed of what hangs beside it (together.h); 0: not at all */
    struct bodies bodies;
    struct vec place, tip;                           /* m; where it begins, as the parent sees it, and where it ends, as it sees that itself */
    struct quat stands, leans;                       /* how it is turned as she stands; and how its parent is then, on the stage */
    struct quat rest;                                /* how it is drawn to be turned at the moment: as she stands, but for what sways (sways.h) or her thighs carry (led.h) */
    double length, thick, furthest;                  /* m, m, rad */
    double firm;                                     /* only for hair that lies on her: how firmly the settings have it, 1 for each step of the game */
    double back, sinks;                              /* 1/s: how fast it is drawn back; m/s2: how it comes down if it is higher than it is drawn to be */
    /* Only for a tight skirt, which her thighs carry (led.h); place, tip and length are then as they are at the moment: */
    bool led;
    struct vec whole;                                /* its tip, if it is as large as it was built */
    struct vec outwards, hinge;                      /* which way is away from the middle of her, and the line about which it is lifted that way; as the parent sees them */
    int with;                                        /* the piece that it lies on, and with which it is turned; -1 for all others */
    /* How it is at the moment, on the stage: */
    struct vec at, speed, goal;                      /* its end, and where that is drawn to; m, m/s */
    struct quat round, held;                         /* how it is turned, and how it would be if nothing swung */
};

/* A spot on what hangs: between some ends, by a share of each; what is left of 1 goes to where the first of them begins. */
enum { MOST_ENDS = 4 };
struct spot_on { int of, count; struct end ends[MOST_ENDS]; double lowest, *deep, down; };    /* lowest: m, over the floor; deep: m, how deep it may be in each of its bodies; down: for a tight skirt how far down its strips, of 1 */
struct side_by_side { int a, b; double far, counts; };    /* two pieces whose ends hang near each other; far: m, as she stands; counts: of 1, the more the nearer */
struct beside { int a, b; };                         /* two pieces of neighbouring strips of a skirt, equally far down */

struct hanging {
    const struct character *her;
    int count, body_count, spot_count, tie_count, pair_count;
    struct piece *pieces;
    struct body *body;
    struct spot_on *spots;
    struct beside *ties;                             /* of a tight skirt */
    struct side_by_side *pairs;                      /* of what goes together */
};

/* Only what her dance in this outfit moves by itself: what it borrows from the default outfit hangs as it does there. used: of each line "hangs", whether something hangs by it. */
/* on_her: only the long hair that lies on her, or only all else. */
bool hanging_begin(struct hanging *h, const struct character *her, struct tracks *dance, const struct dance_text *text, int dancer, bool on_her, bool *used, char why[REASON_ROOM]);
void hanging_end(struct hanging *h);
bool hanging_names(const struct character *her, const struct dance_text *text, int dancer, const char *settings);    /* whether anything of hers hangs by settings that are called so */

struct vec piece_begins(const struct piece *p, const struct vec *at, const struct quat *round);    /* at, round: of each of her bones, on the stage */
