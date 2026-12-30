/* test_hall_look.c: puts the character of balls on the ray-traced stage and compares her drawn look with that on the plain floor: what is alike, and what is meant to be different.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that the pictures were left out */
#include "made_up_balls.h"
#include "made_up_hall.h"

static struct picture on_floor, in_hall, hall_without;
static struct seen_camera from;

static struct color_seen floor_at(enum ball ball, struct spot s) { return seen_at(&on_floor, &from, ball, s); }
static struct color_seen hall_at(enum ball ball, struct spot s) { return seen_at(&in_hall, &from, ball, s); }

static int show_all(void)    /* 0: no card here traces rays */
{
    static const char SCRIPT[] = "0 size 1600 1200\n0 write\n0 picture floor\n0 key F8\n0.5 picture hall\n0.5 write\n";
    const wchar_t *data = balls("hall-look", WITHOUT, FAULTLESS);
    write_hall(data);
    show("hall-look-without", data, SCRIPT);
    if (strstr(shown, "cannot trace rays")) return 0;
    hall_without = open_picture("hall");
    show("hall-look", balls("hall-look", WITH, FAULTLESS), SCRIPT);
    on_floor = open_picture("floor");
    in_hall = open_picture("hall");
    from = camera_written(0);
    return 1;
}

static double light_of(double seen) { seen /= 255; return seen <= 0.04045 ? seen / 12.92 : pow((seen + 0.055) / 1.055, 2.4); }

/* As much light, but for a little that the hall's haze lays over it. */
static int as_bright(double floor, double hall) { const double more = light_of(hall) - light_of(floor); return more > -0.02 && more < 0.08; }
static int same_light(struct color_seen floor, struct color_seen hall) { return as_bright(floor.red, hall.red) && as_bright(floor.green, hall.green) && as_bright(floor.blue, hall.blue); }

static int all_alike(enum ball ball, const struct spot *spots, int count)
{
    int same = 0;
    for (int i = 0; i < count; i++) {
        const struct color_seen a = floor_at(ball, spots[i]), b = hall_at(ball, spots[i]);
        same += same_light(a, b);
        if (!same_light(a, b)) printf("ball %d, spot %d: %.0f %.0f %.0f on the plain floor, %.0f %.0f %.0f on the stage\n", ball, i, a.red, a.green, a.blue, b.red, b.green, b.blue);
    }
    return same == count;
}

/* The balls are of skin, which is as bright on both. */
static void as_on_the_plain_floor(void)
{
    static const struct spot ALL_OVER[] = { { 0.47, 0.47, 0.747 }, { 0.2, 0.85, 0.48 }, { -0.5, -0.4, 0.77 }, { -0.6, -0.5, 0.62 }, { 0.25, 0.25, 0.93 }, { 0.1, 0.35, 0.93 }, { 0.1, -0.35, 0.93 }, { -0.5, 0.5, 0.7 }, { 0.4, -0.5, 0.77 } };
    const struct { enum ball ball; const char *says; } LIKE[] = {
        { STEPS, "light falls on her in steps, each in its hue" }, { FURTHER_ROUND, "further round where she is marked so" }, { BUMPY, "and by her bumps" },
        { MATCAP_MIXED, "a matcap is seen as on the plain floor" }, { MATCAP_ADDED, "one that is added too" }, { MATCAP_OVER, "and one that is laid over" }, { MATCAP_NOT_PAINTED, "but not where the finish says so" },
        { SPOT_SHINE, "she shines in a round spot" }, { STREAK_SHINE, "and in streaks" }, { METAL, "metal looks as there" }, { METAL_SHINE, "and shines in its own color" },
    };
    for (int i = 0; i < _countof(LIKE); i++) check(all_alike(LIKE[i].ball, ALL_OVER, _countof(ALL_OVER)), LIKE[i].says);
    const struct spot middle = { 0, 0, 1 };
    check(same_light(floor_at(SEEN_FROM_BEHIND, middle), hall_at(SEEN_FROM_BEHIND, middle)), "a cloth of both sides is seen from behind, with the place that is painted for it, and lit from there");
    const struct color_seen one_side = seen_at(&hall_without, &from, SEEN_FROM_BEHIND, middle);
    check(fabs(one_side.red - one_side.green) < 40, "and one of one side is not");
}

static struct color_seen on_wall(const struct picture *p, double left, double up)    /* the wall that a ball sticks out of */
{
    double at[3], x, y;
    ball_middle(EDGE_BEFORE_WALL, at);
    project(p, &from, (double[]){ at[0] + left, at[1] + up, at[2] + 0.06 }, &x, &y);
    const unsigned char *found = pixel_at(p, x, y);
    return (struct color_seen){ found[2], found[1], found[0] };
}

/* How much more there is of a color than of another at most, along the edge of a ball on that side, at its height. */
static double most_at_edge(enum ball ball, int right, int of, int than)    /* 0: blue, 1: green, 2: red */
{
    double middle[3], side[3], x, y, side_x, side_y, most = -255;
    ball_middle(ball, middle);
    memcpy(side, middle, sizeof side);
    side[0] += right ? -RADIUS : RADIUS;
    project(&in_hall, &from, middle, &x, &y);
    project(&in_hall, &from, side, &side_x, &side_y);
    for (double r = 0.85; r <= 1; r += 0.005) {
        const unsigned char *found = pixel_at(&in_hall, x + r * (side_x - x), y);
        most = fmax(most, (double)found[of] - found[than]);
    }
    return most;
}

static void meant_to_be_different(void)
{
    const double floor = light_of(floor_at(HAIR, LIT).green), hall = light_of(hall_at(HAIR, LIT).green);
    if (fabs(hall / floor - 1.2) > 0.04) printf("%.3f times as bright\n", hall / floor);
    check(fabs(hall / floor - 1.2) <= 0.04, "what is not skin is a fifth brighter");
    const double pink = most_at_edge(METAL, 0, 2, 1), cyan = most_at_edge(METAL, 1, 0, 2);
    if (pink < 30 || cyan < 30) printf("%.0f more red than green on the left, %.0f more blue than red on the right\n", pink, cyan);
    check(pink >= 30 && cyan >= 30, "the stage's light runs along her edges: pink on the left, cyan on the right");
    check(most_at_edge(EDGE_BEFORE_WALL, 0, 2, 1) < 10 && most_at_edge(EDGE_BEFORE_WALL, 1, 0, 2) < 10, "but not where she touches something");
    const struct color_seen lit = on_wall(&in_hall, 0.22, 0.22), shaded = on_wall(&in_hall, -0.143, -0.143);
    if (sum(shaded) > sum(lit) - 100) printf("%.0f in the shadow, %.0f beside it\n", sum(shaded), sum(lit));
    check(sum(shaded) < sum(lit) - 100, "she throws a shadow on herself");
}

int main(void)
{
    if (!show_all()) {
        printf("Left out: no graphics card here traces rays, so there is no picture of the hall to look at.\n");
        return finish();
    }
    as_on_the_plain_floor();
    meant_to_be_different();
    return finish();
}
