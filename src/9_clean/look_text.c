/* look_text.c: the text that says what is done with the colors of the clothes: what is never touched, and what is mended.
 * In:     the text beside the dance's own, called the same but for its ending .look; its remarks explain its words
 * Out:    its lines, or in plain words what is wrong in it
 * Test:   tests/9_clean/test_clean.c */
#include "look_text.h"
#include "memory.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void look_name(wchar_t name[PATH_ROOM], const wchar_t *dance)
{
    const wchar_t *file = wcsrchr(dance, L'\\'), *ending = wcsrchr(dance, L'.');
    wcscpy_s(name, PATH_ROOM, dance);
    if (ending && (!file || ending > file)) name[ending - dance] = 0;
    wcscat_s(name, PATH_ROOM, L".look");
}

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
        if (!i && l->does == LOOK_LEAVES && !strcmp(word, "piece")) { l->does = LOOK_LEAVES_PIECE; needed = 2; word = next_word(rest); }
        *to[i] = (int)strtol(word, &end, 10);
        if (end == word || *end || *to[i] < 0) return false;
    }
    return l->does == LOOK_LEAVES_PIECE || (l->wide > 0 && l->high > 0);
}

static const char *take_line(char *line, char texture[NAME_ROOM], struct look_text *t)    /* what is wrong with it, or NULL */
{
    char *rest = line;
    const char *word = next_word(&rest);
    struct look_line l = { 0 };
    if (!*word || *word == '#') return NULL;
    if (!strcmp(word, "texture")) { const char *name = next_word(&rest); if (!*name || strlen(name) >= NAME_ROOM) return "texture needs its name, as the survey says it."; strcpy_s(texture, NAME_ROOM, name); return NULL; }
    if (!strcmp(word, "leave")) l.does = LOOK_LEAVES;
    else if (!strcmp(word, "mend")) {
        const char *how = next_word(&rest);
        if (strcmp(how, "along") && strcmp(how, "even")) return "mend needs along or even, where, and what lies there, as in: mend along 640 896 256 128 the emblem";
        l.does = !strcmp(how, "along") ? LOOK_MENDS_ALONG : LOOK_MENDS_EVEN;
    } else if (!strcmp(word, "painted")) l.does = LOOK_TAKES_PAINTED;
    else return "it knows only texture, leave, mend and painted.";
    if (!*texture) return "a line \"texture\" has to come before this one.";
    if (!take_area(&rest, &l)) return "it has to say where, by \"all\" or by left and upper edge, width and height in pixels.";
    if (l.does == LOOK_TAKES_PAINTED && !MultiByteToWideChar(CP_UTF8, 0, next_word(&rest), -1, l.painted, FILE_ROOM)) return "the name of this folder is too long.";
    if (l.does == LOOK_TAKES_PAINTED && !l.painted[0]) return "painted needs the folder of the picture too.";
    rest += strspn(rest, " \t");
    if (!*rest) return "it has to say what lies there, or why.";
    if (strlen(rest) >= sizeof l.what) return "what it says is too long; 127 letters are the most.";
    if (t->count == MOST_LOOK_LINES) return "there are too many lines; 1024 are the most.";
    strcpy_s(l.what, sizeof l.what, rest);
    strcpy_s(l.texture, sizeof l.texture, texture);
    t->lines[t->count++] = l;
    return NULL;
}

const struct look_text *look_text_open(const wchar_t *path, char why[REASON_ROOM])
{
    struct look_text *t = room_for(1, sizeof *t);
    char line[512], texture[NAME_ROOM] = "";
    const char *amiss = NULL;
    FILE *in = _wfopen(path, L"r");
    if (!in) { refuse(why, "it cannot be opened."); free(t); return NULL; }
    for (int number = 1; !amiss && fgets(line, sizeof line, in); number++) {
        size_t length = strcspn(line, "\r\n");
        amiss = !line[length] && !feof(in) ? "this line is too long." : NULL;
        while (length && strchr(" \t", line[length - 1])) length--;
        line[length] = 0;
        if (!amiss) amiss = take_line(line, texture, t);
        if (amiss) refuse(why, "line %d: %s", number, amiss);
    }
    fclose(in);
    if (amiss) { free(t); return NULL; }
    return t;
}
