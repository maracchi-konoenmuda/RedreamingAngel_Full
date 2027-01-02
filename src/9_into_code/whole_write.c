/* whole_write.c: writes a dance that is a text as code: each of its lines but the wishes as a call, with the comments between them.
 * In:     the dance's text, and the files that its lines "code" name, with the header <name of the dance>.h beside them that into_code.exe --names wrote for these
 * Out:    in a folder: names.h, the_dance.c, those files; and a file with the wishes that stand in the text still, as they are
 * Test:   tests/shared/test_whole_dance.c
 *
 * A comment goes where the line below it goes. Numbers are read and written anew: 012 would be ten in C, and -0 would be 0. */
#include "whole.h"
#include "as_call.h"
#include "bytes.h"
#include "dance_code.h"
#include "dance_folder.h"
#include "dance_read.h"
#include "memory.h"
#include "place.h"
#include "result.h"
#include <windows.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { NAME_LONG = MOVE_ROOM + 16, MOST_NAMES = MOST_SECTIONS + MOST_MOVES, IN_CODE = 2 * CHANGE_ROOM + 8, MOST_STRETCHES = 64, FILE_OF_CODE = 1 << 20 };    /* letters: each may need a \ before it, and quotes; bytes, far more than a stretch has */
static const char INDENT[] = "    ";

struct writing {
    const struct dance_text *t;
    char *header;                                            /* the names that the wishes go by already, or "" */
    struct bytes names, master, waiting, still;              /* waiting: comments and empty lines whose place the next line tells; still: wishes that are no code yet */
    char (*is)[NAME_LONG];                                    /* what each section, and behind them each move, is called in the code */
    char last_said[TEXT_ROOM];                               /* the dancer whose lines these are */
    int still_count, section, move, asked, stretch_count;    /* section, move, asked: how many were written */
    char stretches[MOST_STRETCHES][FILE_ROOM];               /* the files with wishes */
    const wchar_t *into;
    char *why;
};

/* ---- Names ---- */

/* Words that the vocabularies have for themselves. One that is missing here the compiler finds, as a name that is there twice. */
static const char *const TAKEN[] = {
    "ALL", "BODY", "HIPS", "CHEST", "HEAD", "ARMS", "HANDS", "LEGS", "FEET", "LEFT", "RIGHT", "FRONT", "BACK", "UP", "DOWN", "ALONG", "BESIDE", "PALM", "THUMB", "LITTLE", "IN", "OUT", "OPEN", "OKAYISH", "ACCEPTED", "WAY_OUT_OPEN", "STANDS", "IN_AIR", "DRAGS",
    "HER_CHEEK", "HER_HIP", "STRAND", "LONG", "RING", "TIGHT", "ON_HER", "KEY_POSE", "POSE_BEFORE", "AUDIENCE", "WORDS", "LETTERS", "NOT_YET_SAID", "LEFT_ARM", "RIGHT_ARM", "LEFT_HAND", "RIGHT_HAND", "LEFT_LEG", "RIGHT_LEG", "LEFT_FOOT", "RIGHT_FOOT",
};

