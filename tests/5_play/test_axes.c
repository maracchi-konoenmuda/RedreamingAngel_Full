/* test_axes.c: finds the three axes and their letters in the corner, and looks through the floor from below.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

/* In pixels: where the axes meet, from the upper right corner; how long they are; how far out their letters stand. */
enum { FROM_CORNER = 84, AXIS_LENGTH = 49, LETTER_AT = 63 };
enum { LETTER_HALF = 7 };                  /* pixels from a letter's middle to its top */
enum { STRONG = 60 };                      /* a color this far above the others is no grey and no soft edge */

enum color { BLUE, GREEN, RED };           /* as a picture stores them */

static int has_color(const struct picture *p, double x, double y, enum color color)
{
    for (int j = -1; j <= 1; j++)
        for (int i = -1; i <= 1; i++) {
            const unsigned char *at = pixel(p, (int)x + i, (int)y + j);
            if (at[color] > at[(color + 1) % 3] + STRONG && at[color] > at[(color + 2) % 3] + STRONG) return 1;
        }
    return 0;
}

/* An axis runs from a place in the picture its whole length, and only to that side.
 * Its beginning is left out: the letter of an axis that points at the camera stands there. */
static int runs(const struct picture *p, double x, double y, int right, int down, enum color color)
{
    for (int i = LETTER_HALF + 4; i < AXIS_LENGTH; i++)
        if (!has_color(p, x + right * i, y + down * i, color)) return 0;
    return !has_color(p, x - right * (LETTER_HALF + 4), y - down * (LETTER_HALF + 4), color);
}

/* X is empty at the middle of its top and bottom, Y at its top only, Z nowhere. */
static char letter(const struct picture *p, double x, double y, enum color color)
{
    int top = has_color(p, x, y - LETTER_HALF, color), middle = has_color(p, x, y, color),
        bottom = has_color(p, x, y + LETTER_HALF, color);
    return !middle ? '?' : top && bottom ? 'Z' : bottom ? 'Y' : top ? '?' : 'X';
}

static int same_corner(const struct picture *a, const struct picture *b)
{
    for (int y = 0; y < 2 * FROM_CORNER; y++)
        if (memcmp(pixel(a, a->width - 2 * FROM_CORNER, y), pixel(b, b->width - 2 * FROM_CORNER, y), 2 * FROM_CORNER * 3)) return 0;
    return 1;
}

static int colored_outside_corner(const struct picture *p)
{
    int count = 0;
    for (int y = 0; y < p->height; y++)
        for (int x = 0; x < p->width; x++) {
            const unsigned char *at = pixel(p, x, y);
            if (y >= 2 * FROM_CORNER || x < p->width - 2 * FROM_CORNER) count += at[0] != at[1] || at[1] != at[2];
        }
    return count;
}

int main(void)
{
    const wchar_t *data = made_up_data("axes");

    /* From above, with the audience at the bottom: x goes to the left and z down, to the audience. */
    show("axes-above", data, "0 drag left 0 2000\n0 picture above\n");
    struct picture p = open_picture("above");
    double x = p.width - FROM_CORNER, y = FROM_CORNER;
    check(runs(&p, x, y, -1, 0, RED), "from above, x is a red line to the audience's left");
    check(runs(&p, x, y, 0, 1, BLUE), "from above, z is a blue line towards the audience");
    check(letter(&p, x - LETTER_AT, y, RED) == 'X', "the letter X is at the end of x");
    check(letter(&p, x, y + LETTER_AT, BLUE) == 'Z', "the letter Z is at the end of z");
    check(!colored_outside_corner(&p), "the axes are in the corner only");

    show("axes-front", data, "0 drag left 0 -18\n0 picture front\n0 press Right\n0 press PageUp\n0.5 release Right\n0.5 release PageUp\n"
                             "0.5 wheel 5\n0.5 picture moved\n0.5 drag left 100 0\n0.5 picture turned\n0.6 size 700 500\n0.6 picture small\n");
    p = open_picture("front");
    struct picture moved = open_picture("moved"), turned = open_picture("turned"), little = open_picture("small");
    check(runs(&p, x, y, 0, -1, GREEN), "from the front, y is a green line up");
    check(letter(&p, x, y - LETTER_AT, GREEN) == 'Y', "the letter Y is at the end of y");
    check(runs(&p, x, y, -1, 0, RED), "from the front, x is a red line to the left");
    check(same_corner(&p, &moved), "they stay as they are while the camera moves or comes closer");
    check(!same_corner(&p, &turned), "they turn with the camera");
    check(same_corner(&turned, &little), "in a small window they are in the corner too, as large as before");

    /* From below, looking straight up. */
    show("axes-below", data, "0 drag left 0 -2000\n0 write\n0 picture below\n");
    struct seen_camera c = camera_written(0);
    p = open_picture("below");
    double metre = p.height / (2 * tan(c.view * 3.14159265358979 / 360) * -c.eye[1]);
    x = p.width / 2.0;
    y = p.height / 2.0;
    int between = pixel(&p, (int)(x + metre * 1.25), (int)(y + metre * 1.25))[1];
    int dot = pixel(&p, (int)(x + metre * 2), (int)y)[1];
    check(c.eye[1] < -1, "the camera is below the floor");
    check(between < 20, "from below, the floor is not there between the dots");
    check(dot > between + 40, "but its dots are still seen");
    return finish();
}
