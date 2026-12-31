/* sheet_text.c: the words of the reference sheet: titles, names, what is pointed at, and whose colors are shown.
 * In:     the dance's sheet.c, by the library that was made of it; or a text, line by line. README.md explains the words
 * Out:    what it says, or in plain words what is wrong in it
 * Test:   tests/9_sheet/test_sheet.c */
#include "sheet_text.h"
#include "memory.h"
#include "text_call.h"
#include "text_code.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct reading { const struct dance_text *dance; struct sheet_text *text; struct outfit_text *outfit; struct figure_text *figure; };

static const char *take_words(const char *from, char to[TEXT_ROOM])
{
    if (!*from) return "this line needs its words.";
    return strcpy_s(to, TEXT_ROOM, strlen(from) < TEXT_ROOM ? from : "") || !*to ? with_number("its words are too long; %d letters are the most.", TEXT_ROOM - 1) : NULL;
}

static const char *take_outfit(struct reading *r, const char *name)
{
    for (int i = 0; i < OUTFITS; i++) if (!_stricmp(name, i == OUTFIT_DEFAULT ? "default" : OUTFIT_NAMES[i])) { r->outfit = &r->text->outfits[i]; r->figure = NULL; return r->outfit->figure_count ? "this outfit was there already." : NULL; }
    return "there is no such outfit; it knows default and moonlit.";
}

static const char *take_dancer(struct reading *r, const char *name)
{
    int who = 0;
    while (who < r->dance->dancer_count && strcmp(r->dance->dancers[who].name, name)) who++;
    if (who == r->dance->dancer_count) return "the dance's text has no dancer of this name.";
    for (int i = 0; i < r->outfit->figure_count; i++) if (r->outfit->figures[i].dancer == who) return "she stands in this row already.";
    if (r->outfit->figure_count == SHEET_PLACES) return "the row is full.";
    r->figure = &r->outfit->figures[r->outfit->figure_count++];
    r->figure->dancer = who;
    return NULL;
}

static const char *take_swatch(struct figure_text *f, const char *rest)
{
    struct swatch_text s = { 0 };
    int letters = 0;
    if (f->swatch_count == MOST_SWATCHES) return with_number("she has %d colors already, and there is no room for more.", MOST_SWATCHES);
    if (sscanf_s(rest, "%63s %d %d %n", s.texture, (unsigned)sizeof s.texture, &s.x, &s.y, &letters) != 3 || !letters || s.x < 0 || s.y < 0) return "color needs a texture's name, a pixel of it, and what has this color.";
    const char *amiss = take_words(rest + letters, s.what);
    if (!amiss) f->swatches[f->swatch_count++] = s;
    return amiss;
}

static const char *take_pointed(struct figure_text *f, const char *rest)
{
    struct pointed_text p = { 0 };
    int letters = 0;
    if (f->pointed_count == MOST_POINTED) return with_number("%d things of hers are pointed at already, and there is no room for more.", MOST_POINTED);
    if (sscanf_s(rest, "%f %f %n", &p.x, &p.y, &letters) != 2 || !letters) return "point needs how far beside her middle and above the floor, in metres, and what is there.";
    if (!(p.x > -SHEET_SPACING / 2 && p.x < SHEET_SPACING / 2 && p.y > -SHEET_FLOOR && p.y < SHEET_HIGH - SHEET_FLOOR)) return "this is beyond her place in the row.";
    const char *amiss = take_words(rest + letters, p.what);
    if (!amiss) f->pointed[f->pointed_count++] = p;
    return amiss;
}

static const char *amiss_in(struct reading *r, char *line)    /* what is wrong with it, or NULL */
{
    char *word = line + strspn(line, " \t"), *end = word + strcspn(word, " \t"), *rest = end + strspn(end, " \t");
    if (!*word || *word == '#') return NULL;
    *end = 0;
    if (!strcmp(word, "title")) return take_words(rest, r->text->title);
    if (!strcmp(word, "outfit")) return take_outfit(r, rest);
    if (!r->outfit) return "a line \"outfit\" has to come before this one.";
    if (!strcmp(word, "about")) return take_words(rest, r->outfit->about);
    if (!strcmp(word, "dancer")) return take_dancer(r, rest);
    if (strcmp(word, "height") && strcmp(word, "color") && strcmp(word, "point")) return "it knows only title, outfit, about, dancer, height, color and point.";
    if (!r->figure) return "a line \"dancer\" has to come before this one.";
    return *word == 'h' ? take_words(rest, r->figure->height) : *word == 'c' ? take_swatch(r->figure, rest) : take_pointed(r->figure, rest);
}

static bool take_line(void *to, char *line, char why[REASON_ROOM])
{
    size_t length = strlen(line);
    while (length && strchr(" \t", line[length - 1])) length--;
    line[length] = 0;
    const char *amiss = amiss_in(to, line);
    return !amiss || refuse(why, "%s", amiss);
}

static bool take_text(const wchar_t *path, struct reading *r, char *why)
{
    char line[256], because[REASON_ROOM];
    FILE *in = _wfopen(path, L"r");
    bool right = in || refuse(why, "it cannot be opened.");
    for (int number = 1; right && fgets(line, sizeof line, in); number++) {
        const size_t length = strcspn(line, "\r\n");
        right = line[length] || feof(in) || refuse(because, "this line is too long.");
        line[length] = 0;
        right = (right && take_line(r, line, because)) || refuse(why, "line %d: %s", number, because);
    }
    if (in) fclose(in);
    return right;
}

const struct sheet_text *sheet_text_open(const wchar_t *path, const struct dance_text *dance, char why[REASON_ROOM])
{
    struct reading r = { .dance = dance, .text = room_for(1, sizeof *r.text) };
    if (text_is_code(path) ? text_code_read(path, SHEET_SAYS, take_line, &r, why) : take_text(path, &r, why)) return r.text;
    free(r.text);
    return NULL;
}