/* Large letters, up to the first comma if there is one: "Right knee up, open palm out" is RIGHT_KNEE_UP. */
static void short_name(const char *name, bool whole, char to[NAME_LONG])
{
    size_t n = 0;
    if (isdigit((unsigned char)*name)) to[n++] = '_';
    for (; *name && (whole || *name != ',') && n + 8 < TEXT_ROOM; name++) {    /* 8: for what may have to stand behind it */
        const bool goes = isalnum((unsigned char)*name) && !(*name & 0x80);
        if (goes) to[n++] = (char)toupper((unsigned char)*name); else if (n && to[n - 1] != '_') to[n++] = '_';
    }
    while (n > 1 && to[n - 1] == '_') n--;
    if (!n) to[n++] = 'X';
    to[n] = 0;
}
static bool is_taken(const struct writing *w, const char *name, int count)
{
    char dancer[CALL_ROOM];
    for (int i = 0; i < _countof(TAKEN); i++) if (!strcmp(TAKEN[i], name)) return true;
    for (int i = 0; i < w->t->dancer_count; i++) { name_in_code(w->t->dancers[i].name, dancer); if (!strcmp(dancer, name)) return true; }
    for (int i = 0; i < w->t->shape_count; i++) { name_in_code(w->t->shapes[i].name, dancer); if (!strcmp(dancer, name)) return true; }
    for (int i = 0; i < count; i++) if (!strcmp(w->is[i], name)) return true;
    return false;
}
/* Whether the wishes have a name for it already. */
static bool is_in_header(const struct writing *w, const char *name)
{
    char is[CALL_ROOM + 8], move[CALL_ROOM + 8];
    sprintf_s(is, sizeof is, " %s = {", name);
    sprintf_s(move, sizeof move, "\nMOVE(%s,", name);
    return strstr(w->header, is) || strstr(w->header, move);
}
static void give_name(struct writing *w, int nth, const char *name)
{
    char *to = w->is[nth], whole[CALL_ROOM];
    name_in_code(name, whole);
    if (nth >= w->t->section_count && is_in_header(w, whole) && strlen(whole) < NAME_LONG) { strcpy_s(to, NAME_LONG, whole); return; }
    short_name(name, false, to);
    if (is_taken(w, to, nth)) short_name(name, true, to);
    const size_t length = strlen(to);
    for (int k = 2; is_taken(w, to, nth); k++) sprintf_s(to + length, NAME_LONG - length, "_%d", k);
}

/* ---- Words and numbers ---- */

static const char *quoted(const char *said, char to[IN_CODE])
{
    size_t n = 0;
    to[n++] = '"';
    for (; *said && n + 4 < IN_CODE; said++) {
        if (*said == '\t') { to[n++] = '\\'; to[n++] = 't'; continue; }
        if (strchr("\"\\", *said)) to[n++] = '\\';
        to[n++] = *said;
    }
    to[n++] = '"';
    to[n] = 0;
    return to;
}

static const char *number(double is)
{
    enum { AT_ONCE = 16 };                                   /* that one call may have */
    static char room[AT_ONCE][NUMBER_ROOM];
    static int next;
    char *to = room[next = (next + 1) % AT_ONCE];
    dance_code_number(is, to);
    if (!strcmp(to, "-0")) strcpy_s(to, NUMBER_ROOM, "-0.0");    /* -0 alone is a whole number in C, and so 0 */
    return to;
}
static const char *number_in(const char *said) { return number(strtod(said, NULL)); }

/* ---- Comments ---- */

static void put_comment_line(struct bytes *to, const char *said)
{
    for (; *said && *said != '\n'; said++) {                 /* what would end or begin a comment is parted by a blank */
        bytes_say(to, "%c", *said);
        if ((said[0] == '*' && said[1] == '/') || (said[0] == '/' && said[1] == '*')) bytes_say(to, " ");
    }
}
/* What waits goes into the code: lines that follow on each other as one comment. */
static void put_waiting(struct writing *w)
{
    char *all, *rest = NULL;
    bool within = false;
    if (!w->waiting.size) return;
    bytes_put(&w->waiting, "", 1);
    all = (char *)w->waiting.all;
    for (char *line = all; line && *line; line = rest) {
        const size_t length = strcspn(line, "\n"), blanks = strspn(line, " \t");
        rest = line[length] ? line + length + 1 : NULL;
        const bool is_comment = line[blanks] == '#', goes_on = is_comment && rest && rest[strspn(rest, " \t")] == '#';
        if (!is_comment) { bytes_say(&w->master, "\n"); continue; }
        const char *said = line + blanks + 1;
        if (*said == ' ') said++;
        bytes_say(&w->master, "%s%s%s", INDENT, within ? " *" : "/*", length > blanks + 1 && *said != '\n' ? " " : "");
        put_comment_line(&w->master, said);
        bytes_say(&w->master, goes_on ? "\n" : " */\n");
        within = goes_on;
    }
    w->waiting.size = 0;
}

/* ---- One line, one call ---- */

static void call(struct writing *w, const char *format, ...)
{
    char line[4096];
    va_list with;
    va_start(with, format);
    vsprintf_s(line, sizeof line, format, with);             /* a line of a text has 511 letters, and its words are written out no more than four times as long */
    va_end(with);
    bytes_say(&w->master, "%s%s;\n", INDENT, line);
}
static const char *her(const struct writing *w)
{
    static char name[CALL_ROOM];
    name_in_code(w->last_said, name);
    return name;
}

