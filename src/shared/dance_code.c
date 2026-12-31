/* dance_code.c: takes wishes that stand in code into a dance's text, in the place where a line "code" of it names their file.
 * In:     a line such as "code dances/chorus.c"; the library that into_code.exe --compile or wish.exe made of that file
 * Out:    the same changes, one after another, as if they were lines "change" of the text; or in plain words why not
 * Test:   tests/shared/test_dance_code.c
 *
 * A call fills the very structure that dance_changes.c fills from a line. So all that comes after knows nothing of where a wish stood, but for its name in a message. */
#include "dance_code.h"
#include "dance_call.h"
#include "dance_folder.h"
#include "memory.h"
#include "place.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char CODE[] = "code";
static const wchar_t LIBRARIES[] = L"build\\dances";
static const char TOO_LONG[] = "this is too long.";
enum { MOST_CODES = 64 };                            /* files; one for each section, and there are at most so many */

static HMODULE libraries[MOST_CODES];
static int library_count, call_count;
static struct dance_call *calls;                     /* of all libraries that are open; what they point to lies in these */
static dance_code_finds *finds = dance_code_built;

/* ---- Where a library lies ---- */

void dance_code_found_by(dance_code_finds *by) { finds = by; }

bool dance_code_newest(const wchar_t *source, FILETIME *written)
{
    wchar_t headers[MAX_PATH];
    WIN32_FIND_DATAW found;
    if (!dance_file_written(source, written)) return false;
    wcscpy_s(headers, MAX_PATH, source);
    wcscpy_s(wcsrchr(headers, L'\\') + 1, MAX_PATH - (wcsrchr(headers, L'\\') + 1 - headers), L"*.h");
    HANDLE search = FindFirstFileW(headers, &found);
    for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = FindNextFileW(search, &found)) if (CompareFileTime(&found.ftLastWriteTime, written) > 0) *written = found.ftLastWriteTime;
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    return true;
}

bool dance_code_library(const wchar_t *source, wchar_t library[MAX_PATH], char *why)
{
    wchar_t beside[MAX_PATH], name[MAX_PATH];
    _wsplitpath_s(source, NULL, 0, NULL, 0, name, MAX_PATH, NULL, 0);
    if (_snwprintf_s(beside, MAX_PATH, _TRUNCATE, L"%s\\%s.dll", LIBRARIES, name) < 0) return refuse(why, "its name is too long.");
    return place_beside(beside, library, why);
}

bool dance_code_built(const wchar_t *source, wchar_t library[MAX_PATH], char *why)
{
    static const char HOW[] = "run build\\tools\\into_code.exe --compile with this file.";
    FILETIME source_at, library_at;
    const wchar_t *file = wcsrchr(source, L'\\');
    if (file && !_wcsicmp(file + 1, THE_DANCE_FILE)) {    /* all of its folder */
        wchar_t folder[MAX_PATH];
        wcsncpy_s(folder, MAX_PATH, source, file - source);
        return dance_folder_built(folder, library, why);
    }
    if (!dance_code_library(source, library, why)) return false;
    if (!dance_file_written(library, &library_at)) return refuse(why, "it was not compiled yet: %s", HOW);
    return (dance_code_newest(source, &source_at) && CompareFileTime(&source_at, &library_at) <= 0) || refuse(why, "it was changed after it was compiled: %s", HOW);
}

/* ---- The line "code" ---- */

struct taking { struct dance_text *text; const char *fault; };

/* The words that a kind is told, one after another with a blank before each, as the text would have them. False if they are too long. */
static bool put_words(const struct dance_text *t, const struct call_word *of, bool may_look, char *to, size_t room, const char **fault);

/* A shape of a hand that a call names has to be known by its name, as if a line "shape" said it. */
static const char *take_shape(struct dance_text *t, const struct dance_call *call)
{
    struct shape_text shape = { 0 };
    const char *fault = NULL;
    if (strlen(call->shape) >= sizeof shape.name || !put_words(t, call->shaped, false, shape.words, sizeof shape.words, &fault)) return "a shape of a hand is too long.";
    strcpy_s(shape.name, sizeof shape.name, call->shape);
    memmove(shape.words, shape.words + 1, strlen(shape.words));    /* the blank */
    for (int i = 0; i < t->shape_count; i++) if (!strcmp(t->shapes[i].name, shape.name)) return strcmp(t->shapes[i].words, shape.words) ? "a shape of a hand has the name of another one." : NULL;
    if (t->shape_count == MOST_SHAPES) return "there are too many shapes of hands; 64 are the most.";
    t->shapes[t->shape_count++] = shape;
    return NULL;
}

