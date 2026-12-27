/* test_smooth.c: gives the viewer a character that is one leaning square, and looks at its edges.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was
 *
 * The square is as bright as painted and the floor behind it is dark, so each pixel of an edge says how much of it is covered. */
#include "made_up_look.h"

static const double HALF_SIDE = 0.5, LEANS = 0.17, MIDDLE[3] = { 0, 1, 0 };    /* m and rad */
enum { PAINTED = 170 };
enum { BESIDE = 6 };    /* pixels to each side of an edge that are looked at */

static void put_square(void)
{
    static const uint8_t MARKS[4] = { 0, 128, 0, 0 };
    put_part_head("Square", 1, 4, 6, NO_HEAD);
    for (int i = 0; i < 4; i++) {
        double x = i & 1 ? HALF_SIDE : -HALF_SIDE, y = i & 2 ? HALF_SIDE : -HALF_SIDE;
        double at[3] = { MIDDLE[0] - 1 + x * cos(LEANS) - y * sin(LEANS), MIDDLE[1] - 1 + x * sin(LEANS) + y * cos(LEANS), MIDDLE[2] + 0.85 };
        put_vertex(at, (double[]){ 0.5, 0.5, 0.5, 0.5 }, (double[]){ 0, 0, 1 }, (double[]){ 1, 0, 0, 1 }, MARKS);
    }
    put_joint(1);
    static const uint32_t CORNERS[6] = { 0, 1, 2, 1, 3, 2 };
    put(CORNERS, sizeof CORNERS);
    put_number(0); put_number(6); put_number(0);
}

static const wchar_t *one_square(void)
{
    const wchar_t *folder = made_up_data("smooth");
    begin_character();
    put_number(2); put_number(1); put_number(1); put_number(1); put_number(0); put_number(2); put_number(0);
    put_bone("Bone_Root", -1, 0);
    put_bone(MADE_UP[ELDREDA].hips, 0, 1);
    put_words("made up", 64);
    put_number(29); put_number(1); put_number(1); put_number(1); put_number(4);
    put((uint8_t[]){ PAINTED, PAINTED, PAINTED, 255 }, 4);
    plain_material(0);
    put(material, sizeof material);
    put_square();
    write_still(folder);
    return folder;
}

/* A dot of the floor close to the edge would be taken for a part of the square. */
static int dot_beside(const struct picture *p, int y, int about)
{
    for (int x = about - BESIDE; x < about - 1; x++) if (abs(pixel(p, x, y)[1] - pixel(p, about - BESIDE, y)[1]) > 2) return 1;
    return 0;
}

/* Where the square's left edge crosses a row, by how much of each pixel it covers; how many of these are covered in part is added up. */
static double left_edge(const struct picture *p, int y, int about, int *in_part)
{
    double floor = pixel(p, about - BESIDE, y)[1], covered = 0;
    for (int x = about - BESIDE; x < about + BESIDE; x++) {
        double share = (pixel(p, x, y)[1] - floor) / (PAINTED - floor);
        covered += share;
        *in_part += share > 0.1 && share < 0.9;
    }
    return about + BESIDE - covered;
}

static void edges_are_smooth(void)
{
    struct picture p = open_picture("square");
    struct seen_camera c = camera_written(0);
    double upper[2], lower[2], corner[3] = { MIDDLE[0], MIDDLE[1], MIDDLE[2] };
    /* The audience has +x on its left. */
    corner[0] += HALF_SIDE * cos(LEANS) - HALF_SIDE * sin(LEANS);
    corner[1] += HALF_SIDE * sin(LEANS) + HALF_SIDE * cos(LEANS);
    project(&p, &c, corner, &upper[0], &upper[1]);
    corner[0] = MIDDLE[0] + HALF_SIDE * cos(LEANS) + HALF_SIDE * sin(LEANS);
    corner[1] = MIDDLE[1] + HALF_SIDE * sin(LEANS) - HALF_SIDE * cos(LEANS);
    project(&p, &c, corner, &lower[0], &lower[1]);
    double furthest_off = 0;
    int rows = 0, in_part = 0;
    for (int y = (int)upper[1] + 10; y < (int)lower[1] - 10; y++) {
        double there = upper[0] + (lower[0] - upper[0]) * (y + 0.5 - upper[1]) / (lower[1] - upper[1]);
        if (dot_beside(&p, y, (int)there)) continue;
        rows++;
        furthest_off = fmax(furthest_off, fabs(left_edge(&p, y, (int)there, &in_part) - there));
    }
    printf("edge: %d rows, %d pixels covered in part, at most %.2f pixels off\n", rows, in_part, furthest_off);
    check(rows > 100, "the edge is long enough to be looked at");
    check(in_part > rows / 2, "where an edge covers a pixel in part, the pixel is in between");
    check(furthest_off < 0.25, "an edge is a straight line, without steps");
}

/* From tiny to large and back: each picture is whole, and the last is as the first. */
static void every_size(void)
{
    static const struct { const char *name; int width, height; } SIZES[] = { { "tiny", 1, 1 }, { "flat", 300, 3 }, { "narrow", 3, 200 }, { "large", 2560, 1440 } };
    for (int i = 0; i < 4; i++) {
        struct picture p = open_picture(SIZES[i].name);
        check(p.width == SIZES[i].width && p.height == SIZES[i].height, "a picture of any size can be drawn");
    }
    struct picture before = open_picture("square"), after = open_picture("again");
    check(same_picture(&before, &after), "after other sizes the picture is as it was before");
}

int main(void)
{
    show("smooth", one_square(), "0 key H\n0 write\n0 picture square\n0 size 1 1\n0 picture tiny\n0 size 300 3\n0 picture flat\n"
                                 "0 size 3 200\n0 picture narrow\n0 size 2560 1440\n0 picture large\n0 size 1280 720\n0 picture again\n");
    edges_are_smooth();
    every_size();
    return finish();
}