/* A word whose call takes only what is said, as words or as a number: its name in the code, with _ for each -. */
enum takes { WORDS_ONLY, ONE_NUMBER, TWO_NUMBERS, THREE_NUMBERS, SOME_FRAMES, SOME_BARS, HER_WORDS, HER_NUMBER, HER_TWO_NUMBERS, HER_FRAMES, HER_BONES };
static const struct { const char *word; enum takes takes; } PLAIN[] = {
    { "name", WORDS_ONLY }, { "song", WORDS_ONLY }, { "video", WORDS_ONLY }, { "studio", WORDS_ONLY }, { "stored-on", WORDS_ONLY }, { "movement", WORDS_ONLY }, { "stretches", WORDS_ONLY }, { "clean-colors", WORDS_ONLY }, { "big-screen", WORDS_ONLY }, { "hands-read", WORDS_ONLY }, { "maps", WORDS_ONLY },
    { "tempo", ONE_NUMBER }, { "beats", ONE_NUMBER }, { "first-bar", ONE_NUMBER }, { "begins", ONE_NUMBER }, { "studio-floor", THREE_NUMBERS }, { "hold-hands", SOME_FRAMES }, { "better-than-read", SOME_FRAMES }, { "open-again", SOME_FRAMES }, { "crowd-jumps", SOME_BARS },
    { "file", HER_WORDS }, { "dance", HER_WORDS }, { "outfit", HER_WORDS }, { "outfit-dance", HER_WORDS }, { "further-outfit", HER_WORDS }, { "clips", HER_WORDS }, { "outfit-clips", HER_WORDS }, { "takes-off", HER_WORDS },
    { "outline", HER_NUMBER }, { "shoulders", HER_NUMBER }, { "chest-gives", HER_NUMBER }, { "mark", HER_TWO_NUMBERS }, { "lost", HER_FRAMES }, { "lies-on", HER_BONES }, { "lies-on-back-of", HER_BONES },
};

static bool plain_call(struct writing *w, const char *word, const char *said)
{
    int i = 0, first = 0, last = 0;
    double n[3] = { 0 };
    char name[TEXT_ROOM], q[IN_CODE];
    while (i < _countof(PLAIN) && strcmp(PLAIN[i].word, word)) i++;
    if (i == _countof(PLAIN)) return false;
    strcpy_s(name, sizeof name, word);
    for (char *at = name; (at = strchr(at, '-')) != NULL;) *at = '_';
    sscanf(said, "%lf %lf %lf", &n[0], &n[1], &n[2]);
    sscanf(said, "%d-%d", &first, &last);
    switch (PLAIN[i].takes) {
    case WORDS_ONLY: call(w, "%s(%s)", name, quoted(said, q)); break;
    case ONE_NUMBER: call(w, "%s(%s)", name, number(n[0])); break;
    case THREE_NUMBERS: call(w, "%s(%s, %s, %s)", name, number(n[0]), number(n[1]), number(n[2])); break;
    case SOME_FRAMES: call(w, "%s(frames(%d, %d))", name, first, last); break;
    case HER_WORDS: call(w, "%s(%s, %s)", name, her(w), quoted(said, q)); break;
    case HER_NUMBER: call(w, "%s(%s, %s)", name, her(w), number(n[0])); break;
    case HER_TWO_NUMBERS: call(w, "%s(%s, %s, %s)", name, her(w), number(n[0]), number(n[1])); break;
    case SOME_BARS: call(w, "%s(bars(%d, %d))", name, first, last); break;
    case HER_FRAMES: call(w, "%s(%s, frames(%d, %d))", name, her(w), first, last); break;
    case HER_BONES: call(w, "%s(%s, bones(%s))", name, her(w), quoted(said, q)); break;
    default: return false;
    }
    return true;
}

