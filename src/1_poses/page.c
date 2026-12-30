/* page.c: lays out poses: who and when, all of her, her two hands large, and what is written of it.
 * In:     the poses, where her hands are, and the frames of the video
 * Out:    one picture for each pose, without words; or numbered pages with pictures and words, as wide as a telephone shows them
 * Test:   tests/1_poses/test_poses.c */
#include "page.h"
#include "cut.h"
#include "result.h"
#include "words.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* A telephone shows a page some 400 of its points wide, so that the words are about as high there as those of a message. */
enum { PAGE_WIDE = 1080, GAP = 12, TILES = 3, TILE_WIDE = (PAGE_WIDE - (TILES + 1) * GAP) / TILES, TILE_HIGH = 460, LETTERS_HIGH = 32, LINE = 40, TITLE_HIGH = 44, TITLE_LINE = 56, FRAME = 4 };    /* pixels */
enum { FULL_PAGE = 3100, CUT_LARGER = 2 };   /* pixels: a page is ended before it gets higher; a picture by itself is so many times as large */
enum { PER_LINE = (PAGE_WIDE - 2 * GAP) * 16 / (LETTERS_HIGH * 9) };    /* letters; each is 9/16 as wide as it is high in canvas.h's font */
static const double HAND_WIDE = 0.36, ROUND_HER = 0.12;    /* m: so much is seen from side to side round the knuckles; and round all of her joints */
static const struct color PAPER = { 24, 26, 30 }, INK = { 240, 240, 240 }, PALE = { 165, 170, 180 }, NOTHING = { 45, 48, 54 }, OF_HAND[SIDES] = { { 90, 190, 255 }, { 255, 165, 60 } };
static const char SIDES_SAID[] = "Left and right are the dancer's own.", EMPTY[] = "(not filled in)";

static void fill(struct canvas *c, const struct tile *t, struct color color)
{
    for (int y = 0; y < t->high; y++) for (int x = 0; x < t->wide; x++) {
        uint8_t *to = c->pixels + ((size_t)(t->top + y) * c->wide + t->left + x) * 4;
        to[0] = color.red, to[1] = color.green, to[2] = color.blue;
    }
}
static void frame(struct canvas *c, const struct tile *t, int wide, struct color color)
{
    const struct tile sides[] = { { t->left, t->top, t->wide, wide }, { t->left, t->top + t->high - wide, t->wide, wide }, { t->left, t->top, wide, t->high }, { t->left + t->wide - wide, t->top, wide, t->high } };
    for (int i = 0; i < _countof(sides); i++) fill(c, &sides[i], color);
}

static int film_of(const struct shown *s, int shown) { int n = 0; while (n < s->film->count - 1 && s->frames[n] != shown) n++; return n; }

static void draw_nothing(struct canvas *c, const struct tile *t, int larger, const char *words)
{
    fill(c, t, NOTHING);
    canvas_words(c, t->left + t->wide / 2.0, t->top + t->high / 2.0, larger * LETTERS_HIGH, ROUND_THERE, INK, words);
}

