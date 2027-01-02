/* test_look.c: gives the viewer a character of balls, and changes one thing of the drawn look on each.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was
 *
 * All balls are in one file, and the file is shown twice, without and with what each ball is there for. So the two pictures say
 * what each thing does, and that it does nothing elsewhere. */
#include "made_up_balls.h"

static double differs(const struct picture *a, const struct picture *b, double right, double down)
{
    const unsigned char *one = pixel_at(a, right, down), *other = pixel_at(b, right, down);
    return fmax(fmax(abs(one[0] - other[0]), abs(one[1] - other[1])), abs(one[2] - other[2]));
}

/* How the pictures differ in a ring round a ball's middle, from and to in its radii: how wide that is on average, in pixels, and how much at most.
 * Looked at is the quarter to the upper left, or to the upper right. */
static double differing(const struct picture *a, const struct picture *b, const struct seen_camera *c, enum ball ball, double from, double to, int to_the_right, double *most)
{
    enum { WAYS = 45, IN_A_PIXEL = 4 };
    double middle[3], side[3], x, y, side_x, side_y, count = 0, greatest = 0;
    ball_middle(ball, middle);
    memcpy(side, middle, sizeof side);
    side[0] += RADIUS;
    project(a, c, middle, &x, &y);
    project(a, c, side, &side_x, &side_y);
    double radius = hypot(side_x - x, side_y - y);
    for (int i = 0; i < WAYS; i++) {
        double round = (i + 0.5) / WAYS * 1.570796327, across = to_the_right ? cos(round) : -cos(round);
        for (double r = from * radius; r <= to * radius; r += 1.0 / IN_A_PIXEL) {
            double by = differs(a, b, x + across * r, y - sin(round) * r);
            greatest = fmax(greatest, by);
            count += by > 12;
        }
    }
    if (most) *most = greatest;
    return count / WAYS / IN_A_PIXEL;
}

/* Whether the pictures are the same all round a ball, itself included. */
static int same_round(const struct picture *a, const struct picture *b, const struct seen_camera *c, enum ball ball)
{
    double middle[3], x, y;
    ball_middle(ball, middle);
    project(a, c, middle, &x, &y);
    for (int down = -58; down <= 58; down++) for (int right = -58; right <= 58; right++) if (differs(a, b, x + right, y + down) > 0) return 0;
    return 1;
}

static const char SCRIPT[] = "0 size 1600 1200\n0 write\n0 picture far\n0 drag left 628 0\n0 write\n0 picture round\n0 drag left -628 0\n"
                             "0 wheel 6.5788\n0 write\n0 picture near\n0 wheel 13.1576\n0 write\n0 picture close\n";
enum when { FAR_OFF, OTHER_SIDE, NEARER, CLOSEST, PICTURES };
static struct picture without[PICTURES], with[PICTURES], glowing;
static struct seen_camera from[PICTURES];
/* From both sides in twice as many pixels: the full shadow is a strip along the ball's edge, else hardly a pixel wide. */
static const char SIDES_SCRIPT[] = "0 size 3200 2400\n0 write\n0 picture far\n0 drag left 628 0\n0 write\n0 picture round\n";
static struct picture sides[2];
static struct seen_camera sides_from[2];

static void show_both(void)
{
    static const char *const NAMES[PICTURES] = { "far", "round", "near", "close" };
    show("look-without", balls("look", WITHOUT, FAULTLESS), SCRIPT);
    for (int i = 0; i < PICTURES; i++) without[i] = open_picture(NAMES[i]);
    show("look-with", balls("look", WITH, FAULTLESS), SCRIPT);
    for (int i = 0; i < PICTURES; i++) { with[i] = open_picture(NAMES[i]); from[i] = camera_written(i); }
    show("look-sides", balls("look", WITH, FAULTLESS), SIDES_SCRIPT);
    for (int i = 0; i < 2; i++) { sides[i] = open_picture(NAMES[i]); sides_from[i] = camera_written(i); }
    show("look-glowing", balls("look", GLOWING, FAULTLESS), SCRIPT);
    glowing = open_picture(NAMES[FAR_OFF]);
}

static struct color_seen off(enum ball ball, struct spot s) { return seen_at(&without[FAR_OFF], &from[FAR_OFF], ball, s); }
static struct color_seen on(enum ball ball, struct spot s) { return seen_at(&with[FAR_OFF], &from[FAR_OFF], ball, s); }

