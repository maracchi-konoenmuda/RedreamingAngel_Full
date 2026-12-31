/* as_call.c: a line "change" of a dance's text, put as a call in C.
 * In:     what stands behind the word "change", in a text that was read and found right
 * Out:    the call; for a kind that has none of its own, or what a call has no words for, the line itself in not_yet_code()
 * Test:   tests/shared/test_dance_code.c
 *
 * Numbers are read and written anew: 012 would be ten in C. */
#include "as_call.h"
#include "dance_code.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { WORDS_OF_A_LINE = CHANGE_ROOM / 2 + 1, MOST_WAYS = 5 };    /* ways: as many as to() takes */

struct said { int count; char is[WORDS_OF_A_LINE][CHANGE_ROOM]; };
struct in_code { const char *said, *code; };

static const struct in_code WAYS[] = {
    { "left", "LEFT" }, { "right", "RIGHT" }, { "front", "FRONT" }, { "back", "BACK" }, { "up", "UP" }, { "down", "DOWN" }, { "own-left", "OWN_LEFT" }, { "own-right", "OWN_RIGHT" }, { "own-front", "OWN_FRONT" },
    { "own-back", "OWN_BACK" }, { "own-up", "OWN_UP" }, { "own-down", "OWN_DOWN" }, { 0 },
}, OF_HER_PATH[] = { { "along", "ALONG" }, { "beside", "BESIDE" }, { 0 } }, OF_A_HAND[] = { { "palm", "PALM" }, { "thumb", "THUMB" }, { "little", "LITTLE" }, { "in", "IN" }, { "out", "OUT" }, { 0 } },
  PARTS[] = {
    { "body", "BODY" }, { "hips", "HIPS" }, { "chest", "CHEST" }, { "head", "HEAD" }, { "left-arm", "LEFT_ARM" }, { "right-arm", "RIGHT_ARM" }, { "arms", "ARMS" }, { "left-hand", "LEFT_HAND" }, { "right-hand", "RIGHT_HAND" },
    { "hands", "HANDS" }, { "left-leg", "LEFT_LEG" }, { "right-leg", "RIGHT_LEG" }, { "legs", "LEGS" }, { 0 },
};

static const char *found(const struct in_code *of, const char *word)
{
    while (of->said && strcmp(of->said, word)) of++;
    return of->code;
}
static bool put(char to[CALL_ROOM], const char *format, ...)
{
    const size_t has = strlen(to);
    va_list with;
    va_start(with, format);
    const int more = _vsnprintf_s(to + has, CALL_ROOM - has, _TRUNCATE, format, with);
    va_end(with);
    return more >= 0;
}

void name_in_code(const char *name, char to[CALL_ROOM])
{
    size_t n = 0;
    if (isdigit((unsigned char)*name)) to[n++] = '_';
    for (; *name && n + 1 < CALL_ROOM; name++) to[n++] = isalnum((unsigned char)*name) && !(*name & 0x80) ? (char)toupper((unsigned char)*name) : '_';
    to[n] = 0;
}

/* Words with blanks between them; one in quotes keeps these, and its blanks. */
static void take_apart(const char *line, struct said *s)
{
    s->count = 0;
    while (*(line += strspn(line, " \t")) && s->count < WORDS_OF_A_LINE) {
        size_t n = 0;
        for (bool within = false; *line && (within || !strchr(" \t", *line)); line++) {
            if (*line == '"') within = !within;
            s->is[s->count][n++] = *line;
        }
        s->is[s->count++][n] = 0;
    }
}

static bool number(const char *word, char to[NUMBER_ROOM])
{
    char *end;
    const double is = strtod(word, &end);
    if (end == word || *end || !(is > -1e9 && is < 1e9)) return false;    /* no number, or none that anybody means */
    dance_code_number(is, to);
    return true;
}

/* 640 is frame(640), 57.2 is beat(57, 2) and 57.2.5 beat(57, 2.5). */
static bool put_moment(char *to, const char *word)
{
    int bar, beat, tenth, end = 0;
    if (sscanf(word, "%d.%d.%1d%n", &bar, &beat, &tenth, &end) == 3 && end && !word[end]) return put(to, "beat(%d, %d.%d)", bar, beat, tenth);
    if (sscanf(word, "%d.%d%n", &bar, &beat, &end) == 2 && end && !word[end]) return put(to, "beat(%d, %d)", bar, beat);
    return sscanf(word, "%d%n", &bar, &end) == 1 && end && !word[end] && put(to, "frame(%d)", bar);
}

static bool put_when(char *to, const char *word)
{
    char first[CHANGE_ROOM];
    int from, until, end = 0;
    if (*word == '"') return strchr(word + 1, '"') == word + strlen(word) - 1 && !strchr(word, '\\') && put(to, "move(%s)", word);
    if (sscanf(word, "%d-%d%n", &from, &until, &end) == 2 && !word[end]) return put(to, "frames(%d, %d)", from, until);
    const char *between = strchr(word, '-');
    if (!between) return false;
    strncpy_s(first, sizeof first, word, between - word);
    return put(to, "between(") && put_moment(to, first) && put(to, ", ") && put_moment(to, between + 1) && put(to, ")");
}