/* A word with large letters, and _ for -. */
static const char *large(const char *word)
{
    static char to[2][TEXT_ROOM];
    static int next;
    char *is = to[next = !next];
    size_t n = 0;
    for (; *word && n + 1 < TEXT_ROOM; word++) is[n++] = *word == '-' ? '_' : (char)toupper((unsigned char)*word);
    is[n] = 0;
    return is;
}

static void put_section(struct writing *w, const char *said)
{
    int first, last;
    char accepted[16];
    if (sscanf(said, "%d-%d %15s", &first, &last, accepted) == 3) call(w, "section(%s, bars(%d, %d), %s)", w->is[w->section++], first, last, large(accepted));
}

/* A move with all that the lines below it say of it: these stand in the text one by one. */
static void put_move(struct writing *w)
{
    const struct move_text *m = &w->t->moves[w->move];
    char q[IN_CODE];
    struct bytes more = { 0 };
    if (*m->tells) bytes_say(&more, ", tells(%s)", quoted(m->tells, q));
    if (m->like != NO_MOVE) bytes_say(&more, ", goes_like(%s)", w->is[w->t->section_count + m->like]);
    if (m->held != NO_FRAME) bytes_say(&more, ", held_until(%d)", m->held);
    bytes_put(&more, "", 1);
    call(w, "written_move(%s, frames(%d, %d), LED_BY_%s%s)", strcmp(m->name, LEFT_OPEN) ? w->is[w->t->section_count + w->move] : "NOT_YET_SAID", m->frames.first, m->frames.last, large(PART_WORDS[m->lead]), (const char *)more.all);
    bytes_free(&more);
    w->move++;
}

static void put_reading(struct writing *w, const char *said)
{
    int first, last, end = 0;
    double begins;
    char files[LINE_LONG], one[IN_CODE], other[IN_CODE];
    if (sscanf(said, "%d-%d %lf %n", &first, &last, &begins, &end) != 3) return;
    strcpy_s(files, sizeof files, said + end);
    char *outlines = strrchr(files, ' '), *ends = outlines;
    while (ends > files && ends[-1] == ' ') ends--;
    *ends = 0;
    call(w, "reading(frames(%d, %d), from_second(%s), folder(%s), outlines(%s))", first, last, number(begins), quoted(files, one), quoted(outlines + 1, other));
}

/* By what was read of it: a beat or a written move stands there by its frames then. */
static bool put_asked(struct writing *w)
{
    const struct asked_text *a = &w->t->asked[w->asked++];
    const bool all = a->who == (1u << w->t->dancer_count) - 1;
    char who[CALL_ROOM] = "", one[CALL_ROOM], names[CALL_ROOM] = "", q[IN_CODE];
    int count = 0;
    for (int i = 0; i < w->t->dancer_count; i++) {
        if (!(a->who >> i & 1)) continue;
        name_in_code(w->t->dancers[i].name, one);
        if (count++) strcat_s(who, sizeof who, ", ");
        strcat_s(who, sizeof who, one);
    }
    if (!put_parts(names, a->parts)) return refuse(w->why, "line %d names parts that no words in code are for.", a->line);
    call(w, "owner_asked(%s%s%s, %s, frames(%d, %d), %s)", !all && count > 1 ? "dancers(" : "", all ? "ALL" : who, !all && count > 1 ? ")" : "", names, a->frames.first, a->frames.last, quoted(a->what, q));
    return true;
}

static void put_elsewhere(struct writing *w, const char *said)
{
    int first, last, end = 0;
    char ways[2][16] = { 0 };
    double by[2];
    if (sscanf(said, "%d-%d %n", &first, &last, &end) != 2) return;
    if (sscanf(said + end, "%15s %lf %15s %lf", ways[0], &by[0], ways[1], &by[1]) == 4) call(w, "elsewhere(%s, frames(%d, %d), moved(%s, %s, %s, %s))", her(w), first, last, large(ways[0]), number(by[0]), large(ways[1]), number(by[1]));
    else call(w, "elsewhere(%s, frames(%d, %d), moved(%s, %s))", her(w), first, last, large(ways[0]), number(by[0]));
}

