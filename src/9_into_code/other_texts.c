/* other_texts.c: the texts beside a dance's own as code: its faces, the look of its clothes, its reference sheet, and what an outfit is made of.
 * In:     the command: which of the four, and its file
 * Out:    a file with code; or whether two of them say the same
 * Test:   tests/shared/test_text_code.c */
#include "other_texts.h"
#include "bytes.h"
#include "clothes_text.h"
#include "faces_text.h"
#include "line_as_call.h"
#include "look_text.h"
#include "memory.h"
#include "place.h"
#include "sheet_text.h"
#include <windows.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- The four ---- */

/* What a file says, in memory of its own. dance: NULL where none is needed. NULL if something is wrong in it. */
static void *copy_of(const void *is, size_t size)
{
    void *copy = is ? room_for(1, size) : NULL;
    if (is) memcpy(copy, is, size);
    return copy;
}
static void *open_faces(const wchar_t *path, const struct dance_text *dance, char *why) { return copy_of(faces_text_open(path, dance, why), sizeof(struct faces_text)); }    /* there is only one at a time */
static void *open_look(const wchar_t *path, const struct dance_text *dance, char *why) { (void)dance; return look_text_open(path, why); }
static void *open_sheet(const wchar_t *path, const struct dance_text *dance, char *why) { return (void *)sheet_text_open(path, dance, why); }
static void *open_clothes(const wchar_t *path, const struct dance_text *dance, char *why)
{
    struct clothes_text *t = room_for(1, sizeof *t);
    (void)dance;
    if (clothes_text_open(path, t, why)) return t;
    free(t);
    return NULL;
}

/* Where in what is said something lies, to name it if two differ. each: the size of one of several, or of all. */
struct field { const char *name; size_t at, size, each; };
#define ONE(of, name) { #name, offsetof(struct of, name), sizeof(((struct of *)0)->name), sizeof(((struct of *)0)->name) }
#define SOME(of, name) { #name, offsetof(struct of, name), sizeof(((struct of *)0)->name), sizeof(((struct of *)0)->name[0]) }
static const struct field OF_FACES[] = {
    ONE(faces_text, before), ONE(faces_text, words), ONE(faces_text, words_from), ONE(faces_text, vowel_count), SOME(faces_text, vowels), SOME(faces_text, smile), ONE(faces_text, blink), ONE(faces_text, sings), ONE(faces_text, made_count),
    ONE(faces_text, clip_count), ONE(faces_text, part_count), ONE(faces_text, again_count), ONE(faces_text, over_count), SOME(faces_text, made), SOME(faces_text, clips), SOME(faces_text, parts), SOME(faces_text, again), SOME(faces_text, over), { 0 },
}, OF_LOOK[] = { SOME(look_text, lines), ONE(look_text, count), { 0 } }, OF_SHEET[] = { ONE(sheet_text, title), SOME(sheet_text, outfits), { 0 } }, OF_CLOTHES[] = {
    ONE(clothes_text, outfit), ONE(clothes_text, instead_of), ONE(clothes_text, character), ONE(clothes_text, folder), ONE(clothes_text, into), SOME(clothes_text, files), SOME(clothes_text, pieces), SOME(clothes_text, leaves_off),
    ONE(clothes_text, piece_count), ONE(clothes_text, left_off_count), { 0 },
};

