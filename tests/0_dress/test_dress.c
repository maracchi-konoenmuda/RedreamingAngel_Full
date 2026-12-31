/* test_dress.c: has a made-up character put on made-up clothes, compares the outfit's file with the one that has to come out, and gives the tool what cannot be right.
 * In:     build/tools/dress.exe
 * Out:    what was wrong; ends with 1 if anything was
 *
 * Her parts are hair, body, cloak and face. The clothes take the place of the body, and the cloak goes: so the face has another number then, which its shape has to name. */
#include "../5_play/made_up_dance.h"
#include <math.h>

static const wchar_t HERE[] = L"build\\tests\\dress", MOD[] = L"build\\tests\\dress\\mod";
static const wchar_t HER_FILE[] = L"Ada.character", OUTFIT[] = L"Ada.Dusk.outfit", TEXT_FILE[] = L"dusk.clothes";
static const char TEXT[] =
    "# made up\n\noutfit Dusk\ncharacter Ada.character\nfolder mod\ninto Ada.Dusk.outfit\ninstead-of Body\nleaves-off Cloak\n"
    "places places.buf\nweights weights.buf\nuvs uvs.buf\ntriangles triangles.ib\ncolors colors.dds\nnormals normals.bmp\nmade-of made_of.dds\nfinish finish.dds\n"
    "piece 6 3 a sleeve\npiece 0 3 the front, \"all\" of it\n";
static int passed, failed;
static char said[65536];

static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; it said:\n%s\n", what, said); }
}

/* ---- The clothes ---- */

/* The corners of the mod, of which the taken triangles use 0, 2, 3 and 5. A uv is a number of 16 bits, and what it stands for. */
struct uv { uint16_t bits; double is; };
static const struct uv HALF = { 0x3800, 0.5 }, MINUS_TWO = { 0xC000, -2 }, THIRD = { 0x3555, 1365 / 4096.0 }, SMALLEST = { 0x0001, 1 / 16777216.0 }, NONE_AT_ALL = { 0, 0 };
enum { CORNERS = 6, NUMBERS = 12, TAKEN = 4 };
static const uint32_t TRIANGLES[NUMBERS] = { 0, 2, 3,  1, 4, 1,  5, 3, 2,  4, 4, 4 }, TAKEN_CORNERS[TAKEN] = { 0, 2, 3, 5 }, TAKEN_TRIANGLES[6] = { 3, 2, 1,  0, 1, 2 };

static const double *place_of(uint32_t i)     /* place, normal, tangent */
{
    static double p[10];
    for (int k = 0; k < 10; k++) p[k] = i + k / 8.0;
    return p;
}
static struct uv uv_of(uint32_t i, int k) { const struct uv all[] = { HALF, MINUS_TWO, THIRD, SMALLEST, NONE_AT_ALL }; return all[(i + (uint32_t)k) % 5]; }
static uint32_t marks_of(uint32_t i) { return 0x40302010u + i; }
static const double WEIGHTS[4] = { 0.5, 0.25, 0.25, 0 };
static uint32_t joint_of(uint32_t i, int k) { return (i + (uint32_t)k) % 2; }

static void begin(void) { file_size = 0; }
static void end(const wchar_t *folder, const wchar_t *name) { write_file(folder, name, file_bytes, file_size); }

static void write_shape(void)
{
    begin();
    for (uint32_t i = 0; i < CORNERS; i++) put_floats(10, place_of(i));
    end(MOD, L"places.buf");
    begin();
    for (uint32_t i = 0; i < CORNERS; i++) { put_floats(4, WEIGHTS); for (int k = 0; k < 4; k++) put_number(joint_of(i, k)); }
    end(MOD, L"weights.buf");
    begin();
    for (uint32_t i = 0; i < CORNERS; i++) {
        put_number(marks_of(i));
        for (int k = 0; k < 2; k++) put(&(uint16_t){ uv_of(i, k).bits }, 2);
        put_floats(2, (double[]){ i, -0.5 });
        for (int k = 2; k < 4; k++) put(&(uint16_t){ uv_of(i, k).bits }, 2);
    }
    end(MOD, L"uvs.buf");
    write_file(MOD, L"triangles.ib", TRIANGLES, sizeof TRIANGLES);
}

