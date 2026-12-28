/* test_clean.c: gives build\clean.exe one who wears a made-up cloth, with a text of what is to be mended, and looks at the colors that come out; and at them on her, in the viewer.
 * In:     build/clean.exe, build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was
 *
 * The cloth is packed as the game's are, and has what these have: a slanted edge with stairs across two pieces, skin in the middle of one, hair beside it, and a gap round all of them.
 * What it was before is known here pixel by pixel, so that a single one that changed where it should not is found. */
#include "../../src/shared/png.c"
#include "../../src/shared/reason.c"
#include "../5_play/made_up_look.h"

#define HERE L"build\\tests\\clean"
#define FOLDER "build\\tests\\clean"

/* ---- The cloth ---- */

enum { SIDE = 256, SIZES = 9, MADE_OF_SIDE = 64, IN_ONE = SIDE / MADE_OF_SIDE };
typedef uint8_t color[4];
static const color DARK = { 41, 61, 91, 255 }, LIGHT = { 201, 181, 91, 255 };    /* odd, so that packing keeps them as they are */
struct square_on { int left, top, right, bottom; };
static const struct square_on PANEL = { 16, 16, 112, 240 }, STRAP = { 144, 16, 240, 112 }, LOCK = { 144, 144, 240, 240 }, SKIN_THERE = { 16, 176, 44, 240 };
static bool is_in(const struct square_on *s, int x, int y) { return x >= s->left && y >= s->top && x < s->right && y < s->bottom; }

static color sizes[SIZES][SIDE * SIDE];      /* the cloth before, each size without gaps */
static int side_of(int size) { return SIDE >> size; }
static const uint8_t *was_at(int size, int x, int y) { return sizes[size][y * side_of(size) + x]; }

static void paint_cloth(void)
{
    for (int y = 0; y < SIDE; y++) for (int x = 0; x < SIDE; x++) memcpy(sizes[0][y * SIDE + x], 5 * (y % 64 - 10) > x % 128 ? DARK : LIGHT, 4);
    for (int size = 1; size < SIZES; size++) for (int y = 0; y < side_of(size); y++) for (int x = 0; x < side_of(size); x++) {
        const int block_x = x / 4 * 4, block_y = y / 4 * 4;    /* one color for each packed block: the mean of what it covers */
        int count = 0, sum[3] = { 0 };
        for (int by = block_y; by < block_y + 4 && by < side_of(size); by++) for (int bx = block_x; bx < block_x + 4 && bx < side_of(size); bx++, count++)
            for (int k = 0; k < 3; k++) sum[k] += was_at(0, bx << size, by << size)[k];
        uint8_t *to = sizes[size][y * side_of(size) + x];
        for (int k = 0; k < 3; k++) to[k] = (uint8_t)(sum[k] / count | 1);
        to[3] = 255;
    }
}

/* A block of BC7 with two colors, by its simplest form: one bit for the form, seven for each end's red, green, blue and alpha, one more that they share, and four for each pixel. */
static void put_bits(uint8_t *block, int *at, int value, int count) { for (int i = 0; i < count; i++, ++*at) block[*at / 8] |= (uint8_t)((value >> i & 1) << *at % 8); }
static void put_block(int size, int column, int row)
{
    uint8_t block[16] = { 0 };
    color ends[2];
    int at = 0;
    memcpy(ends[0], was_at(size, column * 4, row * 4), 4);
    memcpy(ends[1], ends[0], 4);
    for (int i = 0; i < 16; i++) { const int x = column * 4 + i % 4, y = row * 4 + i / 4; if (x < side_of(size) && y < side_of(size) && memcmp(was_at(size, x, y), ends[0], 4)) memcpy(ends[1], was_at(size, x, y), 4); }
    put_bits(block, &at, 1 << 6, 7);
    for (int k = 0; k < 4; k++) for (int e = 0; e < 2; e++) put_bits(block, &at, ends[e][k] >> 1, 7);
    put_bits(block, &at, 3, 2);
    for (int i = 0; i < 16; i++) {
        const int x = column * 4 + i % 4, y = row * 4 + i / 4;
        const bool other = x < side_of(size) && y < side_of(size) && memcmp(was_at(size, x, y), ends[0], 4);
        put_bits(block, &at, other ? 15 : 0, i ? 4 : 3);
    }
    put(block, sizeof block);
}
static const char *cloth_is_called = "made_up_cloth";
static void put_the_cloth(void)
{
    uint32_t bytes = 0;
    for (int size = 0; size < SIZES; size++) bytes += (uint32_t)(max(side_of(size), 4) * max(side_of(size), 4));
    put_words(cloth_is_called, 64);
    put_number(99); put_number(SIDE); put_number(SIDE); put_number(SIZES); put_number(bytes);
    for (int size = 0; size < SIZES; size++) for (int row = 0; row < max(side_of(size) / 4, 1); row++) for (int column = 0; column < max(side_of(size) / 4, 1); column++) put_block(size, column, row);
}

