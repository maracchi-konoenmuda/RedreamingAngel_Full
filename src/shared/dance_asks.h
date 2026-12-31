/* dance_asks.h: what a program hands to the library with a whole dance, and what it gets back beside all that is said.
 * In:     whom to tell what the_dance.c says, and whom its wishes
 * Out:    how that is laid out. Every file in a dance's folder is compiled with it, and so are the programs
 * Test:   tests/shared/test_whole_dance.c */
#pragma once
#include "dance_call.h"

struct told;                                                         /* one thing that is said, dance_told.h */
typedef void takes_told(void *to, const struct told *told);
struct dance_asks { void *to; takes_told *told; takes_call *call; int form_of_calls, no_room; };    /* told: NULL if only the form is asked for. no_room: there was none for all that a call was told */
typedef int whole_dance_says(struct dance_asks *asks);                /* gives out all that the dance says, from top to bottom, and then FORM_OF_TOLD */
#define WHOLE_DANCE_SAYS "the_whole_dance_says"                        /* what this function is called in the library */
