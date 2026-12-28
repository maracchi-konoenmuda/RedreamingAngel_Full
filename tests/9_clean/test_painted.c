/* test_painted.c: what build\clean.exe puts together for a model that paints, and which of the pictures that come back it takes. No model is asked: the answers are made up here.
 * In:     build/clean.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define HERE L"build\\tests\\painted_cloth"
#define FOLDER "build\\tests\\painted_cloth"
#include "made_up_cloth.h"

/* ---- Pictures that came back ---- */

enum { SENT = 160, MASK_FROM = 60, MASK_TO = 90, SPILLS = 2, STITCH = 20 };    /* pixels; and by how many levels a stitch is brighter or darker */
static color sent[SENT * SENT], returned[SENT * SENT];
static void keep_picture(const wchar_t *name, const color *pixels, int wide, int high)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, _countof(path), HERE L"\\painted\\%s", name);
    check(SUCCEEDED(png_write(path, (const uint8_t *)pixels, wide, high, (UINT)wide * 4)), "a picture can be written");
}
static struct square_on masked = { MASK_FROM, MASK_FROM, MASK_TO, MASK_TO };
static const struct square_on ON_ONE_TILE = { 34, 66, 62, 94 };    /* nearly all of one tile, with the edge right through it */
static bool is_masked(int x, int y) { return is_in(&masked, x, y); }
static void keep_mask(void)
{
    static color mask[SENT * SENT];
    for (int y = 0; y < SENT; y++) for (int x = 0; x < SENT; x++) { for (int k = 0; k < 3; k++) mask[y * SENT + x][k] = is_masked(x, y) ? 255 : 0; mask[y * SENT + x][3] = 255; }
    keep_picture(L"mask.png", (const color *)mask, SENT, SENT);
}
static void paint_well(void)                 /* as it was, but for stitches as bright as what they lie on; they go beyond the mask by two pixels, as a model's do */
{
    memcpy(returned, sent, sizeof returned);
    for (int y = MASK_FROM - SPILLS; y < MASK_TO + SPILLS; y++) for (int x = MASK_FROM - SPILLS; x < MASK_TO + SPILLS; x++) for (int k = 0; k < 3; k++) returned[y * SENT + x][k] = (uint8_t)(sent[y * SENT + x][k] + (x % 4 < 2 ? STITCH : -STITCH));
}
static int take(int wide, int high)
{
    keep_picture(L"returned.png", (const color *)returned, wide, high);
    forget(L"mended");
    return clean("texture made_up_cloth\npainted 0 0 112 160 painted  stitches\n", "--into " FOLDER "\\mended");
}
static void refused(const char *says, const char *what)
{
    const bool is = take(SENT, SENT) == 0 && strstr(said, "cannot be used: ") && strstr(said, says) && open_mended(HERE L"\\mended\\made_up_cloth.colors") && !changed_in_all();
    if (!is) printf("  it said: %s\n", said);
    check(is, what);
}
static void of_pictures_that_came_back(void)
{
    CreateDirectoryW(HERE L"\\painted", NULL);
    for (int y = 0; y < SENT; y++) for (int x = 0; x < SENT; x++) {
        const bool cloth = is_in(&PANEL, x, y);
        for (int k = 0; k < 3; k++) sent[y * SENT + x][k] = cloth ? was_at(0, x, y)[k] : 128;
        sent[y * SENT + x][3] = 255;
    }
    keep_picture(L"cloth.png", (const color *)sent, SENT, SENT);
    keep_mask();

    paint_well();
    const bool taken = take(SENT, SENT) == 0 && open_mended(HERE L"\\mended\\made_up_cloth.colors");
    if (!taken || strstr(said, "cannot be used")) printf("  it said: %s\n", said);
    bool as_painted = taken, else_same = taken;
    for (int y = 0; y < SIDE; y++) for (int x = 0; x < SIDE; x++) {
        if (x < SENT && y < SENT && is_masked(x, y)) as_painted &= !memcmp(mended[0][y * SIDE + x], returned[y * SENT + x], 3);
        else if (x < MASK_FROM - ROUND || y < MASK_FROM - ROUND || x >= MASK_TO + ROUND || y >= MASK_TO + ROUND) else_same &= !is_changed(0, x, y);
    }
    check(as_painted && else_same, "a picture that is painted only where it was asked for is taken there, and nowhere else");
    const int first_out = was_at(0, MASK_TO, 80)[0] - mended[0][80 * SIDE + MASK_TO][0], second_out = was_at(0, MASK_TO + 1, 80)[0] - mended[0][80 * SIDE + MASK_TO + 1][0];
    check(abs(first_out - STITCH * 3 / 4) <= 1 && abs(second_out - STITCH / 2) <= 1, "round it the new colors go over into the old ones, a quarter less from pixel to pixel");

    for (int y = 0; y < SENT; y++) for (int x = 0; x < SENT; x++) memcpy(returned[y * SENT + x], sent[y * SENT + max(x - 1, 0)], 4);
    refused("by 1 pixels to the right and 0 down", "one that has moved by a pixel is refused");
    paint_well();
    check(take(SENT, SENT - 8) == 0 && strstr(said, "another size") && open_mended(HERE L"\\mended\\made_up_cloth.colors") && !changed_in_all(), "one of another size is refused");
    paint_well();
    for (int y = 0; y < SENT; y++) for (int x = 0; x < SENT; x++) for (int k = 0; k < 3; k++) returned[y * SENT + x][k] = (uint8_t)(returned[y * SENT + x][k] + 24 * (y - SENT / 2) / SENT);
    refused("light or shadow", "one with a gradient over it is refused");
    paint_well();
    for (int i = 0; i < SENT * SENT; i++) returned[i][2] = (uint8_t)(returned[i][2] + 12);
    refused("another palette", "one with another palette is refused");
    paint_well();
    for (int y = 100; y < 132; y++) for (int x = 60; x < 92; x++) for (int k = 0; k < 3; k++) returned[y * SENT + x][k] = (uint8_t)(returned[y * SENT + x][k] + ((x + y) % 2 ? 12 : -12));
    refused("where nobody asked for it", "one that is changed outside of the mask is refused");

    /* Inside of the mask alone: the rest of the picture is as it was sent. */
    masked = ON_ONE_TILE;
    keep_mask();
    memcpy(returned, sent, sizeof returned);
    for (int y = masked.top; y < masked.bottom; y++) for (int x = masked.left; x < masked.right; x++) memcpy(returned[y * SENT + x], sent[(y - 1) * SENT + x], 3);
    refused("by 0 pixels to the right and 1 down", "one that has moved only where it was painted is refused");
    memcpy(returned, sent, sizeof returned);
    for (int y = masked.top; y < masked.bottom; y++) for (int x = masked.left; x < masked.right; x++) for (int k = 0; k < 3; k++) returned[y * SENT + x][k] = (uint8_t)(sent[y * SENT + x][k] - 10);
    refused("10 levels darker", "one that is darker there, though it is so little of the picture");
    memcpy(returned, sent, sizeof returned);
    for (int y = masked.top; y < masked.bottom; y++) for (int x = 48; x < 51; x++) for (int k = 0; k < 3; k++) returned[y * SENT + x][k] = (uint8_t)(sent[y * SENT + x][k] + 50);
    refused("levels brighter", "one with a thin highlight");
    memcpy(returned, sent, sizeof returned);
    for (int y = masked.top; y < masked.bottom; y++) for (int x = masked.left; x < masked.right; x++) for (int k = 0; k < 3; k++) {
        int sum = 0;
        for (int i = 0; i < 9; i++) sum += sent[(y - 1 + i / 3) * SENT + x - 1 + i % 3][k];
        returned[y * SENT + x][k] = (uint8_t)(sum / 9);
    }
    refused("its lines went soft", "and one whose lines went soft");

    masked = (struct square_on){ MASK_FROM, MASK_FROM, MASK_TO, MASK_TO };
    keep_mask();
    paint_well();
    keep_picture(L"returned.png", (const color *)returned, SENT, SENT);
    forget(L"mended");
    check(clean("texture made_up_cloth\npainted 8 0 112 160 painted  stitches\n", "--into " FOLDER "\\mended") != 0 && strstr(said, "was not cut out where this line lies"), "one is not laid in anywhere but where it was cut out");
    DeleteFileW(HERE L"\\painted\\returned.png");
    check(mend_by("texture made_up_cloth\npainted 0 0 112 160 painted  stitches\nmend along 144 16 96 96  the strap\n") && strstr(said, "the game's own colors stay for \"stitches\"") && !changed_on(&PANEL) && changed_on(&STRAP) > 40,
          "where no answer has come yet the old colors stay, and all else is mended");
}

