/* callouts.c: writes the sheet as an SVG: the layers as linked pictures, and over them names, heights, what is pointed at, and colors as real text and shapes in named groups.
 * In:     the words of the sheet, the heights, the measured colors, and the names of the layers' files
 * Out:    the .svg, which any drawing program opens layer by layer
 * Test:   tests/9_sheet/test_sheet.c */
#include "callouts.h"
#include "bytes.h"
#include "memory.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* Pixels of the sheet. Below the figures: name, height, and the colors with their words and numbers. */
enum { SWATCH_WIDE = 204, SWATCH_HIGH = 130, SWATCH_GAP = 12, NAME_DOWN = 84, HEIGHT_DOWN = 140, SWATCH_DOWN = 200, WORDS_DOWN = 40, NUMBER_DOWN = 76 };
enum { LABEL_IN = 24, LABEL_UP = 10, DOT = 7 };    /* a label begins so far inside of its place in the row, and stands so high above its line */
static const char STYLE[] =
    "text{font-family:'Segoe UI','Helvetica Neue',Arial,sans-serif;fill:#23262e}"
    ".title{font-size:120px;font-weight:600}.about{font-size:64px;fill:#5b606c}.name{font-size:80px;font-weight:600}.height{font-size:40px;fill:#5b606c}"
    ".side{font-size:44px;fill:#5b606c}.metres{font-size:28px;fill:#7a808d}.word{font-size:28px}.number{font-size:26px;fill:#5b606c}"
    ".point{font-size:32px}.lead{stroke:#23262e;stroke-width:2.5;fill:none}.dot{fill:#fff;stroke:#23262e;stroke-width:2.5}.swatch{stroke:#23262e;stroke-width:1.5}.measure{stroke:#5b606c;stroke-width:3;fill:none}";

static void put(struct bytes *b, const char *format, ...)
{
    char line[2048];
    va_list values;
    va_start(values, format);
    const int length = vsnprintf(line, sizeof line, format, values);
    va_end(values);
    if (!bytes_put(b, line, (size_t)min(max(length, 0), (int)sizeof line - 1))) stop_for_memory();
}

/* A word may hold what means something else in an SVG. */
static const char *plain(const char *words)
{
    static char to[2][8 * TEXT_ROOM];
    static int turn;
    char *at = to[turn ^= 1];
    const char *const start = at;
    for (; *words; words++) {
        const char *instead = *words == '&' ? "&amp;" : *words == '<' ? "&lt;" : *words == '>' ? "&gt;" : *words == '"' ? "&quot;" : NULL;
        if (instead) { strcpy_s(at, 8, instead); at += strlen(instead); } else *at++ = *words;
    }
    *at = 0;
    return start;
}
static const char *in_utf8(const wchar_t *words)
{
    static char to[3 * PATH_ROOM];
    if (!WideCharToMultiByte(CP_UTF8, 0, words, -1, to, sizeof to, NULL, NULL)) to[0] = 0;
    return to;
}
static void text(struct bytes *b, const char *kind, const char *anchor, int x, int y, const char *words) { put(b, "   <text class=\"%s\" text-anchor=\"%s\" x=\"%d\" y=\"%d\">%s</text>\n", kind, anchor, x, y, plain(words)); }

static const char *name_of(const struct callouts *c, int place) { return c->dance->dancers[c->words->figures[place].dancer].name; }

/* Drawing programs show a group with these two words as a layer of that name. */
static void begin_layer(struct bytes *b, int number, const char *name) { put(b, " <g id=\"layer-%d\" inkscape:groupmode=\"layer\" inkscape:label=\"%d %s\">\n", number, number, plain(name)); }
static void begin_group(struct bytes *b, const char *name) { put(b, "  <g id=\"%s\">\n", name); }
static void end_group(struct bytes *b) { put(b, "  </g>\n"); }
static void put_picture(struct bytes *b, int number, const char *name, const wchar_t *file)
{
    begin_layer(b, number, name);
    put(b, "  <image x=\"0\" y=\"0\" width=\"%d\" height=\"%d\" xlink:href=\"%s\"/>\n </g>\n", CANVAS_WIDE, CANVAS_HIGH, plain(in_utf8(file)));
}

static void put_sides(struct bytes *b)
{
    begin_group(b, "sides");
    for (int i = 0; i < BANDS; i++) text(b, "side", "start", SHEET_BANDS[i].left + LABEL_IN, SHEET_BANDS[i].top + 56, SHEET_BANDS[i].side);
    end_group(b);
    begin_group(b, "metres");
    const struct band *b0 = &SHEET_BANDS[0];
    for (int half = 1; (float)half / 2 < SHEET_HIGH - SHEET_FLOOR; half++) {
        char says[16];
        sprintf_s(says, sizeof says, "%.1f m", half / 2.0);
        text(b, "metres", "end", b0->left + BAND_WIDE(b0->scale) - LABEL_IN / 2, floor_of(b0) - half * b0->scale / 2 - LABEL_UP, says);
    }
    end_group(b);
}

