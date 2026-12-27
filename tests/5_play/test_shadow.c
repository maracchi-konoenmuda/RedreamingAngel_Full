/* test_shadow.c: gives the viewer two characters of squares, and looks at the shadows that these throw.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was
 *
 * Where a shadow has to be follows from the light alone: it comes from (0.47, 0.47, 0.747): from the front, from above and,
 * as the audience sees it, from the left. */
#include "made_up_look.h"

static const double LIGHT[3] = { 0.47, 0.47, 0.747 };
enum { PAINTED = 170 };
enum { AS_PAINTED, DRAWN, MATERIALS };    /* the materials */

/* A wall that shadows fall on, with a place on it for each; and what throws them. All face the audience. */
static const double WALL[3] = { 0.9, 1.3, -1.2 }, PAINTED_WALL[3] = { -1.1, 1.3, -1.2 };
static const double SHADED_BY_HERSELF[3] = { 1.1, 1.3, -1.2 }, SHADED_BY_THE_OTHER[3] = { 0.7, 1.3, -1.2 }, LIT_THERE[3] = { 0.9, 1.05, -1.2 };
static const double OVER_THE_FLOOR[3] = { 0, 1, 0.6 };
static const double HALF_WALL = 0.4, HALF_BLOCKER = 0.08, HALF_OVER_THE_FLOOR = 0.5;    /* m */

struct square { double middle[3], half; int material; };

static struct square before(const double place_on_wall[3])
{
    struct square s = { .half = HALF_BLOCKER, .material = AS_PAINTED };
    for (int i = 0; i < 3; i++) s.middle[i] = place_on_wall[i] + 0.5 * LIGHT[i];
    return s;
}

static void put_square(int who, struct square s)
{
    static const uint8_t MARKS[4] = { 0, 128, 0, 0 };
    put_part_head("Square", 1, 4, 6, NO_HEAD);
    for (int i = 0; i < 4; i++) {
        double at[3] = { s.middle[0] + (i & 1 ? s.half : -s.half) - MADE_UP[who].mark[0], s.middle[1] + (i & 2 ? s.half : -s.half) - 1, s.middle[2] - MADE_UP[who].mark[1] };
        put_vertex(at, (double[]){ 0.5, 0.5, 0.5, 0.5 }, (double[]){ 0, 0, 1 }, (double[]){ 1, 0, 0, 1 }, MARKS);
    }
    put_joint(1);
    static const uint32_t CORNERS[6] = { 0, 1, 2, 1, 3, 2 };
    put(CORNERS, sizeof CORNERS);
    put_number(0); put_number(6); put_number(s.material);
}

static void write_squares(const wchar_t *folder, int who, int count, const struct square *squares)
{
    static const uint8_t GREY[4] = { PAINTED, PAINTED, PAINTED, 255 }, FLAT[4] = { 128, 128, 128, 255 }, NOTHING[4] = { 0, 0, 0, 255 };
    who_is_made = who;
    begin_character();
    put_number(2); put_number(3); put_number(MATERIALS); put_number((uint32_t)count); put_number(0); put_number(2); put_number(0);
    put_bone("Bone_Root", -1, 0);
    put_bone(MADE_UP[who].hips, 0, 1);
    for (int i = 0; i < 3; i++) {
        put_words("made up", 64);
        put_number(i ? 28 : 29); put_number(1); put_number(1); put_number(1); put_number(4);
        put(i == 0 ? GREY : i == 1 ? FLAT : NOTHING, 4);
    }
    for (int i = 0; i < MATERIALS; i++) {
        plain_material(0);
        set_number(BOTH_SIDES, 1);
        if (i == DRAWN) {
            set_number(LOOK, 1); set_number(NORMALS, 1); set_number(MADE_OF, 2); set_number(FINISH, 2);
            for (int k = 0; k < 5; k++) set_three(stuff(k, HALF_SHADOW), 0.5, 0.5, 0.5);
        }
        put(material, sizeof material);
    }
    for (int i = 0; i < count; i++) put_square(who, squares[i]);
    write_still(folder);
}

static const wchar_t *squares(void)
{
    const wchar_t *folder = made_up_data("shadow");
    struct square hers[] = {
        { { WALL[0], WALL[1], WALL[2] }, HALF_WALL, DRAWN }, { { PAINTED_WALL[0], PAINTED_WALL[1], PAINTED_WALL[2] }, HALF_WALL, AS_PAINTED },
        { { OVER_THE_FLOOR[0], OVER_THE_FLOOR[1], OVER_THE_FLOOR[2] }, HALF_OVER_THE_FLOOR, AS_PAINTED },
        before(SHADED_BY_HERSELF), before(PAINTED_WALL),
    };
    struct square of_the_other = before(SHADED_BY_THE_OTHER);
    write_squares(folder, ELDREDA, _countof(hers), hers);
    write_squares(folder, LINDVERNE, 1, &of_the_other);
    return folder;
}

enum { FROM_THE_FRONT, FROM_ABOVE, A_LITTLE_ASIDE, FROM_ASIDE, FROM_BEHIND, PICTURES };
static const char *const NAMES[PICTURES] = { "front", "above", "little", "aside", "behind" };
static struct picture pictures[PICTURES];
static struct seen_camera from[PICTURES];

