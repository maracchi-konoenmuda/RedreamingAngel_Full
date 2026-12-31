/* look_text.c: what a dance says of the colors of its clothes: what is never touched, and what is mended.
 * In:     its look.c, by the library that was made of it; or a text, line by line, as a trial's. README.md explains the words
 * Out:    its lines, or in plain words what is wrong in it
 * Test:   tests/9_clean/test_clean.c */
#include "look_text.h"
#include "memory.h"
#include "text_call.h"
#include "text_code.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *next_word(char **rest)
{
    char *word = *rest + strspn(*rest, " \t"), *end = word + strcspn(word, " \t");
    *rest = end + (*end != 0);
    *end = 0;
    return word;
}

/* "all"; left and upper edge, width and height; or of what is left alone "piece" and one of its pixels. */
static bool take_area(char **rest, struct look_line *l)
{
    int *const to[] = { &l->x, &l->y, &l->wide, &l->high };
    int needed = _countof(to);
    for (int i = 0; i < needed; i++) {
        const char *word = next_word(rest);
        char *end;
        if (!i && !strcmp(word, "all")) return true;
        if (!i && l->does == LEAVE_AREA && !strcmp(word, "piece")) { l->does = LEAVE_PIECE; needed = 2; word = next_word(rest); }
        *to[i] = (int)strtol(word, &end, 10);
        if (end == word || *end || *to[i] < 0) return false;
    }
    return l->does == LEAVE_PIECE || (l->wide > 0 && l->high > 0);
}

static const char *amiss_in(char *line, char texture[NAME_ROOM], struct look_text *t)    /* what is wrong with it, or NULL */
{
    char *rest = line;
    const char *word = next_word(&rest);
    struct look_line l = { 0 };
    if (!*word || *word == '#') return NULL;
    if (!strcmp(word, "texture")) { const char *name = next_word(&rest); if (!*name || strlen(name) >= NAME_ROOM) return "texture needs its name, as the survey says it."; strcpy_s(texture, NAME_ROOM, name); return NULL; }
    if (!strcmp(word, "leave")) l.does = LEAVE_AREA;
    else if (!strcmp(word, "mend")) {
        const char *how = next_word(&rest);
        if (strcmp(how, "along") && strcmp(how, "even")) return "mend needs along or even, where, and what lies there, as in: mend along 640 896 256 128 the emblem";
        l.does = !strcmp(how, "along") ? MEND_ALONG : MEND_EVEN;
    } else if (!strcmp(word, "painted")) l.does = TAKE_PAINTED;
    else return "it knows only texture, leave, mend and painted.";
    if (!*texture) return "a line \"texture\" has to come before this one.";
    if (!take_area(&rest, &l)) return "it has to say where, by \"all\" or by left and upper edge, width and height in pixels.";
    if (l.does == TAKE_PAINTED && !MultiByteToWideChar(CP_UTF8, 0, next_word(&rest), -1, l.painted, FILE_ROOM)) return "the name of this folder is too long.";
    if (l.does == TAKE_PAINTED && !l.painted[0]) return "painted needs the folder of the picture too.";
    rest += strspn(rest, " \t");
    if (!*rest) return "it has to say what lies there, or why.";
    if (strlen(rest) >= sizeof l.what) return with_number("what it says is too long; %d letters are the most.", (int)sizeof l.what - 1);
    if (t->count == MOST_LOOK_LINES) return with_number("there are too many lines; %d are the most.", MOST_LOOK_LINES);
    strcpy_s(l.what, sizeof l.what, rest);
    strcpy_s(l.texture, sizeof l.texture, texture);
    t->lines[t->count++] = l;
    return NULL;
}

struct taking { struct look_text *text; char texture[NAME_ROOM]; };    /* whose lines follow */
static bool take_line(void *to, char *line, char why[REASON_ROOM])
{
    struct taking *t = to;
    size_t length = strlen(line);
    while (length && strchr(" \t", line[length - 1])) length--;
    line[length] = 0;
    const char *amiss = amiss_in(line, t->texture, t->text);
    return !amiss || refuse(why, "%s", amiss);
}

static bool take_text(const wchar_t *path, struct taking *t, char *why)
{
    char line[512], because[REASON_ROOM];
    FILE *in = _wfopen(path, L"r");
    bool right = in || refuse(why, "it cannot be opened.");
    for (int number = 1; right && fgets(line, sizeof line, in); number++) {
        const size_t length = strcspn(line, "\r\n");
        right = line[length] || feof(in) || refuse(because, "this line is too long.");
        line[length] = 0;
        right = (right && take_line(t, line, because)) || refuse(why, "line %d: %s", number, because);
    }
    if (in) fclose(in);
    return right;
}

struct look_text *look_text_open(const wchar_t *path, char why[REASON_ROOM])
{
    struct taking t = { .text = room_for(1, sizeof *t.text) };
    if (text_is_code(path) ? text_code_read(path, LOOK_SAYS, take_line, &t, why) : take_text(path, &t, why)) return t.text;
    free(t.text);
    return NULL;
}

static bool says_so_too(const struct look_text *t, const struct look_line *l)
{
    for (int i = 0; i < t->count; i++) { const struct look_line *is = &t->lines[i]; if (is->does == l->does && !strcmp(is->texture, l->texture) && is->x == l->x && is->y == l->y && is->wide == l->wide && is->high == l->high) return true; }
    return false;
}
bool look_text_leaves_too(struct look_text *t, const struct look_text *own, char why[REASON_ROOM])
{
    for (int i = 0; i < own->count; i++) {
        const struct look_line *l = &own->lines[i];
        if ((l->does != LEAVE_AREA && l->does != LEAVE_PIECE) || says_so_too(t, l)) continue;
        if (t->count == MOST_LOOK_LINES) return refuse(why, "there are too many lines; %d are the most.", MOST_LOOK_LINES);
        t->lines[t->count++] = *l;
    }
    return true;
}
