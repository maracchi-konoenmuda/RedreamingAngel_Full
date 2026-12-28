/* weighed.h: what is known of dancers who are given their weight, and what is looked for: laid out alike for C and for the graphics card.
 * In:     nothing
 * Out:    the things that weighed_pose.h, weighed_pulls.h and weighed_solve.h work with
 * Test:   tests/2_weigh/test_weigh.c
 *
 * What is looked for are NUMBERS numbers for each dancer in each frame: by how much her hips go elsewhere (m, in the room), and how each of her WEIGHED_BONES bones is
 * turned further, as the bone before it sees that. A turn is written as a line: about it, and as long as twice the tangent of half its angle, so that it takes only
 * + - * / and roots, and 0 is no turn at all. So where nothing pulls, what comes out is 0, and she stays bit by bit.
 *
 * Read by C and by CUDA, which is C++. All of it is in doubles. */
#pragma once
#include "both_ways.h"

/* Her body's own bones: a parent before its children. From W_CLAVICLE on there is one on each side; those of the right follow. */
enum weighed_bone { W_HIPS, W_SPINE, W_SPINE1, W_SPINE2, W_NECK, W_HEAD, W_CLAVICLE, W_UPPER_ARM, W_FOREARM, W_HAND, W_THIGH, W_CALF, W_FOOT, W_TOE,
                    W_OF_A_SIDE = W_TOE + 1 - W_CLAVICLE, WEIGHED_BONES = W_CLAVICLE + 2 * W_OF_A_SIDE };
#define W_ON_SIDE(bone, side) ((bone) + (side) * W_OF_A_SIDE)
enum { NUMBERS = 3 * (1 + WEIGHED_BONES), W_SIDES = 2 };

enum {
    W_POINTS = 16,               /* places on her whose way through the room is looked at: how fast, and how suddenly it changes */
    W_MIDDLES = 3,               /* the first of these: hips, chest and head */
    W_SOLES = 16,                /* places under her shoes that carry her, half of them under each */
    W_EDGES = 60,                /* places on her shoes, half of them on each, that come down first as a foot tilts: tips, heels and sides */
    W_ROUNDS = 24,               /* round pieces that her body is taken for */
    W_PAIRS = 160,               /* of these, which two of her own may not go through each other */
    W_WAYS = 16,                 /* over the floor, evenly round: so far she can lean each way */
    W_TIES = 4,                  /* places of hers that are held to another place, in one frame */
    W_KEPT = 6,                  /* pairs of which it is told on which side one is of the other, in one frame */
    MOST_PUSHES = 104,           /* on one dancer in one frame */
    W_WHOLE = 4,                 /* pulls on all of her weight in one frame */
    W_NEAR = 6,                  /* of a number in a frame, the one before and the one behind it: which two have to do with each other */
    W_HALF = 64,                 /* frames; the guess is worked out for twice as many at a time, and each frame is in two of these stretches */
    W_SUMS = 128,                /* so many frames are summed up at a time, and then these sums */
};

/* What is wrong, by the kinds in which it is told. */
enum weighed_fault { W_SLIDES, W_IN_FLOOR, W_LEAPS, W_TOO_FAST, W_FALLS, W_FLIES, W_THROUGH, W_BENT, W_FLOATS, W_FAULTS };

struct w_place { int bone; struct vec at; };                 /* on a bone, as that bone sees it */
struct w_round { int bone; struct vec from, to; double thick; };    /* all that is no further than thick from the line between these two */
struct w_pair { int one, other; double may; };               /* which two round pieces; m, so deep they may be in each other */

struct w_edge { struct vec on_foot, on_toes; double toes; };  /* a place on a shoe, as each of the two bones that carry it sees it; and the share that her toes carry, of 1 */

/* How one of them is built, and what her body can. */
struct w_figure {
    int parent[WEIGHED_BONES];
    double weight[WEIGHED_BONES], below[WEIGHED_BONES];      /* shares of 1: of each bone; and with all that hangs on it */
    struct vec middle[WEIGHED_BONES];                        /* of its weight, as the bone sees it */
    struct w_place points[W_POINTS], soles[W_SOLES], nose;
    struct w_edge edges[W_EDGES];
    double most_changed[W_POINTS], most_fast[W_POINTS];      /* m, from one frame to the next */
    int round_count, pair_count;
    struct w_round rounds[W_ROUNDS];
    struct w_pair pairs[W_PAIRS];
    double stays[NUMBERS], evens[NUMBERS];                   /* how firmly each number stays 0, and stays even in time: 1 over what counts as much as any other fault does */
    struct quat straight[WEIGHED_BONES];                     /* the middle of how a joint is turned in all that she does */
    struct vec least[WEIGHED_BONES], most[WEIGHED_BONES];    /* so far from there it goes: as twice the first three numbers of the turn, about the bone's own axes */
};

struct w_tie { int bone, other_her, other_bone; struct vec at, there; double firm; };    /* a place on a bone, and the place on another bone, hers or another dancer's, where it stays */
struct w_kept { int pair; struct vec way; };                 /* the way out of the other for the one of that pair */

