/* ask.c: puts together what a model would be asked to paint: a rectangle cut out of one piece of clothing, where it may paint, and the words.
 * In:     the lines "painted" of the text, and the garments they lie on
 * Out:    for each a folder with cloth.png, mask.png and ask.txt. Nothing is sent by this: paint.py does that, and only if it is told to
 * Test:   tests/9_clean/test_painted.c */
#include "ask.h"
#include "bytes.h"
#include "memory.h"
#include "mend.h"
#include "png.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const uint8_t COVERED = 128;          /* grey over everything but this one piece of cloth: skin, hair, faces, what is left alone, and other pieces */
enum { PART_OF_SIDE = 2 };                   /* of a texture's width and height: never more than a quarter of it goes out at a time (ADR 0007) */
static const char WORDS[] =
    "The first picture is one flat piece of the color texture of a game character's clothes, drawn in cel shading; the second is a mask of the same size. "
    "Paint only where the mask is white, and there do this: %s. "
    "Keep every line, seam and edge exactly where it is, to the pixel: do not move, turn, crop or scale anything. "
    "Keep the colors as they are. Add no light, no shadow, no shine and no gradient: this is the flat color alone, and light falls on it later. "
    "Add no letters and no signs. Leave the plain grey areas plain grey.\n";

/* The rectangle lies in the upper left corner of the picture. The mask is white on all of the piece that is in it: the soft edge lies inside of the mask (returned.c). */
static void cut_out(const struct cloth_table *t, const struct look_line *l, int piece, int side, rgba *cloth, rgba *mask)
{
    for (int i = 0; i < side * side; i++) { memset(cloth[i], COVERED, 3); cloth[i][3] = mask[i][3] = 255; }
    for (int y = 0; y < l->high; y++) for (int x = 0; x < l->wide; x++) {
        const size_t from = (size_t)(l->y + y) * t->of->wide + l->x + x, to = (size_t)y * side + x;
        if (t->pieces[from] != piece || t->skin_in_gap[from]) continue;    /* the gap round a piece has its colors too: grey right at its border would be painted into it. But some of it has those of skin */
        memcpy(cloth[to], t->colors[from], 3);
        memset(mask[to], 255, 3);
    }
}

static bool keep_picture(const wchar_t *folder, const wchar_t *name, const rgba *picture, int side, char *why)
{
    wchar_t path[PATH_ROOM + NAME_ROOM];
    swprintf_s(path, _countof(path), L"%s\\%s", folder, name);
    return SUCCEEDED(png_write(path, (const uint8_t *)picture, side, side, (UINT)side * sizeof *picture)) || refuse(why, "%ls cannot be written.", path);
}

/* Is what lies there what would be asked now? */
static bool has_picture(const wchar_t *folder, const wchar_t *name, const rgba *picture, int side)
{
    wchar_t path[PATH_ROOM + NAME_ROOM];
    char because[REASON_ROOM];
    rgba *there = NULL;
    int wide = 0, high = 0;
    swprintf_s(path, _countof(path), L"%s\\%s", folder, name);
    const bool same = png_read(path, &there, &wide, &high, because) && wide == side && high == side && !memcmp(there, picture, (size_t)side * side * sizeof *picture);
    free(there);
    return same;
}
static bool has_words(const wchar_t *folder, const struct bytes *words)
{
    wchar_t path[PATH_ROOM + NAME_ROOM];
    swprintf_s(path, _countof(path), L"%s\\ask.txt", folder);
    FILE *file = _wfopen(path, L"rb");
    if (!file) return false;
    uint8_t *there = room_for(words->size + 1, 1);
    const bool same = fread(there, 1, words->size + 1, file) == words->size && !memcmp(there, words->all, words->size);
    fclose(file);
    free(there);
    return same;
}