static void put_foot(struct writing *w, const char *said)
{
    int first, last;
    char side[16], is[16], high[NUMBER_ROOM + 1] = "";
    if (sscanf(said, "%d-%d %15s %15s %32s", &first, &last, side, is, high) < 4) return;
    if (!strcmp(is, "lifted")) call(w, "foot(%s, %s_FOOT, frames(%d, %d), lifted(%s))", her(w), large(side), first, last, number_in(high));
    else call(w, "foot(%s, %s_FOOT, frames(%d, %d), %s)", her(w), large(side), first, last, !strcmp(is, "air") ? "IN_AIR" : large(is));
}

static void put_reach(struct writing *w, const char *said)
{
    int first, last, name = 0;
    char side[16], what[16], other[16], whose[CALL_ROOM];
    if (sscanf(said, "%d-%d %15s %15s %15s %n", &first, &last, side, what, other, &name) == 5 && name) {
        name_in_code(said + name, whose);
        call(w, "reach(%s, %s_HAND, frames(%d, %d), hand_of(%s, %s_HAND))", her(w), large(side), first, last, whose, large(other));
    } else call(w, "reach(%s, %s_HAND, frames(%d, %d), HER_%s)", her(w), large(side), first, last, large(what));
}

static bool put_hanging(struct writing *w, const char *word, const char *said)
{
    char a[LINE_LONG], b[LINE_LONG], c[LINE_LONG] = "", one[IN_CODE], other[IN_CODE], third[IN_CODE];
    double n[8];
    int begins, first, last, comes, goes;
    const char *she = her(w);
    if (!strcmp(word, "hangs") && sscanf(said, "%511s %511s %lf %lf %lf %lf %lf", a, b, &n[0], &n[1], &n[2], &n[3], &n[4]) == 7)
        call(w, "hangs(%s, settings(%s), %s, back(%s), calmed(%s), air(%s), down(%s), off(%s))", she, quoted(a, one), large(b), number(n[0]), number(n[1]), number(n[2]), number(n[3]), number(n[4]));
    else if (!strcmp(word, "hangs-too") && sscanf(said, "%511s %511s %511s", a, b, c) >= 2) {
        if (*c) call(w, "hangs_too(%s, bones(%s), settings(%s), kept_out_of(settings(%s)))", she, quoted(a, one), quoted(b, other), quoted(c, third));
        else call(w, "hangs_too(%s, bones(%s), settings(%s))", she, quoted(a, one), quoted(b, other));
    } else if (!strcmp(word, "turns-with") && sscanf(said, "%511s %511s", a, b) == 2) call(w, "turns_with(%s, bones(%s), bones(%s))", she, quoted(a, one), quoted(b, other));
    else if (!strcmp(word, "sways") && sscanf(said, "%511s %d %d-%d by %lf comes %d goes %d", a, &begins, &first, &last, &n[0], &comes, &goes) == 7)
        call(w, "sways(%s, clip(%s), in_frame(%d), frames(%d, %d), by(%s), ease(%d, %d))", she, quoted(a, one), begins, first, last, number(n[0]), comes, goes);
    else if (!strcmp(word, "kept-off") && sscanf(said, "%511s %511s %lf %lf %lf %lf %lf %lf %lf %lf", a, b, &n[0], &n[1], &n[2], &n[3], &n[4], &n[5], &n[6], &n[7]) == 10)
        call(w, "kept_off(%s, settings(%s), bones(%s), from(%s, %s, %s), to(%s, %s, %s), thick(%s, %s))", she, quoted(a, one), quoted(b, other), number(n[0]), number(n[1]), number(n[2]), number(n[3]), number(n[4]), number(n[5]), number(n[6]), number(n[7]));
    else if (!strcmp(word, "goes-together") && sscanf(said, "%511s %lf", a, &n[0]) == 2) call(w, "goes_together(%s, settings(%s), %s)", she, quoted(a, one), number(n[0]));
    else if (!strcmp(word, "turns-at-most") && sscanf(said, "%511s %lf", a, &n[0]) == 2) call(w, "turns_at_most(%s, bones(%s), %s)", she, quoted(a, one), number(n[0]));
    else return false;
    return true;
}

/* ---- The wishes ---- */

static bool is_free(const wchar_t *path, char *why) { return !result_is_there(path) || refuse(why, "%ls is there already, and nothing is written over.", path); }

