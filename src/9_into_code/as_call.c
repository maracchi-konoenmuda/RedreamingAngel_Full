/* as_call.c: a line "change" of a dance's text, put as a call in C; and a line "shape" as the constant that such a call takes.
 * In:     what stands behind the word, in a text that was read and found right
 * Out:    the call or the constant; or, for a line that no program would carry out either, why there is none
 * Test:   tests/shared/test_dance_code.c
 *
 * Numbers are read and written anew: 012 would be ten in C. What a kind is told, kinds_as_calls.c knows. */
#include "as_call.h"
#include "kinds_as_calls.h"
#include <ctype.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const struct in_code PARTS[] = {                      /* what is made up of others stands before these */
    { "body", "BODY" }, { "hips", "HIPS" }, { "chest", "CHEST" }, { "head", "HEAD" }, { "arms", "ARMS" }, { "left-arm", "LEFT_ARM" }, { "right-arm", "RIGHT_ARM" }, { "hands", "HANDS" }, { "left-hand", "LEFT_HAND" }, { "right-hand", "RIGHT_HAND" },
    { "legs", "LEGS" }, { "left-leg", "LEFT_LEG" }, { "right-leg", "RIGHT_LEG" }, { "feet", "FEET" }, { "left-foot", "LEFT_FOOT" }, { "right-foot", "RIGHT_FOOT" }, { 0 },
};

const char *code_for(const struct in_code *of, const char *word)
{
    while (of->said && strcmp(of->said, word)) of++;
    return of->code;
}
bool put(char to[CALL_ROOM], const char *format, ...)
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
    for (; *name && n + 1 < CALL_ROOM; name++) {
        const char is = isalnum((unsigned char)*name) && !(*name & 0x80) ? (char)toupper((unsigned char)*name) : '_';
        if (is != '_' || !n || to[n - 1] != '_') to[n++] = is;
    }
    to[n] = 0;
}

void number_in_code(double is, char to[NUMBER_ROOM])
{
    dance_code_number(is, to);
    if (!strcmp(to, "-0")) strcpy_s(to, NUMBER_ROOM, "-0.0");
}

