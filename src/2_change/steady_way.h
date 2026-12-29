/* steady_way.h: steadies one way: finds how far it may go elsewhere in each frame, and has it go the calmest way in that room.
 * In:     a way of so many numbers a frame, and how far it may go elsewhere; and on which leashes it goes, as hips do that hang over feet which stand
 * Out:    the calmest way: ripples are gone, and swings that are larger than these go as far as they did
 * Test:   tests/2_change/test_change_steady.c */
#pragma once
#include "exact.h"
#include "calmest_way.h"

struct leash { struct vec *at; double *is_long; };    /* of each frame: no further than so far from there, m. For a way of places */

/* way: frame by frame, so many numbers each; overwritten. within: how long the difference of all numbers of a frame may be at most, more than 0. level: for a way of places, how high it is stays all but as it was. known: as calmest_way has it. */
enum { A_PLACE = 3, A_TURN = 4, MOST_LEASHES = 2 };         /* numbers */
void steady_way(double *way, int frames, int numbers, double within, const struct leash *leashes, int leash_count, bool level, struct known_way *known);

/* Where a way turns that goes on by at least so much before it turns again, by the first of so many numbers of a frame; also where it begins to go and where it ends. turns: room for all frames. Gives back how many. */
int find_turns(const double *way, int frames, int numbers, double least, int *turns);
