/* clothes_text.c: reads what an outfit is made of.
 * In:     a clothes.c in outfits/, by the library that was made of it; or a text, line by line. README.md explains the words
 * Out:    what it says, or in plain words what is wrong in it
 * Test:   tests/0_dress/test_dress.c */
#include "clothes_text.h"
#include "text_call.h"
#include "text_code.h"
#include <windows.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* What has to be said once: a name, or a file. */
#define PLACE(of) offsetof(struct clothes_text, of)
static const struct { const char *word; bool is_file; size_t place; } ONCE[] = {
    { "outfit", false, PLACE(outfit) }, { "character", true, PLACE(character) }, { "folder", true, PLACE(folder) }, { "into", true, PLACE(into) }, { "instead-of", false, PLACE(instead_of) },
    { "places", true, PLACE(files[FILE_PLACES]) }, { "weights", true, PLACE(files[FILE_WEIGHTS]) }, { "uvs", true, PLACE(files[FILE_UVS]) }, { "triangles", true, PLACE(files[FILE_TRIANGLES]) },
    { "colors", true, PLACE(files[FILE_COLORS]) }, { "normals", true, PLACE(files[FILE_NORMALS]) }, { "made-of", true, PLACE(files[FILE_MADE_OF]) }, { "finish", true, PLACE(files[FILE_FINISH]) },
};

const char *clothes_file_word(enum clothes_file which)
{
    int i = 0;
    while (ONCE[i].place != PLACE(files) + which * sizeof(wchar_t[FILE_ROOM])) i++;    /* each file has its word */
    return ONCE[i].word;
}

static bool take_piece(struct clothes_text *t, const char *said, char *why)
{
    long long first, count;
    int name = 0;
    if (t->piece_count == MOST_PIECES) return refuse(why, "there are too many pieces; %d are the most.", MOST_PIECES);
    if (sscanf(said, "%lld %lld %n", &first, &count, &name) != 2 || !name || !said[name] || strlen(said + name) >= TEXT_ROOM || first < 0 || count <= 0 || first > UINT32_MAX || count > UINT32_MAX)
        return refuse(why, "piece needs the first of its numbers, how many they are, and what it is, as in: piece 43230 1356 a belt");
    if (count % 3) return refuse(why, "a piece has three numbers for each triangle, and %lld is no multiple of three.", count);
    struct piece *p = &t->pieces[t->piece_count++];
    p->first = (uint32_t)first;
    p->count = (uint32_t)count;
    strcpy_s(p->what, sizeof p->what, said + name);
    return true;
}

static bool take_line(void *to_text, char *line, char why[REASON_ROOM])
{
    struct clothes_text *t = to_text;
    char *word = line + strspn(line, " \t"), *end = word + strcspn(word, " \t"), *said = end + strspn(end, " \t");
    if (!*word || *word == '#') return true;
    *end = 0;
    for (size_t last = strlen(said); last && strchr(" \t", said[last - 1]); last--) said[last - 1] = 0;
    if (!*said) return refuse(why, "nothing stands after \"%s\".", word);
    if (!strcmp(word, "piece")) return take_piece(t, said, why);
    if (!strcmp(word, "leaves-off")) {
        if (t->left_off_count == MOST_LEFT_OFF) return refuse(why, "too much is left off; %d parts are the most.", MOST_LEFT_OFF);
        if (strlen(said) >= NAME_ROOM) return refuse(why, "this is too long; %d letters are the most.", NAME_ROOM - 1);
        strcpy_s(t->leaves_off[t->left_off_count++], NAME_ROOM, said);
        return true;
    }
    int i = 0;
    while (i < _countof(ONCE) && strcmp(word, ONCE[i].word)) i++;
    if (i == _countof(ONCE)) return refuse(why, "there is no word \"%s\".", word);
    void *to = (char *)t + ONCE[i].place;
    if (ONCE[i].is_file ? *(wchar_t *)to != 0 : *(char *)to != 0) return refuse(why, "\"%s\" stands here a second time.", word);
    if (ONCE[i].is_file) return MultiByteToWideChar(CP_UTF8, 0, said, -1, to, FILE_ROOM) || refuse(why, "the name of this file is too long.");
    if (strlen(said) >= NAME_ROOM) return refuse(why, "this is too long; %d letters are the most.", NAME_ROOM - 1);
    strcpy_s(to, NAME_ROOM, said);
    return true;
}

static bool says_enough(const struct clothes_text *t, char *why)
{
    for (int i = 0; i < _countof(ONCE); i++) {
        const void *is = (const char *)t + ONCE[i].place;
        if (ONCE[i].is_file ? !*(const wchar_t *)is : !*(const char *)is) return refuse(why, "a line \"%s\" is missing.", ONCE[i].word);
    }
    const wchar_t *ending = wcsrchr(t->into, L'.');
    if (!ending || _wcsicmp(ending, L".outfit")) return refuse(why, "what \"into\" names has to end in .outfit.");    /* a slip of the pen must not write over her own file */
    return t->piece_count || refuse(why, "it names no piece, so there is nothing to put on.");
}

static bool take_text(const wchar_t *path, struct clothes_text *t, char *why)
{
    char line[512], because[REASON_ROOM];
    bool right = true;
    FILE *in = _wfopen(path, L"r");
    if (!in) return refuse(why, "it cannot be opened.");
    for (int number = 1; right && fgets(line, sizeof line, in); number++) {
        size_t length = strcspn(line, "\r\n");
        right = line[length] || feof(in) || refuse(because, "this line is too long.");
        line[length] = 0;
        right = right && take_line(t, line, because);
        if (!right) refuse(why, "line %d: %s", number, because);
    }
    fclose(in);
    return right;
}

bool clothes_text_open(const wchar_t *path, struct clothes_text *t, char why[REASON_ROOM])
{
    memset(t, 0, sizeof *t);
    return (text_is_code(path) ? text_code_read(path, CLOTHES_SAY, take_line, t, why) : take_text(path, t, why)) && says_enough(t, why);
}