/* 8 by 8 pixels in four sizes, of 4, 1, 1 and 1 packed blocks. */
enum { PACKED_BYTES = 7 * 16, SRGB = 99, LINEAR = 98, BRIGHT = 95 };
static void put_blocks(uint32_t format) { for (uint32_t i = 0; i < PACKED_BYTES; i++) put(&(uint8_t){ (uint8_t)(i * 5 + format) }, 1); }
static void write_packed(const wchar_t *name, uint32_t format)
{
    begin();
    put("DDS ", 4);
    const uint32_t first[] = { 124, 0x21007, 8, 8, 64, 1, 4 };
    put(first, sizeof first);
    for (int i = 0; i < 11; i++) put_number(0);
    put_number(32); put_number(4); put("DX10", 4);
    for (int i = 0; i < 10; i++) put_number(0);
    put_number(format); put_number(3); put_number(0); put_number(1); put_number(0);
    put_blocks(format);
    end(MOD, name);
}

/* The normals are twice as wide as may be, and as high as they cannot be halved twice. */
enum { NORMALS_WIDE = 4096, NORMALS_HIGH = 2 };
static uint8_t normal_at(int x, int y, int k) { return (uint8_t)((x * 7 + y * 101 + k * 53 + x / 256) % 251); }    /* k: red, green, blue */
static void write_picture(const wchar_t *name, int wide, int high)
{
    const uint32_t row = ((uint32_t)wide * 3 + 3) & ~3u;
    BITMAPFILEHEADER start = { .bfType = 0x4D42, .bfSize = 54 + row * (uint32_t)high, .bfOffBits = 54 };
    BITMAPINFOHEADER info = { .biSize = 40, .biWidth = wide, .biHeight = high, .biPlanes = 1, .biBitCount = 24 };
    begin();
    put(&start, sizeof start); put(&info, sizeof info);
    for (int y = high - 1; y >= 0; y--) {
        for (int x = 0; x < wide; x++) for (int k = 2; k >= 0; k--) put(&(uint8_t){ normal_at(x, y, k) }, 1);
        put(&(uint32_t){ 0 }, row - (uint32_t)wide * 3);
    }
    end(MOD, name);
}

static void write_mod(void)
{
    write_shape();
    write_packed(L"colors.dds", SRGB);
    write_packed(L"made_of.dds", BRIGHT);
    write_packed(L"finish.dds", LINEAR);
    write_picture(L"normals.bmp", NORMALS_WIDE, NORMALS_HIGH);
}

/* ---- She, and what has to come out ---- */

enum her_fault { SHE_IS_RIGHT, CLOAK_BY_THE_SAME_PAINT, NO_DRAWN_LOOK, FACE_ON_BODY, BODY_OF_TWO_PAINTS, BODY_NOT_SEEN };
enum { HAIR_PAINT, BODY_PAINT, CLOAK_PAINT, PAINTS };

static void put_her_paint(int which, enum her_fault fault, int changed)
{
    enum { TEXTURE = 64, LOOK = 108, NORMALS = 112, MADE_OF = 116, FINISH = 120 };
    const size_t at = file_size;
    put_paint(0);
    if (which == BODY_PAINT && fault != NO_DRAWN_LOOK) number_at(at + LOOK, 1);
    if (!changed || which != BODY_PAINT) return;
    number_at(at + TEXTURE, 1); number_at(at + NORMALS, 2); number_at(at + MADE_OF, 3); number_at(at + FINISH, 4);
}

