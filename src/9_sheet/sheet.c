/* sheet.c: makes the reference sheet of the dancers in layers: the backdrop, each figure from the front, the side and behind, and all lettering.
 * In:     the dance's text and its sheet.c; the characters' files; the review room, which draws the figures
 * Out:    for each outfit a folder with sheet.svg, its layers as .png, and all of them laid over each other
 * Test:   tests/9_sheet/test_sheet.c */
#include "bytes.h"
#include "callouts.h"
#include "card.h"
#include "character.h"
#include "colors_file.h"
#include "memory.h"
#include "place.h"
#include "text_code.h"
#include "unpack.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { DONE = 0, CANNOT = NO_MEMORY };
enum { ROUND_SPOT = 4 };                     /* pixels to each side of the one that is named: a color is the mean of these, so that no grain counts */

struct asked { const wchar_t *dance, *data, *sheet, *into; };

static bool take_words(int count, wchar_t **word, struct asked *asked)
{
    const struct { const wchar_t *word; const wchar_t **to; } OPTIONS[] = { { L"--dance", &asked->dance }, { L"--data", &asked->data }, { L"--sheet", &asked->sheet }, { L"--into", &asked->into } };
    for (int i = 1; i < count; i++) {
        int k = 0;
        while (k < _countof(OPTIONS) && wcscmp(word[i], OPTIONS[k].word)) k++;
        if (k == _countof(OPTIONS) || i + 1 == count) { printf("It does not know what to do with \"%ls\".\nbuild\\tools\\sheet.exe [--into <folder>] [--sheet <file>] [--dance <file>] [--data <folder>]\n", word[i]); return false; }
        *OPTIONS[k].to = word[++i];
    }
    return true;
}

/* From her texture as the game has it: cleaning takes out stairs and leaves such colors as they are. */
static bool measure(const struct texture *t, const struct swatch_text *s, uint8_t to[3], char *why)
{
    const int wide = (int)t->head->width, high = (int)t->head->height;
    if (t->head->format != PACKED_SRGB && t->head->format != COLORS_SRGB) return refuse(why, "%s is not a texture of colors.", s->texture);
    if (s->x >= wide || s->y >= high) return refuse(why, "%d, %d is beyond the %d by %d pixels of %s.", s->x, s->y, wide, high, s->texture);
    rgba *colors = room_for((size_t)wide * high, sizeof *colors);
    int sum[3] = { 0 }, count = 0;
    if (t->head->format == PACKED_SRGB) unpack_colors(t->bytes, wide, high, colors); else memcpy(colors, t->bytes, (size_t)wide * high * sizeof *colors);
    for (int y = max(s->y - ROUND_SPOT, 0); y <= min(s->y + ROUND_SPOT, high - 1); y++) for (int x = max(s->x - ROUND_SPOT, 0); x <= min(s->x + ROUND_SPOT, wide - 1); x++, count++)
        for (int k = 0; k < 3; k++) sum[k] += colors[(size_t)y * wide + x][k];
    for (int k = 0; k < 3; k++) to[k] = (uint8_t)((2 * sum[k] + count) / (2 * count));
    free(colors);
    return true;
}

static bool measure_colors(const struct character *her, const struct figure_text *f, uint8_t to[MOST_SWATCHES][3], char *why)
{
    for (int k = 0; k < f->swatch_count; k++) {
        uint32_t i = 0;
        while (i < her->texture_count && strcmp(her->textures[i].head->name, f->swatches[k].texture)) i++;
        if (i == her->texture_count) return refuse(why, "She has no texture called %s in this outfit.", f->swatches[k].texture);
        if (!measure(&her->textures[i], &f->swatches[k], to[k], why)) return false;
    }
    return true;
}

static bool measure_outfit(const struct dance_text *dance, enum outfit outfit, const wchar_t *data, struct callouts *c, char *why)
{
    bool right = true;
    for (int i = 0; right && i < c->words->figure_count; i++) {
        const struct dancer_text *d = &dance->dancers[c->words->figures[i].dancer];
        struct character her[OUTFITS] = { 0 };
        wchar_t path[PATH_ROOM];
        swprintf_s(path, _countof(path), L"%s/%s", data, d->file);
        right = character_open(path, &her[OUTFIT_DEFAULT], why);
        if (right && outfit == OUTFIT_MOONLIT) {
            right = d->outfit || refuse(why, "%s has no other outfit.", d->name);
            if (right) { swprintf_s(path, _countof(path), L"%s/%s", data, d->outfit); right = character_open_outfit(path, &her[OUTFIT_DEFAULT], &her[OUTFIT_MOONLIT], why); }
        }
        right = right && measure_colors(&her[outfit], &c->words->figures[i], c->colors[i], why);
        for (int k = OUTFITS - 1; k >= 0; k--) if (her[k].file) character_close(&her[k]);
    }
    return right;
}

