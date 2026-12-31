/* test_axes.c: finds the ball in the corner with its three axes and their letters, and looks through the floor from below.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

/* In pixels: the ball's middle from the upper right corner, its radius, and the radius of the small balls that carry the letters. */
enum { FROM_CORNER = 84, BALL = 56, END = 11 };
enum { LETTER_TOP = 5 };                   /* pixels from a letter's middle to its top */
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

/* An axis runs from the ball's middle to the small ball on its surface, and only to that side.
 * Its beginning is left out: the small ball of an axis that points at the camera is there. */
static int runs(const struct picture *p, double x, double y, int right, int down, enum color color)
{
    for (int i = END + 3; i < BALL - END; i++)
        if (!has_color(p, x + right * i, y + down * i, color)) return 0;
    return !has_color(p, x - right * (END + 3), y - down * (END + 3), color);
}

static double light(const struct picture *p, double x, double y)    /* of the four pixels that meet there */
{
    double sum = 0;
    for (int i = 0; i < 4; i++)
        for (int color = 0; color < 3; color++) sum += pixel(p, (int)x - (i & 1), (int)y - (i >> 1))[color];
    return sum / 12;
}

/* Letters are dark on their small ball. X is empty at the middle of its top and bottom, Y at its top only, Z nowhere. */
static char letter(const struct picture *p, double x, double y, enum color color)
{
    if (!has_color(p, x - END + 3, y, color) || !has_color(p, x + END - 3, y, color)) return '?';
    double dark = light(p, x - END + 3, y) / 2;
    int top = light(p, x, y - LETTER_TOP) < dark, middle = light(p, x, y) < dark, bottom = light(p, x, y + LETTER_TOP) < dark;
    return !middle ? '?' : top && bottom ? 'Z' : bottom ? 'Y' : top ? '?' : 'X';
}

/* Round: there on every side just inside its edge, and gone just beyond the small balls. */
static int round_ball(const struct picture *p, double x, double y)
{
    double around = light(p, x - FROM_CORNER + 3, y - FROM_CORNER + 3);
    for (int degrees = 0; degrees < 360; degrees += 5) {
        double c = cos(degrees * 3.14159265358979 / 180), s = sin(degrees * 3.14159265358979 / 180);
        if (light(p, x + c * (BALL - 3), y + s * (BALL - 3)) < around + 8) return 0;
        if (fabs(light(p, x + c * (BALL + END + 3), y + s * (BALL + END + 3)) - around) > 1) return 0;
    }
    return 1;
}

/* Along the lower right edge the ball is dark, and a ring has one strong color, with at most 70 of the others.
 * Rings smeared together are light in all three. Elsewhere the letters' small balls are as light. */
static int specks(const struct picture *p)
{
    const int LIGHTEST = 86;
    int count = 0;
    for (int y = 0; y < 2 * FROM_CORNER; y++)
        for (int x = p->width - 2 * FROM_CORNER; x < p->width; x++) {
            if (fabs(hypot(x + 0.5 - (p->width - FROM_CORNER), y + 0.5 - FROM_CORNER) - BALL) > 1.5) continue;
            if (x - (p->width - FROM_CORNER) + y - FROM_CORNER <= 20) continue;
            const unsigned char *at = pixel(p, x, y);
            count += min(at[0], min(at[1], at[2])) > LIGHTEST;
        }
    return count;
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
    for (int y = 0; y < p->height - TIMELINE; y++)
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
    check(letter(&p, x - BALL, y, RED) == 'X', "the letter X is at the end of x");
    check(letter(&p, x, y + BALL, BLUE) == 'Z', "the letter Z is at the end of z");
    check(!colored_outside_corner(&p), "the axes are in the corner only");

    show("axes-front", data, "0 drag left 0 -18\n0 picture front\n0 press Right\n0 press PageUp\n0.5 release Right\n0.5 release PageUp\n"
                             "0.5 wheel 5\n0.5 picture moved\n0.5 drag left 100 0\n0.5 picture turned\n0.6 size 700 500\n0.6 picture small\n");
    p = open_picture("front");
    struct picture moved = open_picture("moved"), turned = open_picture("turned"), little = open_picture("small");
    check(round_ball(&p, x, y), "they are in a round ball");
    check(light(&p, x - 25, y - 30) > light(&p, x + 25, y + 30) + 15, "the ball is lit from above, so that it looks round");
    check(letter(&p, x, y, BLUE) == 'Z', "what points at the camera is in front");
    check(runs(&p, x, y, 0, -1, GREEN), "from the front, y is a green line up");
    check(letter(&p, x, y - BALL, GREEN) == 'Y', "the letter Y is at the end of y");
    check(runs(&p, x, y, -1, 0, RED), "from the front, x is a red line to the left");
    check(same_corner(&p, &moved), "they stay as they are while the camera moves or comes closer");
    check(!same_corner(&p, &turned), "they turn with the camera");
    show("axes-tilted", data, "0 drag left -500 34\n0 picture tilted\n");
    struct picture tilted = open_picture("tilted");
    check(!specks(&tilted), "the ball's edge is clean, without light specks");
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
