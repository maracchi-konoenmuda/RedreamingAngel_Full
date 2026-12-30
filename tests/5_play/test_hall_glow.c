/* test_hall_glow.c: looks at the light around what is bright on the ray-traced stage: the strip of the set, and squares on a dancer, of which some glow; and at where in the window it ends.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that the pictures were left out */
#include "made_up_squares.h"
#include "made_up_hall.h"

/* ---- What glows on a dancer ---- */

/* Squares side by side, before a large one that is black: so only what they light is seen between them. */
enum { BEHIND_THEM, GLOWING, AS_BRIGHT_AS_WHITE, DIM, MATERIALS };
static const double HALF = 0.12, HEIGHT = 1.6, DEEP = 0.3;    /* m */
static double across_of(int number) { return 1.4 * (number - 2); }

static int glows = 1;
static void make_material(int number)
{
    plain_material(number == BEHIND_THEM ? BLACK : WHITE);
    set_number(BOTH_SIDES, 1);
    if (number == BEHIND_THEM) return;
    if (number == DIM) set_three(COLOR, 0.4, 0.4, 0.4);
    set_number(LOOK, 1); set_number(NORMALS, FLAT); set_number(MADE_OF, BLACK); set_number(FINISH, BLUE);
    set_number(GLOWS, number == GLOWING ? glows : 0);
    for (int k = 0; k < 5; k++) set_three(stuff(k, GLOW), 1, 1, 1);
}

struct around { struct picture picture; double itself[MATERIALS], beside[MATERIALS]; };    /* levels of green */
static struct around look(const char *name, int with_glow)
{
    static const char SCRIPT[] = "0 size 960 540\n0 key H\n0 lens 0 1.6 5 0 1.6 0 35 0\n0 write\n0 picture floor\n0 key F8\n1 picture hall\n1 write\n";
    const wchar_t *folder = made_up_data("hall-glow");
    struct square squares[MATERIALS] = { { { 0, HEIGHT, 0 }, 3, BEHIND_THEM } };
    for (int i = 1; i < MATERIALS; i++) squares[i] = (struct square){ { across_of(i), HEIGHT, DEEP }, HALF, i };
    glows = with_glow;
    write_hall(folder);
    write_squares(folder, ELDREDA, MATERIALS, make_material, MATERIALS, squares);
    show("hall-glow", folder, SCRIPT);
    struct around seen = { open_picture(name) };
    const struct seen_camera c = camera_written(0);
    for (int i = 1; i < MATERIALS; i++) {
        double x, y, edge;
        project(&seen.picture, &c, (double[]){ across_of(i), HEIGHT, DEEP }, &x, &y);
        project(&seen.picture, &c, (double[]){ across_of(i) + HALF, HEIGHT, DEEP }, &edge, &y);
        seen.itself[i] = pixel_at(&seen.picture, x, y)[1];
        for (int k = -4; k <= 4; k++) seen.beside[i] += pixel_at(&seen.picture, edge - 8, y + k)[1] / 9.0;    /* +x is on the picture's left */
    }
    return seen;
}

static void on_a_dancer(void)
{
    const struct around hall = look("hall", 1), without = look("hall", 0);
    for (int i = 1; i < MATERIALS; i++) printf("square %d: %.0f, and beside it %.1f; without the glow %.0f and %.1f\n", i, hall.itself[i], hall.beside[i], without.itself[i], without.beside[i]);
    check(hall.beside[GLOWING] > without.beside[GLOWING] + 20, "what glows on a dancer lights the air around it");
    check(hall.beside[AS_BRIGHT_AS_WHITE] > hall.beside[DIM] + 20, "and so does what is only as bright as white, for on the stage light spreads by brightness");
    check(hall.itself[DIM] > 150 && hall.beside[DIM] < 20, "but nothing darker does, or the whole stage would be in a mist");
    free(hall.picture.pixels); free(without.picture.pixels);
}

/* ---- What glows in the hall, and where the light ends ---- */

/* The strip lies in the lower left corner of the dance's half: the video cuts it off on its left, and the timeline below. Behind it is a black square of a dancer's. */
static void beside_the_video(void)
{
    const wchar_t *folder = made_up_data("hall-glow-corner");
    write_hall(folder);
    write_squares(folder, ELDREDA, MATERIALS, make_material, 1, &(struct square){ { 2.5, 1.5, 2.4 }, 4, BEHIND_THEM });
    with_video = 1;
    show("hall-glow-corner", folder, "0 size 960 540\n0 lens 1.2 2.56 8 1.2 2.56 0 35 0\n0 picture floor\n0 key F8\n1 picture hall\n");
    with_video = 0;
    const struct picture floor = open_picture("floor"), hall = open_picture("hall");
    const int left = hall.width / 2, below = hall.height - TIMELINE;
    double near_to = 0, far_off = 0;
    int top = below, same = 1;
    while (top > 0 && pixel(&hall, left, top - 1)[1] > 240) top--;
    check(top < below - 20 && pixel(&hall, left + 20, below - 1)[1] > 240, "the test itself: the strip reaches to the video and to the timeline");
    for (int i = 0; i < 20; i++) { near_to += pixel(&hall, left + i, top - 6)[1] / 20.0; far_off += pixel(&hall, left + i, top - 200)[1] / 20.0; }
    printf("strip from row %d of %d: %.1f beside it, %.1f far off\n", top, below, near_to, far_off);
    check(near_to > far_off + 15, "a bright strip lights the air around it");
    for (int y = 0; y < below; y++) same &= !memcmp(pixel(&floor, 0, y), pixel(&hall, 0, y), (size_t)left * 3);
    check(same, "its light does not go over the video");
    same = 1;
    for (int y = below + 2; y < hall.height; y++) same &= !memcmp(pixel(&floor, 0, y), pixel(&hall, 0, y), (size_t)hall.width * 3);
    check(same, "nor over the timeline and its writing");
    free(floor.pixels); free(hall.pixels);
}

static int no_rays(void)
{
    const wchar_t *folder = made_up_data("hall-glow");
    write_hall(folder);
    show("hall-glow", folder, "0 key F8\n0 write\n");
    return strstr(shown, "cannot trace rays") != NULL;
}

int main(void)
{
    if (no_rays()) {
        printf("Left out: no graphics card here traces rays, so there is no picture of the hall to look at.\n");
        return finish();
    }
    on_a_dancer();
    beside_the_video();
    return finish();
}
