/* dance_names.h: what all files in the folder of one dance share: the types of the names that a dance gives, and how a file with wishes is one stretch of it.
 * In:     dances/<name>/names.h, which gives each section and written move of that dance a word of its own by these types
 * Out:    names that the compiler knows, so that a wrong one, or one of another kind, is refused; WISHES, with which a file of wishes begins
 * Test:   tests/shared/test_whole_dance.c
 *
 *     WISHES(chorus_1)
 *     {
 *         turn(SOMEBODY, RIGHT_ARM, frames(2953, 3003), about(LEFT, 14), ease(15, 29));
 *         place(ALL, BODY, frames(2640, 2800), to(LEFT, 0.1));
 *     }
 *
 * the_dance.c has it carried out by wishes(chorus_1), in the place where that stands. */
#pragma once
#include "dance_words.h"
#include "dance_asks.h"

struct a_section { const char *name; };
struct written_move { const char *name; };
typedef struct who one_dancer;                                       /* what a dancer's name is in dance_words.h: not all, and not some, though only a program that reads it can say so */

/* What stands behind it in braces is a stretch of the dance, by a name that no other file in the folder has. */
#define WISHES(name_) static void wishes_here(void); \
    void wishes_of_##name_(struct dance_asks *asks) { takes = asks->call; takes_to = asks->to; wishes_here(); asks->no_room |= room_ended; } \
    static void wishes_here(void)
