/* view.h: the studio, our stage and the picture of the rehearsal video, and what takes a place from one to another.
 * In:     the studio's camera, how its floor lies on our stage by the dance's text, and places
 * Out:    places in the studio: m, x to the right of the picture, y up from the floor, z away from the camera; and pixels
 * Test:   tests/6_check/test_place.c */
#pragma once
#include "camera_moves.h"
#include "dance_text.h"
#include "exact.h"
#include "studio.h"

struct vec view_from_camera(const struct studio *studio, const double seen[3]);    /* seen: m, as the camera has it */
struct vec view_from_stage(const struct dance_text *text, struct vector on_stage);
bool view_in_picture(const struct studio *studio, struct vec place, double at[2]);    /* false if it is not before the camera; at: pixels */

bool view_in_video(const struct view *view, struct vec place, double at[2]);         /* the same by a camera that has moved */

/* Which way somebody faces, by a joint on the left and one on the right: degrees from above, 0 to the camera, 90 to the right of the picture, -90 to its left. */
double view_faces(struct vec left, struct vec right);
