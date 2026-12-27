/* areas.c: works out where in the window the rehearsal video and the dance lie.
 * In:     the window's size, the timeline's upper edge, and whether the video is shown
 * Out:    a place for each
 * Test:   tests/5_play/test_video.c */
#include "areas.h"
#include "timeline.h"
#include "video.h"

enum { SHAPE_WIDE = 16, SHAPE_HIGH = 9 };    /* of the picture that the camera's view belongs to, beside the video */

/* As large as fits into the left half above the timeline; at the middle of the window's height, unless the timeline lies there.
 * The timeline has its place also while the markings are hidden, or the video would jump with every H. */
static struct area video_area(struct window_size window, int half, struct area shape)
{
    int room = max(0, min(timeline_top(window), window.height));
    double times = min((double)half / shape.width, (double)room / shape.height);
    struct area a = { .width = min((int)(shape.width * times + 0.5), half), .height = min((int)(shape.height * times + 0.5), room) };
    if (a.width < 1 || a.height < 1) return (struct area){ 0 };
    a.left = (half - a.width) / 2;
    a.top = min((window.height - a.height) / 2, room - a.height);
    return a;
}

struct areas areas_of(struct window_size window)
{
    struct area shape = { 0 };
    int half = window.width / 2;
    if (!video_beside(&shape.width, &shape.height) || half < 1) return (struct areas){ .dance = { 0, 0, window.width, window.height } };
    return (struct areas){ .video = video_area(window, half, shape), .dance = { half, 0, window.width - half, window.height } };
}

struct picture_size areas_picture(struct areas areas)
{
    struct area a = areas.dance;
    int as_video = a.left ? max(1, a.width * SHAPE_HIGH / SHAPE_WIDE) : a.height;
    return (struct picture_size){ a.width, a.height, min(as_video, a.height) };
}

struct picture_size areas_picture_in(struct window_size window) { return areas_picture(areas_of(window)); }