/* ---- What a model would be asked ---- */

enum { CUT_X = 4, CUT_Y = 120, CUT_WIDE = 80, CUT_HIGH = 90, COVERED_GREY = 128, ASKED_SIDE = 1024 };    /* pixels: a rectangle on the panel, partly over the skin in it, and beyond its left border */
static const struct square_on NOT_THIS = { 60, 130, 70, 140 }, WITH_GAP = { 16 - GAP, 16 - GAP, 112 + GAP, 240 + GAP };
static rgba *open_asked(const wchar_t *path)
{
    char why[REASON_ROOM];
    rgba *picture = NULL;
    int wide = 0, high = 0;
    const bool right = png_read(path, &picture, &wide, &high, why) && wide == ASKED_SIDE && high == ASKED_SIDE;
    check(right, "what would be sent is a picture of a size in which the model answers");
    return right ? picture : NULL;
}
static void of_asking(void)
{
    static const char LOOK[] = "texture made_up_cloth\nleave 60 130 10 10  not this\npainted 4 120 80 90 asked  a finer weave\n";
    forget(L"asked");
    const bool made = clean(LOOK, "--ask") == 0;
    if (!made) printf("  it said: %s\n", said);
    check(made && file_has(HERE L"\\asked\\ask.txt", "Paint only where the mask is white, and there do this: a finer weave."), "a line \"painted\" says what a model would be asked, and it is put together in its folder");
    rgba *cloths_picture = open_asked(HERE L"\\asked\\cloth.png"), *mask = open_asked(HERE L"\\asked\\mask.png");
    if (!cloths_picture || !mask) return;
    bool only_cloth = true, right_mask = true;
    int cloths = 0, white = 0;
    for (int y = 0; y < ASKED_SIDE; y++) for (int x = 0; x < ASKED_SIDE; x++) {
        const uint8_t *p = cloths_picture[y * ASKED_SIDE + x], *m = mask[y * ASKED_SIDE + x];
        const int on_x = CUT_X + x, on_y = CUT_Y + y;
        const bool in_cut = x < CUT_WIDE && y < CUT_HIGH, is_skin = on_x < SKIN_THERE.right + IN_ONE && on_y >= SKIN_THERE.top - IN_ONE;    /* with a pixel round it of the texture that says what is skin */
        if (on_x < PANEL.left && on_y >= SKIN_THERE.top - 2 * GAP) continue;    /* whose the gap beside the skin is does not matter */
        const bool cloth = in_cut && is_in(&WITH_GAP, on_x, on_y) && !is_skin && !is_in(&NOT_THIS, on_x, on_y);
        only_cloth &= cloth ? !memcmp(p, was_at(0, on_x, on_y), 3) : p[0] == COVERED_GREY && p[1] == COVERED_GREY && p[2] == COVERED_GREY;
        right_mask &= m[0] == (cloth && x >= ROUND && y >= ROUND && x < CUT_WIDE - ROUND && y < CUT_HIGH - ROUND ? 255 : 0);
        cloths += cloth;
        white += m[0] == 255;
    }
    check(only_cloth && cloths > 1000, "on it is nothing but the cloth in the rectangle, a little beyond its border too: skin, what is left alone and all beside it are plain grey");
    check(right_mask && white > 1000, "and it may be painted on only so far inside that the soft edge round it finds painted colors");
    free(cloths_picture); free(mask);

    check(clean(LOOK, "--judge " FOLDER "\\asked") != 0 && strstr(said, "returned.png"), "without an answer there is nothing to judge");
    CopyFileW(HERE L"\\asked\\cloth.png", HERE L"\\asked\\returned.png", FALSE);
    check(clean(LOOK, "--judge " FOLDER "\\asked") == 0, "an answer that is as it was sent may be used");
    CopyFileW(HERE L"\\asked\\mask.png", HERE L"\\asked\\returned.png", FALSE);
    check(clean(LOOK, "--judge " FOLDER "\\asked") != 0, "and one that is something else may not");
    check(clean(LOOK, "--ask") == 0 && strstr(said, "is there already") && file_has(HERE L"\\asked\\ask.txt", "a finer weave"), "what was asked once is not put together again");
    check(clean("texture made_up_cloth\npainted all everything  x\n", "--ask") != 0 && strstr(said, "never more than a quarter of a texture"), "a whole texture is never asked for");
    check(clean("texture made_up_cloth\npainted 0 0 256 256 everything  x\n", "--ask") != 0 && clean("texture made_up_cloth\npainted 0 0 129 20 everything  x\n", "--ask") != 0 && strstr(said, "128 by 128 pixels at most"), "nor by a rectangle that is as large, or larger than a quarter");
    check(clean("texture made_up_cloth\npainted 144 144 90 90 everything  x\n", "--ask") != 0 && strstr(said, "there is no cloth"), "nor where there is only hair");
    forget(L"both");
    check(clean("texture made_up_cloth\npainted 40 20 120 60 both  x\n", "--ask") == 0, "a rectangle may lie over two pieces");
    cloths_picture = open_asked(HERE L"\\both\\cloth.png");
    int of_strap = 0, of_panel = 0;
    for (int y = 0; cloths_picture && y < 60; y++) for (int x = 0; x < 120; x++) { const bool is_cloth = cloths_picture[y * ASKED_SIDE + x][0] != COVERED_GREY; of_strap += is_cloth && x + 40 >= STRAP.left - GAP; of_panel += is_cloth && x + 40 < PANEL.right; }
    check(!of_strap && of_panel == 60 * (PANEL.right - 40), "but only the one that takes up most of it is on the picture");
    free(cloths_picture);
    check(clean("texture made_up_cloth\nmend along all  x\n", "--ask") != 0 && strstr(said, "nothing to ask for"), "and nothing if no line wants it");
}

int main(void)
{
    begin_with_cloth();
    of_pictures_that_came_back();
    of_asking();
    return finish();
}