void as_remark(const char *said, char to[2 * LINE_LONG])
{
    size_t n = 0;
    for (; *said && *said != '\n' && n + 2 < 2 * LINE_LONG; said++) {
        to[n++] = *said;
        if ((said[0] == '*' && said[1] == '/') || (said[0] == '/' && said[1] == '*')) to[n++] = ' ';
    }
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

bool put_number(char *to, const char *word)
{
    char *end, number[NUMBER_ROOM];
    const double is = strtod(word, &end);
    if (end == word || *end || !(is > -1e9 && is < 1e9)) return false;    /* no number, or none that anybody means */
    number_in_code(is, number);
    return put(to, "%s", number);
}
bool put_count(char *to, const char *word)
{
    return word[strspn(word, "+-0123456789")] == 0 && put_number(to, strtod(word, NULL) == 0 ? "0" : word);    /* -0 too: a count is a whole number in the call */
}

/* 640 is frame(640), 57.2 is beat(57, 2) and 57.2.5 beat(57, 2.5). */
bool put_moment(char *to, const char *word)
{
    int bar, beat, tenth, end = 0;
    if (sscanf(word, "%d.%d.%1d%n", &bar, &beat, &tenth, &end) == 3 && end && !word[end]) return tenth ? put(to, "beat(%d, %d.%d)", bar, beat, tenth) : put(to, "beat(%d, %d)", bar, beat);
    if (sscanf(word, "%d.%d%n", &bar, &beat, &end) == 2 && end && !word[end]) return put(to, "beat(%d, %d)", bar, beat);
    return sscanf(word, "%d%n", &bar, &end) == 1 && end && !word[end] && put(to, "frame(%d)", bar);
}

bool put_when(char *to, const char *word)
{
    char first[CHANGE_ROOM];
    int from, until, end = 0;
    if (*word == '"') {
        char name[CALL_ROOM];
        const size_t length = strlen(word);
        if (length < 3 || strchr(word + 1, '"') != word + length - 1) return false;
        strncpy_s(first, sizeof first, word + 1, length - 2);
        name_in_code(first, name);
        return put(to, "%s", name);
    }
    if (sscanf(word, "%d-%d%n", &from, &until, &end) == 2 && !word[end]) return put(to, "frames(%d, %d)", from, until);
    const char *between = strchr(word, '-');
    if (!between) return false;
    strncpy_s(first, sizeof first, word, between - word);
    return put(to, "between(") && put_moment(to, first) && put(to, ", ") && put_moment(to, between + 1) && put(to, ")");
}

bool put_dancer(char *to, const char *name)
{
    char is[CALL_ROOM];
    name_in_code(name, is);
    return put(to, "%s", is);
}
static bool put_who(char *to, char *word)
{
    char *rest = NULL;
    const bool some = strchr(word, ',') != NULL;
    int count = 0;
    if (!strcmp(word, "all")) return put(to, "ALL");
    if (some) put(to, "dancers(");
    for (char *one = strtok_s(word, ",", &rest); one; one = strtok_s(NULL, ",", &rest)) if (!strcmp(one, "all") || !put(to, count++ ? ", " : "") || !put_dancer(to, one)) return false;    /* "all" beside a name says all, and is for a person to look at */
    return count && (!some || put(to, ")"));
}

static unsigned parts_of(const char *names)
{
    char word[CHANGE_ROOM];
    unsigned are = 0;
    strcpy_s(word, sizeof word, names);
    dance_changes_parts(word, &are);
    return are;
}
/* By as few names as say the same: both hands are HANDS, and a hand beside its arm needs no name, as the arm is meant with it. */
static bool put_parts(char *to, const char *names)
{
    const unsigned all = parts_of(names);
    const char *said[_countof(PARTS)] = { 0 };
    unsigned are = 0;
    int count = 0;
    for (int i = 0; PARTS[i].said; i++) {
        const unsigned these = parts_of(PARTS[i].said);
        if ((these & ~all) || (these & are)) continue;
        said[count++] = PARTS[i].code;
        are |= these;
    }
    if (!count || are != all) return false;
    if (count > 1) put(to, "parts(");
    for (int i = 0; i < count; i++) if (!put(to, "%s%s", i ? ", " : "", said[i])) return false;
    return count == 1 || put(to, ")");
}

enum option { SAYS_BY, SAYS_COMES, SAYS_GOES, SAYS_ABOUT, OPTIONS };
static const char *const OPTION_SAID[OPTIONS] = { "by", "comes", "goes", "about" };

static bool put_options(char *to, const char *const said[OPTIONS])
{
    if (said[SAYS_BY] && !(put(to, ", by(") && put_number(to, said[SAYS_BY]) && put(to, ")"))) return false;
    if (said[SAYS_COMES] && said[SAYS_GOES]) return put(to, ", ease(%d, %d)", atoi(said[SAYS_COMES]), atoi(said[SAYS_GOES]));
    if (said[SAYS_COMES]) return put(to, ", comes(%d)", atoi(said[SAYS_COMES]));
    return !said[SAYS_GOES] || put(to, ", goes(%d)", atoi(said[SAYS_GOES]));
}
static bool put_pose(char *to, const char *option, const char *about)
{
    if (!put(to, ", %s(", option)) return false;
    return (!strcmp(about, "key") || !strcmp(about, "before") ? put(to, *about == 'k' ? "KEY_POSE" : "POSE_BEFORE") : put_moment(to, about)) && put(to, ")");
}

bool as_call(const char *line, char to[CALL_ROOM])
{
    static struct said s, own;
    enum { WHEN, WHO, PART, KIND, REST };
    const char *options[OPTIONS] = { 0 };
    to[0] = 0;
    take_apart(line, &s);
    const struct kind_as_call *kind = s.count > KIND ? kind_as_call(s.is[KIND]) : NULL;
    if (!kind) return false;
    own.count = 0;                                           /* the kind's own words: the options may stand between them */
    for (int i = REST; i < s.count; i++) {
        int which = 0;
        while (which < OPTIONS && strcmp(s.is[i], OPTION_SAID[which])) which++;
        if (which == OPTIONS) { strcpy_s(own.is[own.count++], CHANGE_ROOM, s.is[i]); continue; }
        if (i + 1 == s.count) return false;
        options[which] = s.is[++i];                          /* the last one counts */
    }
    if (options[SAYS_ABOUT] ? !kind->goes_by : kind->needs_a_pose) return false;
    return put(to, "%s(", kind->call) && put_who(to, s.is[WHO]) && put(to, ", ") && put_parts(to, s.is[PART]) && put(to, ", ") && put_when(to, s.is[WHEN]) && kind->put(to, &own) &&
           (!options[SAYS_ABOUT] || put_pose(to, kind->goes_by, options[SAYS_ABOUT])) && put_options(to, options) && put(to, ");");
}

bool shape_as_constant(const struct shape_text *shape, char to[CALL_ROOM])
{
    static struct said s;
    char name[CALL_ROOM];
    to[0] = 0;
    take_apart(shape->words, &s);
    name_in_code(shape->name, name);
    return !strpbrk(shape->name, "\"\\") && put(to, "SHAPE(%s, \"%s\", ", name, shape->name) && put_fingers(to, &s) && put(to, ");");
}
