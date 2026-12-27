/* test_floor.c: looks straight down on the stage and measures the dots in the picture.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

static const double PI = 3.14159265358979;

struct dot { double x, y, peak; };

/* Brightness of the dot nearest to a place, and its middle, within a few pixels. */
static struct dot dot_near(const struct picture *p, double x, double y, int reach, double floor)
{
    double sum = 0;
    struct dot d = { 0 };
    for (int j = (int)y - reach; j <= (int)y + reach; j++)
        for (int i = (int)x - reach; i <= (int)x + reach; i++) {
            if (i < 0 || j < 0 || i >= p->width || j >= p->height) continue;
            double light = pixel(p, i, j)[1] - floor;
            if (light < 4) continue;
            sum += light;
            d.x += light * (i + 0.5);
            d.y += light * (j + 0.5);
            if (light > d.peak) d.peak = light;
        }
    if (sum > 0) { d.x /= sum; d.y /= sum; }
    return d;
}

/* The axes x, y and z are drawn in the upper right corner, and the timeline below; test_axes.c and test_timeline.c look at them. */
static int on_others(const struct picture *p, double x, double y)
{
    const int CORNER = 168;    /* pixels */
    return (x > p->width - CORNER && y < CORNER) || y >= p->height - TIMELINE;
}

int main(void)
{
    /* Dragging far down brings the camera right above the stage. */
    show("floor", made_up_data("floor"), "0 drag left 0 2000\n0 write\n0 picture above\n");
    struct seen_camera c = camera_written(0);
    struct picture p = open_picture("above");
    check(fabs(c.eye[0]) < 0.001 && fabs(c.eye[2]) < 0.001, "the camera is above the middle of the stage");

    /* A pinhole camera at this height shows a metre as this many pixels. */
    double metre = p.height / (2 * tan(c.view * PI / 360) * c.eye[1]);
    int half = (int)(metre / 2);
    double floor = pixel(&p, p.width / 2 + half / 2, p.height / 2 + half / 2)[1];
    check(floor > 15 && floor < 70, "the floor is dark, but not black");

    int across = (int)((p.width / 2 - 10) / (metre / 2)), down = (int)((p.height / 2 - 10) / (metre / 2));
    check(across >= 4 && down >= 3, "the picture shows some metres of floor");
    int misplaced = 0, wrong_light = 0;
    double darkest_metre = 255, brightest_half = 0;
    for (int j = -down; j <= down; j++)
        for (int i = -across; i <= across; i++) {
            double x = p.width / 2.0 + i * metre / 2, y = p.height / 2.0 + j * metre / 2;
            if (on_others(&p, x + half / 2, y - half / 2) || on_others(&p, x, y + half / 2)) continue;    /* the search for the dot would reach them */
            struct dot d = dot_near(&p, x, y, half / 2, floor);
            if (d.peak == 0 || fabs(d.x - x) > 0.6 || fabs(d.y - y) > 0.6) misplaced++;
            if (i % 2 == 0 && j % 2 == 0) { if (d.peak < darkest_metre) darkest_metre = d.peak; }
            else if (d.peak > brightest_half) brightest_half = d.peak;
        }
    wrong_light = darkest_metre < 1.5 * brightest_half;
    check(!misplaced, "there is a dot at every 0.5 m");
    check(!wrong_light, "the dots at every 1 m are clearly brighter");

    int between = 0, colored = 0;
    for (int y = 0; y < p.height; y++)
        for (int x = 0; x < p.width; x++) {
            const unsigned char *at = pixel(&p, x, y);
            double u = (x + 0.5 - p.width / 2.0) / (metre / 2), v = (y + 0.5 - p.height / 2.0) / (metre / 2);
            if (on_others(&p, x, y)) continue;
            if (hypot(u - round(u), v - round(v)) > 0.12 && abs(at[1] - (int)floor) > 3) between++;
            if (at[0] != at[1] || at[1] != at[2]) colored++;
        }
    check(!between, "there is nothing between the dots");
    check(!colored, "the light is neutral, so that the floor has no color");
    return finish();
}
