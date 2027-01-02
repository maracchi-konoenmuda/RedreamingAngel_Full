/* into_code.c: writes lines "change" of a dance's text as calls in C, with the comments between them, and its dancers, moves and shapes of hands as constants; and says whether two texts ask for the same changes.
 * In:     a dance's text, and which of its lines; or two such texts
 * Out:    a file with code, and if it is asked for the text that names it instead of these lines; or each change in which the two texts differ
 * Test:   tests/shared/test_dance_code.c */
#include "as_call.h"
#include "bytes.h"
#include "dance_code.h"
#include "other_texts.h"
#include "place.h"
#include "result.h"
#include "tidy.h"
#include "whole.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct words { const wchar_t *dance, *lines, *into, *text, *same; bool names; };

/* ---- The code ---- */

static void put_comment(struct bytes *to, const char *indent, const char *said)
{
    char words[2 * LINE_LONG];
    as_remark(said + strspn(said, " \t"), words);
    bytes_say(to, "%s/* %s */\n", indent, words);
}

/* The first word of a line, and what stands behind it. */
static const char *word_of(const char *line, char word[TEXT_ROOM])
{
    line += strspn(line, " \t");
    const size_t length = strcspn(line, " \t");
    strncpy_s(word, TEXT_ROOM, line, min(length, TEXT_ROOM - 1));
    return line + length + strspn(line + length, " \t");
}

/* The name of a file without its folder, or without its ending too. */
static void name_of(const wchar_t *path, bool with_ending, char to[FILE_ROOM])
{
    wchar_t name[MAX_PATH], ending[MAX_PATH], whole[2 * MAX_PATH];
    _wsplitpath_s(path, NULL, 0, NULL, 0, name, MAX_PATH, ending, MAX_PATH);
    swprintf_s(whole, _countof(whole), L"%s%s", name, with_ending ? ending : L"");
    if (!WideCharToMultiByte(CP_UTF8, 0, whole, -1, to, FILE_ROOM, NULL, NULL)) to[0] = 0;
}

/* Shapes that stood in a row are named in one comment, as they are constants now, in the header. shapes: "" if there are none. */
static void put_shapes(struct bytes *code, char shapes[CALL_ROOM], const char *header)
{
    if (shapes[0]) bytes_say(code, "    /* Here stood the shapes%s: they are in %s.h. */\n", shapes, header);
    shapes[0] = 0;
}

/* A remark "done: change ..." keeps a wish that is in the dance already: that goes into done( ). False if it is another remark, or a wish that nobody could carry out today; remark: what stands behind the #. */
static bool put_done(const struct dance_text *t, const char *remark, struct bytes *code)
{
    static struct change_text c;
    char word[TEXT_ROOM], call[CALL_ROOM], said[LINE_LONG], because[REASON_ROOM];
    remark = word_of(remark, word);
    if (strcmp(word, "done:")) return false;
    strcpy_s(said, sizeof said, word_of(remark, word));
    for (char *tab = said; (tab = strchr(tab, '\t')) != NULL;) *tab = ' ';
    if (strcmp(word, "change") || !dance_changes_one(t, said, &c, because) || !as_call(said, call)) return false;
    call[strlen(call) - 1] = 0;                              /* its ; stands behind the bracket of done */
    bytes_say(code, "    done(%s);\n", call);
    return true;
}