static bool keep_file(const struct writing *w, const char *name, const struct bytes *b)
{
    wchar_t path[MAX_PATH];
    if (_snwprintf_s(path, MAX_PATH, _TRUNCATE, L"%s\\%hs", w->into, name) < 0) return refuse(w->why, "the path of %hs is too long.", name);
    return is_free(path, w->why) && bytes_keep_text(b, path, w->why);
}

/* Lines "change" and "shape" that are no code yet go into a file of their own, carried out in the place where they stood. */
static void put_still(struct writing *w, const char *line)
{
    if (!w->still.size) bytes_say(&w->still, "# Wishes that are no code yet, as a dance's text has them. the_dance.c has them carried out, in the place where it names this file.\n");
    bytes_put(&w->still, w->waiting.all, w->waiting.size);
    w->waiting.size = 0;
    bytes_say(&w->still, "%s\n", line);
}
static bool end_still(struct writing *w)
{
    char name[TEXT_ROOM];
    if (!w->still.size) return true;
    sprintf_s(name, sizeof name, "still_as_text_%d.txt", ++w->still_count);
    const bool right = keep_file(w, name, &w->still);
    bytes_free(&w->still);
    w->still = (struct bytes){ 0 };
    call(w, "still_as_text(\"%s\")", name);
    return right;
}

/* One word of a file for another, wherever it stands. */
static void put_with(struct bytes *to, const char *from, const char *const (*instead)[2], int count)
{
    while (*from) {
        int i = 0;
        while (i < count && strncmp(from, instead[i][0], strlen(instead[i][0]))) i++;
        if (i == count) { bytes_put(to, from++, 1); continue; }
        bytes_say(to, "%s", instead[i][1]);
        from += strlen(instead[i][0]);
    }
}

/* The file with a stretch of wishes, as into_code.exe --lines wrote it, comes into the folder; there it is one file of several, and goes by names.h. */
static bool put_stretch(struct writing *w, const char *said, const wchar_t *text)
{
    static char code[FILE_OF_CODE];
    wchar_t file[MAX_PATH], source[MAX_PATH], name[MAX_PATH], header_wide[MAX_PATH];
    char stem[FILE_ROOM], called[FILE_ROOM + 2], begins[FILE_ROOM + 32], place[FILE_ROOM + 64], header[FILE_ROOM];
    if (w->stretch_count == MOST_STRETCHES) return refuse(w->why, "there are too many files with wishes; %d are the most.", MOST_STRETCHES);
    if (!MultiByteToWideChar(CP_UTF8, 0, said, -1, file, MAX_PATH) || !place_beside(file, source, w->why)) return false;
    _wsplitpath_s(source, NULL, 0, NULL, 0, name, MAX_PATH, NULL, 0);
    WideCharToMultiByte(CP_UTF8, 0, name, -1, stem, sizeof stem, NULL, NULL);
    _wsplitpath_s(text, NULL, 0, NULL, 0, header_wide, MAX_PATH, NULL, 0);
    WideCharToMultiByte(CP_UTF8, 0, header_wide, -1, header, sizeof header - 2, NULL, NULL);
    strcat_s(header, sizeof header, ".h");
    FILE *in = _wfopen(source, L"rb");
    if (!in) return refuse(w->why, "%ls cannot be read.", source);
    const size_t size = fread(code, 1, sizeof code, in);
    fclose(in);
    if (size == sizeof code) return refuse(w->why, "%ls is too long.", source);
    code[size] = 0;
    char *identifier = w->stretches[w->stretch_count];
    size_t n = 0;
    const char *from = stem + strspn(stem, "0123456789_");    /* 4_chorus_1.c, as files stand in their order, is wishes(chorus_1) */
    for (const char *at = *from ? from : stem; *at; at++) identifier[n++] = isalnum((unsigned char)*at) && !(*at & 0x80) ? *at : '_';
    identifier[n] = 0;
    for (int i = 0; i < w->stretch_count; i++) if (!strcmp(w->stretches[i], identifier)) return refuse(w->why, "two files with wishes would both be called %s.", identifier);
    w->stretch_count++;
    sprintf_s(begins, sizeof begins, "WISHES(%s)", identifier);
    sprintf_s(place, sizeof place, "in the place where the_dance.c has wishes(%s)", identifier);
    const char *const INSTEAD[][2] = { { header, "names.h" }, { "THE_DANCE", begins }, { "in the place where a line \"code\" of it names this file", place }, { "read the dance's text", "read the dance" }, { "tests/shared/test_dance_code.c", "tests/shared/test_whole_dance.c" } };
    struct bytes to = { 0 };
    put_with(&to, code, INSTEAD, _countof(INSTEAD));
    sprintf_s(called, sizeof called, "%s.c", stem);
    const bool right = keep_file(w, called, &to);
    bytes_free(&to);
    call(w, "wishes(%s)", identifier);
    return right;
}

