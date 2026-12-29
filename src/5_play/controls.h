/* controls.h: what the one at the window does with keys and mouse.
 * In:     the window's messages of keys and mouse
 * Out:    where the camera is, what is hidden, and the dance told where to go on, and who is driven where
 * Test:   tests/5_play/test_review.c */
#pragma once
#include "camera.h"
#include "dance_text.h"
#include <windows.h>

void controls_start(const struct dance_text *text);
bool controls_message(HWND window, UINT message, WPARAM w, LPARAM l);    /* false: it still is for Windows to see to */
void controls_pass(double seconds);          /* moves the camera, and drives who is chosen, by the keys that are held */

const struct camera *controls_camera(void);
void controls_lens(const float lens[8]);     /* a film's camera from now on: eye, target, height of the view and roll in degrees */
void controls_shift(float right, float up, float focus);    /* the same from another point of its lens, in metres from the middle; what is so far away stays where it is in the picture */
bool controls_bare(void);                    /* only the stage and the dancers are to be shown, without any marking or writing */
const POINT *controls_mouse(void);           /* NULL while nothing under it is to be told of */
