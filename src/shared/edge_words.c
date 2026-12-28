/* edge_words.c: the text that calls places of the dancers sharp, ridged or round, where the angle between their triangles does not tell.
 * In:     a file such as dances/redreaming-angel.edges, which also explains its words
 * Out:    what it says of a bone, a thing or a material of somebody, or in plain words what is wrong in it
 * Test:   tests/shared/test_finer.c */
#include "edge_words.h"
#include "bone_name.h"
#include <stdio.h>
#include <string.h>

enum { LINE_ROOM = 512 };            /* letters */

static const char *const ARE[] = { [EDGES_SHARP] = "sharp", [EDGES_RIDGED] = "ridged", [EDGES_ROUND] = "round" }, *const BY[] = { "bone", "thing", "material" };

/* One line: what the places are, whose, and which. The name comes last, as those of bones have spaces in them. */
static const char *take_line(char *line, struct edge_line *to)
{
    char are[16], kind[16];
    int name = 0;
    size_t length = strlen(line);
    while (length && strchr(" \t\r\n", line[length - 1])) line[--length] = 0;
    if (sscanf(line, "%15s %63s %15s %n", are, to->who, kind, &name) != 3 || !name || !line[name])
        return "it needs sharp, ridged or round, a dancer, bone, thing or material, and a name, as in: sharp * bone *Horn*";
    for (to->are = EDGES_SHARP; to->are <= EDGES_ROUND && strcmp(are, ARE[to->are]); ) to->are++;
    if (to->are > EDGES_ROUND) return "a line begins with sharp, ridged or round.";
    for (to->by = BY_BONE; to->by <= BY_MATERIAL && strcmp(kind, BY[to->by]); ) to->by++;
    if (to->by > BY_MATERIAL) return "after the dancer comes bone, thing or material.";
    char *of = strstr(line + name, " of ");
    strcpy_s(to->of, NAME_ROOM, "*");
    if (of && to->by != BY_MATERIAL) {
        if (strlen(of + 4) >= NAME_ROOM) return "this name is too long; 63 letters are the most.";
        strcpy_s(to->of, NAME_ROOM, of + 4 + strspn(of + 4, " \t"));
        while (of > line + name && strchr(" \t", of[-1])) of--;
        *of = 0;
    }
    if (strlen(line + name) >= NAME_ROOM) return "this name is too long; 63 letters are the most.";
    strcpy_s(to->what, NAME_ROOM, line + name);
    return NULL;
}

bool edge_words_open(const wchar_t *path, struct edge_words *words, char why[REASON_ROOM])
{
    char line[LINE_ROOM];
    const char *fault = NULL;
    int number = 0;
    FILE *file = _wfopen(path, L"r");
    words->count = 0;
    while (file && !fault && fgets(line, sizeof line, file)) {
        size_t begins = strspn(line, " \t\r\n");
        number++;
        if (!line[begins] || line[begins] == '#') continue;
        if (words->count == MOST_EDGE_LINES) fault = "there are more lines than the program has room for.";
        else fault = take_line(line + begins, &words->lines[words->count]);
        if (!fault) words->count++;
    }
    if (file) fclose(file);
    return !fault || refuse(why, "line %d: %s", number, fault);
}

void edge_words_beside(const wchar_t *dance, wchar_t *path, size_t room)
{
    const wchar_t *ending = wcsrchr(dance, L'.');
    if (!ending || wcspbrk(ending, L"\\/")) ending = dance + wcslen(dance);
    _snwprintf_s(path, room, _TRUNCATE, L"%.*ls.edges", (int)(ending - dance), dance);
}

enum edges_are edge_words_of(const struct edge_words *words, enum edges_by by, const char *who, const char *name, const char *material)
{
    for (int i = words ? words->count - 1 : -1; i >= 0; i--) {
        const struct edge_line *l = &words->lines[i];
        if (l->by == by && name_fits(who, l->who) && name_fits(name, l->what) && name_fits(material, l->of)) return l->are;
    }
    return EDGES_AS_FOUND;
}
