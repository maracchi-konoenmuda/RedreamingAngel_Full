/* lies.h: where the camera was when a picture was filmed, by where the spots of the room are in it.
 * In:     the spots, how far away each is, and where each was found; where the camera was in the pictures before and after
 * Out:    where it was and how it was turned, against the picture on which the room was measured; and how sure that is
 * Test:   tests/1_camera/test_camera.c */
#pragma once
#include "camera_moves.h"
#include "corners.h"

enum { OF_CAMERA = 6 };                        /* numbers: turned about its axes to the right, down and away, radians; gone along them, m */
struct place_of_camera {
    double is[OF_CAMERA];
    int found;                                 /* spots that were found and agree */
    double rest;                               /* pixels: half of the spots lie nearer than that to where they have to be, across their edges */
    double ahead;                              /* m: where on the floor what seemed to lie 3 m ahead lies by this place */
    double unsure;                             /* m: how much further or nearer a spot on the floor may be that seems to lie 3 m ahead; one time in three it is more */
};
struct spots_found { double (*at)[2]; bool *is; };    /* of each corner */

void lies_expected(const struct room *room, const struct corner *corners, int count, const double camera[OF_CAMERA], double (*at)[2]);

/* like: where it was nearly, from which it is sought. to: NULL, or where it was in the pictures beside this one, to which it is held softly. */
void lies_find(const struct room *room, const struct corner *corners, int count, const struct spots_found *found, const double like[OF_CAMERA], const double *to, double far_off, struct place_of_camera *place);
double lies_off(const struct corner *corner, const double expected[2], const double found[2]);    /* pixels, across its edge */
struct camera_line lies_line(const struct room *room, const struct place_of_camera *place, int frame);
