/* test_free_camera.c: turns, moves and brings closer the free camera, and sends it back to where it began.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

static double apart(const double *a, const double *b)
{
    return sqrt((a[0] - b[0]) * (a[0] - b[0]) + (a[1] - b[1]) * (a[1] - b[1]) + (a[2] - b[2]) * (a[2] - b[2]));
}
static int near_to(double a, double b) { return fabs(a - b) < 0.002; }

static int floor_begins(const struct picture *p, int x)    /* the first row from above that is the floor's and not the dark behind it */
{
    int y = 1;
    while (y < p->height && pixel(p, x, y)[1] < pixel(p, p->width / 2, 0)[1] + 8) y++;
    return y;
}

/* A script puts the camera anywhere, with any height of its view, and rolled. */
static void by_lens(const wchar_t *data)
{
    show("camera-lens", data, "0 key H\n0 lens 2 3 -6 -1 0.5 1 60 0\n0 write\n0 picture level\n0 lens 2 3 -6 -1 0.5 1 60 180\n0 picture over\n"
                              "0 lens 0 2 9 0 2 0 60 20\n0 picture leans\n0 lens 0 9 0.001 0 0 0 60 0\n0 write\n0 drag right 100 50\n0 write\n0 key Home\n0 write\n");
    struct seen_camera put = camera_written(0), above = camera_written(1), slid = camera_written(2), home = camera_written(3);
    check(apart(put.eye, (double[]){ 2, 3, -6 }) < 0.002 && apart(put.target, (double[]){ -1, 0.5, 1 }) < 0.002 && near_to(put.view, 60), "the camera is where the script puts it");
    struct picture level = open_picture("level"), over = open_picture("over"), leans = open_picture("leans");
    double off = 0;
    for (int y = 0; y < level.height; y++) for (int x = 0; x < level.width; x++) off += abs(pixel(&level, x, y)[1] - pixel(&over, level.width - 1 - x, level.height - 1 - y)[1]);
    check(off / (level.width * level.height) < 1 && !same_picture(&level, &over), "rolled by half a turn, the picture stands on its head");
    check(floor_begins(&leans, 100) + 200 < floor_begins(&leans, leans.width - 100), "rolled a little, its upper edge leans to the right");
    double metre = 720 / (2 * tan(30 * 3.14159265358979 / 180) * 9);
    check(fabs(slid.eye[0] - above.eye[0] - 100 / metre) < 0.01 && fabs(slid.eye[2] - above.eye[2] + 50 / metre) < 0.01, "the stage still follows the mouse");
    check(fabs(home.view - 29.86) < 0.1, "and Home takes the free camera back");
}

