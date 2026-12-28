/* camera_moves.h: how the camera of the rehearsal video moved, and what was read through it as if it had stood still.
 * In:     the file that src/1_camera writes beside the studio's own: camera-moves.txt beside camera.json. Lines that begin with # say what it is; of the others the first seven
 *         numbers count: a frame of the video; how far the camera is to the right, up and ahead of where the studio's file has it, in cm; and how it is turned from there,
 *         in degrees about its own axes to the right, down and away. Between two lines it goes evenly
 * Out:    where on the studio's floor a spot of any picture is; a reading as the camera would have seen it if it had never moved
 * Test:   tests/2_carry/test_camera_moves.c */
#pragma once
#include "exact.h"
#include "seen.h"
#include "studio.h"

struct camera_line { int frame; struct vec at, turned; };    /* m along the studio's axes; radians, as line_of has a turn */
struct camera_moves { struct camera_line *lines; int count; };    /* count 0: there is no such file, and it stands still */

bool camera_moves_open(const wchar_t *studio_path, struct camera_moves *moves, char why[REASON_ROOM]);    /* false only if there is a file that cannot be used */
void camera_moves_free(struct camera_moves *moves);

struct view { struct studio studio; struct vec at; struct quat turned; };    /* the camera at one moment; at: m, against where it stood; studio.height has that in it */
struct view camera_view(const struct camera_moves *moves, const struct studio *still, double frame);
struct vec view_place(const struct view *view, struct vec seen);    /* what the camera sees there, on the studio's axes, y up from the floor */
void view_floor(const struct view *view, double x, double y, double over_floor, double *floor_x, double *floor_z);    /* as studio_floor */

void seen_as_still(struct seen *seen, const struct studio *still, const struct camera_moves *moves);
