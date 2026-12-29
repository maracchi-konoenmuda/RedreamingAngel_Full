/* calmest_way.h: finds the calmest way between walls: without ripples, still where it can be, and as smooth as there is room for.
 * In:     a way of so many numbers a frame, and round which spots and how far from them it may go
 * Out:    the calmest one
 * Test:   tests/2_change/test_change_steady.c */
#pragma once
#include <stdbool.h>

/* One wall goes round a spot of its own in each frame. For each number of each frame: where its middle is, and one over how far from there the way may go; 0 if this wall does not hold that number.
 * What all numbers of a frame are off, each as a share of how far it may go, is together less than 1, as inside of a ball. */
struct wall { double *middle, *narrow; };

/* A way as it was worked out the last time, for a program that stays open: all 0 at first. There is only one calmest way between the same walls, so that only where a wall is another one, and as far around as that is felt,
 * it has to be looked for again. What is known never makes the way another one, but quicker to find. */
enum { MOST_WALLS = 4 };
struct known_way { int frames, numbers, count; struct wall walls[MOST_WALLS]; double *way; };
struct known_ways { int count; struct known_way *of; };    /* of a line of the text: one for each way that it has to find */
void known_ways_room(struct known_ways *k, int count);     /* has room for so many, and keeps what is there if it is as many */
void known_ways_free(struct known_ways *k);

/* way: frame by frame, so many numbers each, inside of all walls; overwritten. It should be measured so that 1 is about as far as it may go. known: NULL, or what is known of it; it gets what is found. */
void calmest_way(double *way, int frames, int numbers, const struct wall *walls, int count, struct known_way *known);