static const struct kind {
    const wchar_t *option;
    enum text_kind is;
    const char *name, *begins, *words, *about, *readers, *out;
    bool needs_dance;
    size_t size;
    void *(*open)(const wchar_t *path, const struct dance_text *dance, char *why);
    const struct field *fields;
} KINDS[] = {
    { L"--faces", TEXT_OF_FACES, "faces", "THE_FACES", "faces_words.h", "the faces of this dance: who has which when, who blinks, smiles and sings.", "src/4_join", "build\\tools\\join.exe puts them into the dance", true, sizeof(struct faces_text), open_faces, OF_FACES },
    { L"--look", TEXT_OF_LOOK, "look", "THE_LOOK", "look_words.h", "the colors of the clothes in this dance: what is never touched in their textures, and what is mended.", "src/9_clean", "build\\tools\\clean.exe carries it out", false, sizeof(struct look_text), open_look, OF_LOOK },
    { L"--sheet", TEXT_OF_SHEET, "sheet", "THE_SHEET", "sheet_words.h", "the words of this dance's reference sheet, and what is pointed at on it.", "src/9_sheet", "build\\tools\\sheet.exe draws it", true, sizeof(struct sheet_text), open_sheet, OF_SHEET },
    { L"--clothes", TEXT_OF_CLOTHES, "clothes", "THE_CLOTHES", "clothes_words.h", "what an outfit is made of that somebody made as a mod of the game.", "src/0_dress", "build\\tools\\dress.exe makes the outfit's file of it", false, sizeof(struct clothes_text), open_clothes, OF_CLOTHES },
};

/* ---- The code ---- */

enum { LINE_ROOM = 512 };                                    /* bytes; the longest that one of these texts may have */

/* Remarks that follow each other become one, with their columns as they were. What would end or begin a comment is parted by a blank. */
static void put_remark(struct bytes *to, const char *said, bool goes_on)
{
    char words[2 * LINE_ROOM];
    size_t n = 0;
    said += *said == ' ';
    for (; *said; said++) {
        words[n++] = *said;
        if ((said[0] == '*' && said[1] == '/') || (said[0] == '/' && said[1] == '*')) words[n++] = ' ';
    }
    while (n && strchr(" \t", words[n - 1])) n--;
    words[n] = 0;
    bytes_say(to, goes_on ? "\n     *%s%s" : "    /*%s%s", n ? " " : "", words);
}

static bool put_lines(FILE *from, const struct kind *k, struct names *names, struct bytes *body, int *calls, char *why)
{
    char line[LINE_ROOM], call[LINE_AS_CALL_ROOM];
    bool in_remark = false;
    for (int nth = 1; fgets(line, sizeof line, from); nth++) {
        const char *said = line + strspn(line, " \t");
        line[strcspn(line, "\r\n")] = 0;
        if (in_remark && *said != '#') { bytes_say(body, " */\n"); in_remark = false; }
        if (*said == '#') { put_remark(body, said + 1, in_remark); in_remark = true; }
        else if (!*said) bytes_say(body, "\n");
        else {
            const char *indent = said > line ? "        " : "    ";    /* what stood below a dancer still does */
            while (*said) {                                  /* once, but for more blinks than one call may have */
                if (!line_as_call(k->is, &said, names, call)) return refuse(why, "line %d has nothing to be called by: %s", nth, line);
                bytes_say(body, "%s%s;\n", indent, call);
                ++*calls;
            }
        }
    }
    if (in_remark) bytes_say(body, " */\n");
    return true;
}

static bool write_code(const struct kind *k, const wchar_t *text, const wchar_t *into, char *why)
{
    static struct names names;
    struct bytes body = { 0 }, all = { 0 };
    int calls = 0;
    FILE *from = _wfopen(text, L"rb");
    if (!from) return refuse(why, "%ls cannot be read again.", text);
    bool right = put_lines(from, k, &names, &body, &calls, why);
    fclose(from);
    if (right) {
        bytes_say(&all, "/* %s.c: %s\n * In:     the words of src/shared/%s; what each says is told by %s/README.md\n * Out:    these calls from top to bottom; %s\n * Test:   tests/shared/test_text_code.c\n *\n"
                        " * To change something, change a call or add one, and run build.cmd. A name that is not declared here is refused by the compiler: a new one gets its line among the names.\n"
                        " * This was a text once, and its remarks came along. A word that has a dash in them has a _ here%s */\n#include \"%s\"\n\n", k->name, k->about, k->words, k->readers, k->out,
                        k->is == TEXT_OF_FACES ? ": shut-calm is shut_calm(). A frame of the timeline, @3000 there, is timeline(3000)." : ".", k->words);
        names_put(&names, &all);
        bytes_say(&all, "%s\n{\n", k->begins);
        right = (bytes_put(&all, body.all, body.size) && bytes_put(&all, "}\n", 2)) || refuse(why, "there is no memory for it.");
    }
    right = right && bytes_keep_text(&all, into, why);
    if (right) printf("%d calls, by %d names that are declared\n", calls, names.count);
    bytes_free(&body);
    bytes_free(&all);
    return right;
}

