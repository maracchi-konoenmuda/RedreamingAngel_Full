/* survey_page.c: writes down what the survey found, so that it can be looked at.
 * In:     the places, the worst first
 * Out:    survey.html, survey.txt, look.c and a picture of each place in a folder: left as it is, right as the card alone would make it
 * Test:   tests/9_clean/test_clean.c */
#include "survey.h"
#include "bytes.h"
#include "memory.h"
#include "png.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *const FAULT_WORDS[FAULTS] = { "stairs along an edge", "bands", "noise of packed blocks", "faint scratches" };
enum { LARGER = 4, BETWEEN = 16, SHOWN = WINDOW * LARGER };    /* so that single pixels can be seen */

static bool write_close_up(const struct found_place *p, const wchar_t *path, char *why)
{
    const int wide = 2 * SHOWN + BETWEEN;
    rgba *page = room_for((size_t)wide * SHOWN, sizeof *page);
    memset(page, 255, (size_t)wide * SHOWN * sizeof *page);
    for (int y = 0; y < SHOWN; y++) for (int x = 0; x < SHOWN; x++) {
        const size_t from = (size_t)(y / LARGER) * WINDOW + x / LARGER, to = (size_t)y * wide + x;
        memcpy(page[to], p->is[from], 3);
        memcpy(page[to + SHOWN + BETWEEN], p->tried[from], 3);
    }
    const HRESULT how = png_write(path, (const uint8_t *)page, wide, SHOWN, (UINT)wide * sizeof *page);
    free(page);
    return SUCCEEDED(how) || refuse(why, "%ls cannot be written (0x%08lx).", path, (unsigned long)how);
}

static const char *outfit_of(const struct garment *g) { return g->in_both ? "both outfits" : OUTFIT_NAMES[g->worn.outfit]; }

static const char HEAD[] =
    "<!DOCTYPE html>\n<html lang=\"en\"><meta charset=\"utf-8\"><meta name=\"viewport\" content=\"width=device-width\"><title>Survey of the clothes' colors</title>\n"
    "<style>body{font:16px/1.5 'Segoe UI',sans-serif;max-width:1560px;margin:2em auto;padding:0 1em;color:#1c1c1c;background:#f6f6f4}"
    "figure{margin:0 0 3em}img{width:100%;image-rendering:pixelated;border:1px solid #ccc}figcaption b{font-size:1.25em}small{color:#555}</style>\n";

/* A texture's name as names stand in code: large letters, and _ for all that no name in C may have. */
static void name_in_look(const char *name, char to[NAME_ROOM + 1])
{
    size_t n = 0;
    if (*name >= '0' && *name <= '9') to[n++] = '_';
    for (; *name && n < NAME_ROOM; name++) to[n++] = *name >= 'a' && *name <= 'z' ? (char)(*name - 'a' + 'A') : (*name >= 'A' && *name <= 'Z') || (*name >= '0' && *name <= '9') ? *name : '_';
    to[n] = 0;
}

/* The places as calls for the dance's look.c: whoever has said which are faults only copies these. */
static bool write_lines(const struct survey *s, const struct wardrobe *w, const wchar_t *folder, char *why)
{
    struct bytes names = { 0 }, lines = { 0 };
    wchar_t path[PATH_ROOM];
    char texture[NAME_ROOM + 1];
    bytes_say(&names, "/* The places of the survey as calls for look.c in the dance's folder: copy there those that are faults, and the name of a texture that is not declared there yet. */\n#include \"look_words.h\"\n\n");
    for (int g = 0; g < w->count; g++) {
        bool named = false;
        for (int i = 0; i < s->count; i++) {
            const struct found_place *p = &s->places[i];
            if (p->garment != g) continue;
            name_in_look(w->garments[g].name, texture);
            if (!named) bytes_say(&names, "static const struct texture %s = { \"%s\" };\n", texture, w->garments[g].name);
            if (!named) bytes_say(&lines, "    texture(%s);\n", texture);
            named = true;
            bytes_say(&lines, "    mend(%s, area(%d, %d, %d, %d), \"%s, place %d of the survey\");\n", p->worst == FAULT_STAIRS ? "ALONG" : "EVEN", p->x, p->y, WINDOW, WINDOW, FAULT_WORDS[p->worst], i + 1);
        }
    }
    bytes_say(&names, "\nTHE_LOOK\n{\n");
    if (!bytes_put(&names, lines.all, lines.size)) stop_for_memory();
    bytes_say(&names, "}\n");
    swprintf_s(path, _countof(path), L"%s\\look.c", folder);
    const bool right = bytes_keep_text(&names, path, why);
    bytes_free(&names);
    bytes_free(&lines);
    return right;
}

bool survey_write(const struct survey *s, const struct wardrobe *w, const wchar_t *folder, char why[REASON_ROOM])
{
    struct bytes page = { 0 }, list = { 0 };
    wchar_t path[PATH_ROOM];
    bool right = true;
    bytes_say(&page, "%s<h1>Where the clothes' colors may have faults</h1>\n<p>%d places, the worst first. Left: as the game has it. Right: as the graphics card alone would make it. "
             "Four pixels here are one of the texture; grey is skin, hair or a gap, and is never touched.</p>\n<p>Which of these are faults, and which are painted so? The numbers are enough.</p>\n", HEAD, s->count);
    bytes_say(&list, "The worst first. Amount: square millimetres on her, times the levels by which they are off.\n\n%4s %8s  %-24s %-34s %-14s %6s  %-12s %s\n", "no.", "amount", "what", "texture", "at", "mm", "goes with", "whose");
    for (int i = 0; right && i < s->count; i++) {
        const struct found_place *p = &s->places[i];
        const struct garment *g = &w->garments[p->garment];
        const char *who = w->text->dancers[g->worn.dancer].name, *used = cloth_used_words(p->used);
        double all = 0;
        char at[32];
        for (int k = 0; k < FAULTS; k++) all += p->of[k];
        sprintf_s(at, sizeof at, "%d,%d", p->x, p->y);
        bytes_say(&list, "%4d %8.0f  %-24s %-34s %-14s %6.2f  %-12s %s, %s%s\n", i + 1, all, FAULT_WORDS[p->worst], g->name, at, p->mm, p->where, who, outfit_of(g), used);
        bytes_say(&page, "<figure><figcaption><b>%d. %s, %s: %s</b><br>on the bone %s%s; %.0f mm of cloth from edge to edge<br><small>%s, %d by %d pixels from %s on</small></figcaption><img src=\"place-%02d.png\" alt=\"as it is, and as the card makes it\" loading=\"lazy\"></figure>\n",
                 i + 1, who, outfit_of(g), FAULT_WORDS[p->worst], p->where, used, p->mm * WINDOW, g->name, WINDOW, WINDOW, at, i + 1);
        swprintf_s(path, _countof(path), L"%s\\place-%02d.png", folder, i + 1);
        right = write_close_up(p, path, why);
    }
    bytes_say(&list, "\nAll clothes together: ");
    for (int k = 0; k < FAULTS; k++) bytes_say(&list, "%s %.0f%s", FAULT_WORDS[k], s->all[k], k + 1 < FAULTS ? ", " : "\n");
    if (right) { swprintf_s(path, _countof(path), L"%s\\survey.txt", folder); right = bytes_keep_text(&list, path, why); }
    if (right) { swprintf_s(path, _countof(path), L"%s\\survey.html", folder); right = bytes_keep_text(&page, path, why); }
    bytes_free(&page); bytes_free(&list);
    return right && write_lines(s, w, folder, why);
}
