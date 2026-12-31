/* dance_code.c: takes wishes that stand in code into a dance's text, in the place where a line "code" of it names their file.
 * In:     a line such as "code dances/chorus.c"; the library that build.cmd or wish.exe made of that file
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
enum { MOST_CODES = 64 };                            /* files; one for each section, and there are at most so many */

static HMODULE libraries[MOST_CODES];
static int library_count, call_count;
static struct dance_call *calls;                     /* of all libraries that are open; what they point to lies in these */
static dance_code_finds *finds = dance_code_built;

/* ---- Where a library lies ---- */

void dance_code_found_by(dance_code_finds *by) { finds = by; }

static bool written_at(const wchar_t *path, FILETIME *at)
{
    WIN32_FILE_ATTRIBUTE_DATA is;
    if (!GetFileAttributesExW(path, GetFileExInfoStandard, &is)) return false;
    *at = is.ftLastWriteTime;
    return true;
}

bool dance_code_newest(const wchar_t *source, FILETIME *written)
{
    wchar_t headers[MAX_PATH];
    WIN32_FIND_DATAW found;
    if (!written_at(source, written)) return false;
    wcscpy_s(headers, MAX_PATH, source);
    wcscpy_s(wcsrchr(headers, L'\\') + 1, MAX_PATH - (wcsrchr(headers, L'\\') + 1 - headers), L"*.h");
    HANDLE search = FindFirstFileW(headers, &found);
    for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = FindNextFileW(search, &found)) if (CompareFileTime(&found.ftLastWriteTime, written) > 0) *written = found.ftLastWriteTime;
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    return true;
}

bool dance_code_built(const wchar_t *source, wchar_t library[MAX_PATH], char *why)
{
    wchar_t beside[MAX_PATH], name[MAX_PATH];
    FILETIME source_at, library_at;
    const wchar_t *file = wcsrchr(source, L'\\');
    if (file && !_wcsicmp(file + 1, THE_DANCE_FILE)) {    /* all of its folder */
        wchar_t folder[MAX_PATH];
        wcsncpy_s(folder, MAX_PATH, source, file - source);
        return dance_folder_built(folder, library, why);
    }
    _wsplitpath_s(source, NULL, 0, NULL, 0, name, MAX_PATH, NULL, 0);
    if (_snwprintf_s(beside, MAX_PATH, _TRUNCATE, L"%s\\%s.dll", LIBRARIES, name) < 0) return refuse(why, "its name is too long.");
    if (!place_beside(beside, library, why)) return false;
    if (!written_at(library, &library_at)) return refuse(why, "it was not compiled yet: run build.cmd.");
    return (dance_code_newest(source, &source_at) && CompareFileTime(&source_at, &library_at) <= 0) || refuse(why, "it was changed after it was compiled: run build.cmd.");
}

/* ---- The line "code" ---- */

struct taking { struct dance_text *text; bool are_too_many; };

static void take_call(void *to, const struct dance_call *call)
{
    struct taking *t = to;
    if (t->text->change_count == MOST_CHANGES) { t->are_too_many = true; return; }
    calls = more_room(calls, call_count, sizeof *calls);
    calls[call_count++] = *call;
    struct change_text *c = &t->text->changes[t->text->change_count++];
    *c = (struct change_text){ .line = call->line, .call = call_count };
    const char *name = call->file + strlen(call->file);
    while (name > call->file && !strchr("/\\", name[-1])) name--;
    strncpy_s(c->file, sizeof c->file, name, _TRUNCATE);
}

