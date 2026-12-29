/* calmest_way.h: finds the calmest way between walls: without ripples, still where it can be, and as smooth as there is room for.
 * In:     a way of so many numbers a frame, and round which spots and how far from them it may go
 * Out:    the calmest one
 * Test:   tests/2_change/test_change_steady.c */
#pragma once

/* One wall goes round a spot of its own in each frame. For each number of each frame: where its middle is, and one over how far from there the way may go; 0 if this wall does not hold that number.
 * What all numbers of a frame are off, each as a share of how far it may go, is together less than 1, as inside of a ball. */
struct wall { double *middle, *narrow; };

/* way: frame by frame, so many numbers each, inside of all walls; overwritten. It should be measured so that 1 is about as far as it may go. */
void calmest_way(double *way, int frames, int numbers, const struct wall *walls, int count);
