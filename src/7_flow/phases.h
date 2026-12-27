/* phases.h: how the body goes from one key pose to the next: what leads, and wind-back, tame, tsume, breakdown and settle.
 * In:     how she goes in a stretch of her dance, and a move in it
 * Out:    the phases of the move, and how much later than the lead each part begins
 * Test:   tests/7_flow/test_flow.c */
#pragma once
#include "rows.h"

struct cell {                        /* of a part of the body */
    int begins;                      /* in which frame of the timeline it speeds up, by the side that does so first; NO_FRAME if it hardly moves */
    int side, last_side;             /* the one that begins first, and the one that begins last */
    int last_begins;                 /* when that one does */
    int ends, last_ends;             /* when the first and the last of both sides have slowed down again */
    bool leads;                      /* it begins first, or so soon after the first that nobody sees which it was */
    double fast;                     /* the most, legs a second */
};
enum plants { NEVER_PLANTED, PLANTED_ALL_THROUGH, PLANTED_FROM, PLANTED_UNTIL };
struct planted { enum plants is; int frame; };
struct way_off { int part, side, frame; double much; };    /* frame: NO_FRAME if there is nothing of the kind */

struct phases {
    struct cell parts[BODY_PARTS];
    enum body_part lead, last;       /* the first in the list of those that lead, and the part that begins last */
    int lead_at, last_at, last_side; /* the first two are NO_FRAME if nothing moves */
    struct way_off wind_back;        /* much: which share of its way it goes the other way first */
    int tame;                        /* frames before the tsume; 0 if there is none */
    struct frames tsume;             /* first is NO_FRAME if nothing moves */
    bool is_tsume_clear;             /* not if she is as fast all through the move */
    double fast;                     /* the whole body at its fastest, legs a second */
    struct way_off breakdown;        /* much: how far a part is from the straight way between both key poses, legs */
    int key_pose;                    /* where she is slowest at the end of the move, or NO_FRAME if she does not slow down there */
    struct frames quiet;             /* the moving hold round that key pose; first is NO_FRAME if there is none */
    struct planted feet[SIDES];
    bool is_cardboard, is_dominoes;  /* patterns of faults, by the names of GLOSSARY.md */
};

void phases_take(const struct rows *rows, struct frames move, double beat, struct phases *phases);    /* beat: in frames */
/* Whether the written frame is that of the key pose: between the end of the tsume and where she is slowest she settles into it, and any frame of that may be meant. */
bool agrees_on_key_pose(const struct phases *phases, int frame, double beat);
bool agrees_on_hold(const struct phases *phases, int held, double beat);
int settle_of(const struct phases *phases);    /* frames from the end of the tsume to the key pose; NO_FRAME if there is no such pose */