static void put_names(struct bytes *b, const struct callouts *c)
{
    const struct band *front = &SHEET_BANDS[0];
    const int below = front->top + BAND_HIGH(front->scale);
    begin_group(b, "names");
    for (int i = 0; i < c->words->figure_count; i++) text(b, "name", "middle", middle_of(front, i), below + NAME_DOWN, name_of(c, i));
    end_group(b);
    begin_group(b, "heights");
    for (int i = 0; i < c->words->figure_count; i++) {
        char says[2 * TEXT_ROOM];
        sprintf_s(says, sizeof says, "%.2f m%s%s", c->heights[i], *c->words->figures[i].height ? " " : "", c->words->figures[i].height);
        text(b, "height", "middle", middle_of(front, i), below + HEIGHT_DOWN, says);
    }
    end_group(b);
}

static void put_pointed(struct bytes *b, const struct callouts *c)
{
    const struct band *front = &SHEET_BANDS[0];
    const int half = (int)(SHEET_SPACING * (float)front->scale / 2);
    begin_group(b, "pointed-at");
    for (int i = 0; i < c->words->figure_count; i++) for (int k = 0; k < c->words->figures[i].pointed_count; k++) {
        const struct pointed_text *p = &c->words->figures[i].pointed[k];
        const int x = middle_of(front, i) + (int)(p->x * (float)front->scale), y = floor_of(front) - (int)(p->y * (float)front->scale);
        const int end = middle_of(front, i) + (p->x < 0 ? LABEL_IN - half : half - LABEL_IN);
        put(b, "   <path class=\"lead\" d=\"M%d %dH%d\"/>\n   <circle class=\"dot\" cx=\"%d\" cy=\"%d\" r=\"%d\"/>\n", x, y, end, x, y, DOT);
        text(b, "point", p->x < 0 ? "start" : "end", end, y - LABEL_UP, p->what);
    }
    end_group(b);
}

static void put_swatches(struct bytes *b, const struct callouts *c)
{
    const struct band *front = &SHEET_BANDS[0];
    const int top = front->top + BAND_HIGH(front->scale) + SWATCH_DOWN;
    begin_group(b, "colors");
    for (int i = 0; i < c->words->figure_count; i++) {
        const struct figure_text *f = &c->words->figures[i];
        int x = middle_of(front, i) - (f->swatch_count * (SWATCH_WIDE + SWATCH_GAP) - SWATCH_GAP) / 2;
        for (int k = 0; k < f->swatch_count; k++, x += SWATCH_WIDE + SWATCH_GAP) {
            char number[8];
            sprintf_s(number, sizeof number, "#%02X%02X%02X", c->colors[i][k][0], c->colors[i][k][1], c->colors[i][k][2]);
            put(b, "   <rect class=\"swatch\" x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"%s\"/>\n", x, top, SWATCH_WIDE, SWATCH_HIGH, number);
            text(b, "word", "start", x, top + SWATCH_HIGH + WORDS_DOWN, f->swatches[k].what);
            text(b, "number", "start", x, top + SWATCH_HIGH + NUMBER_DOWN, number);
        }
    }
    end_group(b);
}

/* So long is a metre in the large band, and so in the small ones. */
static void put_scale(struct bytes *b)
{
    begin_group(b, "scale");
    for (int i = 0; i < 2; i++) {
        const struct band *band = &SHEET_BANDS[i];
        const int right = SHEET_BANDS[1].left + BAND_WIDE(SMALL), y = TITLE + BAND_HIGH(LARGE) + 110 + i * 130;
        put(b, "   <path class=\"measure\" d=\"M%d %dv24m0 -12h%dm0 -12v24\"/>\n", right - band->scale, y, band->scale);
        text(b, "height", "end", right - band->scale - LABEL_IN, y + 26, i ? "1 m, side and behind" : "1 m, front");
    }
    end_group(b);
}

bool callouts_write(const struct callouts *c, const wchar_t *path, char why[REASON_ROOM])
{
    struct bytes b = { 0 };
    put(&b, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<svg xmlns=\"http://www.w3.org/2000/svg\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" xmlns:inkscape=\"http://www.inkscape.org/namespaces/inkscape\""
            " width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\">\n", CANVAS_WIDE, CANVAS_HIGH, CANVAS_WIDE, CANVAS_HIGH);
    put(&b, " <title>%s</title>\n <style>%s</style>\n", plain(c->title), STYLE);
    put_picture(&b, 0, "backdrop", BACKDROP_NAME);
    for (int i = 0; i < c->words->figure_count; i++) put_picture(&b, 1 + i, name_of(c, i), c->files[i]);
    begin_layer(&b, 1 + SHEET_PLACES, "callouts");
    begin_group(&b, "titles");
    text(&b, "title", "start", MARGIN, 160, c->title);
    text(&b, "about", "start", MARGIN, 248, c->words->about);
    end_group(&b);
    put_sides(&b);
    put_names(&b, c);
    put_pointed(&b, c);
    put_swatches(&b, c);
    put_scale(&b);
    put(&b, " </g>\n</svg>\n");
    const bool right = bytes_keep_text(&b, path, why);
    bytes_free(&b);
    return right;
}