/* ---- All of it ---- */

static bool put_line(struct writing *w, const char *line, char *word, const char *said, const wchar_t *text)
{
    if (!strcmp(word, "tells") || !strcmp(word, "like") || !strcmp(word, "moving-hold")) return true;    /* the move has them already; a comment above them waits */
    const bool is_wish = !strcmp(word, "change") || !strcmp(word, "shape");
    if (is_wish) { put_still(w, line); return true; }
    if (!end_still(w)) return false;
    put_waiting(w);
    if (!strcmp(word, "code")) return put_stretch(w, said, text);
    if (!strcmp(word, "owner-asked")) return put_asked(w);
    if (!strcmp(word, "section")) put_section(w, said);
    else if (!strcmp(word, "move")) put_move(w);
    else if (!strcmp(word, "reading")) put_reading(w, said);
    else if (!strcmp(word, "dancer")) { strcpy_s(w->last_said, sizeof w->last_said, said); call(w, "dancer(%s)", her(w)); }
    else if (!strcmp(word, "elsewhere")) put_elsewhere(w, said);
    else if (!strcmp(word, "foot")) put_foot(w, said);
    else if (!strcmp(word, "reach")) put_reach(w, said);
    else if (!plain_call(w, word, said) && !put_hanging(w, word, said))
        return refuse(w->why, "a line \"%s\" is what the programs write themselves: it belongs into the record beside a made dance, and not into its code. Take these lines out first.", word);
    return true;
}

static void put_names(struct writing *w)
{
    char name[CALL_ROOM], q[IN_CODE];
    bytes_say(&w->names, "/* names.h: the names of this dance: its dancers, its sections, the moves that are written for it, and the files with its wishes.\n"
                         " * In:     nothing\n * Out:    a word for each, of a type of its own, for the_dance.c and the wishes beside it\n * Test:   tests/shared/test_whole_dance.c */\n#pragma once\n#include \"dance_names.h\"\n\n");
    if (*w->header) {                                        /* all of it but its first remark and what it includes */
        const char *body = strstr(w->header, "#include \"dance_words.h\"");
        bytes_say(&w->names, "%s\n", body ? body + strcspn(body, "\n") + strspn(body + strcspn(body, "\n"), "\n") : w->header);
    }
    for (int i = 0; i < w->t->dancer_count; i++) { name_in_code(w->t->dancers[i].name, name); if (!is_in_header(w, name)) bytes_say(&w->names, "static const one_dancer %s = { %s };\n", name, quoted(w->t->dancers[i].name, q)); }
    bytes_say(&w->names, "\n");
    for (int i = 0; i < w->t->section_count; i++) bytes_say(&w->names, "static const struct a_section %s = { %s };\n", w->is[i], quoted(w->t->sections[i].name, q));
    bytes_say(&w->names, "\n");
    for (int i = 0; i < w->t->move_count; i++) if (strcmp(w->t->moves[i].name, LEFT_OPEN) && !is_in_header(w, w->is[w->t->section_count + i])) bytes_say(&w->names, "MOVE(%s, %s);\n", w->is[w->t->section_count + i], quoted(w->t->moves[i].name, q));
    if (w->stretch_count) bytes_say(&w->names, "\n");
    for (int i = 0; i < w->stretch_count; i++) bytes_say(&w->names, "void wishes_of_%s(struct dance_asks *asks);\n", w->stretches[i]);
}

