/* tidy.c: lays the wishes of a dance's code in columns, as a table: what, who, which part, when, and then the rest.
 * In:     a folder with a dance's code, or one file with wishes
 * Out:    the same files with other blanks; or, with --check, only which of them are not tidy
 * Test:   tests/shared/test_tidy.c
 *
 * A wish is one line within braces: a word, its arguments in brackets and a semicolon, or that in done( ); behind it only a remark. Whatever is anything else stays byte for byte as it is.
 * A wish begins four blanks in for each brace that it stands in. If a file has wishes in done( ), the others begin as far right as those do behind done(: so every word stands below every other,
 * and done( in the margin.
 * Only blanks change, and none in quotes or remarks: before a file is written, what it was and what it is to be are held against each other without them. */
#include "tidy.h"
#include "bytes.h"
#include "dance_compile.h"
#include "memory.h"
#include "result.h"
#include <windows.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { WHO, PART, WHEN, COLUMNS };                           /* the arguments that have a column each */
enum { MOST_ARGUMENTS = 32,                                  /* far more than any wish has; a call with more is left as it is */
       FILE_OF_CODE = 1 << 20,                               /* bytes; far more than a stretch has */
       INDENT = 4 };                                         /* blanks for each brace, as in all code here */
static const char BLANKS[] = " \t", DONE[] = "done", DONE_OPENS[] = "done(", FRAMES[] = "frames(";

/* ---- What is code, and what stands in quotes or in a remark ---- */

enum within { CODE, QUOTES, LETTER, REMARK, REMARK_TO_THE_END };

/* Goes over what belongs together, one letter or two, and says how many it were. */
static size_t step(enum within *is, const char *at)
{
    const bool escaped = at[0] == '\\' && at[1];
    switch (*is) {
    case CODE:
        if (at[0] == '/' && (at[1] == '*' || at[1] == '/')) { *is = at[1] == '*' ? REMARK : REMARK_TO_THE_END; return 2; }
        if (at[0] == '"') *is = QUOTES;
        if (at[0] == '\'') *is = LETTER;
        return 1;
    case REMARK:
        if (at[0] == '*' && at[1] == '/') { *is = CODE; return 2; }
        return 1;
    case REMARK_TO_THE_END:
        if (at[0] == '\n') *is = CODE;
        return escaped ? 2 : 1;
    default:
        if (at[0] == '\n' || at[0] == (*is == QUOTES ? '"' : '\'')) *is = CODE;
        return escaped ? 2 : 1;
    }
}

/* A \ at the end of a line has the next one go on with it. */
static bool goes_on_below(const char *at) { return at[0] == '\\' && at[1] == '\n'; }

static void keep(struct bytes *to, const char *from, size_t length) { if (!bytes_put(to, from, length)) stop_for_memory(); }

/* All but the blanks in the code itself. */
static void without_blanks(const char *text, struct bytes *to)
{
    enum within is = CODE;
    for (size_t length; *text; text += length) {
        const bool goes = is == CODE && strchr(BLANKS, *text);
        length = step(&is, text);
        if (!goes) keep(to, text, length);
    }
    keep(to, "", 1);
}
static bool same_but_for_blanks(const char *was, const char *now)
{
    struct bytes one = { 0 }, other = { 0 };
    without_blanks(was, &one);
    without_blanks(now, &other);
    const bool same = one.size == other.size && !memcmp(one.all, other.all, one.size);
    bytes_free(&one);
    bytes_free(&other);
    return same;
}

/* ---- One line, one wish ---- */

struct piece { const char *at; int length; };
struct wish { struct piece word, argument[MOST_ARGUMENTS]; int count; bool is_done; const char *rest; };    /* rest: what stands behind the semicolon */

static const char *over_blanks(const char *at) { return at + strspn(at, BLANKS); }
static struct piece name_at(const char *at)
{
    int length = 0;
    if (!isdigit((unsigned char)*at)) while (isalnum((unsigned char)at[length]) || at[length] == '_') length++;
    return (struct piece){ at, length };
}
static bool is_word(struct piece p, const char *word) { return p.length == (int)strlen(word) && !strncmp(p.at, word, p.length); }