int main(void)
{
    const wchar_t *data = made_up_data("camera");

    show("camera-turn", data, "0 write\n0 picture before\n0 drag left 200 0\n0 write\n0 picture after\n"
                              "0 key Home\n0 write\n0 picture back\n");
    struct seen_camera start = camera_written(0), then = camera_written(1);
    struct picture before = open_picture("before"), after = open_picture("after"), back = open_picture("back");
    check(start.eye[2] > 3 && near_to(start.eye[0], 0), "it begins in front of the stage, where the audience is");
    check(start.eye[1] > 0.5 && start.eye[1] < 3, "it begins at about the height of somebody's eyes");
    check(apart(start.target, then.target) < 0.001, "turning keeps looking at the same point");
    check(near_to(apart(start.eye, start.target), apart(then.eye, then.target)), "turning keeps the distance");
    check(then.eye[0] > 1, "dragged to the right, the stage turns to the right");
    check(!same_picture(&before, &after), "turning is seen in the picture");
    then = camera_written(2);
    check(apart(start.eye, then.eye) == 0 && same_picture(&before, &back), "Home goes back after turning");

    /* Seen from the front, x grows to the left. */
    show("camera-move", data, "0 write\n0 press Right\n1 release Right\n1 write\n1 press Up\n1.5 release Up\n1.5 write\n"
                              "1.5 press PageUp\n2 release PageUp\n2 write\n3 write\n3 key Home\n3 write\n");
    struct seen_camera right = camera_written(1), forward = camera_written(2), up = camera_written(3),
                       later = camera_written(4), home = camera_written(5);
    start = camera_written(0);
    check(near_to(right.eye[0], start.eye[0] - 2) && near_to(right.eye[2], start.eye[2]), "Right goes 2 m to the right in a second");
    check(near_to(right.target[0], start.target[0] - 2), "moving does not turn it");
    check(near_to(forward.eye[2], start.eye[2] - 1) && near_to(forward.eye[1], start.eye[1]), "Up goes forwards, level with the floor");
    check(near_to(up.eye[1], start.eye[1] + 1), "PageUp goes up");
    check(apart(up.eye, later.eye) == 0, "it stands still once the key is released");
    check(apart(start.eye, home.eye) == 0 && apart(start.target, home.target) == 0, "Home goes back after moving");

    show("camera-opposite", data, "0 write\n0 press Left\n0.5 release Left\n0.5 write\n0.5 press Down\n1 release Down\n"
                                  "1 press PageDown\n1.25 release PageDown\n1.25 write\n");
    start = camera_written(0);
    struct seen_camera left = camera_written(1), low = camera_written(2);
    check(near_to(left.eye[0], start.eye[0] + 1), "Left goes to the left");
    check(near_to(low.eye[2], start.eye[2] + 1) && near_to(low.eye[1], start.eye[1] - 0.5), "Down goes back, PageDown goes down");

    show("camera-alt", data, "0 press Up\n0.5 press Alt\n0.5 release Up\n0.5 write\n1 write\n1 release Alt\n1.5 write\n");
    struct seen_camera released = camera_written(0), with_alt = camera_written(1), after_alt = camera_written(2);
    check(apart(released.eye, with_alt.eye) == 0 && apart(released.eye, after_alt.eye) == 0,
          "a key released while Alt is held does not stick");

    show("camera-closer", data, "0 write\n0 wheel 5\n0 write\n0 wheel -5\n0 write\n0 wheel 200\n0 write\n0 key Home\n0 write\n");
    start = camera_written(0);
    struct seen_camera closer = camera_written(1), away = camera_written(2), closest = camera_written(3);
    double whole = apart(start.eye, start.target);
    check(apart(closer.eye, closer.target) < 0.7 * whole, "the wheel comes closer");
    check(near_to(apart(away.eye, away.target), whole), "and goes away again");
    check(apart(closest.eye, closest.target) > 0.1, "it never comes so close that it passes through");
    home = camera_written(4);
    check(apart(start.eye, home.eye) == 0, "Home goes back after coming closer");

    /* What lies under the mouse follows it: above the stage, one metre in the picture is one metre of floor. */
    show("camera-slide", data, "0 drag left 0 2000\n0 write\n0 drag right 100 50\n0 write\n");
    struct seen_camera above = camera_written(0), slid = camera_written(1);
    double metre = 720 / (2 * tan(above.view * 3.14159265358979 / 360) * (above.eye[1] - above.target[1]));
    check(near_to(slid.eye[0], above.eye[0] + 100 / metre) && near_to(slid.eye[2], above.eye[2] - 50 / metre),
          "the right button slides the stage along with the mouse");

    /* Beside the video the camera sees the stage smaller, so the same way of the mouse is a longer one on the floor. */
    with_video = 1;
    show("camera-video", data, "0 drag left 0 2000\n0 write\n0 drag right 100 50\n0 write\n");
    above = camera_written(0);
    slid = camera_written(1);
    double smaller = 720 / (2 * tan(above.view * 3.14159265358979 / 360) * (above.eye[1] - above.target[1]));
    check(fabs(smaller - metre / 2) < 0.002 * metre, "beside the video the stage is half as large");
    check(near_to(slid.eye[0], above.eye[0] + 100 / smaller) && near_to(slid.eye[2], above.eye[2] - 50 / smaller), "and still follows the mouse");
    with_video = 0;
    by_lens(data);

    /* The lens: 24 mm of picture are the view's height. What the camera looks at stays as large. */
    show("camera-lens", data, "0 write\n0 picture before\n0 key ]\n1 write\n1 press Ctrl\n1 wheel 100\n1.05 write\n3 write\n3 picture long\n3 wheel -100\n5 write\n5 picture short\n"
                              "5 release Ctrl\n5 wheel 2\n5 write\n5 key [\n6 write\n6 key Home\n6 write\n6 picture back\n");
    enum { STARTED, ONE_LONGER, ON_ITS_WAY, LONGEST, SHORTEST, BY_WHEEL, TOO_SHORT, HOME, WRITTEN };
    double lens[WRITTEN], high[WRITTEN];
    struct seen_camera seen[WRITTEN];
    for (int i = 0; i < WRITTEN; i++) {
        seen[i] = camera_written(i);
        const double half = tan(seen[i].view * 3.14159265358979 / 360);
        lens[i] = 12 / half;
        high[i] = 2 * half * apart(seen[i].eye, seen[i].target);
    }
    printf("      lenses of %.2f, %.2f, %.2f, %.2f and %.2f mm\n", lens[STARTED], lens[ONE_LONGER], lens[ON_ITS_WAY], lens[LONGEST], lens[SHORTEST]);
    check(fabs(lens[STARTED] - 45) < 0.01, "it begins with a lens of 45 mm");
    check(fabs(lens[ONE_LONGER] - 46) < 0.01, "] makes it 1 mm longer");
    check(lens[ON_ITS_WAY] > 47 && lens[ON_ITS_WAY] < 199, "it glides to another lens and does not jump");
    check(fabs(lens[LONGEST] - 200) < 0.05 && fabs(lens[SHORTEST] - 14) < 0.01, "Ctrl and the wheel go from 14 to 200 mm and no further");
    int as_large = 0, same_way = 0;
    for (int i = ONE_LONGER; i <= SHORTEST; i++) {
        as_large += fabs(high[i] / high[STARTED] - 1) < 0.001;
        same_way += apart(seen[i].target, seen[STARTED].target) == 0
                    && fabs(seen[i].eye[2] / (seen[i].eye[1] - 1) / (seen[STARTED].eye[2] / (seen[STARTED].eye[1] - 1)) - 1) < 0.001;
    }
    check(as_large == SHORTEST, "with every lens what it looks at is as large");
    check(same_way == SHORTEST, "and is seen from the same side");
    check(fabs(lens[BY_WHEEL] - 14) < 0.01 && high[BY_WHEEL] < 0.9 * high[SHORTEST], "without Ctrl the wheel comes closer and leaves the lens");
    check(fabs(lens[TOO_SHORT] - 14) < 0.01, "[ does not go below the shortest");
    struct picture first = open_picture("before"), by_long = open_picture("long"), by_short = open_picture("short"), again = open_picture("back");
    check(!same_picture(&first, &by_long) && !same_picture(&first, &by_short) && !same_picture(&by_long, &by_short), "the lens is seen in the picture");
    check(apart(seen[HOME].eye, seen[STARTED].eye) == 0 && seen[HOME].view == seen[STARTED].view, "Home brings back the first lens");
    check(same_picture(&first, &again), "and the first picture");
    return finish();
}