static void light_in_steps(void)
{
    struct color_seen lit = on(STEPS, LIT), half = on(STEPS, HALF), shadow = on(STEPS, SHADOWED);
    check(alike(lit, on(STEPS, LIT_TOO), 4), "where the light falls it is all alike");
    check(alike(half, on(STEPS, HALF_TOO), 4), "and so it is in the half shadow");
    check(sum(half) < sum(lit) - 60 && sum(shadow) < sum(half) - 60, "from the light to the half shadow to the shadow there is a step each");
    check(half.red > half.blue + 10 && shadow.blue > shadow.red + 30, "each shadow has the hue that the material gives it");
    const struct spot ALL[] = { LIT, HALF, SHADOWED };
    int unlike = 0;
    for (int i = 0; i < _countof(ALL); i++) unlike += !alike(seen_at(&sides[0], &sides_from[0], STEPS, ALL[i]), seen_at(&sides[1], &sides_from[1], STEPS, ALL[i]), 4);
    check(!unlike, "she is lit alike from the other side");
    check(alike(off(FURTHER_ROUND, LIT), on(FURTHER_ROUND, LIT), 2) && sum(off(FURTHER_ROUND, HALF_TOO)) > 400 && sum(on(FURTHER_ROUND, HALF_TOO)) < 120,
          "where she is marked so, the light goes round less far below");
    check(sum(off(BUMPY, HALF)) < 120 && sum(on(BUMPY, HALF)) > 400,
          "bumps turn her to the light where she herself is turned away");
    struct color_seen painted = on(AS_PAINTED, LIT);
    check(alike(painted, (struct color_seen){ 170, 170, 170 }, 1) && alike(painted, on(AS_PAINTED, SHADOWED), 1), "what has no drawn look is as painted, without light");
}

static void matcaps(void)
{
    const struct spot upper_left = { 0.5, 0.5, 0.7 }, upper_right = { -0.5, 0.5, 0.7 }, lower = { 0.4, -0.5, 0.77 };
    struct color_seen a = on(MATCAP_MIXED, upper_left), b = on(MATCAP_MIXED, upper_right), c = on(MATCAP_MIXED, lower);
    check(a.red > a.green + 100 && a.red > a.blue + 100 && b.green > b.red + 100 && b.green > b.blue + 100 && c.blue > c.red + 100 && c.blue > c.green + 100,
          "a matcap is a picture of a ball: each side of hers has the color of that side");
    c = seen_at(&with[OTHER_SIDE], &from[OTHER_SIDE], MATCAP_MIXED, upper_left);
    check(alike(a, c, 12), "it goes round with the camera");
    struct color_seen before = off(MATCAP_ADDED, upper_left), after = on(MATCAP_ADDED, upper_left);
    check(after.red > before.red + 20 && fabs(after.blue - before.blue) < 12, "a matcap may be added");
    before = off(MATCAP_OVER, upper_left); after = on(MATCAP_OVER, upper_left);
    check(after.red > before.red + 10 && after.blue < 90 && after.red > on(MATCAP_MIXED, upper_left).blue, "or laid over, which makes what is bright in it brighter and the rest darker");
    check(same_round(&without[FAR_OFF], &with[FAR_OFF], &from[FAR_OFF], MATCAP_NOT_PAINTED), "where the finish says so, it is not seen");
    check(same_round(&without[FAR_OFF], &with[FAR_OFF], &from[FAR_OFF], NO_MATCAP), "a stuff without a matcap has none");
}

static void shines(void)
{
    const struct spot bright = { 0.25, 0.25, 0.93 }, upper = { 0.1, 0.35, 0.93 }, below = { 0.1, -0.35, 0.93 };
    check(sum(on(SPOT_SHINE, bright)) > sum(off(SPOT_SHINE, bright)) + 45, "a round spot shines between the light and the eye");
    check(alike(on(SPOT_SHINE, HALF_TOO), off(SPOT_SHINE, HALF_TOO), 2), "and nowhere else");
    check(sum(on(NO_GLOSS, HALF)) > sum(off(NO_GLOSS, HALF)) + 60, "without gloss it is spread all over");
    check(sum(on(STREAK_SHINE, upper)) > sum(off(STREAK_SHINE, upper)) + 30 && alike(on(STREAK_SHINE, below), off(STREAK_SHINE, below), 2),
          "a streak shines where it is painted, and only there");
    check(sum(on(METAL, bright)) < sum(off(METAL, bright)) / 2, "metal has little color but where it shines");
    struct color_seen metal = on(METAL_SHINE, bright), other = off(METAL_SHINE, bright), dull = off(METAL_SHINE, HALF);
    check(metal.red > 80 && metal.green < 0.5 * metal.red && other.green > dull.green + 30, "it shines in its own color, and everything else in the light's");
    struct color_seen dark = off(OWN_SHINE, SHADOWED), glows = seen_at(&glowing, &from[FAR_OFF], OWN_SHINE, SHADOWED);
    check(glows.red > dark.red + 25 && glows.red - dark.red > 2 * (glows.green - dark.green) && glows.red - dark.red > 2 * (glows.blue - dark.blue), "what shines by itself does so in the shadow too");
}