static void take_call(void *to, const struct dance_call *call)
{
    struct taking *t = to;
    if (t->fault) return;
    if (t->text->change_count == MOST_CHANGES) { t->fault = "there are too many changes; 4096 are the most."; return; }
    if (call->shape && (t->fault = take_shape(t->text, call)) != NULL) return;
    calls = more_room(calls, call_count, sizeof *calls);
    calls[call_count++] = *call;
    struct change_text *c = &t->text->changes[t->text->change_count++];
    *c = (struct change_text){ .line = call->line, .call = call_count };
    const char *name = call->file + strlen(call->file);
    while (name > call->file && !strchr("/\\", name[-1])) name--;
    strncpy_s(c->file, sizeof c->file, name, _TRUNCATE);
}

/* Opens the library of a file and has it give out its calls. NULL if it could not, or if they are not to be trusted; closed again by whoever calls. */
static HMODULE say_calls(const wchar_t *source, takes_call *take, void *to, char *why)
{
    wchar_t library[MAX_PATH];
    if (!finds(source, library, why)) return NULL;
    HMODULE opened = LoadLibraryExW(library, NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!opened) { refuse(why, "its library %ls cannot be opened (error %lu).", library, GetLastError()); return NULL; }
    dance_says *say = (dance_says *)(void *)GetProcAddress(opened, DANCE_SAYS);
    const int form = say ? say(take, to) : 0;
    if (form == FORM_OF_CALLS) return opened;
    FreeLibrary(opened);
    refuse(why, form == NO_ROOM_FOR_CALLS ? "there are too many wishes in one file: part it into two." : "it was compiled for another version of this program: compile it anew, by build\\tools\\into_code.exe --compile.");
    return NULL;
}

bool dance_code_take(struct dance_text *t, const char *word, const char *said, const char **fault)
{
    static char says[REASON_ROOM + FILE_ROOM];
    char because[REASON_ROOM];
    wchar_t file[FILE_ROOM], source[MAX_PATH];
    *fault = NULL;
    if (strcmp(word, CODE)) return false;
    *fault = says;
    strcpy_s(says, sizeof says, "code needs a C file with wishes, as seen from the project's folder, as in: code dances/chorus.c");
    if (!*said || !MultiByteToWideChar(CP_UTF8, 0, said, -1, file, FILE_ROOM)) return true;
    for (wchar_t *at = file; *at; at++) if (*at == L'/') *at = L'\\';
    if (library_count == MOST_CODES) { *fault = "there are too many lines \"code\"; 64 are the most."; return true; }
    FILETIME at;
    struct taking taking = { t };
    bool right = place_beside(file, source, because) && (dance_file_written(source, &at) || refuse(because, "there is no such file beside build\\."));
    if (right) right = (libraries[library_count] = say_calls(source, take_call, &taking, because)) != NULL;
    if (right) library_count++;                      /* what its calls point to is asked for until dance_code_leave */
    if (right && taking.fault) right = refuse(because, "%s", taking.fault);
    if (right) *fault = NULL;
    else _snprintf_s(says, sizeof says, _TRUNCATE, "%s: %s", said, because);
    return true;
}

void dance_code_leave(void)
{
    while (library_count) FreeLibrary(libraries[--library_count]);
    free(calls);
    calls = NULL;
    call_count = 0;
}

/* ---- What a call says ---- */

void dance_code_number(double number, char to[NUMBER_ROOM])
{
    enum { SOME = 15, ALWAYS = 17 };                 /* digits that are kept as written; that give every number back */
    for (int digits = SOME; digits <= ALWAYS; digits++) {
        sprintf_s(to, NUMBER_ROOM, "%.*g", digits, number);
        if (strtod(to, NULL) == number) return;
    }
}

static bool add(char *to, size_t room, const char *what) { return strlen(to) + strlen(what) < room && !strcat_s(to, room, what); }

/* A number that is looked for goes as ? and which of them it is. Only where somebody looks for any: else it is a number like others, and too large for all. */
static bool is_looked_for(double number, bool may_look) { return may_look && number >= LOOKED_FOR; }
static void put_number(double number, bool may_look, char to[NUMBER_ROOM])
{
    if (is_looked_for(number, may_look)) sprintf_s(to, NUMBER_ROOM, "?%.0f", number - LOOKED_FOR); else dance_code_number(number, to);
}