static bool put_together(const wchar_t *folder, const rgba *cloth, const rgba *mask, int side, const struct bytes *words, char *why)
{
    wchar_t part[PATH_ROOM], path[PATH_ROOM + NAME_ROOM];
    swprintf_s(part, _countof(part), L"%s.part", folder);
    if (!result_begin(folder, part, why)) return false;
    swprintf_s(path, _countof(path), L"%s\\ask.txt", part);
    const bool right = keep_picture(part, L"cloth.png", cloth, side, why) && keep_picture(part, L"mask.png", mask, side, why) && bytes_keep_text(words, path, why) && file_name_it(part, folder, why);
    if (!right) result_forget(part);
    return right;
}

static bool ask_one(const struct look_line *l, const struct cloth_table *t, const wchar_t *data, char *why)
{
    const int side = max(l->wide, l->high) <= ASKED_SMALL ? ASKED_SMALL : ASKED_LARGE;
    wchar_t named[PATH_ROOM], folder[MOST_PATH];
    const int most_wide = min(t->of->wide / PART_OF_SIDE, ASKED_LARGE), most_high = min(t->of->high / PART_OF_SIDE, ASKED_LARGE);
    if (!l->wide || l->wide > most_wide || l->high > most_high) return refuse(why, "\"%s\" of %s: a model is sent %d by %d pixels at most, and never more than a quarter of a texture.", l->what, l->texture, most_wide, most_high);
    if (min(l->wide, l->high) <= 2 * FADES_OVER) return refuse(why, "\"%s\" of %s: it is so narrow that the soft edge would be all of it. %d pixels are the least.", l->what, l->texture, 2 * FADES_OVER + 1);
    const int piece = cloth_piece_in(t, l->x, l->y, l->wide, l->high);
    if (!piece) return refuse(why, "\"%s\" of %s: there is no cloth that may be painted.", l->what, l->texture);
    if (_snwprintf_s(named, _countof(named), _TRUNCATE, L"%s/%s", data, l->painted) < 0) return refuse(why, "The path of %ls is too long.", l->painted);
    if (!result_path(named, folder, why)) return false;
    rgba *cloth = room_for((size_t)side * side, sizeof *cloth), *mask = room_for((size_t)side * side, sizeof *mask);
    struct bytes b = { 0 };
    cut_out(t, l, piece, side, cloth, mask);
    bytes_say(&b, WORDS, l->what);
    bool right = true;
    if (!result_is_there(folder)) {
        right = put_together(folder, (const rgba *)cloth, (const rgba *)mask, side, &b, why);
        if (right) printf("  %-36s %ls: %d by %d pixels, for \"%s\"%s\n", l->texture, folder, side, side, l->what, cloth_used_words(cloth_how_used(t, l->x, l->y, l->wide, l->high)));
    } else if (!has_picture(folder, L"cloth.png", (const rgba *)cloth, side) || !has_picture(folder, L"mask.png", (const rgba *)mask, side) || !has_words(folder, &b))
        right = refuse(why, "%ls holds something else than \"%s\" of %s would ask for now, and must not be sent. Delete it, or name another folder.", folder, l->what, l->texture);
    if (right) printf("  %-36s %ls is as it would be asked for now\n", l->texture, l->painted);    /* paint.py sends nothing that this line does not name */
    bytes_free(&b);
    free(cloth); free(mask);
    return right;
}

bool ask_all(const struct look_text *text, const struct wardrobe *w, const wchar_t *data, char why[REASON_ROOM])
{
    int asked = 0;
    for (int g = 0; g < w->count; g++) {
        struct cloth_table t;
        bool laid_out = false, right = true;
        for (int i = 0; right && i < text->count; i++) {
            const struct look_line *l = &text->lines[i];
            if (l->does != TAKE_PAINTED || strcmp(l->texture, w->garments[g].name)) continue;
            if (!laid_out) { cloth_lay_out(w, g, &t); laid_out = true; right = mend_leave(text, &t, why); }
            right = right && ask_one(l, &t, data, why);
            asked++;
        }
        if (laid_out) cloth_put_away(&t);
        if (!right) return false;
    }
    return asked || refuse(why, "The text has no line \"painted\", so there is nothing to ask for.");
}