static void put_body_head(uint32_t vertices, uint32_t indices, uint32_t patches)
{
    put_words("Body", 64);
    put_number(1); put_number(vertices); put_number(2); put_number(indices); put_number(patches);
    put_number(UINT32_MAX);
    put_floats(6, (double[]){ 0, 0, 1, 0, 1, 0 });
}
static void put_body_joints(void)
{
    for (uint32_t bone = 1; bone < 3; bone++) { put_number(bone); put_floats(12, (double[]){ 1, 0, 0, bone, 0, 1, 0, 0, 0, 0, 1, 0 }); }
}
static void put_her_body(enum her_fault fault)    /* one triangle, on two joints */
{
    const uint32_t patches = fault == BODY_NOT_SEEN ? 0 : fault == BODY_OF_TWO_PAINTS ? 2 : 1;
    put_body_head(3, 3, patches);
    for (int i = 0; i < 3; i++) { for (int k = 0; k < 7; k++) put_float(i * k); put_number(0); put_number(0); put_floats(4, (double[]){ 1, 0, 0, 0 }); for (int k = 0; k < 10; k++) put_float(k); }
    put_body_joints();
    for (uint32_t i = 0; i < 3; i++) put_number(i);
    for (uint32_t i = 0; i < patches; i++) { put_number(0); put_number(3); put_number(i ? CLOAK_PAINT : BODY_PAINT); }
}
static void put_new_body(void)
{
    put_body_head(TAKEN, 6, 1);
    for (int n = 0; n < TAKEN; n++) {
        const uint32_t i = TAKEN_CORNERS[n];
        put_floats(3, place_of(i));
        for (int k = 0; k < 4; k++) put_float(uv_of(i, k).is);
        for (int k = 0; k < 4; k++) put(&(uint16_t){ (uint16_t)joint_of(i, k) }, 2);
        put_floats(4, WEIGHTS);
        put_floats(7, place_of(i) + 3);
        put_number(marks_of(i));
        put_floats(2, (double[]){ i, -0.5 });
    }
    put_body_joints();
    put(TAKEN_TRIANGLES, sizeof TAKEN_TRIANGLES);
    put_number(0); put_number(6); put_number(BODY_PAINT);
}

static void put_her_parts(enum her_fault fault, int dressed)
{
    static const double MIDDLE[3] = { 0, 0, 0 }, HALF_OF_IT[3] = { 0.1, 0.1, 0.1 };
    put_box("Hair", 1, 2, MIDDLE, HALF_OF_IT, 0.25, 0.25, 0.75, HAIR_PAINT);
    if (dressed) put_new_body(); else put_her_body(fault);
    if (!dressed) put_box("Cloak", 1, 1, MIDDLE, HALF_OF_IT, 0.25, 0.25, 0.75, CLOAK_PAINT);
    put_box("Face", 1, 1, MIDDLE, HALF_OF_IT, 0.75, 0.75, 0.75, fault == CLOAK_BY_THE_SAME_PAINT ? BODY_PAINT : HAIR_PAINT);
    if (fault != FACE_ON_BODY) { put_shape("Out", dressed ? 2 : 3, 0.2); return; }
    put_words("Out", 64); put_number(1); put_number(1); put_number(0); put_floats(3, (double[]){ 0, 0, 1 });
}

static void put_her_bones(void) { put_bone("Bone_Root", -1, 0); put_bone("Bip001", 0, 1); put_bone("Hair", 1, 0.6); put_bone("Skirt", 1, -0.6); }
static void put_her_clips(int dressed)
{
    for (int i = 0; i < CLIPS; i++) {
        const enum made_up_clip c = IN_DEFAULT[i];
        const int then = followed_by(c);
        put_clip(HER_CLIPS[c].name, HER_CLIPS[c].use, HER_CLIPS[c].goes_round, then < 0 ? UINT32_MAX : place_among(IN_DEFAULT, then), HER_CLIPS[c].frames, dressed ? 0 : HER_CLIPS[c].tracks, 0);
        if (!dressed) put_clip_tracks(c, 0);
    }
    put_rest(IN_DEFAULT);
}