/* ---- Whether two say the same ---- */

/* All bytes of what the reader filled, so nothing can be forgotten here: it is empty before, and so are the gaps in it. */
static bool are_the_same(const struct kind *k, const void *one, const void *other, char *why)
{
    const char *a = one, *b = other;
    size_t at = 0;
    while (at < k->size && a[at] == b[at]) at++;
    if (at == k->size) { printf("The same %s: all %zu bytes of what both say are alike\n", k->name, k->size); return true; }
    const struct field *f = k->fields;
    while (f[1].name && f[1].at <= at) f++;
    if (f->each < f->size) return refuse(why, "They do not say the same: \"%s\", number %zu, is another one.", f->name, (at - f->at) / f->each + 1);
    return refuse(why, "They do not say the same: \"%s\" is another one.", f->name);
}

static bool carry_out(const struct kind *k, const wchar_t *text, const wchar_t *into, const wchar_t *same, const wchar_t *dance, char *why)
{
    char because[REASON_ROOM];
    wchar_t own[MAX_PATH];
    if (k->needs_dance && !dance && !place_of_dance(own, why)) return false;
    const struct dance_text *t = k->needs_dance ? dance_text_open(dance ? dance : own, because) : NULL;
    if (k->needs_dance && !t) return refuse(why, "%ls: %s", dance ? dance : own, because);
    void *one = k->open(text, t, because), *other = one && same ? k->open(same, t, because) : NULL;
    bool right = (one && (other || !same)) || refuse(why, "%ls: %s", one ? same : text, because);    /* only what is right is put otherwise */
    if (right && same) right = are_the_same(k, one, other, why);
    if (right && into) right = (!result_is_there(into) || refuse(why, "%ls is there already, and nothing is written over.", into)) && write_code(k, text, into, why);
    free(one);
    free(other);
    free((void *)t);
    return right;
}

void other_texts_help(void)
{
    printf("into_code --faces|--look|--sheet|--clothes <text> --into <file.c> [--dance <file>]: writes one of the other texts as code\n"
           "into_code --faces|--look|--sheet|--clothes <file> --same <file> [--dance <file>]: says whether these two, texts or code, say the same\n");
}

bool other_texts_asked(int count, wchar_t **word, int *ends_with)
{
    const struct kind *k = NULL;
    const wchar_t *text = NULL, *into = NULL, *same = NULL, *dance = NULL;
    char why[REASON_ROOM];
    for (int i = 0; count > 1 && i < _countof(KINDS); i++) if (!wcscmp(word[1], KINDS[i].option)) k = &KINDS[i];
    if (!k) return false;
    bool right = count % 2 == 1;
    for (int i = 1; right && i + 1 < count; i += 2) {
        const wchar_t **to = i == 1 ? &text : !wcscmp(word[i], L"--into") ? &into : !wcscmp(word[i], L"--same") ? &same : !wcscmp(word[i], L"--dance") ? &dance : NULL;
        if (to) *to = word[i + 1]; else right = false;
    }
    if (!right || !text || !into == !same) { other_texts_help(); *ends_with = 1; return true; }
    right = carry_out(k, text, into, same, dance, why);
    if (!right) printf("%s\n", why);
    *ends_with = !right;
    return true;
}
