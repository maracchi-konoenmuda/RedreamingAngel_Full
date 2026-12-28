/* card_asks.h: what can be asked of the graphics card: the one thing that our programs in C and the library in CUDA have to agree on.
 * In:     nothing
 * Out:    the questions, as functions that the library gives out in one table
 * Test:   tests/shared/test_in_body.c
 *
 * Read by C and by CUDA, which is C++. Whoever changes anything here, or in what the functions are given, counts CARD_ASKS_AS up: a library with another number
 * is not used. How to add a question: src/card/README.md. */
#pragma once
#include "both_ways.h"

enum { CARD_ASKS_AS = 1 };

/* Of places in somebody's poses: whether they are in her, and which triangle of her surface is nearest (in_body.h). One pose after another; a body and its places
 * have as many points in each. The room is the library's own, from where the card fetches things fastest. */
struct card_body;
struct card_poses { float (*body)[3], (*places)[3]; struct ahead_of *of; };

struct card_asks {
    const char *(*begin)(void);              /* NULL, or why there is no card to ask */
    const char *(*went_wrong)(void);         /* why the last function that gave back NULL did so */

    struct card_body *(*body_begin)(int points, int triangles, const int (*corners)[3], const bool *outer, int places, double within);
    struct card_poses (*body_room)(struct card_body *body, int poses);    /* to be filled in before asking; all NULL if there is none */
    const int *(*body_ask)(struct card_body *body, int poses);            /* of each place in each pose: the triangle, or -1. NULL if it did not work */
    void (*body_end)(struct card_body *body);
};

/* The one function that the library gives out, by this name. NULL if it goes by another number. */
typedef const struct card_asks *card_asks_function(int asks_as);
#define CARD_ASKS_FUNCTION "card_asks"
