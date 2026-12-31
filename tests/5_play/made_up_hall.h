/* made_up_hall.h: a small concert hall, in the format of the game's own files.
 * In:     the data folder
 * Out:    16_stage/ in it, with each file that the review room asks for
 *
 * Every part has as many materials as the game's, and most are a tiny square below the floor, where nobody sees them. What can be seen:
 * a floor of 40 by 40 m; one square metre of a bright strip over it, to the audience's left and in front; a big screen; one spotlight straight down; and four of the audience,
 * to the audience's right and behind. The others stand far off, and before the stage stand those whom the review room adds.
 * The game's files have their floor 3.31 m up, x as the dance has it, and z the other way round; in rig.json x is turned round too. */
#pragma once
#include "made_up_bytes.h"
#include <stdarg.h>

#define HALL L"16_stage"
static const double HALL_FLOOR = 3.31;    /* m; the game's */
static const double STRIP_AT[3] = { 4, 0.5, 3 };                 /* m, in the dance's axes: the middle of the strip, which stands upright and faces the audience */
static const double SCREEN_HALF = 15, SCREEN_HIGH = 20, SCREEN_BACK = 46;    /* m: half as wide, from the floor up, and so far behind the middle */
static const double SPOT_AT[3] = { 14, 12, 0 };                  /* m, in the dance's axes */

/* Whom test_crowd.c looks at: their number in the file, by which each gets a color, and where their feet are. */
static const struct { int number; double at[3]; } HALL_WATCHED[] = { { 5, { -13, 0, -5.75 } }, { 6, { -13, 0, -7.25 } }, { 9, { -13, 0, -8.75 } }, { 17, { -13, 0, -10.25 } } };
enum { HALL_AUDIENCE = 18 };

struct hall_file { char text[1 << 14]; size_t used; int places; };
static void hall_say(struct hall_file *f, const char *format, ...)
{
    va_list values;
    va_start(values, format);
    f->used += (size_t)vsprintf_s(f->text + f->used, sizeof f->text - f->used, format, values);
    va_end(values);
}
/* One material: a flat piece with its middle at x, y and z of the file. across: half as wide, along x; up: half as high, along y if it stands, and along z if it lies. */
static void hall_square(struct hall_file *f, double x, double y, double z, double across, double up, int stands)
{
    static const int CORNERS[6] = { 1, 2, 3, 2, 4, 3 };
    for (int i = 0; i < 4; i++) {
        double side = i & 1 ? across : -across, high = i & 2 ? up : -up;
        hall_say(f, "v %f %f %f\nvn %s\nvt %d %d\n", x + side, y + (stands ? high : 0), z + (stands ? 0 : high), stands ? "0 0 -1" : "0 1 0", i & 1, i >> 1);
    }
    hall_say(f, "g material_%d", f->places);
    for (int i = 0; i < 6; i++) hall_say(f, "%s %d/%d/%d", i % 3 ? "" : "\nf", f->places + CORNERS[i], f->places + CORNERS[i], f->places + CORNERS[i]);
    hall_say(f, "\n");
    f->places += 4;
}
static void hall_write(const wchar_t *data, const wchar_t *name, const struct hall_file *f)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, HALL L"\\%s", name);
    write_file(data, path, f->text, f->used);
}

