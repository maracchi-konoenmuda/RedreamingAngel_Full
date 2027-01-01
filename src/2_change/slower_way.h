/* slower_way.h: finds, next to a way that goes too fast or sets off and stops too suddenly, the nearest one that does not.
 * In:     a way of so many numbers a frame, and how far it may go in a frame at most
 * Out:    the nearest way within that, and within what follows from it for how suddenly it may set off and stop
 * Test:   tests/2_change/test_change_soft_hands.c */
#pragma once

/* way: frame by frame, so many numbers each; overwritten. most: how far all numbers of a frame together may go until the next one. What keeps to all bounds already stays. Its first and last three frames stay in any case. */
void slower_way(double *way, int frames, int numbers, double most);