/* Takes the arguments apart at the commas that stand in no brackets and in no quotes. Gives where the last bracket is, or NULL if they do not end in this line, or if it is nothing that a wish is told. */
static const char *read_arguments(const char *at, struct wish *w)
{
    enum within is = CODE;
    int deep = 0;
    w->count = 0;
    for (const char *from = at; *at && *at != '\n';) {
        if (is == CODE && !deep && (*at == ',' || *at == ')')) {
            const char *end = at;
            from = over_blanks(from);
            while (end > from && strchr(BLANKS, end[-1])) end--;
            if (end == from || w->count == MOST_ARGUMENTS) return NULL;
            w->argument[w->count++] = (struct piece){ from, (int)(end - from) };
            if (*at == ')') return at;
            from = at + 1;
        }
        if (is == CODE && strchr("([{", *at)) deep++;
        if (is == CODE && strchr(")]}", *at)) deep--;
        if ((is == CODE && *at == ';') || goes_on_below(at)) return NULL;    /* for (...) has a ; there */
        at += step(&is, at);
        if (is == REMARK || is == REMARK_TO_THE_END) return NULL;
    }
    return NULL;
}

/* Behind a wish stands nothing, or a remark that ends in this line. */
static bool ends_well(const char *at)
{
    enum within is = CODE;
    while (*at && *at != '\n') {
        if (is == CODE && !strchr(" \t\r", *at) && !(at[0] == '/' && (at[1] == '*' || at[1] == '/'))) return false;
        if (goes_on_below(at)) return false;
        at += step(&is, at);
    }
    return is != REMARK;
}

static bool read_wish(const char *line, struct wish *w)
{
    const char *at = over_blanks(line);
    w->word = name_at(at);
    w->is_done = is_word(w->word, DONE);
    at = over_blanks(at + w->word.length);
    if (w->is_done && *at == '(') {
        w->word = name_at(over_blanks(at + 1));
        at = over_blanks(w->word.at + w->word.length);
    }
    if (!w->word.length || *at != '(' || (w->is_done && is_word(w->word, DONE)) || !(at = read_arguments(at + 1, w))) return false;
    if (w->is_done && *(at = over_blanks(at + 1)) != ')') return false;
    w->rest = at + 2;
    return at[1] == ';' && w->count >= COLUMNS && ends_well(w->rest);
}

/* ---- The table ---- */

struct table { int word, column[COLUMNS]; bool has_done; };  /* letters: how wide the word and each column are in this file; has_done: a wish of it stands in done( ) */

static void widen(struct table *t, const struct wish *w)
{
    t->word = max(t->word, w->word.length);
    t->has_done |= w->is_done;
    for (int i = 0; i < COLUMNS; i++) {
        const struct piece *a = &w->argument[i];
        const bool counts = i == WHEN ? !strncmp(a->at, FRAMES, sizeof FRAMES - 1) && a->at[a->length - 1] == ')' : !memchr(a->at, '(', a->length);
        if (counts) t->column[i] = max(t->column[i], a->length);
    }
}

/* What is too wide for its column pushes only its own line: that finds back into the columns behind as soon as it can. */
static void put_wish(struct bytes *to, const struct table *t, const struct wish *w, int braces)
{
    int at = t->word + 1, begins = at;                       /* letters from where the word begins */
    const int margin = t->has_done && !w->is_done ? (int)sizeof DONE_OPENS - 1 : 0;    /* where done( would stand */
    bytes_say(to, "%*s%s%.*s%*s(", INDENT * braces + margin, "", w->is_done ? DONE_OPENS : "", w->word.length, w->word.at, t->word - w->word.length, "");
    for (int i = 0; i < w->count; i++) {
        keep(to, w->argument[i].at, w->argument[i].length);
        at += w->argument[i].length;
        if (i + 1 == w->count) break;
        if (i < COLUMNS) begins += t->column[i] + 2;         /* the comma and a blank */
        const int blanks = i < COLUMNS ? max(1, begins - at - 1) : 1;
        bytes_say(to, ",%*s", blanks, "");
        at += 1 + blanks;
    }
    bytes_say(to, w->is_done ? "));" : ");");
}

/* ---- A whole file ---- */

struct place { enum within is; int braces, brackets; char last; bool directive, goes_on, has_wishes; };    /* last: the last letter of code; goes_on: the line before ended with a \ */

static void go_over_line(struct place *p, const char *line, const char *end)
{
    if (p->is == CODE && !p->goes_on) p->directive = *over_blanks(line) == '#';
    p->goes_on = end - line > 1 && goes_on_below(end - 2);
    while (line < end) {
        const char *at = line;
        if (p->is == CODE && !p->directive) {
            const struct piece name = name_at(at);
            if (name.length) {
                p->has_wishes |= !p->braces && !p->brackets && (is_word(name, "WISHES") || is_word(name, "THE_DANCE"));
                p->last = 'a';
                line += name.length;
                continue;
            }
            p->braces += (*at == '{') - (*at == '}');
            p->brackets += (*at == '(' || *at == '[') - (*at == ')' || *at == ']');
        }
        line += step(&p->is, at);
        if (p->is != REMARK && p->is != REMARK_TO_THE_END && !p->directive && !isspace((unsigned char)*at) && !(line - at == 2 && at[0] == '*')) p->last = *at;
    }
    if (!p->goes_on) p->directive = false;
}