/* A .png whose bytes are stored as they are. */
enum { PNG_ROOM = 1 << 16 };
struct png { uint8_t bytes[PNG_ROOM + 256]; size_t size; };
static void png_number(uint8_t *to, uint32_t n) { for (int i = 0; i < 4; i++) to[i] = (uint8_t)(n >> (24 - 8 * i)); }
static void png_piece(struct png *p, const uint8_t *named, size_t size)    /* named: its four letters, and what is in it */
{
    png_number(p->bytes + p->size, (uint32_t)size - 4);
    memcpy(p->bytes + p->size + 4, named, size);
    png_number(p->bytes + p->size + 4 + size, made_up_checksum(named, size));
    p->size += size + 8;
}
static void hall_picture_of(const wchar_t *data, const wchar_t *name, int wide, int high, const uint8_t (*pixels)[4])
{
    static struct png p;
    static uint8_t packed[PNG_ROOM + 64] = { 'I', 'D', 'A', 'T', 0x78, 1, 1 };
    static const uint8_t START[8] = { 0x89, 'P', 'N', 'G', 13, 10, 26, 10 };
    uint8_t head[17] = { 'I', 'H', 'D', 'R', 0, 0, 0, 0, 0, 0, 0, 0, 8, 6 };
    uint32_t a = 1, b = 0;
    const int size = high * (1 + 4 * wide);
    if (size >= PNG_ROOM) { printf("the made-up picture is too large\n"); exit(1); }
    uint8_t *to = packed + 7;
    *to++ = (uint8_t)size; *to++ = (uint8_t)(size >> 8); *to++ = (uint8_t)~size; *to++ = (uint8_t)(~size >> 8);
    for (int y = 0; y < high; y++) {
        *to++ = 0;
        memcpy(to, pixels[y * wide], (size_t)wide * 4);
        to += wide * 4;
    }
    for (int i = 0; i < size; i++) { a = (a + to[i - size]) % 65521; b = (b + a) % 65521; }
    png_number(to, b << 16 | a);
    png_number(head + 4, (uint32_t)wide); png_number(head + 8, (uint32_t)high);
    memcpy(p.bytes, START, 8); p.size = 8;
    png_piece(&p, head, sizeof head);
    png_piece(&p, packed, (size_t)(to + 4 - packed));
    png_piece(&p, (const uint8_t *)"IEND", 4);
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, HALL L"\\%s", name);
    write_file(data, path, p.bytes, p.size);
}
/* colors: of its left upper, right upper, left lower and right lower quarter. */
static void hall_picture(const wchar_t *data, const wchar_t *name, int wide, int high, const uint8_t colors[4][4])
{
    static uint8_t pixels[PNG_ROOM / 4][4];
    for (int i = 0; i < min(wide * high, PNG_ROOM / 4); i++) memcpy(pixels[i], colors[(i / wide >= high / 2) * 2 + (i % wide >= wide / 2)], 4);
    hall_picture_of(data, name, wide, high, pixels);
}
static void hall_plain(const wchar_t *data, const wchar_t *name, uint8_t red, uint8_t green, uint8_t blue)
{
    const uint8_t c[4][4] = { { red, green, blue, 255 }, { red, green, blue, 255 }, { red, green, blue, 255 }, { red, green, blue, 255 } };
    hall_picture(data, name, 8, 8, c);
}

/* Red, green, blue and white: so it is seen which side is up, and which left. */
#define COVER L"cover.png"
static const uint8_t COVER_COLORS[4][4] = { { 255, 0, 0, 255 }, { 0, 255, 0, 255 }, { 0, 0, 255, 255 }, { 255, 255, 255, 255 } };

static const struct { const wchar_t *file; int materials; } HALL_PARTS[] = {
    { L"VirtualStage_Ground_Stage_01.obj", 3 }, { L"VirtualStage_Ground_Stage_02.obj", 1 }, { L"VirtualStage_Prop_Light_01.obj", 1 }, { L"VirtualStage_Prop_Light_02.obj", 1 },
    { L"VirtualStage_Prop_Light_03.obj", 1 }, { L"VirtualStage_Prop_Backdrop_01.obj", 4 }, { L"VirtualStage_Prop_Backdrop_02.obj", 4 }, { L"VirtualStage_Prop_Backdrop_03.obj", 4 },
    { L"VirtualStage_Prop_Backdrop_04.obj", 2 }, { L"VirtualStage_Prop_Auditorium_01.obj", 2 }, { L"VirtualStage_Prop_Sound_01.obj", 1 },
};
enum { WITH_FLOOR_AND_STRIP = 0, WITH_BIG_SCREEN = 8 };    /* of these */
static const wchar_t *const HALL_TEXTURES[] = {
    L"VirtualStage_Ground_Stage_01_01_D.png", L"VirtualStage_Ground_Stage_01_01_M.png", L"VirtualStage_Ground_Stage_01_02_D.png", L"VirtualStage_Ground_Stage_01_02_M.png", L"VirtualStage_Ground_Stage_01_02_N.png",
    L"VirtualStage_Prop_Backdrop_01_01_D.png", L"VirtualStage_Prop_Backdrop_01_01_M.png", L"VirtualStage_Prop_Backdrop_01_01_N.png", L"VirtualStage_Prop_Backdrop_01_02_D.png", L"VirtualStage_Prop_Backdrop_01_02_M.png",
    L"VirtualStage_Prop_Backdrop_01_02_N.png", L"VirtualStage_Prop_Auditorium_01_01_D.png", L"VirtualStage_Prop_Auditorium_01_01_M.png", L"VirtualStage_Prop_Auditorium_01_01_N.png", L"VirtualStage_Prop_Light_01_01_D.png",
    L"VirtualStage_Prop_Light_01_01_M.png", L"VirtualStage_Prop_Light_01_01_N.png", L"VirtualStage_Prop_Sound_01_01_D.png", L"VirtualStage_Prop_Sound_01_01_M.png", L"VirtualStage_Prop_Sound_01_01_N.png",
    L"Seq_VirtualStage_puple1.png", L"Seq_VirtualStage_puple2.png",
};
enum { HALL_FILES = sizeof HALL_PARTS / sizeof *HALL_PARTS + sizeof HALL_TEXTURES / sizeof *HALL_TEXTURES + 1 };    /* and rig.json. The cover is the dance's */