/* As a file is called: small letters, and nothing but letters and digits. */
static void name_layer(wchar_t to[PATH_ROOM], int number, const char *name)
{
    int at = swprintf_s(to, PATH_ROOM, L"%d-", number);
    for (; *name && at < TEXT_ROOM; name++) to[at++] = *name >= 'A' && *name <= 'Z' ? (wchar_t)(*name + 'a' - 'A') : *name >= 'a' && *name <= 'z' || *name >= '0' && *name <= '9' ? (wchar_t)*name : L'-';
    to[at] = 0;
    wcscat_s(to, PATH_ROOM, L".png");
}

static bool make_sheet(const struct sheet_text *words, const struct dance_text *dance, enum outfit outfit, const struct rows_from *from, const wchar_t *folder, char *why)
{
    struct callouts c = { .title = words->title, .words = &words->outfits[outfit], .dance = dance };
    struct row_pictures rows = { 0 };
    struct layers layers = { 0 };
    static wchar_t names[SHEET_PLACES][PATH_ROOM];
    wchar_t of_rows[PATH_ROOM], svg[PATH_ROOM];
    if (!CreateDirectoryW(folder, NULL)) return refuse(why, "%ls cannot be made (error %lu).", folder, GetLastError());
    swprintf_s(of_rows, _countof(of_rows), L"%s\\rows", folder);
    swprintf_s(svg, _countof(svg), L"%s\\sheet.svg", folder);
    for (int i = 0; i < c.words->figure_count; i++) name_layer(names[i], 1 + i, dance->dancers[c.words->figures[i].dancer].name);
    const struct rows_from here = { .who = c.words, .outfit = outfit, .dance = from->dance, .data = from->data, .text = dance };
    bool right = measure_outfit(dance, outfit, from->data, &c, why) && rows_draw(&here, of_rows, &rows, why) && layers_make(&rows, c.words->figure_count, &layers, why)
              && layers_keep(&layers, folder, (const wchar_t (*)[PATH_ROOM])names, why);
    c.heights = layers.heights;
    c.files = (const wchar_t (*)[PATH_ROOM])names;
    right = right && callouts_write(&c, svg, why);
    if (right) printf("%-8s %d figures; laid over each other the layers are off from one drawing of all by %d of 255 at most, in %d pixels\n", outfit ? "Moonlit" : "default", layers.count, layers.most_off, layers.off);
    rows_free(&rows);
    layers_free(&layers);
    return right;
}

static bool make_all(const struct asked *asked, const struct sheet_text *words, const struct dance_text *dance, const struct rows_from *from, char *why)
{
    static const wchar_t *const FOLDERS[OUTFITS] = { L"default", L"moonlit" };
    wchar_t folder[MOST_PATH], part[PATH_ROOM], inside[PATH_ROOM];
    int count = 0;
    if (!result_path(asked->into ? asked->into : L"build\\reference-sheet", folder, why)) return false;
    if (result_is_there(folder)) return refuse(why, "%ls is there already. Delete it, or name another folder by --into.", folder);
    swprintf_s(part, _countof(part), L"%s.part", folder);
    if (!result_begin(folder, part, why)) return false;
    bool right = true;
    for (int i = 0; right && i < OUTFITS; i++) {
        if (!words->outfits[i].figure_count) continue;
        swprintf_s(inside, _countof(inside), L"%s\\%s", part, FOLDERS[i]);
        right = make_sheet(words, dance, (enum outfit)i, from, inside, why);
        count++;
    }
    right = right && (count || refuse(why, "The text of the sheet names no dancer.")) && file_name_it(part, folder, why);
    if (right) printf("%ls\n", folder); else result_forget(part);
    return right;
}

int wmain(int count, wchar_t **word)
{
    struct asked asked = { 0 };
    char why[REASON_ROOM] = "", because[REASON_ROOM];
    wchar_t dance[PATH_ROOM], data[MAX_PATH], sheet[PATH_ROOM];
    setlocale(LC_CTYPE, ".UTF8");
    if (!take_words(count, word, &asked)) return CANNOT;
    if (asked.dance) wcscpy_s(dance, _countof(dance), asked.dance);
    bool right = (asked.dance || place_of_dance(dance, why)) && (asked.data ? result_path(asked.data, data, why) : place_beside(L"data", data, why));    /* a \ at its end would take the quote behind it along, on its way to the review room */
    const struct dance_text *text = right ? dance_text_open(dance, why) : NULL;
    const struct sheet_text *words = NULL;
    if (text) {
        if (asked.sheet) wcscpy_s(sheet, _countof(sheet), asked.sheet); else right = text_beside(dance, L"sheet", sheet, why);
        words = right ? sheet_text_open(sheet, text, because) : NULL;
        if (right && !words) refuse(why, "%ls: %s", sheet, because);
    }
    right = words && make_all(&asked, words, text, &(struct rows_from){ .dance = dance, .data = data }, why);
    if (!right) printf("%s\n", why);
    free((void *)words); free((void *)text);
    return right ? DONE : CANNOT;
}