/* One name, or some in what holds them together. of: NULL for dancers, whose names are not known here. */
static bool put_names(char *to, char *word, const char *together, const struct in_code *of)
{
    char name[CALL_ROOM], *rest = NULL;
    const bool some = strchr(word, ',') != NULL;
    int count = 0;
    if (some) put(to, "%s(", together);
    for (char *one = strtok_s(word, ",", &rest); one; one = strtok_s(NULL, ",", &rest)) {
        const char *is = name;
        if (of) is = found(of, one); else name_in_code(one, name);
        if (!is || !put(to, "%s%s", count++ ? ", " : "", is)) return false;
    }
    return count && (!some || put(to, ")"));
}

/* What the kinds themselves are told: the words from .. to after. */
static bool put_turn(char *to, const struct said *s, int from, int after)
{
    char degrees[NUMBER_ROOM];
    const int count = after - from;
    if (count == 1 && !strcmp(s->is[from], "audience")) return put(to, "TO_AUDIENCE");
    if (count == 2 && !strcmp(s->is[from], "tilts") && !strpbrk(s->is[from + 1], "\"\\")) return put(to, "tilts(\"%s\")", s->is[from + 1]);
    const char *way = count == 1 ? "UP" : count == 2 ? found(WAYS, s->is[from + 1]) : NULL;    /* without a word it is about up */
    if (count == 2 && !way) way = found(OF_A_HAND, s->is[from + 1]);
    return way && number(s->is[from], degrees) && put(to, "about(%s, %s)", way, degrees);
}
static bool put_place(char *to, const struct said *s, int from, int after)
{
    char metres[NUMBER_ROOM];
    if (from == after || (after - from) % 2 || after - from > 2 * MOST_WAYS) return false;
    for (int i = from; i < after; i += 2) {
        const char *way = found(WAYS, s->is[i]);
        if (!way) way = found(OF_HER_PATH, s->is[i]);
        if (!way || !number(s->is[i + 1], metres) || !put(to, "%s%s, %s", i == from ? "to(" : ", ", way, metres)) return false;
    }
    return put(to, ")");
}

enum option { SAYS_BY, SAYS_COMES, SAYS_GOES, SAYS_ABOUT, OPTIONS };
static const char *const OPTION_SAID[OPTIONS] = { "by", "comes", "goes", "about" };

static bool put_options(char *to, const char *const said[OPTIONS])
{
    char share[NUMBER_ROOM];
    const char *about = said[SAYS_ABOUT];
    if (said[SAYS_BY] && !(number(said[SAYS_BY], share) && put(to, ", by(%s)", share))) return false;
    if (said[SAYS_COMES] && said[SAYS_GOES]) put(to, ", ease(%d, %d)", atoi(said[SAYS_COMES]), atoi(said[SAYS_GOES]));
    else if (said[SAYS_COMES]) put(to, ", comes(%d)", atoi(said[SAYS_COMES]));
    else if (said[SAYS_GOES]) put(to, ", goes(%d)", atoi(said[SAYS_GOES]));
    if (!about) return true;
    if (!strcmp(about, "key") || !strcmp(about, "before")) return put(to, ", path_round(%s)", *about == 'k' ? "KEY_POSE" : "POSE_BEFORE");
    return put(to, ", path_round(") && put_moment(to, about) && put(to, ")");
}

static bool translated(const char *line, char to[CALL_ROOM])
{
    static struct said s;
    enum { WHEN, WHO, PART, KIND, REST };
    const char *options[OPTIONS] = { 0 };
    to[0] = 0;
    take_apart(line, &s);
    if (s.count <= KIND) return false;
    const bool turns = !strcmp(s.is[KIND], "turn");
    if (!turns && strcmp(s.is[KIND], "place")) return false;
    int after = REST;                                        /* the kind's own words, moved together in front of the options that stood between them */
    for (int i = REST; i < s.count; i++) {
        int which = 0;
        while (which < OPTIONS && strcmp(s.is[i], OPTION_SAID[which])) which++;
        if (which == OPTIONS) { if (after < i) return false; after++; continue; }    /* an option in the midst of the kind's words is for a person to look at */
        if (options[which] || i + 1 == s.count) return false;
        options[which] = s.is[++i];
    }
    if (options[SAYS_ABOUT] && !turns) return false;
    return put(to, "%s(", s.is[KIND]) && put_names(to, s.is[WHO], "dancers", NULL) && put(to, ", ") && put_names(to, s.is[PART], "parts", PARTS) && put(to, ", ") && put_when(to, s.is[WHEN]) && put(to, ", ") &&
           (turns ? put_turn(to, &s, REST, after) : put_place(to, &s, REST, after)) && put_options(to, options) && put(to, ");");
}

bool as_call(const char *said, char to[CALL_ROOM])
{
    if (translated(said, to)) return true;
    strcpy_s(to, CALL_ROOM, "not_yet_code(\"");
    for (size_t n = strlen(to); *said; said++, to[n] = 0) {
        if (strchr("\"\\", *said)) to[n++] = '\\';
        to[n++] = *said == '\t' ? ' ' : *said;
    }
    put(to, "\");");
    return false;
}