/* The header that the first line "code" goes by, beside the file that it names. */
static char *read_header(const wchar_t *text)
{
    wchar_t of[MAX_PATH], path[MAX_PATH], name[MAX_PATH];
    char line[LINE_LONG], *word, *said, why[REASON_ROOM], *all = room_for(FILE_OF_CODE, 1);
    bool found = false;
    FILE *in = _wfopen(text, L"r");
    while (in && !found && fgets(line, sizeof line, in)) {
        line[strcspn(line, "\r\n")] = 0;
        found = dance_read_line(line, &word, &said) && !strcmp(word, "code") && MultiByteToWideChar(CP_UTF8, 0, said, -1, of, MAX_PATH) && place_beside(of, path, why);
    }
    if (in) fclose(in);
    if (!found) return all;
    _wsplitpath_s(text, NULL, 0, NULL, 0, name, MAX_PATH, NULL, 0);
    wchar_t *file = wcsrchr(path, L'\\');
    if (_snwprintf_s(file + 1, MAX_PATH - (file + 1 - path), _TRUNCATE, L"%s.h", name) < 0 || (in = _wfopen(path, L"r")) == NULL) return all;
    all[fread(all, 1, FILE_OF_CODE - 1, in)] = 0;
    fclose(in);
    return all;
}

bool whole_write(const wchar_t *text, const wchar_t *into, char why[REASON_ROOM])
{
    static char names[MOST_NAMES][NAME_LONG];
    char because[REASON_ROOM], line[LINE_LONG], copy[LINE_LONG], *word, *said;
    enum dance_named named;
    wchar_t code[MAX_PATH], folder[MOST_PATH];
    struct writing w = { .is = names, .into = folder, .why = why };
    if (!result_path(into, folder, why) || !dance_folder_of(text, &named, code, why)) return false;
    if (named != NAMED_BY_A_TEXT) return refuse(why, "%ls is code already.", text);
    if (!(w.t = dance_text_open(text, because))) return refuse(why, "%ls: %s", text, because);    /* only what is right is put otherwise */
    FILE *in = _wfopen(text, L"r");
    if (!in) return refuse(why, "%ls cannot be read again.", text);
    CreateDirectoryW(folder, NULL);
    w.header = read_header(text);
    for (int i = 0; i < w.t->section_count; i++) give_name(&w, i, w.t->sections[i].name);
    for (int i = 0; i < w.t->move_count; i++) give_name(&w, w.t->section_count + i, w.t->moves[i].name);
    bytes_say(&w.master, "/* the_dance.c: all that this dance is, from top to bottom: song, sections, moves, wishes, dancers, and what swings.\n"
                         " * In:     its names, names.h, and the words of src/shared/dance_master.h, which says of each what it takes\n"
                         " * Out:    a library, together with the other files of this folder: every program that is given this dance reads it\n"
                         " * Test:   tests/shared/test_whole_dance.c\n"
                         " *\n"
                         " * This was a text once, and its remarks came along: a word that has a dash in them has a _ here, and a line \"dancer\" is dancer(), after which each call names her itself. */\n"
                         "#include \"names.h\"\n#include \"dance_master.h\"\n\nTHE_WHOLE_DANCE\n{\n");
    bool right = true;
    for (int nth = 1; right && fgets(line, sizeof line, in); nth++) {
        char *from = nth == 1 && !strncmp(line, "\xEF\xBB\xBF", 3) ? line + 3 : line;
        from[strcspn(from, "\r\n")] = 0;
        strcpy_s(copy, sizeof copy, from);
        if (dance_read_line(copy, &word, &said)) right = put_line(&w, from, word, said, text);
        else bytes_say(&w.waiting, "%s\n", from);
    }
    fclose(in);
    right = right && end_still(&w);
    put_waiting(&w);
    bytes_say(&w.master, "}\n");
    put_names(&w);
    right = right && keep_file(&w, "names.h", &w.names) && keep_file(&w, "the_dance.c", &w.master);
    if (right) printf("%ls\n%d files with wishes came along; %d with lines \"change\" and \"shape\" are no code yet\n", folder, w.stretch_count, w.still_count);
    free(w.header);
    bytes_free(&w.names);
    bytes_free(&w.master);
    bytes_free(&w.waiting);
    bytes_free(&w.still);
    return right;
}