static void stuffs(void)
{
    /* The five lie one above the other, the first below. */
    int right = 0;
    for (int i = 0; i < 5; i++) {
        double up = 3.141592654 * ((i + 0.5) / 5 - 0.5);
        struct spot s = { 0, sin(up), cos(up) };
        struct color_seen before = off(STUFF_BY_STUFF, s), after = seen_at(&glowing, &from[FAR_OFF], STUFF_BY_STUFF, s);
        /* It lights itself a little too, in the color that is seen there: in the hues that it glows in it gains more. */
        double red = after.red - before.red, green = after.green - before.green, blue = after.blue - before.blue, enough = fmin(red, fmin(green, blue)) + 8;
        right += (red > enough) == (i == 0 || i == 3) && (green > enough) == (i == 1 || i == 3 || i == 4) && (blue > enough) == (i == 2 || i == 4);
    }
    check(right == 5, "each of the five stuffs has values of its own");
    struct color_seen hair = on(HAIR, HALF), cloth = off(HAIR, HALF);
    check(hair.green > cloth.green + 3 && fabs(hair.red - cloth.red) < 3, "hair has light of its own hue");
    struct color_seen from_behind = on(SEEN_FROM_BEHIND, (struct spot){ 0, 0, 1 });
    check(sum(off(SEEN_FROM_BEHIND, (struct spot){ 0, 0, 1 })) < 120, "a cloth of one side is not seen from behind");
    check(from_behind.green > 170 && from_behind.red < 60, "one of both sides is, with the place that is painted for it, and lit from there");
}

static void edges(void)
{
    double most, inside, before_wall;
    double wide = differing(&without[NEARER], &with[NEARER], &from[NEARER], EDGE, 0.85, 1.1, 0, &most);
    differing(&without[NEARER], &with[NEARER], &from[NEARER], EDGE, 0, 0.85, 0, &inside);
    differing(&without[NEARER], &with[NEARER], &from[NEARER], EDGE_BEFORE_WALL, 0, 1.1, 0, &before_wall);
    check(most > 30 && wide > 0.7 && wide < 4, "a narrow light runs along her edge");
    check(inside <= 1, "and does not reach further in");
    check(before_wall <= 1, "where she touches something, there is no edge");
}

/* In how many of these rows the outermost pixel of the line round her is neither the line nor what lies behind it: her right side is looked at. */
static double soft_rows(const struct picture *a, const struct picture *b, const struct seen_camera *c, enum ball ball)
{
    double middle[3], side[3], x, y, side_x, side_y;
    ball_middle(ball, middle);
    memcpy(side, middle, sizeof side);
    side[0] -= RADIUS;
    project(a, c, middle, &x, &y);
    project(a, c, side, &side_x, &side_y);
    double radius = side_x - x;
    int rows = 0, soft = 0;
    for (int row = (int)(y - 0.6 * radius); row < y + 0.6 * radius; row++, rows++) {
        double at = x + 1.15 * radius;
        while (at > x && differs(a, b, at, row) == 0) at--;
        double outermost = differs(a, b, at, row), further_in = fmax(differs(a, b, at - 1, row), differs(a, b, at - 2, row));
        soft += outermost < 0.85 * further_in;
    }
    return (double)soft / rows;
}

static void outlines(void)
{
    double none, at_4 = differing(&without[NEARER], &with[NEARER], &from[NEARER], LINE, 0.9, 1.15, 1, NULL);
    double at_1 = differing(&without[CLOSEST], &with[CLOSEST], &from[CLOSEST], LINE, 0.9, 1.15, 1, NULL), inside;
    printf("outline: %.2f pixels wide from %.2f m, %.2f from %.2f m\n", at_4, hypot(from[NEARER].eye[1] - 1, from[NEARER].eye[2]), at_1, hypot(from[CLOSEST].eye[1] - 1, from[CLOSEST].eye[2]));
    check(at_4 > 1.5 && at_4 < 3.5, "a line goes round her");
    check(at_1 > at_4 / 1.5 && at_1 < at_4 * 2, "from four times as close it is still less than twice as wide");
    double soft = soft_rows(&without[NEARER], &with[NEARER], &from[NEARER], LINE);
    printf("outline: soft on its outer side in %.0f of 100 rows\n", 100 * soft);
    check(soft > 0.5, "the line's outer side is smooth too");
    differing(&without[NEARER], &with[NEARER], &from[NEARER], LINE, 0, 0.9, 1, &inside);
    check(inside <= 1, "it is not drawn on her");
    differing(&without[NEARER], &with[NEARER], &from[NEARER], LINE_MARKED_AWAY, 0, 1.1, 0, &none);
    check(none <= 1, "where she is marked so, there is none");
    check(same_round(&without[FAR_OFF], &with[FAR_OFF], &from[FAR_OFF], WITHOUT_SIZE), "of what hangs on a bone without any size nothing is seen");
}

static void damaged(void)
{
    static const enum fault FAULTS[] = { NO_NORMALS, NO_SUCH_MATCAP };
    for (int i = 0; i < 2; i++) {
        show("look-damaged", balls("look-damaged", WITH, FAULTS[i]), "0 write\n");
        check(strstr(shown, "damaged 6_characters_and_dance/Eldreda.character: material 0 has a texture that is not there") != NULL, "a drawn look without one of its textures is refused");
    }
}

int main(void)
{
    show_both();
    check(same_round(&without[FAR_OFF], &with[FAR_OFF], &from[FAR_OFF], STEPS) && same_round(&without[FAR_OFF], &with[FAR_OFF], &from[FAR_OFF], AS_PAINTED), "what one ball has does nothing to another");
    light_in_steps();
    matcaps();
    shines();
    stuffs();
    edges();
    outlines();
    damaged();
    return finish();
}