/* ---- She who wears it ---- */

static const uint8_t STUFF_CLOTH[4] = { 230, 0, 0, 255 }, STUFF_SKIN[4] = { 77, 0, 0, 255 };    /* the first and the fourth of five */
static void put_plain(const char *name, int side, const uint8_t *all, const uint8_t *skin)
{
    put_words(name, 64);
    put_number(28); put_number((uint32_t)side); put_number((uint32_t)side); put_number(1); put_number((uint32_t)(side * side * 4));
    for (int y = 0; y < side; y++) for (int x = 0; x < side; x++) put(skin && is_in(&SKIN_THERE, x * IN_ONE, y * IN_ONE) ? skin : all, 4);
}

/* As it lies on the cloth, so it hangs on her: 1 m for its whole width. The audience sees it as it is painted. */
static void put_garment(const char *name, const struct square_on *s, int is_hair)
{
    const uint8_t marks[4] = { 0, 128, (uint8_t)(is_hair ? 32 : 0), 0 };
    put_part_head(name, 1, 4, 6, NO_HEAD);
    for (int i = 0; i < 4; i++) {
        const double u = (i % 2 ? s->right : s->left) / (double)SIDE, v = (i / 2 ? s->bottom : s->top) / (double)SIDE;
        put_vertex((double[]){ 0.5 - u, 0.5 - v, 0.3 }, (double[]){ u, v, u, v }, (double[]){ 0, 0, 1 }, (double[]){ -1, 0, 0, 1 }, marks);
    }
    put_joint(1);
    put((uint32_t[]){ 0, 1, 2, 1, 3, 2 }, 6 * sizeof(uint32_t));
    put_number(0); put_number(6); put_number(0);
}

static void write_her(void)
{
    static const uint8_t FLAT[4] = { 128, 128, 128, 255 }, NOTHING[4] = { 0, 0, 0, 255 };
    begin_character();
    put_number(2); put_number(4); put_number(1); put_number(3); put_number(0); put_number(1); put_number(0);
    put_bone("Bone_Root", -1, 0);
    put_bone(MADE_UP[ELDREDA].hips, 0, 1);
    put_the_cloth();
    put_plain("made_of", MADE_OF_SIDE, STUFF_CLOTH, STUFF_SKIN);
    put_plain("normals", 4, FLAT, NULL);
    put_plain("finish", 4, NOTHING, NULL);
    plain_material(0);
    set_number(LOOK, 1); set_number(MADE_OF, 1); set_number(NORMALS, 2); set_number(FINISH, 3);
    for (size_t i = 0; i < 5; i++) set_number(MATCAPS + i * 4, UINT32_MAX);
    set_number(SKIN, 3);
    put(material, sizeof material);
    put_garment("Panel", &PANEL, 0);
    put_garment("Strap", &STRAP, 0);
    put_garment("Lock", &LOCK, 1);
    write_still(HERE);
}

static void write_text(const char *more)
{
    char text[1024];
    const int length = sprintf_s(text, sizeof text, "name A\nsong song.wav\nvideo rehearsal.mp4\ntempo 60\nbeats 4\nfirst-bar 0\nbegins 0\nsection 1-2 open S\n%s"
                                                     "dancer Eldreda\nmark 0 0\nfile 6_characters_and_dance/Eldreda.character\ndance 6_characters_and_dance/Eldreda.dance\n", more);
    write_file(HERE, L"dance.txt", text, (size_t)length);
}

/* ---- Runs ---- */