static bool put_lines(const struct words *w, const struct dance_text *t, FILE *from, int first, int last, struct bytes *code, struct bytes *text, char *why)
{
    char line[LINE_LONG], word[TEXT_ROOM], call[CALL_ROOM], own[FILE_ROOM], header[FILE_ROOM], shapes[CALL_ROOM] = "";
    int calls = 0, shape_count = 0, stays = 0, done = 0;
    name_of(w->into, true, own);
    name_of(w->dance, false, header);
    bytes_say(code, "/* %s: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.\n"
                    " * In:     the dancers, moves and shapes of hands by name, %s.h, and the words of src/shared/dance_words.h\n"
                    " * Out:    these wishes, for all programs that read the dance's text, in the place where a line \"code\" of it names this file\n"
                    " * Test:   tests/shared/test_dance_code.c */\n#include \"%s.h\"\n\nTHE_DANCE\n{\n", own, header, header);
    for (int nth = 1; fgets(line, sizeof line, from); nth++) {
        const bool is_ours = nth >= first && nth <= last;
        char ends[4];
        const size_t length = strcspn(line, "\r\n");
        if (length + 1 == sizeof line) return refuse(why, "line %d is too long; %d letters are the most.", nth, LINE_LONG - 2);
        strcpy_s(ends, sizeof ends, line + length);
        if (!is_ours) { bytes_say(text, "%s", line); continue; }
        line[length] = 0;
        const char *said = word_of(line, word);
        const bool is_shape = !strcmp(word, "shape");
        if (!is_shape) put_shapes(code, shapes, header);
        if (!word[0]) bytes_say(code, "\n");
        else if (word[0] == '#') { if (put_done(t, strchr(line, '#') + 1, code)) done++; else put_comment(code, "    ", strchr(line, '#') + 1); }
        else if (!strcmp(word, "change")) {
            if (!as_call(said, call)) return refuse(why, "line %d is not what its kind of change needs, and so there is no call for it: %s", nth, line);
            bytes_say(code, "    %s\n", call);
            calls++;
        } else if (is_shape) {
            char name[TEXT_ROOM], in_code[CALL_ROOM];
            word_of(said, name);
            name_in_code(name, in_code);
            strcat_s(shapes, sizeof shapes, shapes[0] ? ", " : " ");
            strcat_s(shapes, sizeof shapes, in_code);
            shape_count++;
        } else { bytes_say(text, "%s%s", line, ends); stays++; }
        if (nth == last) bytes_say(text, "code       dances/%s%s", own, ends[0] ? ends : "\n");
    }
    put_shapes(code, shapes, header);
    bytes_say(code, "}\n");
    printf("%d lines are calls now, and %d shapes of hands are named%s\n", calls, shape_count, stays ? "; lines of another kind stay in the text, before the line \"code\"" : "");
    if (done) printf("%d wishes that are in the dance already stand in done( )\n", done);
    return true;
}

static bool is_free(const wchar_t *path, char *why) { return !result_is_there(path) || refuse(why, "%ls is there already, and nothing is written over.", path); }

static bool write_code(const struct words *w, char *why)
{
    int first, last, end = 0;
    char because[REASON_ROOM];
    struct bytes code = { 0 }, text = { 0 };
    if (swscanf_s(w->lines, L"%d-%d%n", &first, &last, &end) != 2 || w->lines[end] || first < 1 || last < first) return refuse(why, "--lines needs the first and the last line of the text, as in --lines 120-180.");
    const struct dance_text *t = dance_text_open(w->dance, because);
    if (!t) return refuse(why, "%ls: %s", w->dance, because);    /* only what is right is put otherwise */
    if (!is_free(w->into, why) || (w->text && !is_free(w->text, why))) return false;
    FILE *from = _wfopen(w->dance, L"rb");
    if (!from) return refuse(why, "%ls cannot be read again.", w->dance);
    bool right = put_lines(w, t, from, first, last, &code, &text, why);
    fclose(from);
    right = right && bytes_keep_text(&code, w->into, why) && (!w->text || bytes_keep_text(&text, w->text, why));
    bytes_free(&code);
    bytes_free(&text);
    return right;
}

/* A constant for each, whose name in code nobody else has already. */
enum { MOST_NAMES = MOST_DANCERS + MOST_MOVES + MOST_SHAPES };
static bool is_new(const char *name, char (*names)[CALL_ROOM], int *count, char *why)
{
    for (int i = 0; i < *count; i++) if (!strcmp(names[i], name)) return refuse(why, "two things of this dance would both be called %s in code.", name);
    strcpy_s(names[(*count)++], CALL_ROOM, name);
    return true;
}