/* A moment, and how the text says it: 640, 57.2 or 57.2.5. */
static bool moment(const struct dance_text *t, struct call_moment m, int *frame, char said[NUMBER_ROOM])
{
    if (!m.bar && !m.beat) { *frame = m.frame; sprintf_s(said, NUMBER_ROOM, "%d", m.frame); return m.frame >= 0; }
    if (!(m.beat >= 1 && m.beat < t->beats + 1)) return false;
    const int tenths = (int)floor(m.beat * 10 + 0.5), beat = tenths / 10, tenth = tenths % 10;
    if (fabs(m.beat - tenths / 10.0) > 1e-9 || !dance_changes_beat(t, m.bar, beat, tenth, frame)) return false;    /* a hair: what rounding makes of a tenth */
    if (tenth) sprintf_s(said, NUMBER_ROOM, "%d.%d.%d", m.bar, beat, tenth); else sprintf_s(said, NUMBER_ROOM, "%d.%d", m.bar, beat);
    return true;
}

/* A stretch, one moment or a written move. frames, which: what it is, and which of the written moves. */
static const char *settle_when(const struct dance_text *t, const struct call_when *when, struct frames *frames, int *which, char *said, size_t room)
{
    char first[NUMBER_ROOM], last[NUMBER_ROOM];
    *which = NO_MOVE;
    if (when->move) {
        if ((*which = dance_move_called(t, when->move)) == NO_MOVE) return "there is no move that is called so.";
        *frames = t->moves[*which].frames;
        _snprintf_s(said, room, _TRUNCATE, "\"%s\"", when->move);
        return NULL;
    }
    if (!moment(t, when->first, &frames->first, first) || !moment(t, when->last, &frames->last, last)) return "a frame is 0 or more; a bar is 1 or more, and has no such beat, or it is no whole tenth of one.";
    if (when->is_one) strcpy_s(said, room, first); else sprintf_s(said, room, "%s-%s", first, last);
    return NULL;
}

static bool put_words(const struct dance_text *t, const struct call_word *of, bool may_look, char *to, size_t room, const char **fault)
{
    char said[MOVE_ROOM + 2];
    struct frames frames;
    int which;
    for (const struct call_word *w = of; w && !w->ends; w++) {
        said[0] = 0;
        if (w->when) { if ((*fault = settle_when(t, w->when, &frames, &which, said, sizeof said)) != NULL) return false; }
        else if (!w->word) put_number(w->number, may_look, said);
        if (!add(to, room, " ") || !add(to, room, w->word ? w->word : said)) { *fault = TOO_LONG; return false; }
    }
    return true;
}

static const char *settle_options(const struct dance_text *t, const struct dance_call *call, bool may_look, struct change_text *c, char *said, size_t room)
{
    char number[NUMBER_ROOM];
    const struct call_frames *ways[] = { &call->comes, &call->goes };
    size_t has = 0;
    said[0] = 0;
    c->by = call->by.is_said ? call->by.is : 1;
    c->comes = call->comes.is_said ? call->comes.is : NOT_SAID;
    c->goes = call->goes.is_said ? call->goes.is : NOT_SAID;
    c->about = call->about.by == BY_THE_KEY_POSE ? ABOUT_KEY : call->about.by == BY_THE_POSE_BEFORE ? ABOUT_BEFORE : NOT_SAID;
    if (!is_looked_for(c->by, may_look) && !(c->by >= 0 && c->by <= MOST_BY)) return "by needs which share of the change is wanted, from 0 for none over 1 for all to 3.";
    for (int i = 0; i < 2; i++) if (ways[i]->is_said && !is_looked_for(ways[i]->is, may_look) && (ways[i]->is < 1 || ways[i]->is > LONGEST_WAY)) return "comes and goes need in how many frames, from 1 to 600.";
    if (call->about.by == BY_A_MOMENT && !moment(t, call->about.at, &c->about, number)) return "path_round and stays need a frame that there is, or a beat.";
    if (c->about != NOT_SAID) has += sprintf_s(said + has, room - has, " about %s", c->about == ABOUT_KEY ? "key" : c->about == ABOUT_BEFORE ? "before" : number);
    put_number(c->by, may_look, number);
    if (call->by.is_said) has += sprintf_s(said + has, room - has, " by %s", number);
    for (int i = 0; i < 2; i++) if (ways[i]->is_said) { put_number(ways[i]->is, may_look, number); has += sprintf_s(said + has, room - has, " %s %s", i ? "goes" : "comes", number); }
    return NULL;
}