static uint32_t write_her(enum her_fault fault)
{
    file_size = 20;
    put_words("Ada in the game", 64); put_words("Default", 64);
    const uint32_t counts[] = { 4, 1, PAINTS, 4, 1, CLIPS, 2 };
    put(counts, sizeof counts);
    put_her_bones();
    put_colors("colors", 0);
    for (int i = 0; i < PAINTS; i++) put_her_paint(i, fault, 0);
    put_her_parts(fault, 0);
    put_her_clips(0);
    const uint32_t checksum = close_file(HER_MARK, MADE_UP_VERSION);
    end(HERE, HER_FILE);
    return checksum;
}

/* Each size of the normals is the mean of the picture as it came, rounded once. */
static void put_normals(void)
{
    put_words("Ada in the game_Dusk_normals", 64);
    put_number(28); put_number(2048); put_number(1); put_number(12); put_number(4095 * 4);
    for (int wide = 2048; wide; wide /= 2) for (int x = 0; x < wide; x++) for (int k = 0; k < 4; k++) {
        const int each = NORMALS_WIDE / wide;
        int sum = 0;
        for (int i = 0; i < each; i++) for (int y = 0; y < NORMALS_HIGH; y++) sum += k == 3 ? 255 : normal_at(x * each + i, y, k);
        put(&(uint8_t){ (uint8_t)((sum + each * NORMALS_HIGH / 2) / (each * NORMALS_HIGH)) }, 1);
    }
}
static void put_packed(const char *name, uint32_t format)
{
    put_words(name, 64);
    put_number(format); put_number(8); put_number(8); put_number(4); put_number(PACKED_BYTES);
    put_blocks(format);
}

static void build_expected(uint32_t checksum)    /* into file_bytes */
{
    file_size = 20;
    put_words("Ada in the game", 64); put_words("Dusk", 64);
    put_number(checksum);
    const uint32_t counts[] = { 4, 5, PAINTS, 3, 1, CLIPS, 2 };
    const int32_t shared[] = { 0, 1, 2, 3,  0, -1, -1, -1, -1,  0,  0, 1, 2, 3 };    /* bones, textures, shapes, clips */
    put(counts, sizeof counts);
    put(shared, sizeof shared);
    put_her_bones();
    put_packed("Ada in the game_Dusk_colors", SRGB);
    put_normals();
    put_packed("Ada in the game_Dusk_made-of", BRIGHT);
    put_packed("Ada in the game_Dusk_finish", LINEAR);
    for (int i = 0; i < PAINTS; i++) put_her_paint(i, SHE_IS_RIGHT, 1);
    put_her_parts(SHE_IS_RIGHT, 1);
    put_her_clips(1);
    close_file(OUTFIT_MARK, MADE_UP_VERSION);
}

/* ---- The tool ---- */

static size_t read_file(const wchar_t *name, uint8_t *to, size_t room)    /* 0 if it is not there */
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", HERE, name);
    FILE *file = _wfopen(path, L"rb");
    if (!file) return 0;
    const size_t size = fread(to, 1, room, file);
    fclose(file);
    return size;
}

static const char HER_DATA[] = "build\\tests\\dress";
static const char *data = HER_DATA;    /* the folder that the tool is given */

static int dress(const char *text)     /* NULL: there is no such file */
{
    char command[1024];
    write_file(HERE, TEXT_FILE, text, text ? strlen(text) : 0);
    if (!text) DeleteFileW(L"build\\tests\\dress\\dusk.clothes");
    sprintf_s(command, sizeof command, "\"build\\tools\\dress.exe --data %s build\\tests\\dress\\dusk.clothes >build\\tests\\dress\\said.txt 2>&1\"", data);
    const int code = system(command);
    said[read_file(L"said.txt", (uint8_t *)said, sizeof said - 1)] = 0;
    return code;
}

static uint8_t expected[1 << 20], came[1 << 20];
static size_t expected_size;
static int came_as_expected(void) { return read_file(OUTFIT, came, sizeof came) == expected_size && !memcmp(came, expected, expected_size); }

/* What cannot be right is said, and the outfit that was there before stays as it was. */
static void refuses(const char *text, const char *says)
{
    const int code = dress(text);
    uint8_t one;
    check(code == 3 && strstr(said, says) != NULL && strstr(said, "Nothing was written."), says);
    check(came_as_expected() && !read_file(L"Ada.Dusk.outfit.tried", &one, 1), "what was refused changes nothing, and leaves nothing behind");
}

