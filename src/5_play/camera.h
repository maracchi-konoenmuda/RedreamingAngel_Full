/* camera.h: the free camera. It looks at a point, from a direction and a distance.
 * In:     how far the mouse or a key moves it
 * Out:    where its eye is and which way it looks
 * Test:   tests/5_play/test_camera.c
 *
 * The stage is in metres, y up, left-handed as in the game. The audience is at +z and sees +x at its left. */
#pragma once
#include "layout.h"
#include <stdbool.h>

struct camera {
    float target[3];
    float turn, tilt;    /* radians; turn 0 is the audience's side, tilt 90 degrees looks straight down */
    float distance;
};

struct camera_view { float eye[3], right[3], up[3], forward[3]; };

extern const struct camera CAMERA_START;
extern const float CAMERA_VIEW_DEGREES;    /* from the top of the picture to its bottom */

struct camera_view camera_look(const struct camera *camera);
struct camera_values camera_values(const struct camera *camera, float width_by_height);    /* what camera.hlsli takes; own_0 to own_3 are 0 */
float camera_half_height(void);            /* half the picture's height, 1 m before the eye, in metres */

/* Where a place on the stage lies in a picture of that size, in pixels, and how many pixels a metre takes there. False if it is not in it. */
struct camera_spot { float x, y, metre; };
bool camera_sees(const struct camera *camera, const float place[3], int width, int height, struct camera_spot *spot);

void camera_turn(struct camera *camera, float pixels_right, float pixels_down);
void camera_slide(struct camera *camera, float pixels_right, float pixels_down, int picture_height);
void camera_closer(struct camera *camera, float notches);
void camera_go(struct camera *camera, float right, float up, float forward);    /* metres, level with the floor */
