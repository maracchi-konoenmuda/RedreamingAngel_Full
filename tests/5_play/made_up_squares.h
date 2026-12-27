/* made_up_squares.h: writes a character that is nothing but squares, each facing the audience, for the tests of light and shadow.
 * In:     where each square is, and what its material is like
 * Out:    her file in the made-up data
 * Test:   it is used by them */
#include "made_up_look.h"

struct square { double middle[3], half; int material; double leans; };    /* m, on the stage; rad, towards the audience's left */
enum { GREY, FLAT, BLACK, WHITE, BLUE, SQUARES_TEXTURES };
static const uint8_t GREY_OF[4] = { 170, 170, 170, 255 };

static void put_square(int who, struct square s)
{
    static const uint8_t MARKS[4] = { 0, 128, 0, 0 };
    put_part_head("Square", 1, 4, 6, NO_HEAD);
    for (int i = 0; i < 4; i++) {
        double x = i & 1 ? s.half : -s.half, y = i & 2 ? s.half : -s.half;
        double at[3] = { s.middle[0] + x * cos(s.leans) - y * sin(s.leans) - MADE_UP[who].mark[0], s.middle[1] + x * sin(s.leans) + y * cos(s.leans) - 1, s.middle[2] - MADE_UP[who].mark[1] };
        put_vertex(at, (double[]){ 0.5, 0.5, 0.5, 0.5 }, (double[]){ 0, 0, 1 }, (double[]){ 1, 0, 0, 1 }, MARKS);
    }
    put_joint(1);
    static const uint32_t CORNERS[6] = { 0, 1, 2, 1, 3, 2 };
    put(CORNERS, sizeof CORNERS);
    put_number(0); put_number(6); put_number(s.material);
}

/* make: sets the material of that number. */
static void write_squares(const wchar_t *folder, int who, int materials, void (*make)(int number), int count, const struct square *squares)
{
    static const uint8_t COLORS[SQUARES_TEXTURES][4] = { [FLAT] = { 128, 128, 128, 255 }, [BLACK] = { 0, 0, 0, 255 }, [WHITE] = { 255, 255, 255, 255 }, [BLUE] = { 0, 0, 255, 255 } };
    who_is_made = who;
    begin_character();
    put_number(2); put_number(SQUARES_TEXTURES); put_number((uint32_t)materials); put_number((uint32_t)count); put_number(0); put_number(1); put_number(0);
    put_bone("Bone_Root", -1, 0);
    put_bone(MADE_UP[who].hips, 0, 1);
    for (int i = 0; i < SQUARES_TEXTURES; i++) {
        put_words("made up", 64);
        put_number(i == GREY || i == WHITE ? 29 : 28); put_number(1); put_number(1); put_number(1); put_number(4);
        put(i == GREY ? GREY_OF : COLORS[i], 4);
    }
    for (int i = 0; i < materials; i++) {
        make(i);
        put(material, sizeof material);
    }
    for (int i = 0; i < count; i++) put_square(who, squares[i]);
    write_still(folder);
}