/* The text with one of its pieces put in another's place. */
static const char *with(const char *piece, const char *instead)
{
    static char text[4096];
    const char *at = strstr(TEXT, piece);
    if (!at) { check(0, piece); return TEXT; }
    sprintf_s(text, sizeof text, "%.*s%s%s", (int)(at - TEXT), TEXT, instead, at + strlen(piece));
    return text;
}

static const char *times(const char *what, int count)    /* one after the other */
{
    static char all[2048];
    all[0] = 0;
    while (count--) strcat_s(all, sizeof all, what);
    return all;
}

/* One more than there is room for, or one letter. */
static void refuses_too_much(void)
{
    char line[1024];
    refuses(with("piece 6 3 a sleeve\n", times("piece 6 3 a sleeve\n", 64)), "line 81: there are too many pieces; 64 are the most.");
    refuses(with("leaves-off Cloak\n", times("leaves-off Cloak\n", 17)), "line 24: too much is left off; 16 parts are the most.");
    sprintf_s(line, sizeof line, "outfit %s", times("D", 64));
    refuses(with("outfit Dusk", line), "line 3: this is too long; 63 letters are the most.");
    sprintf_s(line, sizeof line, "leaves-off %s", times("C", 64));
    refuses(with("leaves-off Cloak", line), "line 8: this is too long; 63 letters are the most.");
    sprintf_s(line, sizeof line, "piece 6 3 %s", times("s", 64));
    refuses(with("piece 6 3 a sleeve", line), "line 17: piece needs the first of its numbers");
    sprintf_s(line, sizeof line, "folder %s", times("m", 128));
    refuses(with("folder mod", line), "line 5: the name of this file is too long.");
    sprintf_s(line, sizeof line, "# %s", times("made up ", 70));
    refuses(with("# made up", line), "line 1: this line is too long.");
    sprintf_s(line, sizeof line, "outfit %s\ncharacter Ada.character\nfolder mod\ninto New.outfit", times("D", 50));    /* with her name and "colors" it is too long for a texture's */
    refuses(with("outfit Dusk\ncharacter Ada.character\nfolder mod\ninto Ada.Dusk.outfit", line), "the outfit's name is too long.");
    sprintf_s(line, sizeof line, "%s%s", HER_DATA, times("\\.", 250));    /* the same folder, by a path that is hardly shorter than there is room for */
    data = line;
    refuses(TEXT, "the path of Ada.character is too long.");
    data = HER_DATA;
}

