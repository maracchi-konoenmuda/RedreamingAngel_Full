/* test_sheet.c: has build\tools\sheet.exe make the reference sheet of the made-up three, in both outfits, and looks at each layer; and at the review room, which draws the rows.
 * In:     build/tools/sheet.exe, build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was
 *
 * Where each of the three has to be is worked out here anew, from what they are made of: boxes, whose colors are other ones at each side. */
#include "../../src/shared/png.c"
#include "../../src/shared/reason.c"
#include "../5_play/hidden_viewer.h"
#include <shlwapi.h>
#include <xmllite.h>
#pragma comment(lib, "shlwapi.lib")
#pragma comment(lib, "xmllite.lib")

static const wchar_t *data;
static char said[1 << 16];

static void forget(const char *folder) { char command[512]; sprintf_s(command, sizeof command, "rmdir /s /q build\\tests\\%s 2>nul & rmdir /s /q build\\tests\\%s.part 2>nul", folder, folder); system(command); }
static bool is_there(const char *file) { char path[512]; sprintf_s(path, sizeof path, "build\\tests\\%s", file); return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES; }
static int make_sheet(const char *words, const char *into)    /* what it ends with; what it says is in said */
{
    char command[1024];
    write_file(data, L"dance.sheet", words, strlen(words));
    sprintf_s(command, sizeof command, "\"build\\tools\\sheet.exe --into build\\tests\\%s --dance %ls\\dance.txt --data %ls >build\\tests\\sheet-said.txt 2>&1\"", into, data, data);
    const int code = system(command);
    FILE *file = fopen("build\\tests\\sheet-said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}

static int sheet(const char *words, const char *into) { forget(into); return make_sheet(words, into); }

/* ---- The layers ---- */

/* The sheet's measures, in pixels and metres, written down here once more so that one that changes is noticed. */
enum { WIDE = 6336, HIGH = 3114, FRONT_SCALE = 960, OTHER_SCALE = 480, SEEN_GROUND = 225 };
static const double APART = 1.4, SHOWS_HIGH = 2.4, SHOWS_BELOW = 0.15;
static const struct seen_band { const char *side; int scale, left, top; } SEEN_BANDS[3] = { { "front", FRONT_SCALE, 96, 300 }, { "side", OTHER_SCALE, 4224, 300 }, { "behind", OTHER_SCALE, 4224, 1452 } };
static int seen_wide(const struct seen_band *b) { return (int)(3 * APART * b->scale + 0.5); }
static int seen_high(const struct seen_band *b) { return (int)(SHOWS_HIGH * b->scale + 0.5); }

static rgba *layers[5];                      /* the backdrop, the three from left to right, and all together */
static const int ROW[THREE] = { LINDVERNE, ELDREDA, DRACAENE };
static const uint8_t *layer_at(int layer, int x, int y) { return layers[layer][(size_t)y * WIDE + x]; }

static bool open_layers(const char *folder)
{
    static const char *const NAMES[5] = { "0-backdrop", "1-lindverne", "2-eldreda", "3-dracaene", "together" };
    bool right = true;
    for (int i = 0; i < 5; i++) {
        wchar_t path[MAX_PATH];
        char why[REASON_ROOM];
        int wide = 0, high = 0;
        free(layers[i]);
        layers[i] = NULL;
        swprintf_s(path, MAX_PATH, L"build\\tests\\%hs\\%hs.png", folder, NAMES[i]);
        const bool so = png_read(path, &layers[i], &wide, &high, why) && wide == WIDE && high == HIGH;
        if (!so) printf("  %ls is %d by %d\n", path, wide, high);
        right &= so;
    }
    check(right, "all layers are there and as large as the sheet");
    return right;
}

enum color { RED, CYAN, GREEN, YELLOW };
struct box { int left, top, right, bottom; };
static struct box covered_in(int layer, const struct seen_band *b)    /* what somebody covers more than half of */
{
    struct box c = { INT_MAX, INT_MAX, -1, -1 };
    for (int y = b->top; y < b->top + seen_high(b); y++) for (int x = b->left; x < b->left + seen_wide(b); x++) if (layer_at(layer, x, y)[3] > 127) { c.left = min(c.left, x); c.right = max(c.right, x + 1); c.top = min(c.top, y); c.bottom = max(c.bottom, y + 1); }
    return c;
}
static bool is_color(const uint8_t *p, enum color color)
{
    static const uint8_t HAS[][3] = { [RED] = { 1, 0, 0 }, [GREEN] = { 0, 1, 0 }, [CYAN] = { 0, 1, 1 }, [YELLOW] = { 1, 1, 0 } };
    bool right = p[3] == 255;
    for (int k = 0; k < 3; k++) right &= HAS[color][k] ? p[k] > 150 : p[k] < 100;
    return right;
}

/* Tops are given: her hair ends 2 m up, in Moonlit the loop above it 1.95 m; lowest is her skirt, 0.3 m up, or the ribbon, 0.15 m. */
static void each_in_her_place(double top, double lowest, bool moonlit)
{
    static const enum color LEFT[THREE] = { RED, GREEN, CYAN }, RIGHT[THREE] = { CYAN, YELLOW, RED };    /* of -x and of +x; the audience has +x at its left */
    bool places = true, colors = true, alone = true, empty = true;
    for (int i = 0; i < THREE; i++) for (int k = 0; k < 3; k++) {
        const struct seen_band *b = &SEEN_BANDS[k];
        const struct box c = covered_in(1 + i, b);
        const double middle = b->left + (i + 0.5) * APART * b->scale, floor = b->top + (SHOWS_HIGH - SHOWS_BELOW) * b->scale, half = MADE_UP[ROW[i]].half_width * b->scale;
        bool right = fabs(c.top - (floor - top * b->scale)) <= 2 && fabs(c.bottom - (floor - lowest * b->scale)) <= 2;
        if (k != 1) right &= fabs(c.left - (middle - half)) <= 2 && fabs(c.right - (middle + half)) <= 2;    /* from the side she is as wide as she is thick */
        if (!right) printf("  %s, %s: %d to %d, %d to %d\n", MADE_UP[ROW[i]].name, b->side, c.left, c.right, c.top, c.bottom);
        places &= right;
        const int y = (int)(floor - 1.05 * b->scale), aside = (int)(0.8 * half);
        const enum color hers = moonlit ? LEFT[ROW[i]] : RIGHT[ROW[i]], other = moonlit ? RIGHT[ROW[i]] : LEFT[ROW[i]];    /* at the reader's left from the front */
        if (k != 1) colors &= is_color(layer_at(1 + i, (int)middle - aside, y), k ? other : hers) && is_color(layer_at(1 + i, (int)middle + aside, y), k ? hers : other);
    }
    for (int i = 0; i < THREE; i++) for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) {
        const uint8_t *p = layer_at(1 + i, x, y);
        if (!p[3]) { empty &= !p[0] && !p[1] && !p[2]; continue; }
        bool in_hers = false;
        for (int k = 0; k < 3; k++) { const struct seen_band *b = &SEEN_BANDS[k]; in_hers |= y >= b->top && y < b->top + seen_high(b) && x >= b->left + i * APART * b->scale && x < b->left + (i + 1) * APART * b->scale; }
        alone &= in_hers;
    }
    check(places, "from each side everyone stands where she has to, on the floor's line, and as high as she is");
    check(colors, "from the front and from behind she shows the right side, in the outfit that is asked for");
    check(alone && empty, "in her layer there is nothing but her: nobody else, no shadow, and nothing at all where she is not");
    bool full = true;
    for (size_t at = 0; at < (size_t)WIDE * HIGH; at++) full &= layers[0][at][3] == 255;
    check(full, "the backdrop has no gap, also where they stand");
}

/* The same rounding as in any program that lays pictures over each other. */
static int laid_over(int below, int color, int cover) { return (int)((below * (255 - cover) + color * cover) / 255.0 + 0.5); }

/* Drawn in one go by the review room, asked by the test itself. */
static void as_in_one_go(bool moonlit)
{
    char script[1024] = "";
    if (moonlit) strcat_s(script, sizeof script, "0 key V\n");
    for (int k = 0; k < 3; k++) sprintf_s(script + strlen(script), sizeof script - strlen(script), "0 size %d %d\n0 sheet %d 213 %s\n0 picture %s\n", seen_wide(&SEEN_BANDS[k]), seen_high(&SEEN_BANDS[k]), SEEN_GROUND, SEEN_BANDS[k].side, SEEN_BANDS[k].side);
    show("sheet-one-go", data, script);
    int most = 0, within = 0, rims = 0;
    for (int k = 0; k < 3; k++) {
        const struct seen_band *b = &SEEN_BANDS[k];
        struct picture p = open_picture(b->side);
        check(p.width == seen_wide(b) && p.height == seen_high(b), "a row is as large as it has to be");
        for (int y = 0; y < p.height; y++) for (int x = 0; x < p.width; x++) for (int c = 0; c < 3; c++) {
            int seen = SEEN_GROUND, cover = 0;
            for (int i = 1; i <= THREE; i++) { const uint8_t *q = layer_at(i, b->left + x, b->top + y); seen = laid_over(seen, q[c], q[3]); cover = max(cover, q[3]); }
            const int off = abs(seen - pixel(&p, x, y)[2 - c]);
            most = max(most, off);
            within += off && (!cover || cover == 255);
            rims += cover > 0 && cover < 255;
        }
        free(p.pixels);
    }
    check(rims > 0 && most <= 1 && !within, "laid over each other the layers are what is drawn in one go, off by one level at most, and only at the rims");
    bool same = true;
    for (size_t at = 0; at < (size_t)WIDE * HIGH; at++) for (int c = 0; c < 3; c++) {
        int seen = layers[0][at][c];
        for (int i = 1; i <= THREE; i++) seen = laid_over(seen, layers[i][at][c], layers[i][at][3]);
        same &= abs(seen - layers[4][at][c]) <= 1;
    }
    check(same, "and together.png is the backdrop with all of them over it");
}

/* ---- The callouts ---- */

static char svg[1 << 16];
static bool open_svg(const char *file)       /* false if any reader of XML would stumble over it */
{
    wchar_t path[MAX_PATH];
    IStream *from = NULL;
    IXmlReader *reader = NULL;
    XmlNodeType kind;
    HRESULT how = E_FAIL;
    swprintf_s(path, MAX_PATH, L"build\\tests\\%hs", file);
    if (SUCCEEDED(SHCreateStreamOnFileEx(path, STGM_READ, 0, FALSE, NULL, &from)) && SUCCEEDED(CreateXmlReader(&IID_IXmlReader, (void **)&reader, NULL)) && SUCCEEDED(IXmlReader_SetInput(reader, (IUnknown *)from)))
        while ((how = IXmlReader_Read(reader, &kind)) == S_OK) continue;
    if (reader) IXmlReader_Release(reader);
    if (from) IStream_Release(from);
    FILE *in = _wfopen(path, L"rb");
    svg[in ? fread(svg, 1, sizeof svg - 1, in) : 0] = 0;
    if (in) fclose(in);
    return how == S_FALSE;    /* S_FALSE: at its end */
}
static bool has(const char *words) { const bool is = strstr(svg, words) != NULL; if (!is) printf("  not in it: %s\n", words); return is; }
static const char *group(const char *id)     /* where it begins */
{
    char words[64];
    sprintf_s(words, sizeof words, "<g id=\"%s\"", id);
    return strstr(svg, words);
}

static const char WORDS[] =
    "# made up\ntitle One & <Two>\noutfit default\nabout As they are\n"
    "dancer Lindverne\nheight with her hair\ncolor colors 1 1 upper left\ncolor colors 6 6 lower right\npoint 0.25 1 a side\npoint -0.1 0.4 her skirt\n"
    "dancer Eldreda\ncolor colors 1 1 \"red\"\ndancer Dracaene\n"
    "outfit moonlit\ndancer Lindverne\ndancer Eldreda\ncolor colors 1 1 both outfits have this one\ndancer Dracaene\n";

static void of_the_callouts(void)
{
    check(open_svg("sheet-made\\default\\sheet.svg"), "the sheet is an SVG that can be read as XML");
    check(has("width=\"6336\" height=\"3114\" viewBox=\"0 0 6336 3114\""), "as large as its layers");
    check(has("xlink:href=\"0-backdrop.png\"") && has("xlink:href=\"1-lindverne.png\"") && has("xlink:href=\"2-eldreda.png\"") && has("xlink:href=\"3-dracaene.png\""), "it shows the layers from their files beside it");
    const char *before = svg;
    bool in_order = true;
    static const char *const GROUPS[] = { "layer-0", "layer-1", "layer-2", "layer-3", "layer-4", "titles", "sides", "metres", "names", "heights", "pointed-at", "colors", "scale" };
    for (int i = 0; i < _countof(GROUPS); i++) { const char *at = group(GROUPS[i]); in_order &= at && at > before; before = at ? at : before; }
    check(in_order && has("inkscape:groupmode=\"layer\" inkscape:label=\"2 Eldreda\""), "each layer and each kind of callout is a group with a name, the callouts on top");
    check(has(">One &amp; &lt;Two&gt;</text>") && has(">As they are</text>") && has(">front</text>") && has(">behind</text>") && has(">Dracaene</text>") && has(">&quot;red&quot;</text>"), "all words are text, whatever letters they have");
    check(has(">2.00 m with her hair</text>") && has(">2.00 m</text>"), "heights are measured, and written with their words");
    /* Each is the mean of what lies up to four pixels round the place, as far as the texture goes: of her four colors, which are 16, 8, 8 and 4 of 36 such pixels. */
    check(has("fill=\"#71C61C\"") && has("fill=\"#71C671\"") && has("fill=\"#8E8E39\""), "colors are measured from her textures");
    /* A quarter of a metre to the right of the first one's middle, and a metre up. */
    check(has("<circle class=\"dot\" cx=\"1008\" cy=\"1500\"") && has("text-anchor=\"end\" x=\"1416\" y=\"1490\">a side</text>") && has("text-anchor=\"start\" x=\"120\" y=\"2066\">her skirt</text>"), "what is pointed at is where the text says, its words at the nearer side of her place");
    check(open_svg("sheet-made\\moonlit\\sheet.svg") && has(">1.95 m</text>"), "the other outfit has a sheet of its own");
}

/* ---- Slips ---- */

#define ONE_OF_THEM "outfit default\ndancer Eldreda\n"
static void of_slips(void)
{
    static const struct { const char *words, *says, *what; } SLIPS[] = {
        { "title A\n", "names no dancer", "a sheet without anybody" },
        { "dancer Eldreda\n", "line 1: a line \"outfit\" has to come before", "a dancer without an outfit" },
        { "outfit summer\n", "line 1: there is no such outfit", "an outfit that is not known" },
        { "outfit default\ncolor colors 1 1 x\n", "line 2: a line \"dancer\" has to come before", "a color of nobody's" },
        { "outfit default\ndancer Anybody\n", "no dancer of this name", "a name that is not in the dance's text" },
        { ONE_OF_THEM "dancer Eldreda\n", "line 3: she stands in this row already", "somebody who stands there twice" },
        { ONE_OF_THEM "outfit default\n", "this outfit was there already", "an outfit that is there twice" },
        { ONE_OF_THEM "colour colors 1 1 x\n", "line 3: it knows only title,", "a word that is not known" },
        { ONE_OF_THEM "color colors 1\n", "line 3: color needs", "a color without its place" },
        { ONE_OF_THEM "color colors 1 1\n", "line 3: this line needs its words", "a color without words" },
        { ONE_OF_THEM "color shoes 1 1 x\n", "no texture called shoes", "a texture that she does not have" },
        { ONE_OF_THEM "color colors 8 1 x\n", "beyond the 8 by 8 pixels", "a pixel beyond the texture" },
        { ONE_OF_THEM "point 0.8 1 x\n", "beyond her place", "something pointed at in another's place" },
        { ONE_OF_THEM "point 0 2.3 x\n", "beyond her place", "something pointed at above the row" },
        { ONE_OF_THEM "point 0 1 1234567890123456789012345678901234567890123456789012345678901234\n", "too long", "more words than there is room for" },
    };
    for (int i = 0; i < _countof(SLIPS); i++) {
        char what[128];
        const bool right = sheet(SLIPS[i].words, "sheet-slip") != 0 && strstr(said, SLIPS[i].says);
        if (!right) printf("  it said: %s\n", said);
        sprintf_s(what, sizeof what, "%s is refused, it is said why, and nothing is left behind", SLIPS[i].what);
        check(right && !is_there("sheet-slip") && !is_there("sheet-slip.part"), what);
    }
}

/* ---- Files that are not there ---- */

static void of_missing_files(void)
{
    char command[1024], at_its_end[MAX_PATH];
    const wchar_t *const whole = data;
    static wchar_t with_a_stroke[MAX_PATH];
    swprintf_s(with_a_stroke, _countof(with_a_stroke), L"%s\\", whole);
    data = with_a_stroke;
    const bool so_too = sheet(WORDS, "sheet-stroke") == 0;
    if (!so_too) printf("  it said: %s\n", said);
    data = whole;
    check(so_too, "a data folder that is named with a \\ at its end is the same one");

    sprintf_s(at_its_end, sizeof at_its_end, "%ls\\6_characters_and_dance\\Eldreda.Moonlit.dance", data);
    sprintf_s(command, sizeof command, "move /y \"%s\" \"%s.away\" >nul 2>&1", at_its_end, at_its_end);
    check(system(command) == 0, "her other dance can be put away");
    check(sheet(WORDS, "sheet-lies") != 0 && strstr(said, "Eldreda.Moonlit.dance") && !is_there("sheet-lies"), "without the dance of an outfit the review room would show her in another one: no sheet is made of that");
    sprintf_s(command, sizeof command, "move /y \"%s.away\" \"%s\" >nul 2>&1", at_its_end, at_its_end);
    check(system(command) == 0, "and be put back");
}

/* ---- The review room ---- */

static void of_the_review_room(void)
{
    static const char *const WRONG[] = { "256 123 front", "0 12 front", "0 124 front", "0 11- front", "0 123 above", "0 123", "0 123 front now", "" };
    bool refused = true;
    for (int i = 0; i < _countof(WRONG); i++) {
        char script[64];
        sprintf_s(script, sizeof script, "0 sheet %s\n", WRONG[i]);
        const bool so = run_viewer("sheet-wrong", data, script) != 0 && strstr(shown, "stopped: ") && strstr(shown, "it needs \"off\"");
        if (!so) printf("  taken: sheet %s\n", WRONG[i]);
        refused &= so;
    }
    check(refused, "a row that cannot be is refused by the review room");
    show("sheet-off", data, "0 picture before\n0 sheet 255 123 behind\n0 picture row\n0 sheet off\n0 picture after\n");
    struct picture before = open_picture("before"), row = open_picture("row"), after = open_picture("after");
    check(!same_picture(&before, &row) && same_picture(&before, &after), "with the sheet off the stage is as it was before, bit by bit");
    free(before.pixels); free(row.pixels); free(after.pixels);
}

int main(void)
{
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    CreateDirectoryW(L"build\\tests", NULL);
    data = made_up_data("sheet");
    for (int who = 0; who < THREE; who++) write_character(data, who, 1, NO_FAULT);
    const int made = sheet(WORDS, "sheet-made");
    if (made) printf("  it said: %s\n", said);
    check(!made && !is_there("sheet-made\\default\\rows") && !is_there("sheet-made.part"), "a sheet of both outfits is made, and what was only needed for it is gone");
    if (made) return finish();
    if (open_layers("sheet-made\\default")) { each_in_her_place(2, 0.3, false); as_in_one_go(false); }
    if (open_layers("sheet-made\\moonlit")) { each_in_her_place(1.95, 0.15, true); as_in_one_go(true); }
    of_the_callouts();
    check(make_sheet(WORDS, "sheet-made") != 0 && strstr(said, "is there already"), "it does not write over what is there");
    of_slips();
    of_missing_files();
    of_the_review_room();
    return finish();
}