/* Goes over all lines. to: NULL as long as the columns are only measured. False if it is no file with wishes. */
static bool lay(const char *text, struct table *t, struct bytes *to)
{
    struct place p = { .last = ';' };
    struct wish w;
    for (const char *line = text, *end; *line; line = end) {
        end = line + strcspn(line, "\n");
        if (*end) end++;
        const bool begins_anew = p.is == CODE && !p.goes_on && p.braces > 0 && !p.brackets && strchr(";{}:)", p.last);    /* ) as behind for (...) */
        const bool is_wish = begins_anew && read_wish(line, &w);
        if (is_wish && !to) widen(t, &w);
        if (is_wish && to) { put_wish(to, t, &w, p.braces); keep(to, w.rest, end - w.rest); }
        if (!is_wish && to) keep(to, line, end - line);
        go_over_line(&p, line, end);
    }
    return p.has_wishes;
}

enum found { NO_WISHES, TIDY, NOT_TIDY, CANNOT };

static enum found tidy_file(const wchar_t *path, bool only_look, char *why)
{
    struct table t = { 0 };
    struct bytes now = { 0 };
    enum found is = NO_WISHES;
    FILE *in = _wfopen(path, L"rb");
    if (!in) { refuse(why, "%ls cannot be read.", path); return CANNOT; }
    char *was = room_for(FILE_OF_CODE, 1);
    const size_t size = fread(was, 1, FILE_OF_CODE - 1, in);
    const bool whole = fgetc(in) == EOF && strlen(was) == size;
    fclose(in);
    if (!whole) { refuse(why, "%ls is too long, or is no text.", path); is = CANNOT; }
    else if (lay(was, &t, NULL)) {
        lay(was, &t, &now);
        keep(&now, "", 1);
        now.size--;                                          /* the 0 only ends it for whoever reads it here */
        is = strcmp(was, (const char *)now.all) ? NOT_TIDY : TIDY;
        if (is == NOT_TIDY && !same_but_for_blanks(was, (const char *)now.all)) { refuse(why, "%ls would become another in more than its blanks, and so stays as it is: that is a fault of tidy.c.", path); is = CANNOT; }
        else if (is == NOT_TIDY && !only_look && !bytes_keep_text(&now, path, why)) is = CANNOT;
    }
    free(was);
    bytes_free(&now);
    return is;
}

/* ---- The command ---- */

static const wchar_t TIDY_UP[] = L"--tidy", CHECK[] = L"--check";

bool tidy_is_asked(const wchar_t *option) { return !wcscmp(option, TIDY_UP); }

static bool tidy_all(const wchar_t *asked, bool only_look, int *untidy, char *why)
{
    static wchar_t files[MOST_FILES_OF_CODE][MAX_PATH];
    wchar_t path[MOST_PATH];
    int count = 1, with_wishes = 0;
    if (!result_path(asked, path, why)) return false;
    const DWORD is = GetFileAttributesW(path);
    if (is == INVALID_FILE_ATTRIBUTES) return refuse(why, "%ls is not there.", path);
    if (is & FILE_ATTRIBUTE_DIRECTORY) count = compile_sources(path, files);
    else wcscpy_s(files[0], MAX_PATH, path);
    for (int i = 0; i < count; i++) {
        const enum found found = tidy_file(files[i], only_look, why);
        if (found == CANNOT) return false;
        with_wishes += found != NO_WISHES;
        if (found != NOT_TIDY) continue;
        printf(only_look ? "%ls is not tidy\n" : "%ls is tidy now\n", files[i]);
        ++*untidy;
    }
    if (!with_wishes) return refuse(why, "there are no wishes in %ls.", path);
    printf("%d files with wishes, %d of them %s\n", with_wishes, *untidy, only_look ? "not tidy" : "laid in columns anew");
    return true;
}

int tidy_command(int count, wchar_t **word)
{
    char why[REASON_ROOM];
    const bool only_look = count == 4 && !wcscmp(word[2], CHECK);
    int untidy = 0;
    if (count != 3 && !only_look) {
        printf("into_code --tidy <folder or file>: lays the wishes of a dance's code in columns; nothing but blanks changes\n"
               "into_code --tidy --check <folder or file>: writes nothing, and ends with 1 if a file is not tidy\n");
        return 1;
    }
    if (!tidy_all(word[count - 1], only_look, &untidy, why)) { printf("%s\n", why); return 1; }
    return only_look && untidy > 0;
}
