/* into_code.c: writes lines "change" of a dance's text as calls in C, with the comments between them; and says whether two texts ask for the same changes.
 * In:     a dance's text, and which of its lines; or two such texts
 * Out:    a file with code, and if it is asked for the text that names it instead of these lines; or each change in which the two texts differ
 * Test:   tests/shared/test_dance_code.c */
#include "as_call.h"
#include "bytes.h"
#include "dance_code.h"
#include "other_texts.h"
#include "place.h"
#include "result.h"
#include "whole.h"
#include <windows.h>
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { LINE_ROOM = 512 };                                    /* bytes; as dance_text.c reads them */
struct words { const wchar_t *dance, *lines, *into, *text, *same; bool names; };

/* ---- The code ---- */

static void put_comment(struct bytes *to, const char *indent, const char *said)
{
    char words[2 * LINE_ROOM];
    size_t n = 0;
    said += strspn(said, " \t");
    for (; *said; said++) {                                  /* what would end or begin a comment is parted by a blank */
        words[n++] = *said;
        if ((said[0] == '*' && said[1] == '/') || (said[0] == '/' && said[1] == '*')) words[n++] = ' ';
    }
    words[n] = 0;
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

static bool put_lines(const struct words *w, FILE *from, int first, int last, struct bytes *code, struct bytes *text)
{
    char line[LINE_ROOM], word[TEXT_ROOM], call[CALL_ROOM], own[FILE_ROOM], header[FILE_ROOM];
    int calls = 0, not_yet = 0, stays = 0;
    name_of(w->into, true, own);
    name_of(w->dance, false, header);
    bytes_say(code, "/* %s: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.\n"
                    " * In:     the names of the dancers, %s.h, and the words of src/shared/dance_words.h\n"
                    " * Out:    these wishes, for all programs that read the dance's text, in the place where a line \"code\" of it names this file\n"
                    " * Test:   tests/shared/test_dance_code.c */\n#include \"%s.h\"\n\nTHE_DANCE\n{\n", own, header, header);
    for (int nth = 1; fgets(line, sizeof line, from); nth++) {
        const bool is_ours = nth >= first && nth <= last;
        char ends[4];
        const size_t length = strcspn(line, "\r\n");
        strcpy_s(ends, sizeof ends, line + length);
        if (!is_ours) { bytes_say(text, "%s", line); continue; }
        line[length] = 0;
        const char *said = word_of(line, word);
        if (!word[0]) bytes_say(code, "\n");
        else if (word[0] == '#') put_comment(code, "    ", strchr(line, '#') + 1);
        else if (!strcmp(word, "change")) {
            const bool has_a_call = as_call(said, call);
            bytes_say(code, "    %s\n", call);
            calls += has_a_call;
            not_yet += !has_a_call;
        } else { bytes_say(text, "%s%s", line, ends); stays++; }
        if (nth == last) bytes_say(text, "code       dances/%s%s", own, ends[0] ? ends : "\n");
    }
    bytes_say(code, "}\n");
    printf("%d lines are calls now, %d are not translated yet and stand there as they are%s\n", calls, not_yet, stays ? "; others than \"change\" stay in the text, before the line \"code\"" : "");
    return calls + not_yet > 0;
}

static bool is_free(const wchar_t *path, char *why) { return !result_is_there(path) || refuse(why, "%ls is there already, and nothing is written over.", path); }

static bool write_code(const struct words *w, char *why)
{
    int first, last, end = 0;
    char because[REASON_ROOM];
    struct bytes code = { 0 }, text = { 0 };
    if (swscanf_s(w->lines, L"%d-%d%n", &first, &last, &end) != 2 || w->lines[end] || first < 1 || last < first) return refuse(why, "--lines needs the first and the last line of the text, as in --lines 120-180.");
    if (!dance_text_open(w->dance, because)) return refuse(why, "%ls: %s", w->dance, because);    /* only what is right is put otherwise */
    if (!is_free(w->into, why) || (w->text && !is_free(w->text, why))) return false;
    FILE *from = _wfopen(w->dance, L"rb");
    if (!from) return refuse(why, "%ls cannot be read again.", w->dance);
    bool right = put_lines(w, from, first, last, &code, &text) || refuse(why, "no line \"change\" is among them.");
    fclose(from);
    right = right && bytes_keep_text(&code, w->into, why) && (!w->text || bytes_keep_text(&text, w->text, why));
    bytes_free(&code);
    bytes_free(&text);
    return right;
}

static bool write_names(const struct words *w, char *why)
{
    char name[CALL_ROOM], own[FILE_ROOM], because[REASON_ROOM];
    struct bytes to = { 0 };
    const struct dance_text *t = dance_text_open(w->dance, because);
    if (!t) return refuse(why, "%ls: %s", w->dance, because);
    if (!is_free(w->into, why)) return false;
    name_of(w->into, true, own);
    bytes_say(&to, "/* %s: the names of the dancers, for the stretches of this dance that stand in code. build\\tools\\into_code.exe --names writes it.\n"
                   " * In:     nothing\n * Out:    a word for each, as the dance's text calls her\n * Test:   tests/shared/test_dance_code.c */\n#pragma once\n#include \"dance_words.h\"\n\n", own);
    for (int i = 0; i < t->dancer_count; i++) {
        name_in_code(t->dancers[i].name, name);
        bytes_say(&to, "static const struct who %s = { \"%s\" };\n", name, t->dancers[i].name);
    }
    const bool right = bytes_keep_text(&to, w->into, why);
    bytes_free(&to);
    return right;
}

/* ---- Whether two texts ask for the same ---- */

/* The words of turn and place, one by one, numbers by what they are worth: 0.10 is 0.1, and a turn without an axis goes about up. All others letter by letter, as only their kinds know them. */
static bool same_words(const struct change_text *a, const struct change_text *b)
{
    const bool turns = !strcmp(a->kind, "turn");
    const char *p = a->words, *q = b->words;
    if (!turns && strcmp(a->kind, "place")) return !strcmp(p, q);
    for (int nth = 0;; nth++) {
        char one[sizeof a->words] = "", other[sizeof b->words] = "", *end, *other_end;
        int one_long = 0, other_long = 0;
        sscanf(p, "%127s%n", one, &one_long);
        sscanf(q, "%127s%n", other, &other_long);
        if (!one[0] && !other[0]) return true;
        if (turns && nth == 1 && !one[0]) strcpy_s(one, sizeof one, "up");
        if (turns && nth == 1 && !other[0]) strcpy_s(other, sizeof other, "up");
        const double is = strtod(one, &end), other_is = strtod(other, &other_end);
        const bool are_numbers = one[0] && other[0] && !*end && !*other_end;
        if (are_numbers ? is != other_is : strcmp(one, other) != 0) return false;
        p += one_long;
        q += other_long;
    }
}

static const char *differs(const struct change_text *a, const struct change_text *b)
{
    return a->frames.first != b->frames.first || a->frames.last != b->frames.last ? "when" : a->move != b->move ? "the move" : a->who != b->who ? "who" : a->parts != b->parts ? "the part" : strcmp(a->kind, b->kind) ? "the kind"
         : a->by != b->by ? "by" : a->comes != b->comes ? "comes" : a->goes != b->goes ? "goes" : a->about != b->about ? "about" : !same_words(a, b) ? "what the kind is told" : NULL;
}

static bool are_the_same(const struct words *w, char *why)
{
    char because[REASON_ROOM];
    const struct dance_text *a = dance_text_open(w->dance, because), *b = a ? dance_text_open(w->same, because) : NULL;
    int others = 0, in_code = 0;
    if (!b) return refuse(why, "%ls: %s", a ? w->same : w->dance, because);
    for (int i = 0; i < min(a->change_count, b->change_count); i++) {
        const struct change_text *one = &a->changes[i], *other = &b->changes[i];
        const char *what = differs(one, other);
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
    if (other_texts_asked(count, word, &ends_with)) return ends_with;
    for (int i = 1; i < count && right; i++) {
        const wchar_t **option = !wcscmp(word[i], L"--dance") ? &w.dance : !wcscmp(word[i], L"--lines") ? &w.lines : !wcscmp(word[i], L"--into") ? &w.into : !wcscmp(word[i], L"--text") ? &w.text : !wcscmp(word[i], L"--same") ? &w.same : NULL;
        if (option) { if (i + 1 < count) *option = word[++i]; else right = false; }
        else if (!wcscmp(word[i], L"--names")) w.names = true;
        else right = false;
    }
    if (!right || (!w.same + !w.names + !w.lines != 2) || (!w.same && !w.into)) {
        printf("into_code --lines <first>-<last> --into <file.c> [--text <file>] [--dance <file>]: writes these lines of the dance's text as code, and with --text the dance's text that names it instead of them\n"
               "into_code --names --into <file.h> [--dance <file>]: writes the names of the dancers for such code\n"
               "into_code --same <file> [--dance <file>]: says whether that text asks for the same changes\n"
               "into_code --whole, --same-dance and --compile are for a whole dance; each of them alone says how\n");
        other_texts_help();
        return 1;
    }
    if (!w.dance && !place_of_dance(own, why)) { printf("%s\n", why); return 1; }
    if (!w.dance) w.dance = own;
    right = w.same ? are_the_same(&w, why) : w.names ? write_names(&w, why) : write_code(&w, why);
    if (!right) printf("%s\n", why);
    return !right;
}