static bool write_names(const struct words *w, char *why)
{
    static char names[MOST_NAMES][CALL_ROOM];
    char name[CALL_ROOM], own[FILE_ROOM], because[REASON_ROOM];
    struct bytes to = { 0 };
    int count = 0;
    bool right = true;
    const struct dance_text *t = dance_text_open(w->dance, because);
    if (!t) return refuse(why, "%ls: %s", w->dance, because);
    if (!is_free(w->into, why)) return false;
    name_of(w->into, true, own);
    bytes_say(&to, "/* %s: the names of the dancers, the written moves and the shapes of hands, for the stretches of this dance that stand in code. build\\tools\\into_code.exe --names wrote it.\n"
                   " * In:     nothing\n * Out:    a constant for each\n * Test:   tests/shared/test_dance_code.c */\n#pragma once\n#include \"dance_words.h\"\n\n", own);
    for (int i = 0; right && i < t->dancer_count; i++) {
        name_in_code(t->dancers[i].name, name);
        right = is_new(name, names, &count, why);
        bytes_say(&to, "static const struct dancer %s = { \"%s\" };\n", name, t->dancers[i].name);
    }
    bytes_say(&to, "\n/* A wish may be laid on a move instead of on frames; there it is as long as the text says. */\n");
    for (int i = 0; right && i < t->move_count; i++) {
        if (dance_move_called(t, t->moves[i].name) != i) continue;    /* a line "change" means the first that is called so */
        name_in_code(t->moves[i].name, name);
        right = (!strpbrk(t->moves[i].name, "\"\\") || refuse(why, "the move \"%s\" cannot be named in code, as it has a quote or a \\ in it.", t->moves[i].name)) && is_new(name, names, &count, why);
        bytes_say(&to, "MOVE(%s, \"%s\");\n", name, t->moves[i].name);
    }
    bytes_say(&to, "\n/* Degrees: how far each finger is bent at its root, further out, and at its tip if that is not to go along; and how the thumb lies. src/2_change/README.md, \"fingers\" */\n");
    for (int i = 0; right && i < t->shape_count; i++) {
        char constant[CALL_ROOM];
        name_in_code(t->shapes[i].name, name);
        right = is_new(name, names, &count, why) && (shape_as_constant(&t->shapes[i], constant) || refuse(why, "the shape %s is not what a line \"fingers\" needs.", t->shapes[i].name));
        if (right) bytes_say(&to, "%s\n", constant);
    }
    right = right && bytes_keep_text(&to, w->into, why);
    bytes_free(&to);
    return right;
}

/* ---- Whether two texts ask for the same ---- */

/* Word by word, numbers by what they are worth: 0.10 is 0.1. */
static bool same_words(const char *p, const char *q)
{
    for (;;) {
        char one[CHANGE_ROOM] = "", other[CHANGE_ROOM] = "", *end, *other_end;
        int one_long = 0, other_long = 0;
        sscanf(p, "%255s%n", one, &one_long);
        sscanf(q, "%255s%n", other, &other_long);
        if (!one[0] && !other[0]) return true;
        const double is = strtod(one, &end), other_is = strtod(other, &other_end);
        const bool are_numbers = one[0] && other[0] && !*end && !*other_end;
        if (are_numbers ? is != other_is : strcmp(one, other) != 0) return false;
        p += one_long;
        q += other_long;
    }
}

/* What a kind is told. A turn without an axis goes about up; and a shape has to be the same one, not only be called so. */
static const char *shape_of(const struct dance_text *t, const struct change_text *c)
{
    for (int i = 0; i < t->shape_count; i++) if (same_words(c->words, t->shapes[i].name)) return t->shapes[i].words;
    return "";
}
static bool same_told(const struct dance_text *t, const struct change_text *a, const struct dance_text *u, const struct change_text *b)
{
    char one[CHANGE_ROOM], other[CHANGE_ROOM];
    double degrees;
    const bool turns = !strcmp(a->kind, "turn");
    int end = 0;
    strcpy_s(one, sizeof one, a->words);
    strcpy_s(other, sizeof other, b->words);
    if (turns && sscanf(one, " %lf %n", &degrees, &end) == 1 && end && !one[end]) strcat_s(one, sizeof one, " up");
    if (turns && (end = 0, sscanf(other, " %lf %n", &degrees, &end) == 1) && end && !other[end]) strcat_s(other, sizeof other, " up");
    return same_words(one, other) && (strcmp(a->kind, "fingers") || same_words(shape_of(t, a), shape_of(u, b)));
}

