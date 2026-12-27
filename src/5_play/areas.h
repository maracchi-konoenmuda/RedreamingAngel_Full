/* areas.h: where in the window the rehearsal video and the dance lie.
 * In:     the window's size, the timeline's upper edge, and whether the video is shown
 * Out:    a place for each, and how the dance's picture is seen
 * Test:   tests/5_play/test_video.c */
#pragma once
#include "camera.h"
#include "words.h"

struct area { int left, top, width, height; };    /* pixels, from the window's upper left */

/* Without the video the dance fills the window. With it, video and dance have half of it each; the video's area is empty if there is no room for it. */
struct areas { struct area video, dance; };
struct areas areas_of(struct window_size window);

/* The size of the dance's picture. Its height is that of the window, and beside the video it is higher than wide: there the camera's
 * view reaches over the height that a picture as wide would have in the video's shape. So as much of the stage is seen sideways as before. */
struct picture_size areas_picture(struct areas areas);
struct picture_size areas_picture_in(struct window_size window);    /* the same, for one who needs only that */