/* may_look: numbers may be left open, and then c is good for nothing but its words in said. */
static const char *settle(const struct dance_text *t, const struct dance_call *call, bool may_look, struct change_text *c)
{
    char who[CHANGE_ROOM], names[CHANGE_ROOM], options[CHANGE_ROOM];
    const char *fault = settle_when(t, call->when, &c->frames, &c->move, c->said, CHANGE_ROOM);
    if (!fault && c->move == NO_MOVE && c->frames.last <= c->frames.first) fault = "this change is over before it begins.";
    strcpy_s(c->kind, sizeof c->kind, call->kind);
    for (int i = 0; !fault && i < MOST_TOLD; i++) put_words(t, call->told[i], may_look, c->words, sizeof c->words, &fault);
    if (fault || (fault = settle_options(t, call, may_look, c, options, sizeof options)) != NULL) return fault;
    if (strlen(call->who) >= sizeof who || strlen(call->parts) >= sizeof names) return TOO_LONG;
    strcpy_s(who, sizeof who, call->who);
    strcpy_s(names, sizeof names, call->parts);
    const char *const behind[] = { " ", who, " ", names, " ", c->kind, c->words, options };
    for (int i = 0; i < _countof(behind); i++) if (!add(c->said, CHANGE_ROOM, behind[i])) return TOO_LONG;    /* so the text that comes out says what is in the dance as it ever did */
    if (!dance_changes_who(t, who, &c->who)) return "this change is for somebody who is no dancer of this dance.";
    return dance_changes_parts(names, &c->parts) ? NULL : "there is no such part.";
}

const char *dance_code_settle(const struct dance_text *t, struct change_text *c)
{
    static char says[REASON_ROOM];
    const struct dance_call *call = &calls[c->call - 1];
    const char *fault = settle(t, call, false, c);
    c->call = 0;
    if (!fault) return NULL;
    _snprintf_s(says, sizeof says, _TRUNCATE, "%s: %s", call->called, fault);
    return says;
}

/* ---- For whoever looks for numbers ---- */

struct asking { const struct dance_text *text; char (*lines)[CHANGE_ROOM]; int most, count; const char *fault; };

static void ask_call(void *to, const struct dance_call *call)
{
    struct asking *a = to;
    struct change_text c = { 0 };
    if (a->fault) return;
    if (a->count == a->most) a->fault = "there are too many of them.";
    else if ((a->fault = settle(a->text, call, true, &c)) == NULL) strcpy_s(a->lines[a->count++], CHANGE_ROOM, c.said);
}

bool dance_code_lines(const struct dance_text *t, const wchar_t *source, char (*lines)[CHANGE_ROOM], int most, int *count, char *why)
{
    struct asking a = { .text = t, .lines = lines, .most = most };
    HMODULE opened = say_calls(source, ask_call, &a, why);
    if (opened) FreeLibrary(opened);
    *count = a.count;
    return opened && (!a.fault || refuse(why, "%s", a.fault));
}

/* ---- A whole dance ---- */

/* For a whole dance the library knows only one to give things to, who is told all but the wishes. */
static struct taking *whole_asks;
static void take_call_of_whole(void *to, const struct dance_call *call) { (void)to; take_call(whole_asks, call); }

bool dance_code_whole(struct dance_text *t, const wchar_t *library, takes_told *told, void *to, char why[REASON_ROOM])
{
    struct taking taking = { t };
    struct dance_asks asks = { .told = told, .to = to };
    if (library_count == MOST_CODES) return refuse(why, "too many libraries with code are open.");
    HMODULE opened = LoadLibraryExW(library, NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!opened) return refuse(why, "its library %ls cannot be opened (error %lu).", library, GetLastError());
    libraries[library_count++] = opened;
    /* All of it goes to the one who is told; the wishes come here on their way, so that both are counted in their order. */
    whole_dance_says *say = (whole_dance_says *)(void *)GetProcAddress(opened, WHOLE_DANCE_SAYS);
    if (!say) return refuse(why, "its library %ls does not say a whole dance: the_dance.c needs THE_WHOLE_DANCE.", library);
    const int form = say(&(struct dance_asks){ 0 });         /* first only that: what it says can be read only if both sides have the same layout */
    whole_asks = &taking;
    asks.call = take_call_of_whole;
    if (form == FORM_OF_TOLD) say(&asks);
    if (form != FORM_OF_TOLD || asks.form_of_calls != FORM_OF_CALLS) return refuse(why, "its library %ls was compiled for another version of this program: compile it anew, by build.cmd or by build\\tools\\into_code.exe --compile <its folder>.", library);
    if (asks.no_room) return refuse(why, "there are too many wishes in one file: part it into two.");
    return !taking.fault || refuse(why, "%s", taking.fault);
}

bool dance_code_find(const wchar_t *source, wchar_t library[MAX_PATH], char why[REASON_ROOM]) { return finds(source, library, why); }
