/* even.h: evens out what shakes from picture to picture, and reads between the pictures.
 * In:     a row of numbers, one for each picture or frame
 * Out:    the row evened out, or one number, or the next stretch of a row
 * Test:   tests/6_check/test_check.c */
#pragma once
#include <stdbool.h>

/* Rows of so many numbers for each picture, each column by itself: of each number the mean of those up to reach before and after it. weights: 2 reach + 1 of them, for
 * the first to the last of these; they need not come to 1. Beyond both ends a row goes on as in a mirror; if held, as its last one is. */
void even_by(const double *rows, int count, int each, const double *weights, int reach, bool held, double *to);
void even_columns(const double *rows, int count, int each, double width, bool held, double *to);    /* by a bell curve, as even_softly */

/* The same by a curve that lets all slow movement through as it is, where the bell curve takes a little of it, and then takes quick shaking the more steeply. Of width 1.3 it takes about as
 * much shaking as the bell of 1, and leaves a sudden stop sharper. Where a row jumps, it goes 4 % of the jump too far before it settles. */
void even_gently(const double *rows, int count, int each, double width, bool held, double *to);

/* Beyond both ends the row goes on as in a mirror. */
void even_softly(const double *row, int count, double width, double *to);    /* by its neighbours, less and less the further away; width: in pictures, the sigma of a bell curve */
void even_shakes(const double *row, int count, int near_by, double *to);     /* the middle one of so many, an odd number: what is wrong in one picture alone goes */

void largest_near(const double *row, int count, int near_by, double *to);    /* of so many, an odd number */

double middle_of(const double *row, int count);                              /* as many are larger as are smaller; the mean of the two middle ones if count is even */
double share_below(float *row, int count, double share);                     /* what such a share of them is not above. Sorts the row */
double share_of(const double *row, int count, double share);                    /* the same, and leaves the row as it is */
double between(double at, const double *places, const double *values, int count);    /* on the straight line between two; beyond the first and last it stays */
double at_picture(const double *row, int count, double picture);             /* the same of a row of pictures, counted from 0 */

/* A stretch in which something is so. Begin with an empty run; false if there is no further one. */
struct run { int first, after; };
bool next_run(const bool *there, int count, struct run *run);