/* All of her on the left, with a ring round each hand, and the hands beside. larger: than on a page. told: whether what is written says what is hidden; otherwise the reading's doubt is shown. */
static void draw_pictures(struct canvas *c, const struct shown *s, const struct pose *p, int top, int larger, bool told)
{
    const struct followed *f = &s->followed[p->dancer];
    const struct sighted *at = &f->at[p->shown - f->of.first];
    const int nth = film_of(s, p->shown);
    const bool gone[SIDES] = { told && says_hidden(p->told[TELLS_LEFT]), told && says_hidden(p->told[TELLS_RIGHT]) };
    struct tile tiles[TILES];
    for (int i = 0; i < TILES; i++) tiles[i] = (struct tile){ larger * (GAP + i * (TILE_WIDE + GAP)), top, larger * TILE_WIDE, larger * TILE_HIGH };
    if (!at->is_read || (gone[LEFT] && gone[RIGHT] && says_hidden(p->told[TELLS_GAZE]))) {
        for (int i = 0; i < TILES; i++) draw_nothing(c, &tiles[i], larger, at->is_read ? "hidden" : "not read");
        return;
    }
    const double around = 2 * ROUND_HER * at->a_metre, wide = at->around[1][0] - at->around[0][0] + around, high = at->around[1][1] - at->around[0][1] + around;
    const struct piece her = { { (at->around[0][0] + at->around[1][0]) / 2, (at->around[0][1] + at->around[1][1]) / 2 }, fmin(tiles[0].wide / wide, tiles[0].high / high) };
    cut_out(c, &tiles[0], s->film, nth, &her);
    for (int side = 0; side < SIDES; side++) {
        const struct tile *t = &tiles[1 + side], name = { t->left, t->top, t->wide, larger * LINE };
        const struct piece hand = { { at->hands[side][0], at->hands[side][1] }, t->wide / (HAND_WIDE * at->a_metre) };
        char words[32];
        sprintf_s(words, sizeof words, !told && is_hand_hidden(f, p->shown, side) ? "%s hand, hidden?" : "her %s hand", side == LEFT ? "LEFT" : "RIGHT");
        if (gone[side]) draw_nothing(c, t, larger, "hidden");
        else {
            cut_out(c, t, s->film, nth, &hand);
            canvas_ring(c, (double[]){ tiles[0].left + tiles[0].wide / 2.0 + (hand.middle[0] - her.middle[0]) * her.by, top + tiles[0].high / 2.0 + (hand.middle[1] - her.middle[1]) * her.by },
                        HAND_WIDE / 2 * at->a_metre * her.by, larger * FRAME * 3 / 4, OF_HAND[side]);
        }
        frame(c, t, larger * FRAME, OF_HAND[side]);
        fill(c, &name, OF_HAND[side]);
        canvas_words(c, t->left + t->wide / 2.0, t->top + larger * LINE / 2.0, larger * LETTERS_HIGH * 7 / 8, ROUND_THERE, PAPER, words);
    }
}

static void draw_title(struct canvas *c, const struct shown *s, const struct pose *p, int top, int larger)
{
    char words[256], when[64];
    words_when(s->text, p->shown, when, sizeof when);
    sprintf_s(words, sizeof words, "%d  %s", p->number, s->text->dancers[p->dancer].name);
    canvas_words(c, larger * GAP, top + larger * TITLE_LINE / 2.0, larger * TITLE_HIGH, FROM_THERE, INK, words);
    sprintf_s(words, sizeof words, "%s; %s frames %d to %d, shown %d", when, p->held ? "held," : "a move,", p->frames.first, p->frames.last, p->shown);
    canvas_words(c, larger * GAP, top + larger * (TITLE_LINE + LINE / 2.0), larger * LETTERS_HIGH * 7 / 8, FROM_THERE, PALE, words);
}
enum { ABOVE_PICTURES = TITLE_LINE + LINE + GAP / 2 };

/* ---- Words, broken into lines ---- */

static int letters_of(const char *from, const char *until) { int n = 0; for (; from < until; from++) n += (*from & 0xC0) != 0x80; return n; }    /* UTF-8: only the first byte of a letter counts */