/* What is known of her in one frame. */
struct w_given {
    bool is_free;                                            /* false: she stays as she is there */
    double falls;                                            /* m/s2; so she falls in the air, at the most as a stone does; 0 while the floor carries her */
    struct vec place[WEIGHED_BONES];                         /* as the bone before it sees it; of the hips in the room */
    struct quat turn[WEIGHED_BONES];
    double floats;                                           /* m; so far she has to come down to stand on the floor, over which she only floats; 0 if she does not */
    int stand[W_SIDES];                                      /* which of the stands each foot is in; -1 if it is in none */
    struct vec ball[W_SIDES], heel[W_SIDES];                 /* m, in the room, of a foot that stands: where its ball belongs, and from there to its ankle */
    double lift[W_SIDES];                                    /* m; so high the soles of a foot on its way have to be at least */
    double leans[W_WAYS];                                    /* m; how far along each way over the floor her feet can carry her weight in this frame */
    double gives;                                            /* from 0 to 1: how much of being even is left where she jerked before */
    struct vec looks;                                        /* m, in the room: from her head to her nose */
    int tie_count, kept_count;
    struct w_tie ties[W_TIES];
    struct w_kept kept[W_KEPT];
};
struct w_stand { int her, side, first, after; };             /* one foot on one spot */

/* What counts as wrong: from where on a frame is looked at, or, once it is, how far it is brought back. */
struct w_limits {
    double slides, in_floor, falls, flies, pushed, through, bent;    /* m; m; m; m from one frame to the next, off the way of what flies; the same, that feet on the floor can push her aside; m; radians or so */
    double changed, fast;                                    /* of what each place may */
    double floats;                                           /* m; so high the lowest corner of her soles may be over the floor, unless she jumps */
};
/* How firmly each kind pulls: 1 over what counts as much as any other fault does. */
struct w_firm { double spot, heel, floor, changed, fast, falls, flies, through, bent, tie, looks; };

/* ---- What is worked out in each round ---- */

struct w_pose {
    struct vec at[WEIGHED_BONES], held[WEIGHED_BONES], middle;    /* held: of all that hangs on a bone, with itself, the weight times where its middle is */
    struct quat round[WEIGHED_BONES], above[WEIGHED_BONES];  /* above: how the bone before it is turned, in which its own turn is seen */
    struct vec points[W_POINTS];
};
struct w_push { int bone, other_her, other_bone; struct vec at, there, way; double off, firm, counts; };    /* one place is pushed along a way against another, or against the room if other_her is -1; off: by how much it is wrong, times firm; counts: the share of it that is hers to tell */
struct w_pull { struct vec way; double before, now, next, off, firm; };                        /* on a point: a sum of where it is in three frames */
struct w_whole { struct vec before, now, next; double off, firm; };                            /* the same of the middle of all of her weight */
struct w_pulls {
    int push_count;
    struct w_push pushes[MOST_PUSHES];
    struct w_pull changed[W_POINTS], fast[W_POINTS];
    struct w_whole whole[W_WHOLE];
    double bent[WEIGHED_BONES][6], bends[WEIGHED_BONES][3];  /* of joints at their limit: how firmly they are held about each two ways, and by how much that turns them back */
    double wrong[W_FAULTS];                                  /* by how much more than its limit, at the most; as its limit is told */
};
struct w_goes {                                              /* how all of that goes if the numbers go so */
    struct vec goes[WEIGHED_BONES], spins[WEIGHED_BONES], middle, points[W_POINTS];
    double changed[W_POINTS], fast[W_POINTS], whole[W_WHOLE], pushes[MOST_PUSHES];
};
struct w_near { double of[NUMBERS][W_NEAR]; };               /* before-before, before-now, before-next, now-now, now-next, next-next */
struct w_band { double of[NUMBERS][3]; };                    /* the same solved: what is divided by, and by how much the one and two before count */

enum w_scalar { W_WAS, W_IS, W_LEFT, W_PUSHED, W_STEP, W_ON, W_LEFT_BEFORE, W_SCALARS };

/* All of it. One dancer after another, and of each one frame after another; both from the first on. */
struct weighed {
    int dancers, frames, stand_count;
    bool sees_all;                                           /* also what is wrong where nobody may change */
    double frame;                                            /* s */
    struct w_limits limits;
    struct w_firm firm;
    struct vec ways[W_WAYS];                                 /* over the floor, each 1 long */
    const struct w_figure *figures;
    const struct w_given *given;
    const struct w_stand *stands;
    struct vec *spots;                                       /* of each stand: by how much it is elsewhere than it was */
    double *is, *was, *step, *left, *guess, *along, *pushed;  /* NUMBERS for each: what is looked for; before the step that is tried; and five for working the step out */
    struct w_pose *poses;
    struct w_pulls *pulls;
    struct w_goes *goes;
    struct w_near *nears;
    struct w_band *bands;                                    /* two for each frame, one after the other: of the two stretches that it is in */
    double *halves;                                          /* the same: what each of the two adds to the guess */
    double *parts, *sums, *scalars;                          /* what is summed up: of each frame, of each W_SUMS of them, and of all */
};

BOTH_WAYS int w_all(const struct weighed *w) { return w->dancers * w->frames; }
BOTH_WAYS int w_frame(const struct weighed *w, int i) { return i % w->frames; }
BOTH_WAYS bool w_is_there(const struct weighed *w, int i, int off)    /* whether she has a frame that much further on */
{
    int f = i % w->frames + off;
    return f >= 0 && f < w->frames;
}
