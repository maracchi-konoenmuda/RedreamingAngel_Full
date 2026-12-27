/* even.h: evens out what shakes from picture to picture, and reads between the pictures.
 * In:     a row of numbers, one for each picture. Beyond both ends it goes on as in a mirror
 * Out:    as many
 * Test:   tests/6_check/test_check.c */
#pragma once

void even_softly(const double *row, int count, double width, double *to);    /* by its neighbours, less and less the further away; width: in pictures, the sigma of a bell curve */
void even_shakes(const double *row, int count, int near_by, double *to);     /* the middle one of so many, an odd number: what is wrong in one picture alone goes */
void largest_near(const double *row, int count, int near_by, double *to);    /* of so many, an odd number */

double middle_of(const double *row, int count);                              /* as many are larger as are smaller; the mean of the two middle ones if count is even */
double share_below(float *row, int count, double share);                     /* what such a share of them is not above. Sorts the row */
double between(double at, const double *places, const double *values, int count);    /* on the straight line between two; beyond the first and last it stays */
double at_picture(const double *row, int count, double picture);             /* the same of a row of pictures, counted from 0 */