static void write_rig(const wchar_t *data)
{
    static struct hall_file f;
    f.used = 0;
    hall_say(&f, "{ \"purple\": { \"lights\": [\n"
        "{ \"name\": \"Spot\", \"type\": 0, \"color\": [1, 1, 1, 1], \"intensity\": 6, \"spot\": 20, \"m\": [[1, 0, 0, %f], [0, 0, -1, %f], [0, 1, 0, %f], [0, 0, 0, 1]] },\n"
        "{ \"name\": \"Point_BG\", \"type\": 2, \"color\": [1, 0, 0, 1], \"intensity\": 0.1, \"spot\": 30, \"m\": [[1, 0, 0, 0], [0, 1, 0, 30], [0, 0, 1, 60], [0, 0, 0, 1]] } ] },\n",
        -SPOT_AT[0], SPOT_AT[1] + HALL_FLOOR, -SPOT_AT[2]);
    hall_say(&f, "\"speakers\": [ [[1, 0, 0, 30], [0, 1, 0, 0], [0, 0, 1, 30], [0, 0, 0, 1]] ],\n\"audience\": [");
    for (int i = 0; i < HALL_AUDIENCE; i++) {
        double at[3] = { 50, 0, i };
        for (int k = 0; k < _countof(HALL_WATCHED); k++) if (HALL_WATCHED[k].number == i) memcpy(at, HALL_WATCHED[k].at, sizeof at);
        hall_say(&f, "%s[[0.2, 0, 0, %f], [0, 0.2, 0, %f], [0, 0, 0.2, %f], [0, 0, 0, 1]]", i ? ", " : "", -at[0], at[1] + HALL_FLOOR + 1.2, -at[2]);    /* the game says where the middle of a flat card is, 1.2 m up */
    }
    hall_say(&f, "] }\n");
    hall_write(data, L"rig.json", &f);
}

static void write_part(const wchar_t *data, int i)
{
    static struct hall_file f;
    f.used = 0; f.places = 0;
    hall_say(&f, "# made up\ng %ls\n", HALL_PARTS[i].file);    /* the game's have such a line for the whole, without triangles */
    for (int k = 0; k < HALL_PARTS[i].materials; k++) {
        if (i == WITH_FLOOR_AND_STRIP && k == 0) hall_square(&f, 0, HALL_FLOOR, 0, 20, 20, 0);
        else if (i == WITH_FLOOR_AND_STRIP && k == 1) hall_square(&f, STRIP_AT[0], HALL_FLOOR + STRIP_AT[1], -STRIP_AT[2], 0.5, 0.5, 1);
        else if (i == WITH_BIG_SCREEN && k == 0) hall_square(&f, 0, HALL_FLOOR + 5 + SCREEN_HIGH / 2, 0, SCREEN_HALF, SCREEN_HIGH / 2, 1);    /* the review room hangs it 5 m lower */
        else hall_square(&f, 0, -2, 0, 0.1, 0.1, 0);
    }
    hall_write(data, HALL_PARTS[i].file, &f);
}

static void write_hall(const wchar_t *data)
{
    wchar_t folder[MAX_PATH];
    swprintf_s(folder, MAX_PATH, L"%s\\" HALL, data);
    CreateDirectoryW(folder, NULL);
    for (int i = 0; i < _countof(HALL_PARTS); i++) write_part(data, i);
    for (int i = 0; i < _countof(HALL_TEXTURES); i++) {
        const wchar_t kind = HALL_TEXTURES[i][wcslen(HALL_TEXTURES[i]) - 5];
        if (kind == L'M') hall_plain(data, HALL_TEXTURES[i], 0, 0, 0);
        else if (kind == L'N') hall_plain(data, HALL_TEXTURES[i], 128, 128, 255);
        else hall_plain(data, HALL_TEXTURES[i], 120, 120, 120);
    }
    hall_picture(data, COVER, 32, 24, COVER_COLORS);
    write_rig(data);
}

/* The made-up dance, whose text names the picture on the big screen. */
static void write_dance_with_cover(const wchar_t *data)
{
    static const char LINE[] = "big-screen 16_stage/cover.png\n";
    static char text[sizeof LINE + sizeof DANCE_TEXT];
    sprintf_s(text, sizeof text, "%s%s", LINE, DANCE_TEXT);
    write_file(data, L"dance.txt", text, strlen(text));
}

/* ---- Looking at a dancer on both stages; made_up_look.h comes before ---- */

#ifdef MADE_UP_LOOK
static double light_of(double seen) { seen /= 255; return seen <= 0.04045 ? seen / 12.92 : pow((seen + 0.055) / 1.055, 2.4); }

/* As much light, but for a little that the hall's haze lays over it. */
static int as_bright(double floor, double hall) { const double more = light_of(hall) - light_of(floor); return more > -0.02 && more < 0.08; }
static int same_light(struct color_seen floor, struct color_seen hall) { return as_bright(floor.red, hall.red) && as_bright(floor.green, hall.green) && as_bright(floor.blue, hall.blue); }
#endif