bool dance_code_take(struct dance_text *t, const char *word, const char *said, const char **fault)
{
    static char says[REASON_ROOM + FILE_ROOM];
    char because[REASON_ROOM];
    wchar_t file[FILE_ROOM], source[MAX_PATH], library[MAX_PATH];
    *fault = NULL;
    if (strcmp(word, CODE)) return false;
    *fault = says;
    strcpy_s(says, sizeof says, "code needs a C file with wishes, as seen from the project's folder, as in: code dances/chorus.c");
    if (!*said || !MultiByteToWideChar(CP_UTF8, 0, said, -1, file, FILE_ROOM)) return true;
    for (wchar_t *at = file; *at; at++) if (*at == L'/') *at = L'\\';
    if (library_count == MOST_CODES) { *fault = "there are too many lines \"code\"; 64 are the most."; return true; }
    FILETIME at;
    bool right = place_beside(file, source, because) && (written_at(source, &at) || refuse(because, "there is no such file beside build\\.")) && finds(source, library, because);
    HMODULE opened = right ? LoadLibraryExW(library, NULL, LOAD_LIBRARY_SEARCH_SYSTEM32) : NULL;
    dance_says *say = opened ? (dance_says *)(void *)GetProcAddress(opened, DANCE_SAYS) : NULL;
    struct taking taking = { t };
    if (opened) libraries[library_count++] = opened;
    if (right && !opened) right = refuse(because, "its library %ls cannot be opened (error %lu).", library, GetLastError());
    const int form = right && say ? say(take_call, &taking) : 0;
    if (right && form == NO_ROOM_FOR_CALLS) right = refuse(because, "there are too many wishes in one file: part it into two.");
    if (right) right = form == FORM_OF_CALLS || refuse(because, "it was compiled for another version of this program: run build.cmd.");
    if (right && taking.are_too_many) right = refuse(because, "there are too many changes; %d are the most.", MOST_CHANGES);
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

static bool add(char *to, size_t room, const char *what) { return !strcat_s(to, room, what); }

/* A moment, and how the text says it: 640, 57.2 or 57.2.5. */
static bool moment(const struct dance_text *t, struct call_moment m, int *frame, char said[NUMBER_ROOM])
{
    if (!m.bar) { *frame = m.frame; sprintf_s(said, NUMBER_ROOM, "%d", m.frame); return m.frame >= 0; }
    if (!(m.beat >= 1 && m.beat < t->beats + 1)) return false;
    const int tenths = (int)floor(m.beat * 10 + 0.5), beat = tenths / 10, tenth = tenths % 10;
    if (fabs(m.beat - tenths / 10.0) > 1e-9 || !dance_changes_beat(t, m.bar, beat, tenth, frame)) return false;    /* a hair: what rounding makes of a tenth */
    if (tenth) sprintf_s(said, NUMBER_ROOM, "%d.%d.%d", m.bar, beat, tenth); else sprintf_s(said, NUMBER_ROOM, "%d.%d", m.bar, beat);
    return true;
}

static const char *settle_when(const struct dance_text *t, const struct dance_call *call, struct change_text *c)
{
    char first[NUMBER_ROOM], last[NUMBER_ROOM];
    c->move = NO_MOVE;
    if (call->move) {
        if ((c->move = dance_move_called(t, call->move)) == NO_MOVE) return "there is no move that is called so.";
        c->frames = t->moves[c->move].frames;
        _snprintf_s(c->said, CHANGE_ROOM, _TRUNCATE, "\"%s\"", call->move);
        return NULL;
    }
    if (!moment(t, call->first, &c->frames.first, first) || !moment(t, call->last, &c->frames.last, last)) return "a frame is 0 or more; a bar is 1 or more, and has no such beat, or it is no whole tenth of one.";
    sprintf_s(c->said, CHANGE_ROOM, "%s-%s", first, last);
    return c->frames.last <= c->frames.first ? "this change is over before it begins." : NULL;
}

static const char *settle_options(const struct dance_text *t, const struct dance_call *call, struct change_text *c, char *said, size_t room)
{
    char number[NUMBER_ROOM];
    size_t has = 0;
    said[0] = 0;
    c->by = call->by.is_said ? call->by.is : 1;
    c->comes = call->comes.is_said ? call->comes.is : NOT_SAID;
    c->goes = call->goes.is_said ? call->goes.is : NOT_SAID;
    c->about = call->about.by == BY_THE_KEY_POSE ? ABOUT_KEY : call->about.by == BY_THE_POSE_BEFORE ? ABOUT_BEFORE : NOT_SAID;
    if (!(c->by >= 0 && c->by <= MOST_BY)) return "by needs which share of the change is wanted, from 0 for none over 1 for all to 3.";
    if ((call->comes.is_said && (c->comes < 1 || c->comes > LONGEST_WAY)) || (call->goes.is_said && (c->goes < 1 || c->goes > LONGEST_WAY))) return "comes and goes need in how many frames, from 1 to 600.";
    if (call->about.by == BY_A_MOMENT && !moment(t, call->about.at, &c->about, number)) return "path_round needs a frame that there is, or a beat.";
    if (c->about != NOT_SAID) has += sprintf_s(said + has, room - has, " about %s", c->about == ABOUT_KEY ? "key" : c->about == ABOUT_BEFORE ? "before" : number);
    dance_code_number(c->by, number);
    if (call->by.is_said) has += sprintf_s(said + has, room - has, " by %s", number);
    if (call->comes.is_said) has += sprintf_s(said + has, room - has, " comes %d", c->comes);
    if (call->goes.is_said) has += sprintf_s(said + has, room - has, " goes %d", c->goes);
    return NULL;
}

static const char *settle_words(const struct dance_call *call, struct change_text *c)
{
    char number[NUMBER_ROOM];
    strcpy_s(c->kind, sizeof c->kind, call->kind);
    for (int i = 0; i < call->word_count; i++) {
        const char *word = call->words[i].word;
        if (!word) dance_code_number(call->words[i].number, number);
        if (strlen(c->words) + strlen(word ? word : number) + 2 > sizeof c->words) return "this is too long.";
        add(c->words, sizeof c->words, " ");
        add(c->words, sizeof c->words, word ? word : number);
    }
    return NULL;
}

static const char *settle(const struct dance_text *t, const struct dance_call *call, struct change_text *c)
{
    static const char TOO_LONG[] = "this is too long.";
    char who[CHANGE_ROOM], parts[CHANGE_ROOM], options[CHANGE_ROOM];
    const char *fault;
    if (call->as_text) {
        if (strlen(call->as_text) >= CHANGE_ROOM) return TOO_LONG;
        strcpy_s(c->said, CHANGE_ROOM, call->as_text);
        return dance_changes_read(t, c);
    }
    if ((fault = settle_when(t, call, c)) != NULL || (fault = settle_words(call, c)) != NULL || (fault = settle_options(t, call, c, options, sizeof options)) != NULL) return fault;
    if (strlen(call->who) >= sizeof who || strlen(call->parts) >= sizeof parts) return TOO_LONG;
    strcpy_s(who, sizeof who, call->who);
    strcpy_s(parts, sizeof parts, call->parts);
    if (strlen(c->said) + strlen(who) + strlen(parts) + strlen(c->kind) + strlen(c->words) + strlen(options) + 4 > CHANGE_ROOM) return TOO_LONG;
    for (int i = 0; i < 6; i++) add(c->said, CHANGE_ROOM, (const char *[]){ " ", who, " ", parts, " ", c->kind }[i]);    /* so the text that comes out says what is in the dance as it ever did */
    add(c->said, CHANGE_ROOM, c->words);
    add(c->said, CHANGE_ROOM, options);
    if (!dance_changes_who(t, who, &c->who)) return "this change is for somebody who is no dancer of this dance.";
    return dance_changes_parts(parts, &c->parts) ? NULL : "there is no such part.";
}

const char *dance_code_settle(const struct dance_text *t, struct change_text *c)
{
    static char says[REASON_ROOM];
    const struct dance_call *call = &calls[c->call - 1];
    const char *fault = settle(t, call, c);
    c->call = 0;
    if (!fault) return NULL;
    _snprintf_s(says, sizeof says, _TRUNCATE, "%s: %s", call->called, fault);
    return says;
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
    return !taking.are_too_many || refuse(why, "there are too many changes; %d are the most.", MOST_CHANGES);
}

bool dance_code_find(const wchar_t *source, wchar_t library[MAX_PATH], char why[REASON_ROOM]) { return finds(source, library, why); }
