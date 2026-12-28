/* callouts.c: writes the sheet as an SVG: the layers as linked pictures, and over them names, heights, what is pointed at, and colors as real text and shapes in named groups.
 * In:     the words of the sheet, the heights, the measured colors, and the names of the layers' files
 * Out:    the .svg, which any drawing program opens layer by layer
 * Test:   tests/9_sheet/test_sheet.c */
#include "callouts.h"
#include "bytes.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

/* Pixels of the sheet. Below the figures: name, height, and the colors with their words and numbers. */
enum { SWATCH_WIDE = 204, SWATCH_HIGH = 130, SWATCH_GAP = 12, NAME_DOWN = 84, HEIGHT_DOWN = 140, SWATCH_DOWN = 200, WORDS_DOWN = 40, NUMBER_DOWN = 76 };
enum { LABEL_IN = 24, LABEL_UP = 10, DOT = 7 };    /* a label begins so far inside of its place in the row, and stands so high above its line */
enum { TITLE_DOWN = 160, ABOUT_DOWN = 248, SIDE_DOWN = 56 };    /* the words above the rows; and the side that a row is seen from, below its upper edge */
enum { SCALE_DOWN = 110, SCALE_APART = 130, SCALE_END = 24, SCALE_WORDS_DOWN = 26 };    /* the two lines that are a metre long: below the rows, below one another, their upright ends, and their words */
static const char STYLE[] =
    "text{font-family:'Segoe UI','Helvetica Neue',Arial,sans-serif;fill:#23262e}"
    ".title{font-size:120px;font-weight:600}.about{font-size:64px;fill:#5b606c}.name{font-size:80px;font-weight:600}.height{font-size:40px;fill:#5b606c}"
    ".side{font-size:44px;fill:#5b606c}.metres{font-size:28px;fill:#7a808d}.word{font-size:28px}.number{font-size:26px;fill:#5b606c}"
    ".point{font-size:32px}.lead{stroke:#23262e;stroke-width:2.5;fill:none}.dot{fill:#fff;stroke:#23262e;stroke-width:2.5}.swatch{stroke:#23262e;stroke-width:1.5}.measure{stroke:#5b606c;stroke-width:3;fill:none}";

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
static void text(struct bytes *b, const char *kind, const char *anchor, int x, int y, const char *words) { bytes_say(b, "   <text class=\"%s\" text-anchor=\"%s\" x=\"%d\" y=\"%d\">%s</text>\n", kind, anchor, x, y, plain(words)); }

static const char *name_of(const struct callouts *c, int place) { return c->dance->dancers[c->words->figures[place].dancer].name; }

/* Drawing programs show a group with these two words as a layer of that name. */
static void begin_layer(struct bytes *b, int number, const char *name) { bytes_say(b, " <g id=\"layer-%d\" inkscape:groupmode=\"layer\" inkscape:label=\"%d %s\">\n", number, number, plain(name)); }
static void begin_group(struct bytes *b, const char *name) { bytes_say(b, "  <g id=\"%s\">\n", name); }
static void end_group(struct bytes *b) { bytes_say(b, "  </g>\n"); }
static void put_picture(struct bytes *b, int number, const char *name, const wchar_t *file)
{
    begin_layer(b, number, name);
    bytes_say(b, "  <image x=\"0\" y=\"0\" width=\"%d\" height=\"%d\" xlink:href=\"%s\"/>\n </g>\n", CANVAS_WIDE, CANVAS_HIGH, plain(in_utf8(file)));
}

static void put_sides(struct bytes *b)
{
    begin_group(b, "sides");
    for (int i = 0; i < ROWS; i++) text(b, "side", "start", SHEET_ROWS[i].left + LABEL_IN, SHEET_ROWS[i].top + SIDE_DOWN, SHEET_ROWS[i].side);
    end_group(b);
    begin_group(b, "metres");
    const struct row *front = &SHEET_ROWS[0];
    for (int up = 1; line_over(front, up) > front->top; up++) {
        char says[16];
        sprintf_s(says, sizeof says, "%.1f m", up * LINES_EVERY);
        text(b, "metres", "end", front->left + ROW_WIDE(front->scale) - LABEL_IN / 2, line_over(front, up) - LABEL_UP, says);
    }
    end_group(b);
}

