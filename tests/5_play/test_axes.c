/* test_axes.c: finds the three axes and their letters in pictures, and looks through the floor from below.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

static const double PI = 3.14159265358979;
static const double LETTER_AT = 1.12;      /* m from the middle; the axes themselves are 1 m long */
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

/* An axis runs from a place in the picture by a metre, and only to that side.
 * Its first tenth is left out: from above, the letter Y stands there. */
static int runs(const struct picture *p, double x, double y, double right, double down, enum color color)
{
    for (int i = 2; i <= 19; i++)
        if (!has_color(p, x + right * i / 20, y + down * i / 20, color)) return 0;
    return !has_color(p, x - right / 10, y - down / 10, color);
}

/* X is empty at the middle of its top and bottom, Y at its top only, Z nowhere. */
static char letter(const struct picture *p, double x, double y, enum color color)
{
    int top = has_color(p, x, y - LETTER_HALF, color), middle = has_color(p, x, y, color),
        bottom = has_color(p, x, y + LETTER_HALF, color);
    return !middle ? '?' : top && bottom ? 'Z' : bottom ? 'Y' : top ? '?' : 'X';
}

static double metre_at(const struct picture *p, double view, double away)
{
    return p->height / (2 * tan(view * PI / 360) * away);
}

int main(void)
{
    const wchar_t *data = made_up_data("axes");

    /* From above, with the audience at the bottom: x goes to the left and z down, to the audience. */
    show("axes-above", data, "0 drag left 0 2000\n0 write\n0 picture above\n");
    struct seen_camera c = camera_written(0);
    struct picture p = open_picture("above");
    double x = p.width / 2.0, y = p.height / 2.0, metre = metre_at(&p, c.view, c.eye[1]);
    check(runs(&p, x, y, -metre, 0, RED), "x is a red line of 1 m to the audience's left");
    check(runs(&p, x, y, 0, metre, BLUE), "z is a blue line of 1 m towards the audience");
    check(letter(&p, x - LETTER_AT * metre, y, RED) == 'X', "the letter X is at the end of x");
    check(letter(&p, x, y + LETTER_AT * metre, BLUE) == 'Z', "the letter Z is at the end of z");

    /* Level with the point it looks at, 1 m above the floor. */
    show("axes-front", data, "0 drag left 0 -18\n0 write\n0 picture front\n");
    c = camera_written(0);
    check(fabs(c.eye[1] - 1) < 0.001, "the camera is level");
    p = open_picture("front");
    metre = metre_at(&p, c.view, c.eye[2]);
    check(runs(&p, x, y + metre, 0, -metre, GREEN), "y is a green line of 1 m up from the floor");
    check(letter(&p, x, y - (LETTER_AT - 1) * metre, GREEN) == 'Y', "the letter Y is at the end of y");

    /* In the middle of the axes, and close to one: nothing may be drawn across the picture. */
    show("axes-within", data, "0 wheel 200\n0 press PageDown\n0.45 release PageDown\n0.45 picture within\n0.45 drag left 628 0\n0.45 picture behind\n");
    struct picture behind = open_picture("behind");
    int colored = 0;
    for (int i = 0; i < behind.width * behind.height; i++)
        colored += abs(behind.pixels[i * 3] - behind.pixels[i * 3 + 2]) > STRONG;
    check(colored < behind.width * behind.height / 20, "an axis that passes the camera stays a thin line");

    /* From below, looking straight up. */
    show("axes-below", data, "0 drag left 0 -2000\n0 write\n0 picture below\n");
    c = camera_written(0);
    p = open_picture("below");
    metre = metre_at(&p, c.view, -c.eye[1]);
    int between = pixel(&p, (int)(x + metre * 1.25), (int)(y + metre * 1.25))[1];
    int dot = pixel(&p, (int)(x + metre * 2), (int)y)[1];
    check(c.eye[1] < -1, "the camera is below the floor");
    check(between < 20, "from below, the floor is not there between the dots");
    check(dot > between + 40, "but its dots are still seen");
    check(runs(&p, x, y, -metre, 0, RED), "and what stands on it is seen through it");
    return finish();
}
