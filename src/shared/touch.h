/* touch.h: a hand and what it touches: where the middle of its palm is, when a line "reach" of the dance's text has it there, and which way is out at the spot
 *          it touches. Carrying over puts hands there, and what keeps arms out of clothes leaves them there.
 * In:     metres; frames
 * Out:    the same
 * Test:   tests/2_carry/test_reach.c */
#pragma once
#include "bone_name.h"
#include "dance_text.h"
#include "exact.h"

/* The middle of a palm, as the hand sees it: that share of the way from wrist to knuckle, and m below that; the skin is there or up to 7 mm deeper. In all figures
 * an arm's bones lie along x, and a palm looks along y. */
static const double PALM = 0.75, PALM_DEEP = 0.018;
static const struct vec PALM_LOOKS = { 0, 1, 0 };
static inline struct vec touch_palm(struct vec knuckle) { return plus_times(times(knuckle, PALM), PALM_LOOKS, PALM_DEEP); }    /* knuckle: where a finger begins, as the hand sees it */

/* The two bones in the forearm go along with a hand that turns about it, by so much of that, as in all clips of the game. */
enum { PARTS_OF_WRIST = 2 };
static const double GO_ALONG[PARTS_OF_WRIST] = { 0.24, 0.49 };

enum { TOUCH_COMES = 20 };                           /* frames before and after in which the hand is on its way; a third of a second, as a dancer's is */
static inline double touch_there(struct frames held, int f)     /* 1 while the hand is held, 0 before it comes and after it has gone */
{
    double outside = fmax(fmax(held.first - f, f - held.last), 0);
    return eased(1 - outside / TOUCH_COMES);
}

/* Which way is out at her cheeks and her hips, as she is built; x to her right. */
static inline struct vec touch_out(enum reaches what, int side)
{
    struct vec out = what == REACHES_CHEEK ? (struct vec){ -0.85, -0.1, 0.5 } : (struct vec){ -0.95, 0, 0.3 };
    if (side == RIGHT) out.x = -out.x;
    return unit_vec(out);
}