static void put_names(struct bytes *b, const struct callouts *c)
{
    const struct row *front = &SHEET_ROWS[0];
    const int below = front->top + ROW_HIGH(front->scale);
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
    const struct row *front = &SHEET_ROWS[0];
    const int half = (int)(SHEET_SPACING * (float)front->scale / 2);
    begin_group(b, "pointed-at");
    for (int i = 0; i < c->words->figure_count; i++) for (int k = 0; k < c->words->figures[i].pointed_count; k++) {
        const struct pointed_text *p = &c->words->figures[i].pointed[k];
        const int x = middle_of(front, i) + (int)(p->x * (float)front->scale), y = floor_of(front) - (int)(p->y * (float)front->scale);
        const int end = middle_of(front, i) + (p->x < 0 ? LABEL_IN - half : half - LABEL_IN);
        bytes_say(b, "   <path class=\"lead\" d=\"M%d %dH%d\"/>\n   <circle class=\"dot\" cx=\"%d\" cy=\"%d\" r=\"%d\"/>\n", x, y, end, x, y, DOT);
        text(b, "point", p->x < 0 ? "start" : "end", end, y - LABEL_UP, p->what);
    }
    end_group(b);
}

static void put_swatches(struct bytes *b, const struct callouts *c)
{
    const struct row *front = &SHEET_ROWS[0];
    const int top = front->top + ROW_HIGH(front->scale) + SWATCH_DOWN;
    begin_group(b, "colors");
    for (int i = 0; i < c->words->figure_count; i++) {
        const struct figure_text *f = &c->words->figures[i];
        int x = middle_of(front, i) - (f->swatch_count * (SWATCH_WIDE + SWATCH_GAP) - SWATCH_GAP) / 2;
        for (int k = 0; k < f->swatch_count; k++, x += SWATCH_WIDE + SWATCH_GAP) {
            char number[8];
            sprintf_s(number, sizeof number, "#%02X%02X%02X", c->colors[i][k][0], c->colors[i][k][1], c->colors[i][k][2]);
            bytes_say(b, "   <rect class=\"swatch\" x=\"%d\" y=\"%d\" width=\"%d\" height=\"%d\" fill=\"%s\"/>\n", x, top, SWATCH_WIDE, SWATCH_HIGH, number);
            text(b, "word", "start", x, top + SWATCH_HIGH + WORDS_DOWN, f->swatches[k].what);
            text(b, "number", "start", x, top + SWATCH_HIGH + NUMBER_DOWN, number);
        }
    }
    end_group(b);
}

/* So long is a metre in the large row, and so in the small ones. */
static void put_scale(struct bytes *b)
{
    begin_group(b, "scale");
    for (int i = 0; i < 2; i++) {
        const struct row *row = &SHEET_ROWS[i];
        const int right = SHEET_ROWS[1].left + ROW_WIDE(SMALL), y = TITLE + ROW_HIGH(LARGE) + SCALE_DOWN + i * SCALE_APART;
        bytes_say(b, "   <path class=\"measure\" d=\"M%d %dv%dm0 %dh%dm0 %dv%d\"/>\n", right - row->scale, y, SCALE_END, -SCALE_END / 2, row->scale, -SCALE_END / 2, SCALE_END);
        text(b, "height", "end", right - row->scale - LABEL_IN, y + SCALE_WORDS_DOWN, i ? "1 m, side and behind" : "1 m, front");
    }
    end_group(b);
}

bool callouts_write(const struct callouts *c, const wchar_t *path, char why[REASON_ROOM])
{
    struct bytes b = { 0 };
    bytes_say(&b, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n<svg xmlns=\"http://www.w3.org/2000/svg\" xmlns:xlink=\"http://www.w3.org/1999/xlink\" xmlns:inkscape=\"http://www.inkscape.org/namespaces/inkscape\""
            " width=\"%d\" height=\"%d\" viewBox=\"0 0 %d %d\">\n", CANVAS_WIDE, CANVAS_HIGH, CANVAS_WIDE, CANVAS_HIGH);
    bytes_say(&b, " <title>%s</title>\n <style>%s</style>\n", plain(c->title), STYLE);
    put_picture(&b, 0, "backdrop", BACKDROP_NAME);
    for (int i = 0; i < c->words->figure_count; i++) put_picture(&b, 1 + i, name_of(c, i), c->files[i]);
    begin_layer(&b, 1 + SHEET_PLACES, "callouts");
    begin_group(&b, "titles");
    text(&b, "title", "start", MARGIN, TITLE_DOWN, c->title);
    text(&b, "about", "start", MARGIN, ABOUT_DOWN, c->words->about);
    end_group(&b);
    put_sides(&b);
    put_names(&b, c);
    put_pointed(&b, c);
    put_swatches(&b, c);
    put_scale(&b);
    bytes_say(&b, " </g>\n</svg>\n");
    const bool right = bytes_keep_text(&b, path, why);
    bytes_free(&b);
    return right;
}
