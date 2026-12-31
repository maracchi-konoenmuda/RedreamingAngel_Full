/* screenshot.h: saves what is seen as a .png, and says what stands in its corner.
 * In:     the moment of the dance, the camera, and the picture's pixels
 * Out:    a file with a name of its own, or in plain words why there is none
 * Test:   tests/5_play/test_screenshot.c */
#pragma once
#include "camera.h"
#include "dance_text.h"
#include <windows.h>

enum { ABOUT_ROOM = 512, SAID_ROOM = 1024 };    /* letters, with the closing 0 */

/* Makes an empty file under the first name that is still free: it tells dance, time and section. The folder has to be there. kind: what stands behind the dot. Gives back 0, or what Windows says is wrong. */
DWORD screenshot_take_a_name(const wchar_t *folder, const struct dance_text *text, double at, const wchar_t *kind, wchar_t name[MAX_PATH], wchar_t path[MAX_PATH]);

/* Six lines: the dance, time and frame, section, bar and beat, and the camera's place and what it looks at, in the numbers of the stage. */
void screenshot_about(const struct dance_text *text, double at, const struct camera *camera, wchar_t about[ABOUT_ROOM]);

/* The folder is made if it is not there. The name tells dance, time and section; a file that is there is never written over.
 * pixels: red, green, blue and one more byte; the top row first, each row_bytes long. said: what happened, for the window. */
bool screenshot_save(const wchar_t *folder, const struct dance_text *text, double at, const unsigned char *pixels, int width, int height, UINT row_bytes,
                     wchar_t said[SAID_ROOM]);