static void refuses_texts(void)
{
    refuses(NULL, "dusk.clothes: it cannot be opened.");
    refuses(with("outfit Dusk", "outfits Dusk"), "dusk.clothes: line 3: there is no word \"outfits\".");
    refuses(with("outfit Dusk", "outfit"), "line 3: nothing stands after \"outfit\".");
    refuses(with("folder mod", "outfit Dawn"), "line 5: \"outfit\" stands here a second time.");
    refuses(with("folder mod", "character mod"), "line 5: \"character\" stands here a second time.");
    refuses(with("finish finish.dds\n", ""), "a line \"finish\" is missing.");
    refuses(with("piece 6 3 a sleeve", "piece 6 3"), "line 17: piece needs the first of its numbers, how many they are, and what it is");
    refuses(with("piece 6 3", "piece -6 3"), "line 17: piece needs the first of its numbers");
    refuses(with("piece 6 3", "piece 6 4"), "line 17: a piece has three numbers for each triangle, and 4 is no multiple of three.");
    refuses(with("piece 6 3 a sleeve\npiece 0 3 the front, \"all\" of it\n", ""), "it names no piece, so there is nothing to put on.");
    refuses(with("into Ada.Dusk.outfit", "into Ada.character"), "what \"into\" names has to end in .outfit.");
    refuses(with("character Ada.character", "character Bea.character"), "Bea.character: Windows cannot open it");
    refuses(with("instead-of Body", "instead-of Coat"), "she has no part called \"Coat\".");
    refuses(with("leaves-off Cloak", "leaves-off Cape"), "she has no part called \"Cape\".");
    refuses(with("leaves-off Cloak", "leaves-off Body"), "\"Body\" is named twice among what goes.");
    refuses(with("leaves-off Cloak", "leaves-off Face"), "the part \"Face\" cannot go: the shape \"Out\" of her face moves it.");
    refuses(with("piece 6 3", "piece 6 9"), "triangles.ib: the piece \"a sleeve\" goes from 6 on over 9 numbers, and there are only 12.");
    refuses(with("piece 6 3", "piece 15 3"), "triangles.ib: the piece \"a sleeve\" goes from 15 on over 3 numbers, and there are only 12.");
    refuses(with("weights weights.buf", "weights nowhere.buf"), "nowhere.buf: it cannot be opened. Is it there?");
    refuses(with("finish finish.dds", "finish colors.dds"), "colors.dds: it is of format 99, and 95 (BC6H) or 98 (BC7) is needed.");
    refuses(with("colors colors.dds", "colors finish.dds"), "finish.dds: it is of format 98, and 99 (BC7, sRGB) is needed.");
    refuses(with("colors colors.dds", "colors normals.bmp"), "normals.bmp: it is not a .dds file that says its format by Direct3D's number.");
    refuses(with("normals normals.bmp", "normals triangles.ib"), "triangles.ib: ");
}

/* A file of the clothes that is wrong: another size, or a number that is put into it. */
static void refuses_file(const wchar_t *name, long long longer, size_t at, uint32_t number, const char *says)
{
    wchar_t within[MAX_PATH];
    static uint8_t bytes[1 << 20];
    swprintf_s(within, MAX_PATH, L"mod\\%s", name);
    size_t size = read_file(within, bytes, sizeof bytes);
    if (longer) size = (size_t)((long long)size + longer);
    else memcpy(bytes + at, &number, 4);
    write_file(MOD, name, bytes, size);
    refuses(TEXT, says);
    write_mod();
}

static void refuses_files(void)
{
    const uint32_t not_a_number = 0x7FC00000, two = 0x40000000, infinite_uv = 0x7C00;    /* the last of 16 bits */
    refuses_file(L"places.buf", 1, 0, 0, "places.buf: it is of a wrong size: it has 241 bytes, and each corner takes 40.");
    refuses_file(L"places.buf", -240, 0, 0, "places.buf: it is of a wrong size: it has 0 bytes, and each corner takes 40.");
    refuses_file(L"weights.buf", -32, 0, 0, "weights.buf: it is of a wrong size: it has 160 bytes, and the 6 corners of places.buf need 192.");
    refuses_file(L"uvs.buf", 20, 0, 0, "uvs.buf: it is of a wrong size: it has 140 bytes, and the 6 corners of places.buf need 120.");
    refuses_file(L"triangles.ib", 2, 0, 0, "triangles.ib: it is of a wrong size: it has 50 bytes, and each number takes 4.");
    refuses_file(L"weights.buf", 0, 2 * 32 + 16, 2, "weights.buf: corner 2 hangs on joint 2, and Body has only 2.");
    refuses_file(L"triangles.ib", 0, 7 * 4, 6, "triangles.ib: the piece \"a sleeve\" has a triangle with corner 6, and there are only 6.");
    refuses_file(L"places.buf", 0, 3 * 40, not_a_number, "places.buf: corner 3 makes no sense");
    refuses_file(L"weights.buf", 0, 3 * 32, two, "weights.buf: corner 3 makes no sense: its weights are not 1 together.");
    refuses_file(L"weights.buf", 0, 3 * 32, not_a_number, "weights.buf: corner 3 makes no sense");
    refuses_file(L"uvs.buf", 0, 3 * 20 + 4, infinite_uv, "uvs.buf: corner 3 makes no sense: a number of it is none.");
    refuses_file(L"uvs.buf", 0, 3 * 20 + 16, infinite_uv, "uvs.buf: corner 3 makes no sense");
    refuses_file(L"uvs.buf", 0, 3 * 20 + 12, not_a_number, "uvs.buf: corner 3 makes no sense");
    refuses_file(L"colors.dds", -16, 0, 0, "colors.dds: it is of a wrong size: 8 by 8 pixels in 4 sizes take 112 bytes, and 96 are there.");
    refuses_file(L"colors.dds", 16, 0, 0, "colors.dds: it is of a wrong size: 8 by 8 pixels in 4 sizes take 112 bytes, and 128 are there.");
    refuses_file(L"finish.dds", 0, 16, 6, "finish.dds: there can be no texture of 6 by 8 pixels in 4 sizes.");
    write_picture(L"normals.bmp", 12, 8);
    refuses(TEXT, "normals.bmp: it has 12 by 8 pixels, and each has to be a power of two, up to 4096.");
    write_picture(L"normals.bmp", 8192, 1);
    refuses(TEXT, "normals.bmp: it has 8192 by 1 pixels, and each has to be a power of two, up to 4096.");
    write_mod();
}