static char said[1 << 16];
static void forget(const wchar_t *folder) { wchar_t command[MAX_PATH + 64]; swprintf_s(command, _countof(command), L"rmdir /s /q " HERE L"\\%s 2>nul", folder); _wsystem(command); }
static int clean(const char *look, const char *options)    /* what it ends with; what it says is in said */
{
    char command[1024];
    write_file(HERE, L"dance.look", look, strlen(look));
    sprintf_s(command, sizeof command, "\"build\\clean.exe %s --dance " FOLDER "\\dance.txt --data " FOLDER " >" FOLDER "\\said.txt 2>&1\"", options);
    const int code = system(command);
    FILE *file = fopen(FOLDER "\\said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}

/* The file of cleaned colors, read here number by number. */
static color mended[SIZES][SIDE * SIDE];
static bool open_mended(const wchar_t *path)
{
    uint32_t head[5], numbers[4];
    char name[64];
    FILE *file = _wfopen(path, L"rb");
    bool right = file && fread(head, sizeof head, 1, file) && !memcmp(head, "SUN COLO", 8) && fread(name, sizeof name, 1, file) && !strcmp(name, "made_up_cloth") && fread(numbers, sizeof numbers, 1, file)
              && numbers[0] == SIDE && numbers[1] == SIDE && numbers[2] == SIZES;
    for (int size = 0; right && size < SIZES; size++) right = fread(mended[size], sizeof(color), (size_t)side_of(size) * side_of(size), file) == (size_t)side_of(size) * side_of(size);
    right = right && fgetc(file) == EOF;
    if (file) fclose(file);
    return right;
}
static bool mend_by(const char *look)
{
    forget(L"mended");
    const bool right = clean(look, "--into " FOLDER "\\mended") == 0 && open_mended(HERE L"\\mended\\made_up_cloth.colors");
    if (!right) printf("  it said: %s\n", said);
    return right;
}
static bool is_changed(int size, int x, int y) { return memcmp(mended[size][y * side_of(size) + x], was_at(size, x, y), sizeof(color)) != 0; }
static int changed_in(int left, int top, int right, int bottom)
{
    int count = 0;
    for (int y = top; y < bottom; y++) for (int x = left; x < right; x++) count += is_changed(0, x, y);
    return count;
}
static int changed_on(const struct square_on *s) { return changed_in(s->left, s->top, s->right, s->bottom); }
static int changed_in_all(void) { return changed_in(0, 0, SIDE, SIDE); }

/* ---- What is mended, and what stays ---- */

enum { ROUND = 3, GAP = 8 };                 /* pixels: the soft edge; and how far a piece's colors go on into the gap */
static void of_mending(void)
{
    check(mend_by("texture made_up_cloth\nmend along 48 60 40 100  the edge\n"), "a line of the text is carried out, and its file is as form and reader say");
    const int there = changed_in(48, 60, 88, 160), round = changed_in(48 - ROUND, 60 - ROUND, 88 + ROUND, 160 + ROUND);
    check(there > 40 && changed_in_all() == round, "inside of it the stairs are changed, and beyond it nothing but a soft edge of three pixels, bit by bit");
    bool even = true;
    for (int x = 52; x < 84; x++) { double at_y = 0; for (int y = 74; y < 100; y++) at_y += (LIGHT[0] - mended[0][y * SIDE + x][0]) / (double)(LIGHT[0] - DARK[0]); even &= fabs(100 - at_y - (74.6 + x / 5.0)) < 0.2; }
    check(even, "its edge goes straight on");

    /* The smaller sizes: only what a changed pixel goes into, and as those went. */
    bool only_these = true, same_way = true;
    int smaller = 0;
    for (int size = 1; size < SIZES; size++) for (int y = 0; y < side_of(size); y++) for (int x = 0; x < side_of(size); x++) {
        if (!is_changed(size, x, y)) continue;
        smaller++;
        only_these &= is_changed(size - 1, 2 * x, 2 * y) || is_changed(size - 1, 2 * x + 1, 2 * y) || is_changed(size - 1, 2 * x, 2 * y + 1) || is_changed(size - 1, 2 * x + 1, 2 * y + 1);
        double before = 0, after = 0;
        for (int i = 0; i < 4; i++) { const int at = (2 * y + i / 2) * side_of(size - 1) + 2 * x + i % 2; before += sizes[size - 1][at][0] / 4.0; after += mended[size - 1][at][0] / 4.0; }
        const double went = mended[size][y * side_of(size) + x][0] - was_at(size, x, y)[0];
        if (fabs(after - before) > 8) same_way &= went * (after - before) > 0;
    }
    check(smaller > 0 && only_these, "in the smaller sizes only those pixels are different that a changed one goes into");
    check(same_way, "and they went brighter or darker as those did");

    static color of_place[SIDE * SIDE];
    memcpy(of_place, mended[0], sizeof of_place);

    check(mend_by("# all of it\ntexture made_up_cloth\nmend along all  everything\n"), "all of a texture can be asked for");
    bool as_whole = true;
    for (int y = 60; y < 160; y++) for (int x = 48; x < 88; x++) as_whole &= !memcmp(mended[0][y * SIDE + x], of_place[y * SIDE + x], sizeof(color));
    check(as_whole, "a place that is asked for alone is mended as with all the rest,");
    check(changed_on(&PANEL) > 100 && changed_on(&STRAP) > 40, "then every piece is mended,");
    check(!changed_on(&LOCK) && !changed_on(&SKIN_THERE), "but neither hair nor skin");
    check(changed_in(PANEL.right, 20, PANEL.right + GAP, 170) > 0 && !changed_in(PANEL.right + GAP, 0, STRAP.left - GAP, SIDE), "its colors go on into the gap beside it, so that no seam shows, and end there");

    check(mend_by("texture made_up_cloth\nleave piece 60 30  not this one\nmend along all  everything\n") && !changed_on(&PANEL) && changed_on(&STRAP) > 40, "a piece that is to be left alone is");
    check(mend_by("texture made_up_cloth\nleave 144 16 96 48  not here\nmend along all  everything\n") && !changed_in(144, 16, 240, 64) && changed_in(144, 64, 240, 112) > 10, "and so is a rectangle");
}

static void of_slips(void)
{
    static const struct { const char *look, *says, *what; } SLIPS[] = {
        { "texture made_up_shoe\nleave all  why\n", "Nobody wears a texture called made_up_shoe", "a name that nobody wears" },
        { "texture made_up_cloth\nmend along 200 200 100 100  too far\n", "goes beyond its 256 by 256 pixels", "a place beyond the texture" },
        { "texture made_up_cloth\nleave piece 128 128  the gap\nmend along all  edges\n", "at pixel 128, 128 lies no cloth", "a piece where there is none" },
        { "texture made_up_cloth\nmend sharper all  edges\n", "line 2: mend needs along or even", "a way of mending that is not known" },
        { "mend along all  edges\n", "line 1: a line \"texture\" has to come before", "a line without a texture" },
        { "texture made_up_cloth\nmend along 10 10 20  short\n", "line 2: it has to say where", "a place without its height" },
        { "texture made_up_cloth\nmend along all\n", "line 2: it has to say what lies there", "a line that does not say what for" },
        { "texture made_up_cloth\nleave all  all\n", "nothing to do", "a text that mends nothing" },
    };
    for (int i = 0; i < _countof(SLIPS); i++) {
        char what[128];
        forget(L"slip");
        const bool said_it = clean(SLIPS[i].look, "--into " FOLDER "\\slip") != 0 && strstr(said, SLIPS[i].says);
        if (!said_it) printf("  it said: %s\n", said);
        sprintf_s(what, sizeof what, "%s is refused, it is said why, and nothing is left behind", SLIPS[i].what);
        check(said_it && GetFileAttributesW(HERE L"\\slip") == INVALID_FILE_ATTRIBUTES && GetFileAttributesW(HERE L"\\slip.part") == INVALID_FILE_ATTRIBUTES, what);
    }
}

/* ---- The survey ---- */

static bool file_has(const wchar_t *path, const char *words)
{
    static char text[1 << 16];
    FILE *file = _wfopen(path, L"rb");
    text[file ? fread(text, 1, sizeof text - 1, file) : 0] = 0;
    if (file) fclose(file);
    return strstr(text, words) != NULL;
}
static void of_the_survey(void)
{
    char why[REASON_ROOM];
    rgba *close_up = NULL;
    int wide = 0, high = 0;
    forget(L"survey");
    check(clean("texture made_up_cloth\nleave 144 16 96 96  the strap\n", "--survey --into " FOLDER "\\survey") == 0, "the survey runs");
    check(file_has(HERE L"\\survey\\survey.txt", "stairs along an edge     made_up_cloth") && file_has(HERE L"\\survey\\survey.html", "Eldreda, default outfit: stairs along an edge"), "it lists the stairs, and whose they are");
    check(png_read(HERE L"\\survey\\place-01.png", &close_up, &wide, &high, why) && wide == 2 * high + 16, "with a close-up, as it is and as it would be");
    int grey = 0, cloth = 0, different = 0;
    for (int i = 0; close_up && i < high * high; i++) {
        const uint8_t *is = close_up[i / high * wide + i % high], *made = close_up[i / high * wide + i % high + high + 16];
        grey += is[0] == 128 && is[1] == 128 && is[2] == 128;
        cloth += !memcmp(is, DARK, 3) || !memcmp(is, LIGHT, 3);
        different += memcmp(is, made, 3) != 0;
    }
    check(cloth > 0 && grey > 0 && cloth + grey == high * high && different > 0 && different < cloth / 4, "that shows cloth, and grey for all that is never touched");
    free(close_up);
    forget(L"mended");
    check(clean("", "--look " FOLDER "\\survey\\survey.look --into " FOLDER "\\mended") == 0 && open_mended(HERE L"\\mended\\made_up_cloth.colors") && changed_on(&PANEL) > 40, "its lines can be carried out as they are");
}

/* ---- Pictures that came back ---- */

enum { SENT = 160, MASK_FROM = 60, MASK_TO = 90, SPILLS = 2, STITCH = 20 };    /* pixels; and by how many levels a stitch is brighter or darker */
static color sent[SENT * SENT], returned[SENT * SENT];
static void keep_picture(const wchar_t *name, const color *pixels, int wide, int high)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, _countof(path), HERE L"\\painted\\%s", name);
    check(SUCCEEDED(png_write(path, (const uint8_t *)pixels, wide, high, (UINT)wide * 4)), "a picture can be written");
}
static bool is_masked(int x, int y) { return x >= MASK_FROM && y >= MASK_FROM && x < MASK_TO && y < MASK_TO; }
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
    const bool is = take(SENT, SENT) != 0 && strstr(said, "is refused: ") && strstr(said, says);
    if (!is) printf("  it said: %s\n", said);
    check(is, what);
}
static void of_pictures_that_came_back(void)
{
    static color mask[SENT * SENT];
    CreateDirectoryW(HERE L"\\painted", NULL);
    for (int y = 0; y < SENT; y++) for (int x = 0; x < SENT; x++) {
        const bool cloth = is_in(&PANEL, x, y);
        for (int k = 0; k < 3; k++) { sent[y * SENT + x][k] = cloth ? was_at(0, x, y)[k] : 128; mask[y * SENT + x][k] = is_masked(x, y) ? 255 : 0; }
        sent[y * SENT + x][3] = mask[y * SENT + x][3] = 255;
    }
    keep_picture(L"piece.png", (const color *)sent, SENT, SENT);
    keep_picture(L"mask.png", (const color *)mask, SENT, SENT);

    paint_well();
    const bool taken = take(SENT, SENT) == 0 && open_mended(HERE L"\\mended\\made_up_cloth.colors");
    if (!taken) printf("  it said: %s\n", said);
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
    check(take(SENT, SENT - 8) != 0 && strstr(said, "another size"), "one of another size is refused");
    paint_well();
    for (int y = 0; y < SENT; y++) for (int x = 0; x < SENT; x++) for (int k = 0; k < 3; k++) returned[y * SENT + x][k] = (uint8_t)(returned[y * SENT + x][k] + 24 * (y - SENT / 2) / SENT);
    refused("light or shadow", "one with a gradient over it is refused");
    paint_well();
    for (int i = 0; i < SENT * SENT; i++) returned[i][2] = (uint8_t)(returned[i][2] + 12);
    refused("another palette", "one with another palette is refused");
    paint_well();
    for (int y = 100; y < 132; y++) for (int x = 60; x < 92; x++) for (int k = 0; k < 3; k++) returned[y * SENT + x][k] = (uint8_t)(returned[y * SENT + x][k] + ((x + y) % 2 ? 12 : -12));
    refused("where nobody asked for it", "one that is changed outside of the mask is refused");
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
    rgba *piece = open_asked(HERE L"\\asked\\piece.png"), *mask = open_asked(HERE L"\\asked\\mask.png");
    if (!piece || !mask) return;
    bool only_cloth = true, right_mask = true;
    int cloths = 0, white = 0;
    for (int y = 0; y < ASKED_SIDE; y++) for (int x = 0; x < ASKED_SIDE; x++) {
        const uint8_t *p = piece[y * ASKED_SIDE + x], *m = mask[y * ASKED_SIDE + x];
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
    free(piece); free(mask);

    check(clean(LOOK, "--judge " FOLDER "\\asked") != 0 && strstr(said, "returned.png"), "without an answer there is nothing to judge");
    CopyFileW(HERE L"\\asked\\piece.png", HERE L"\\asked\\returned.png", FALSE);
    check(clean(LOOK, "--judge " FOLDER "\\asked") == 0, "an answer that is as it was sent may be used");
    CopyFileW(HERE L"\\asked\\mask.png", HERE L"\\asked\\returned.png", FALSE);
    check(clean(LOOK, "--judge " FOLDER "\\asked") != 0, "and one that is something else may not");
    check(clean(LOOK, "--ask") == 0 && strstr(said, "is there already") && file_has(HERE L"\\asked\\ask.txt", "a finer weave"), "what was asked once is not put together again");
    check(clean("texture made_up_cloth\npainted all everything  x\n", "--ask") != 0 && strstr(said, "is asked for 2048 by 2048 pixels at most"), "a whole texture is never asked for");
    check(clean("texture made_up_cloth\nmend along all  x\n", "--ask") != 0 && strstr(said, "nothing to ask for"), "and nothing if no line wants it");
}

/* ---- In the viewer ---- */

static void of_the_viewer(void)
{
    dance_file = HERE L"\\dance.txt";
    static const char SCRIPT[] = "0 key H\n0 wheel 8\n0 write\n0 picture first\n0 key C\n0 write\n0 picture second\n0 key C\n0 picture third\n";
    write_text("");
    show("clean-without", HERE, SCRIPT);
    check(nth_shown("\ncolors of the game", 1) && !nth_shown("\ncolors cleaned", 0), "without a folder of cleaned colors there are only those of the game, whatever is pressed");
    const struct picture today = open_picture("first"), still = open_picture("second");
    check(same_picture(&today, &still), "and C changes nothing");
    mend_by("texture made_up_cloth\nmend along all  everything\n");
    write_text("clean-colors mended\n");
    show("clean-with", HERE, SCRIPT);
    const struct picture cleaned = open_picture("first"), own = open_picture("second"), again = open_picture("third");
    check(nth_shown("\ncolors cleaned", 0) && nth_shown("\ncolors of the game", 0) > nth_shown("\ncolors cleaned", 0), "with one the cleaned ones are seen, until C is pressed");
    check(!same_picture(&cleaned, &own) && same_picture(&own, &today), "with the colors of the game the picture is as it was without any others, bit by bit");
    check(same_picture(&again, &cleaned), "C once more, and the cleaned ones are back");

    /* She gets another cloth of the same name: then the file was made from what is no longer worn. */
    sizes[0][0][0] ^= 2;
    write_her();
    show("clean-other", HERE, "0 write\n");
    check(nth_shown("damaged mended/made_up_cloth.colors: it was made from another texture", 0) && nth_shown("\ncolors of the game", 0), "colors that were made from another texture are not shown, and that is said");
    dance_file = NULL;
}

int main(void)
{
    CreateDirectoryW(L"build\\tests", NULL);
    CreateDirectoryW(HERE, NULL);
    CreateDirectoryW(HERE L"\\6_characters_and_dance", NULL);
    paint_cloth();
    write_her();
    write_text("");
    of_mending();
    of_slips();
    of_the_survey();
    of_pictures_that_came_back();
    of_asking();
    of_the_viewer();
    return finish();
}