static double grey_at(int which, const double place_there[3])
{
    double right, down;
    project(&pictures[which], &from[which], place_there, &right, &down);
    return pixel_at(&pictures[which], right, down)[1];
}

static double floor_at(int which, double x, double z) { return grey_at(which, (double[3]){ x, 0, z }); }

static void on_the_floor(void)
{
    /* What is as high as y throws its shadow y to the right, as the audience sees it, and 1.59 y further back. */
    double in_shadow = floor_at(FROM_ABOVE, -1.15, -1.15), lit = floor_at(FROM_ABOVE, 1.25, 0.75);
    printf("floor: %.0f in the light, %.0f in shadow\n", lit, in_shadow);
    check(lit > 28 && in_shadow < lit * 0.6, "what stands in the light throws a shadow on the floor");
    check(floor_at(FROM_ABOVE, -0.25, 0.35) > lit - 2 && floor_at(FROM_ABOVE, -2.1, -1.1) > lit - 2, "and only where it keeps the light away");
}

/* What covers the floor is brighter than it, also in shadow. */
static void stays_put(void)
{
    for (int other = A_LITTLE_ASIDE; other <= FROM_BEHIND; other++) {
        int compared = 0, dark = 0;
        double most = 0;
        for (double x = -2.4; x < 1.2; x += 0.05) for (double z = -2.6; z < 0.6; z += 0.05) {
            if (hypot(x - 0.5 * round(x / 0.5), z - 0.5 * round(z / 0.5)) < 0.1) continue;    /* a dot */
            double one = floor_at(FROM_ABOVE, x, z), two = floor_at(other, x, z);
            if (one > 45 || two > 45) continue;
            compared++;
            dark += one < 22;
            most = fmax(most, fabs(one - two));
        }
        printf("shadow from %s: %d places, %d of them dark, at most %.0f of 255 apart\n", NAMES[other], compared, dark, most);
        check(compared > 1000 && dark > 200 && most <= 4, "a shadow lies at the same place of the stage, wherever the camera is");
    }
}

static void on_the_dancers(void)
{
    double lit = grey_at(FROM_THE_FRONT, LIT_THERE), by_herself = grey_at(FROM_THE_FRONT, SHADED_BY_HERSELF), by_the_other = grey_at(FROM_THE_FRONT, SHADED_BY_THE_OTHER);
    printf("wall: %.0f in the light, %.0f in her own shadow, %.0f in the other's\n", lit, by_herself, by_the_other);
    check(lit > PAINTED - 10, "what faces the light is lit");
    check(by_herself < lit - 30, "a dancer throws shadows on herself");
    check(by_the_other < lit - 30, "and on the others");
    check(grey_at(FROM_THE_FRONT, (double[3]){ 0.6, 1.6, -1.2 }) > lit - 2 && grey_at(FROM_THE_FRONT, (double[3]){ 1.25, 1.0, -1.2 }) > lit - 2, "what faces the light does not shade itself");
    check(fabs(grey_at(FROM_THE_FRONT, PAINTED_WALL) - PAINTED) <= 1, "what has no drawn look has no shadow on it either");
}

static double luminance(double grey) { grey /= 255; return grey <= 0.04045 ? grey / 12.92 : pow((grey + 0.055) / 1.055, 2.4); }
static double contrast(double a, double b) { return (luminance(fmax(a, b)) + 0.05) / (luminance(fmin(a, b)) + 0.05); }

/* How far a dot stands out from the floor right beside it. */
static double dot_stands_out(double x, double z)
{
    double at[3] = { x, 0, z }, right, down, brightest = 0;
    project(&pictures[FROM_ABOVE], &from[FROM_ABOVE], at, &right, &down);
    for (int i = 0; i < 9; i++) brightest = fmax(brightest, pixel_at(&pictures[FROM_ABOVE], right + i % 3 - 1, down + i / 3 - 1)[1]);
    return contrast(brightest, floor_at(FROM_ABOVE, x + 0.08, z + 0.08));
}

static void dots_in_shadow(void)
{
    double half_lit = dot_stands_out(1.5, 0.5), half_shaded = dot_stands_out(-0.5, -0.5), metre_lit = dot_stands_out(2, 0), metre_shaded = dot_stands_out(-1, -1);
    printf("dots: contrast %.2f and %.2f in the light, %.2f and %.2f in shadow\n", half_lit, metre_lit, half_shaded, metre_shaded);
    check(floor_at(FROM_ABOVE, -0.42, -0.42) < 20 && floor_at(FROM_ABOVE, -0.92, -0.92) < 20, "these two dots lie in the shadow");
    check(half_shaded > 0.9 * half_lit && metre_shaded > 0.9 * metre_lit, "in shadow the dots keep nine tenths of their contrast");
}

int main(void)
{
    show("shadow", squares(), "0 size 1600 1200\n0 key H\n0 write\n0 picture front\n0 wheel -3\n0 drag left 0 220\n0 write\n0 picture above\n0 drag left 5 0\n0 write\n0 picture little\n"
                              "0 drag left 115 -40\n0 write\n0 picture aside\n0 drag left 420 0\n0 write\n0 picture behind\n");
    for (int i = 0; i < PICTURES; i++) { pictures[i] = open_picture(NAMES[i]); from[i] = camera_written(i); }
    on_the_floor();
    stays_put();
    on_the_dancers();
    dots_in_shadow();
    return finish();
}