static const char *differs(const struct dance_text *t, const struct change_text *a, const struct dance_text *u, const struct change_text *b)
{
    return a->frames.first != b->frames.first || a->frames.last != b->frames.last ? "when" : a->move != b->move ? "the move" : a->who != b->who ? "who" : a->parts != b->parts ? "the part" : strcmp(a->kind, b->kind) ? "the kind"
         : a->by != b->by ? "by" : a->comes != b->comes ? "comes" : a->goes != b->goes ? "goes" : a->about != b->about ? "about" : !same_told(t, a, u, b) ? "what the kind is told" : NULL;
}

static bool are_the_same(const struct words *w, char *why)
{
    char because[REASON_ROOM];
    const struct dance_text *a = dance_text_open(w->dance, because), *b = a ? dance_text_open(w->same, because) : NULL;
    int others = 0, in_code = 0;
    if (!b) return refuse(why, "%ls: %s", a ? w->same : w->dance, because);
    for (int i = 0; i < min(a->change_count, b->change_count); i++) {
        const struct change_text *one = &a->changes[i], *other = &b->changes[i];
        const char *what = differs(a, one, b, other);
        in_code += one->file[0] || other->file[0];
        if (what && !others++) printf("%s and %s differ in %s:\n  %s\n  %s\n", dance_changes_named(one), dance_changes_named(other), what, one->said, other->said);
    }
    if (a->change_count != b->change_count) return refuse(why, "the one has %d changes, the other %d.", a->change_count, b->change_count);
    if (others) return refuse(why, "%d of %d changes differ; the first is named above.", others, a->change_count);
    printf("The same %d changes, in the same order; %d of them stand in code in one of the two\n", a->change_count, in_code);
    return true;
}

int wmain(int count, wchar_t **word)
{
    struct words w = { 0 };
    wchar_t own[MAX_PATH];
    char why[REASON_ROOM];
    bool right = true;
    int ends_with;
    setlocale(LC_CTYPE, ".UTF8");
    if (count > 1 && whole_is_asked(word[1])) return whole_command(count, word);
    if (count > 1 && tidy_is_asked(word[1])) return tidy_command(count, word);
    if (other_texts_asked(count, word, &ends_with)) return ends_with;
    for (int i = 1; i < count && right; i++) {
        const wchar_t **option = !wcscmp(word[i], L"--dance") ? &w.dance : !wcscmp(word[i], L"--lines") ? &w.lines : !wcscmp(word[i], L"--into") ? &w.into : !wcscmp(word[i], L"--text") ? &w.text : !wcscmp(word[i], L"--same") ? &w.same : NULL;
        if (option) { if (i + 1 < count) *option = word[++i]; else right = false; }
        else if (!wcscmp(word[i], L"--names")) w.names = true;
        else right = false;
    }
    if (!right || (!w.same + !w.names + !w.lines != 2) || (!w.same && !w.into)) {
        printf("into_code --lines <first>-<last> --into <file.c> [--text <file>] [--dance <file>]: writes these lines of the dance's text as code, and with --text the dance's text that names it instead of them\n"
               "into_code --names --into <file.h> [--dance <file>]: writes the names of the dancers, the moves and the shapes of hands for such code\n"
               "into_code --same <file> [--dance <file>]: says whether that text asks for the same changes\n"
               "into_code --whole, --same-dance and --compile are for a whole dance; each of them alone says how\n"
               "into_code --tidy lays the wishes of code in columns; alone it says how\n");
        other_texts_help();
        return 1;
    }
    if (!w.dance && !place_of_dance(own, why)) { printf("%s\n", why); return 1; }
    if (!w.dance) w.dance = own;
    right = w.same ? are_the_same(&w, why) : w.names ? write_names(&w, why) : write_code(&w, why);
    if (!right) printf("%s\n", why);
    return !right;
}
