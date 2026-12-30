/* camera.h: the free camera. It looks at a point, from a direction and a distance.
 * In:     how far the mouse or a key moves it
 * Out:    where its eye is and which way it looks
 * Test:   tests/5_play/test_free_camera.c
 *
 * The stage is in metres, y up, left-handed as in the game. The audience is at +z and sees +x at its left. */
#pragma once
#include "layout.h"
#include <stdbool.h>

struct camera {
    float target[3];
    float turn, tilt;    /* radians; turn 0 is the audience's side, tilt 90 degrees looks straight down */
    float distance;
    float narrower;          /* so many times as narrow a view as CAMERA_VIEW_DEGREES. In this and the next two 0 is as ever: the free camera has none of them */
    float roll;              /* radians; above 0 the picture's upper edge leans to the right */
    float nothing_before;    /* m; how near to the eye something may be and still be drawn */
};

/* Of a picture, in pixels. The camera's view reaches over view_height, in the middle; above and below it goes on at the same scale. */
struct picture_size { int width, height, view_height; };

struct camera_view { float eye[3], right[3], up[3], forward[3]; };

extern const struct camera CAMERA_START;
extern const float CAMERA_VIEW_DEGREES;    /* over the height that belongs to the view */

struct camera_view camera_look(const struct camera *camera);
struct camera_values camera_values(const struct camera *camera, struct picture_size picture);    /* what camera.hlsli takes; own_0 to own_3 are 0 */
/* From where to where in metres, how high a view in degrees, and by how many degrees it is rolled. */
void camera_set(struct camera *camera, const float eye[3], const float target[3], float degrees, float roll);
float camera_half_height(void);            /* half the view's height, 1 m before the eye, in metres; of a camera that is not narrower */
float camera_degrees(const struct camera *camera, struct picture_size picture);    /* from the top of the picture to its bottom */

/* Where a place on the stage lies in a picture, in pixels, and how many pixels a metre takes there. False if it is not in it. */
struct camera_spot { float x, y, metre; };
bool camera_sees(const struct camera *camera, const float place[3], struct picture_size picture, struct camera_spot *spot);

void camera_turn(struct camera *camera, float pixels_right, float pixels_down);
void camera_slide(struct camera *camera, float pixels_right, float pixels_down, int view_height);    /* in pixels, as in picture_size */
void camera_closer(struct camera *camera, float notches);
void camera_go(struct camera *camera, float right, float up, float forward);    /* metres, level with the floor */