static void refuses_her(void)
{
    write_her(CLOAK_BY_THE_SAME_PAINT);
    refuses(TEXT, "the part \"Face\" is drawn by the same material as \"Body\", and would change with it.");
    write_her(NO_DRAWN_LOOK);
    refuses(TEXT, "the part \"Body\" is drawn without normals, made-of and finish, so new ones would not be seen.");
    write_her(FACE_ON_BODY);
    refuses(TEXT, "the part \"Body\" cannot go: the shape \"Out\" of her face moves it.");
    write_her(BODY_OF_TWO_PAINTS);
    refuses(TEXT, "the part \"Body\" is not of one material alone.");
    write_her(BODY_NOT_SEEN);
    refuses(TEXT, "nothing is seen of the part \"Body\", so nothing can take its place.");
    write_her(SHE_IS_RIGHT);
}

/* Under the name of the new file lies what is not hers, or not this outfit: it stays as it is. */
static void refuses_to_write_over(void)
{
    static uint8_t others[sizeof expected];
    refuses(with("outfit Dusk", "outfit Dawn"), "is there already, and is not her outfit \"Dawn\".");
    write_file(HERE, L"Other.outfit", "something else", 14);
    refuses(with("into Ada.Dusk.outfit", "into Other.outfit"), "Other.outfit is there already, and is not her outfit \"Dusk\".");
    memcpy(others, expected, expected_size);
    memcpy(others + 20, "Bea", 3);    /* the name of whose it is, behind the file's head */
    write_file(HERE, L"Other.outfit", others, expected_size);
    refuses(with("into Ada.Dusk.outfit", "into Other.outfit"), "Other.outfit is there already, and is not her outfit \"Dusk\".");
    check(read_file(L"Other.outfit", came, sizeof came) == expected_size && !memcmp(came, others, expected_size), "an outfit of the same name that is another dancer's stays as it is");
}

int main(void)
{
    CreateDirectoryW(HERE, NULL);
    CreateDirectoryW(MOD, NULL);
    write_file(HERE, OUTFIT, "", 0);
    DeleteFileW(L"build\\tests\\dress\\Ada.Dusk.outfit");
    write_mod();
    build_expected(write_her(SHE_IS_RIGHT));
    expected_size = file_size;
    memcpy(expected, file_bytes, file_size);

    check(!dress(TEXT) && came_as_expected(), "the outfit has the new clothes and textures, and all else of hers as it is, byte by byte");
    check(strstr(said, "2 pieces with 2 triangles and 4 of the 6 corners in the files, instead of Body") && strstr(said, "without Cloak") && strstr(said, "opened again as the viewer opens it"),
          "it says what it did");
    check(!dress(TEXT) && came_as_expected(), "made again it is the same, over the one that was there");
    refuses_texts();
    refuses_too_much();
    refuses_files();
    refuses_her();
    refuses_to_write_over();

    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
