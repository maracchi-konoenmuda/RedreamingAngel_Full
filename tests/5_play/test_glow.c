/* test_glow.c: gives the viewer squares that are all equally bright, of which one glows, and looks at what is around them.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "made_up_squares.h"

/* All of them white. The second and third have all that glows but for one thing each: the material does not ask for it, or its finish does not there. */
enum { GLOWING, NOT_ASKED_FOR, NOT_THERE, AS_PAINTED, PAINTED_THIN, MATERIALS };
static const char *const NAMES[MATERIALS] = { "what glows", "what the material does not let glow", "where the finish lets nothing glow", "what is only painted bright",
                                               "what is painted with an alpha that nothing asks for" };
static const double HALF = 0.15, HEIGHT = 1.6, DEEP = 0.3;    /* m */
static double across_of(int number) { return -2.3 + 1.2 * number; }

enum { BACKGROUND = 14 };    /* of 255 */

static int glows = 1;

static void make_material(int number)
{
    plain_material(WHITE);
    set_number(BOTH_SIDES, 1);
    if (number == PAINTED_THIN) set_float(COLOR + 12, 0.25);
    if (number == AS_PAINTED || number == PAINTED_THIN) return;
    set_number(LOOK, 1); set_number(NORMALS, FLAT); set_number(MADE_OF, BLACK);
    set_number(FINISH, number == NOT_THERE ? BLACK : BLUE);
    set_number(GLOWS, number == GLOWING ? glows : number != NOT_ASKED_FOR);
    for (int k = 0; k < 5; k++) set_three(stuff(k, GLOW), 1, 1, 1);
}

static struct picture look(const char *name, int with_glow)
{
    const wchar_t *folder = made_up_data("glow");
    struct square squares[MATERIALS];
    for (int i = 0; i < MATERIALS; i++) squares[i] = (struct square){ { across_of(i), HEIGHT, DEEP }, HALF, i };
    glows = with_glow;
    write_squares(folder, ELDREDA, MATERIALS, make_material, MATERIALS, squares);
    show("glow", folder, "0 size 1200 900\n0 write\n0 picture seen\n");
    return open_picture(name);
}

int main(void)
{
    struct picture dark = look("seen", 0), seen = look("seen", 1);
    struct seen_camera camera = camera_written(0);
    for (int i = 0; i < MATERIALS; i++) {
        double right, down, away, unused;
        project(&seen, &camera, (double[3]){ across_of(i), HEIGHT, DEEP }, &right, &down);
        project(&seen, &camera, (double[3]){ across_of(i), HEIGHT + 1.3 * HALF, DEEP }, &unused, &away);
        int itself = pixel_at(&seen, right, down)[1], beside = pixel_at(&seen, right, away)[1];
        printf("%s: %d, and beside it %d\n", NAMES[i], itself, beside);
        check(itself > 235, "all the squares are as bright");
        if (i == GLOWING) check(beside > BACKGROUND + 15, "what glows lights the air around it");
        else check(beside <= BACKGROUND + 3, "what is bright but does not glow leaves the air around it dark");    /* the glowing one's reach is wide, and faint there */
    }
    /* Far below, where the glow does not reach: the timeline, and the floor before it with its dots. */
    int most = 0;
    for (int y = seen.height * 3 / 4; y < seen.height; y++) for (int x = 0; x < seen.width; x++) for (int c = 0; c < 3; c++)
        most = max(most, abs(pixel(&seen, x, y)[c] - pixel(&dark, x, y)[c]));
    printf("floor and timeline: at most %d of 255 brighter\n", most);
    check(most <= 3, "the timeline and the writing stay as they are");
    /* A dot of the floor is bright too. The floor beside it is not brighter than that far from any. */
    double right, down;
    project(&dark, &camera, (double[3]){ 1, 0, 1 }, &right, &down);
    check(pixel_at(&dark, right, down)[1] > 100, "there is a dot");
    check(abs(pixel_at(&dark, right, down + 7)[1] - pixel_at(&dark, right + 40, down + 7)[1]) <= 1, "the floor's dots do not glow");
    /* The front line of the markings, the widest: from the dot on, the first bright row. */
    int row = (int)down + 10;
    while (row < dark.height - 20 && pixel_at(&dark, right + 40, row)[1] < 100) row++;
    printf("line at row %d: %d; above it %d and %d\n", row, pixel_at(&dark, right + 40, row)[1], pixel_at(&dark, right + 40, row - 4)[1], pixel_at(&dark, right + 40, row - 24)[1]);
    check(row < dark.height * 0.85, "there is a line");
    check(abs(pixel_at(&dark, right + 40, row - 4)[1] - pixel_at(&dark, right + 40, row - 24)[1]) <= 1, "the lines do not glow");
    return finish();
}
