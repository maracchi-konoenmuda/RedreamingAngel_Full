/* made_up_cloth.h: one who wears a made-up cloth, a text of what is to be mended, and runs of build\tools\clean.exe on them.
 * In:     HERE and FOLDER, the test's own folder below build\tests, as wide and as plain letters
 * Out:    the cloth before, pixel by pixel; what was said; and the cloth after
 * Test:   tests/9_clean/test_clean.c
 *
 * The cloth is packed as the game's are, and has what these have: a slanted edge with stairs across two pieces, skin in the middle of one, hair beside it, and a gap round all of them, with skin in it too.
 * What it was before is known here pixel by pixel, so that a single one that changed where it should not is found. */
#pragma once
#include "../../src/shared/png.c"
#include "../../src/shared/reason.c"
#include "../5_play/made_up_look.h"

/* ---- The cloth ---- */

enum { SIDE = 256, SIZES = 9, MADE_OF_SIDE = 64, IN_ONE = SIDE / MADE_OF_SIDE };
typedef uint8_t color[4];
static const color DARK = { 41, 61, 91, 255 }, LIGHT = { 201, 181, 91, 255 };    /* odd, so that packing keeps them as they are */
struct square_on { int left, top, right, bottom; };
static const struct square_on PANEL = { 16, 16, 112, 240 }, STRAP = { 144, 16, 240, 112 }, LOCK = { 144, 144, 240, 240 }, SKIN_THERE = { 16, 176, 44, 240 };
static const struct square_on SKIN_IN_GAP = { 4, 140, 12, 160 };    /* beside cloth, where no triangle lies */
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
    for (int y = 0; y < side; y++) for (int x = 0; x < side; x++) put(skin && (is_in(&SKIN_THERE, x * IN_ONE, y * IN_ONE) || is_in(&SKIN_IN_GAP, x * IN_ONE, y * IN_ONE)) ? skin : all, 4);
}

/* As it lies on the cloth, so it hangs on her: 1 m for its whole width. The audience sees it as it is painted. */
static bool strap_twice;                     /* once more, mirrored, as gloves and boots are */
static void put_garment(const char *name, const struct square_on *s, int is_hair, bool mirrored)
{
    const uint8_t marks[4] = { 0, 128, (uint8_t)(is_hair ? 32 : 0), 0 };
    put_part_head(name, 1, 4, 6, NO_HEAD);
    for (int i = 0; i < 4; i++) {
        const double u = (i % 2 ? s->right : s->left) / (double)SIDE, v = (i / 2 ? s->bottom : s->top) / (double)SIDE;
        put_vertex((double[]){ mirrored ? u - 0.5 : 0.5 - u, 0.5 - v, 0.3 }, (double[]){ u, v, u, v }, (double[]){ 0, 0, 1 }, (double[]){ -1, 0, 0, 1 }, marks);
    }
    put_joint(1);
    put(mirrored ? (uint32_t[]){ 0, 2, 1, 1, 2, 3 } : (uint32_t[]){ 0, 1, 2, 1, 3, 2 }, 6 * sizeof(uint32_t));
    put_number(0); put_number(6); put_number(0);
}

static void write_her(void)
{
    static const uint8_t FLAT[4] = { 128, 128, 128, 255 }, NOTHING[4] = { 0, 0, 0, 255 };
    begin_character();
    put_number(2); put_number(4); put_number(1); put_number(3 + strap_twice); put_number(0); put_number(1); put_number(0);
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
    put_garment("Panel", &PANEL, 0, false);
    put_garment("Strap", &STRAP, 0, false);
    if (strap_twice) put_garment("Other", &STRAP, 0, true);
    put_garment("Lock", &LOCK, 1, false);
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
    sprintf_s(command, sizeof command, "\"build\\tools\\clean.exe %s --dance " FOLDER "\\dance.txt --data " FOLDER " >" FOLDER "\\said.txt 2>&1\"", options);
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

enum { ROUND = 3, GAP = 8 };                 /* pixels: the soft edge; and how far a piece's colors go on into the gap */

static bool file_has(const wchar_t *path, const char *words)
{
    static char text[1 << 16];
    FILE *file = _wfopen(path, L"rb");
    text[file ? fread(text, 1, sizeof text - 1, file) : 0] = 0;
    if (file) fclose(file);
    return strstr(text, words) != NULL;
}

static void begin_with_cloth(void)
{
    CreateDirectoryW(L"build\\tests", NULL);
    CreateDirectoryW(HERE, NULL);
    CreateDirectoryW(HERE L"\\6_characters_and_dance", NULL);
    paint_cloth();
    write_her();
    write_text("");
}
