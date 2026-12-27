/* even.h: evens out what shakes from picture to picture, and reads between the pictures.
 * In:     a row of numbers, one for each picture or frame
 * Out:    the row evened out, or one number, or the next stretch of a row
 * Test:   tests/6_check/test_check.c */
#pragma once
#include <stdbool.h>

/* Beyond both ends the row goes on as in a mirror. */
void even_softly(const double *row, int count, double width, double *to);    /* by its neighbours, less and less the further away; width: in pictures, the sigma of a bell curve */
void even_shakes(const double *row, int count, int near_by, double *to);     /* the middle one of so many, an odd number: what is wrong in one picture alone goes */

void largest_near(const double *row, int count, int near_by, double *to);    /* of so many, an odd number */

double middle_of(const double *row, int count);                              /* as many are larger as are smaller; the mean of the two middle ones if count is even */
double share_below(float *row, int count, double share);                     /* what such a share of them is not above. Sorts the row */
double between(double at, const double *places, const double *values, int count);    /* on the straight line between two; beyond the first and last it stays */
double at_picture(const double *row, int count, double picture);             /* the same of a row of pictures, counted from 0 */

/* A stretch in which something is so. Begin with an empty run; false if there is no further one. */
struct run { int first, after; };
bool next_run(const bool *there, int count, struct run *run);