/* Draws them if there is a canvas; gives back how many lines they take. */
static int in_lines(struct canvas *c, int top, struct color color, const char *words)
{
    int lines = 0;
    for (const char *from = words; *from; lines++) {
        const char *until = from, *next;
        for (next = from; *next;) {                          /* as many words as there is room for; a longer one alone goes on beyond the edge */
            next += strcspn(next, " ");
            if (until != from && letters_of(from, next) > PER_LINE) break;
            until = next;
            next += strspn(next, " ");
        }
        char line[2 * WORD_ROOM];
        strncpy_s(line, sizeof line, from, until - from);
        if (c) canvas_words(c, GAP, top + (lines + 0.5) * LINE, LETTERS_HIGH, FROM_THERE, color, line);
        from = until + strspn(until, " ");
    }
    return lines;
}
static int draw_told(struct canvas *c, int top, const struct pose *p)    /* how high it is, pixels */
{
    static const struct color *const COLORS[TOLD] = { &OF_HAND[LEFT], &OF_HAND[RIGHT], &INK, &INK };
    int high = 0;
    for (int i = 0; i < TOLD; i++) {
        char words[2 * WORD_ROOM];
        sprintf_s(words, sizeof words, "%s: %s", TOLD_WORDS[i], p->told[i][0] ? p->told[i] : EMPTY);
        high += in_lines(c, top + high, *COLORS[i], words) * LINE;
    }
    return high;
}
static int pose_high(const struct pose *p) { return ABOVE_PICTURES + TILE_HIGH + GAP / 2 + draw_told(NULL, 0, p) + LINE; }

/* ---- The files ---- */

bool page_cut(const struct shown *s, const struct pose *p, const wchar_t *path, char why[REASON_ROOM])
{
    struct canvas c;
    canvas_open(CUT_LARGER * PAGE_WIDE, CUT_LARGER * (ABOVE_PICTURES + TILE_HIGH + GAP), PAPER, &c);
    draw_title(&c, s, p, 0, CUT_LARGER);
    draw_pictures(&c, s, p, CUT_LARGER * ABOVE_PICTURES, CUT_LARGER, false);
    const bool right = canvas_save(&c, path, why);
    canvas_close(&c);
    return right;
}

enum { HEAD_HIGH = TITLE_LINE + LINE + GAP };
static int page_end(const struct pose *poses, int count, int first, int *high)    /* the first pose that is on the next page */
{
    int k = first;
    *high = HEAD_HIGH;
    do *high += pose_high(&poses[k++]); while (k < count && *high + pose_high(&poses[k]) <= FULL_PAGE);
    return k;
}

bool pages_lay(const struct shown *s, const struct pose *poses, int count, const wchar_t *folder, int *pages, char why[REASON_ROOM])
{
    wchar_t path[PATH_ROOM];
    int high, page = 0;
    bool right = true;
    *pages = 0;
    for (int k = 0; k < count; k = page_end(poses, count, k, &high)) ++*pages;
    for (int k = 0; right && k < count;) {
        const int after = page_end(poses, count, k, &high);
        int top = HEAD_HIGH;
        char words[256];
        struct canvas c;
        canvas_open(PAGE_WIDE, high, PAPER, &c);
        sprintf_s(words, sizeof words, "%s, page %d of %d", s->section, ++page, *pages);
        canvas_words(&c, GAP, TITLE_LINE / 2.0, TITLE_HIGH, FROM_THERE, INK, words);
        canvas_words(&c, GAP, TITLE_LINE + LINE / 2.0, LETTERS_HIGH, FROM_THERE, PALE, SIDES_SAID);
        for (; k < after; k++) {
            canvas_line(&c, (double[]){ GAP, top - GAP / 2.0 }, (double[]){ PAGE_WIDE - GAP, top - GAP / 2.0 }, 2, PALE);
            draw_title(&c, s, &poses[k], top, 1);
            draw_pictures(&c, s, &poses[k], top + ABOVE_PICTURES, 1, true);
            draw_told(&c, top + ABOVE_PICTURES + TILE_HIGH + GAP / 2, &poses[k]);
            top += pose_high(&poses[k]);
        }
        swprintf_s(path, _countof(path), L"%s\\poses %d.png", folder, page);
        right = canvas_save(&c, path, why);
        canvas_close(&c);
    }
    do swprintf_s(path, _countof(path), L"%s\\poses %d.png", folder, ++page); while (right && DeleteFileW(path));    /* those of a longer text before */
    return right;
}
