/* on_her.h: long hair that lies on her and on her cape, as both are drawn: the points of its own locks are kept off them.
 * In:     the pieces of the hair; her file; where all her bones are in each frame; the lines "lies-on" and "lies-on-back-of" of the dance's text
 * Out:    the ends of the pieces, moved so that the points are far enough off
 * Test:   tests/3_swing/test_hair.c */
#pragma once
#include "hanging.h"
#include "near.h"

/* A point of a lock as it is drawn: which bones carry it, and by which share it goes with the ends of which pieces. */
enum { MOST_CARRY = 4, MOST_GO = 2 * MOST_CARRY, MOST_SURFACES = 4 };
struct carries { int bone; double share; struct vec seen; };    /* seen: where the point is, as that bone sees it */
struct lock_point { int piece, carry_count, end_count; struct carries carry[MOST_CARRY]; struct end ends[MOST_GO]; };    /* piece: with which it goes most */

struct on_her {
    const struct stage *stage;
    int count, few_count, surface_count;
    struct lock_point *points, *few;                 /* all; and some of each piece, far from one another, by which it is kept off while it swings */
    struct surface surfaces[MOST_SURFACES];
};
bool on_her_begin(struct on_her *o, const struct hanging *hair, const struct stage *stage, const struct dance_text *text, int dancer, char why[REASON_ROOM]);
void on_her_end(struct on_her *o);

/* Keeps those points off: first it meets what is too near, or behind the surface; then it pushes that out, and again, as the pieces are set straight in between. */
struct keeper;
struct keeper *keeper_begin(const struct on_her *o, bool all, int cores, double off);    /* off: m; cores: on so many it looks for what is too near */
size_t keeper_hint_count(const struct keeper *k);
void keeper_hints(struct keeper *k, int *hints);             /* has it go by other hints: of each point and surface the triangle that it was nearest to, or -1 */
void keeper_meet(struct keeper *k, int f, int next, double part, const struct vec *at, const struct quat *round);    /* so far on the way from a frame to the next */
void keeper_again(struct keeper *k, const struct vec *at, const struct quat *round);
bool keeper_push(struct keeper *k, struct hanging *hair);    /* false if nothing was to be moved */
void keeper_end(struct keeper *k);
