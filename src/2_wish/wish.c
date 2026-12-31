/* wish.c: stays open while somebody works on the dance, and shows what a wished change makes of it a moment after it was written down.
 * In:     the dance that was carried over, a dance's text with lines "change" that somebody goes on writing in, and calls of this program while it is open
 * Out:    to each call: which frames go otherwise now, what is said of the lines, or why a line cannot be; if it is asked for, the dance in a folder of its own
 * Test:   tests/2_wish/test_wish.c
 *
 * The one that stays open and the one that is called talk by a named pipe, which nobody on another computer can open. A call is its words, one to a line; the answer is what it prints. */
#include "at_work.h"
#include "compiled.h"
#include "even.h"
#include "memory.h"
#include "numbers.h"
#include "on_stage.h"
#include "pictures.h"
#include "news.h"
#include "tried.h"
#include <windows.h>
#include <locale.h>
#include <omp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { CALL_ROOM = 1 << 15, SAID_ROOM = 1 << 17 };           /* letters; bytes */
static const DWORD WAITS = 60000;                            /* ms; so long a call waits for one before it */

static struct at_work work;
static struct news *news;
static char said[SAID_ROOM];
static size_t said_long;

static void say(const char *form, ...)
{
    va_list with;
    va_start(with, form);
    const int more = _vsnprintf_s(said + said_long, SAID_ROOM - said_long, _TRUNCATE, form, with);
    va_end(with);
    said_long = more < 0 ? SAID_ROOM - 1 : said_long + more;
}

/* ---- The one that stays open ---- */

/* more: the lines that are tried, as the text has them; a file with code among them stands for all calls. */
enum { MOST_TRIED = 64 };                                    /* calls in one call of this program */
struct call { char more[(MOST_SOLVED + 16) * (CHANGE_ROOM + 8)], tried[MOST_TRIED][TRIED_ROOM], solves[MOST_SOLVED][TRIED_ROOM]; int tried_count, solve_count; const wchar_t *into; bool closes; struct pictures_asked pictures; };

static bool take_who(const wchar_t *name, uint32_t *who)
{
    char called[NAME_ROOM];
    WideCharToMultiByte(CP_UTF8, 0, name, -1, called, sizeof called, NULL, NULL);
    for (int i = 0; i < work.all.text->dancer_count; i++) if (!strcmp(called, work.all.text->dancers[i].name)) { *who |= 1u << i; return true; }
    return false;
}
/* What is said of the pictures; false if it is not understood. */
static bool take_pictures(const wchar_t *word, const wchar_t *next, struct pictures_asked *p)
{
    if (!wcscmp(word, L"--pictures")) { p->path = next; return true; }
    if (!wcscmp(word, L"--shown")) return swscanf_s(next, L"%d-%d", &p->of.first, &p->of.last) == 2 && p->of.first <= p->of.last;
    if (!wcscmp(word, L"--who")) return take_who(next, &p->who);
    if (!wcscmp(word, L"--each")) return (p->each = _wtoi(next)) > 0;
    return !wcscmp(word, L"--side") && pictures_side(next, &p->side);
}

static const char MIXED[] = "say them all as calls, or all as lines \"change\": which of them comes first decides what comes out.";

static bool take_call(wchar_t *words, struct call *c, char *why)
{
    wchar_t *rest = NULL;
    memset(c, 0, sizeof *c);
    c->pictures.of = (struct frames){ NO_FRAME, NO_FRAME };
    for (wchar_t *word = wcstok_s(words, L"\n", &rest); word; word = wcstok_s(NULL, L"\n", &rest)) {
        const bool is_line = !wcscmp(word, L"--line"), is_into = !wcscmp(word, L"--into"), solves = !wcscmp(word, L"--solve");
        if (!wcscmp(word, L"--close")) { c->closes = true; continue; }
        wchar_t *next = wcstok_s(NULL, L"\n", &rest);
        if (!next || (!is_line && !is_into && !solves && !take_pictures(word, next, &c->pictures))) return refuse(why, "\"%ls %ls\" is not understood.", word, next ? next : L"");
        if (!is_line && !is_into && !solves) continue;
        if (is_into) { c->into = next; continue; }
        char line[TRIED_ROOM];
        const bool fits = WideCharToMultiByte(CP_UTF8, 0, next, -1, line, sizeof line, NULL, NULL) != 0, is_code = fits && tried_is_code(line);
        if (!fits || (!is_code && strlen(line) >= CHANGE_ROOM) || strlen(c->more) + strlen(line) + 2 > sizeof c->more) return refuse(why, "the lines that are tried are too long.");
        if (solves) {
            const char *from = strncmp(line, "change ", 7) ? line : line + 7;
            if (c->solve_count == MOST_SOLVED) return refuse(why, "too many lines are to be solved; %d are the most.", MOST_SOLVED);
            if (c->solve_count && tried_is_code(c->solves[0]) != is_code) return refuse(why, MIXED);
            strcpy_s(c->solves[c->solve_count++], TRIED_ROOM, from + strspn(from, " "));
            continue;
        }
        if (is_code ? c->more[0] != 0 : c->tried_count > 0) return refuse(why, MIXED);
        if (is_code && c->tried_count == MOST_TRIED) return refuse(why, "too many calls are tried; %d are the most.", MOST_TRIED);
        if (is_code) { strcpy_s(c->tried[c->tried_count++], TRIED_ROOM, line); continue; }
        strcat_s(c->more, sizeof c->more, line);
        strcat_s(c->more, sizeof c->more, "\n");
    }
    int none;
    char names[FILE_ROOM + 8];
    if (!c->tried_count) return true;
    if (!tried_put(work.text, c->tried, c->tried_count, false, names, &none, why)) return false;
    strcpy_s(c->more, sizeof c->more, names);
    return !none || refuse(why, "a ? stands only behind --solve.");
}

static void say_others(void)
{
    bool any = false;
    for (struct run r = { 0 }; next_run(work.others, work.frames, &r);) {
        say("%s%d to %d", any ? ", " : "frames that go otherwise by the lines: ", r.first + work.first + work.all.begins, r.after - 1 + work.first + work.all.begins);
        any = true;
    }
    say(any ? "\n" : "nothing goes otherwise\n");
}

/* How they go now, held against the dancers in the video by the check's own yardsticks. */
static void open_news(void)
{
    static struct vec built[MOST_DANCERS][ALL_JOINTS];
    for (int i = 0; i < work.all.text->dancer_count; i++) on_stage_built(&work, i, built[i]);
    news = news_open(work.all.text, work.all.data, work.first, (struct frames){ work.all.of.first + work.all.begins, work.all.of.last + work.all.begins }, built);
}
static void say_news(void)
{
    static char says[SAID_ROOM / 2];
    const double began = omp_get_wtime();
    const size_t n = work.frames;
    for (int i = 0; i < work.all.text->dancer_count; i++) {
        struct vec *joints = room_for(n * ALL_JOINTS, sizeof *joints), *left = room_for(n, sizeof *left);
        double *aside = room_for(n, sizeof *aside);
        on_stage_joints(&work, i, &work.goes[i], 0, work.frames, joints);
        on_stage_face(&work, i, &work.goes[i], 0, work.frames, left, aside);
        news_take(news, i, &(struct on_view){ work.frames, joints, left, aside });
        free(joints);
        free(left);
        free(aside);
    }
    news_tell(news, work.all.text, says, sizeof says);
    say("%sthis look took %.0f ms\n", says, (omp_get_wtime() - began) * 1000);
}

/* Finds the numbers of the lines or calls in question and puts these behind the others that are tried, so that all that follows shows them. */
static bool solve(struct call *c, char *why)
{
    static struct numbers found;
    static char asked[MOST_SOLVED][CHANGE_ROOM];
    char *lines[MOST_SOLVED], names[FILE_ROOM + 8];
    const bool is_code = tried_is_code(c->solves[0]);
    int count = c->solve_count, looked_for = 0, next = 0;
    const double began = omp_get_wtime();
    if (!at_work_again(&work, c->more, why)) return false;    /* they come behind all others, as these now are */
    if (is_code && (!tried_put(work.text, c->solves, count, true, names, &looked_for, why) || !tried_lines(work.all.text, true, asked, MOST_SOLVED, &count, why))) return false;
    for (int k = 0; k < count; k++) {
        if (!is_code) strcpy_s(asked[k], CHANGE_ROOM, c->solves[k]);
        lines[k] = asked[k];
    }
    if (!numbers_find(&work, lines, count, &found, why)) return false;
    if (is_code && found.number_count != looked_for) return refuse(why, "a ? has to stand by itself where a call takes a number, as in about(LEFT, ?).");
    for (int k = 0; is_code && k < c->solve_count; k++) {
        char call[TRIED_ROOM + MOST_WANTED * LONGEST_NUMBER];
        tried_fill(c->solves[k], found.numbers, &next, call, sizeof call);
        say("%s\n", call);
    }
    for (int k = 0; k < found.count; k++) {
        if (strlen(c->more) + strlen(found.lines[k]) + 2 > sizeof c->more) return refuse(why, "the lines that are tried are too long.");
        if (!is_code) say("%s\n", found.lines[k]);
        strcat_s(c->more, sizeof c->more, found.lines[k]);
        strcat_s(c->more, sizeof c->more, "\n");
    }
    say("%s\n%d ways were tried in %.0f ms\n", found.says, found.tried, (omp_get_wtime() - began) * 1000);
    return true;
}

static bool answer(wchar_t *words, bool *closes)
{
    static struct call c;
    char why[REASON_ROOM];
    if (!take_call(words, &c, why)) { say("%s\n", why); return false; }
    if ((*closes = c.closes)) { say("closed\n"); return true; }
    if (c.pictures.path) pictures_begin(&work, &c.pictures);
    if (c.solve_count && !solve(&c, why)) { say("%s\n", why); return false; }
    const double compiled_before = compiled_took();          /* while numbers were looked for */
    const bool right = at_work_again(&work, c.more, why);
    if (!right) say("%s\n", why);
    say_others();
    const double compiled = compiled_took();                 /* the lines had to wait for it */
    if (compiled_before + compiled > 0) say("compiling what stands in code took %.0f ms\n", (compiled_before + compiled) * 1000);
    say("the lines took %.0f ms, the weight %.0f ms\n", max(work.took_lines - compiled, 0) * 1000, work.took_weight * 1000);
    say_news();
    if (c.pictures.path) {
        char says[REASON_ROOM] = "";
        const double began = omp_get_wtime();
        if (!pictures_make(&work, &c.pictures, says, why)) { say("no pictures: %s\n", why); return false; }
        say("%s: %.0f ms; %ls\n", says, (omp_get_wtime() - began) * 1000, c.pictures.path);
    }
    if (c.into && !at_work_keep(&work, c.into, why)) { say("%s\n", why); return false; }
    return right;
}

static bool read_all(HANDLE pipe, void *to, DWORD room, DWORD *size)    /* one message */
{
    return ReadFile(pipe, to, room, size, NULL) && *size > 0;
}

static int stay_open(const wchar_t *name)
{
    static wchar_t words[CALL_ROOM];
    bool closes = false;
    while (!closes) {
        HANDLE pipe = CreateNamedPipeW(name, PIPE_ACCESS_DUPLEX | FILE_FLAG_FIRST_PIPE_INSTANCE, PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_REJECT_REMOTE_CLIENTS, 1, SAID_ROOM, sizeof words, 0, NULL);
        if (pipe == INVALID_HANDLE_VALUE) { printf("One is open already for this text.\n"); return 1; }
        DWORD size = 0, sent;
        if ((ConnectNamedPipe(pipe, NULL) || GetLastError() == ERROR_PIPE_CONNECTED) && read_all(pipe, words, sizeof words - sizeof *words, &size)) {
            words[size / sizeof *words] = 0;
            said_long = 1;                                   /* the first byte says whether all is right */
            said[0] = answer(words, &closes) ? '+' : '-';
            WriteFile(pipe, said, (DWORD)said_long, &sent, NULL);
            FlushFileBuffers(pipe);
        }
        DisconnectNamedPipe(pipe);
        CloseHandle(pipe);
    }
    return 0;
}

/* ---- The one that is called ---- */

static int call(const wchar_t *name, int count, wchar_t **word)
{
    static wchar_t words[CALL_ROOM];
    HANDLE pipe;
    DWORD size, mode = PIPE_READMODE_MESSAGE;
    for (int i = 0; i < count; i++) {
        wchar_t whole[MOST_PATH];
        char why[REASON_ROOM];
        const bool is_path = i && (!wcscmp(word[i - 1], L"--into") || !wcscmp(word[i - 1], L"--pictures"));    /* the other one may have been started elsewhere */
        if (is_path && !result_path(word[i], whole, why)) { printf("%s\n", why); return 1; }
        if (wcslen(words) + wcslen(word[i]) + MOST_PATH > CALL_ROOM) { printf("This is too long.\n"); return 1; }
        wcscat_s(words, CALL_ROOM, is_path ? whole : word[i]);
        wcscat_s(words, CALL_ROOM, L"\n");
    }
    if (!words[0]) wcscpy_s(words, CALL_ROOM, L"\n");
    for (int gone = 0; (pipe = CreateFileW(name, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL)) == INVALID_HANDLE_VALUE;) {
        enum { LOOKS = 15, BETWEEN_MS = 20 };                /* between two calls it is not there for a moment */
        const DWORD because = GetLastError();
        if (because == ERROR_FILE_NOT_FOUND && gone++ < LOOKS) { Sleep(BETWEEN_MS); continue; }
        if (because != ERROR_PIPE_BUSY || (!WaitNamedPipeW(name, WAITS) && GetLastError() != ERROR_FILE_NOT_FOUND)) { printf("None is open for this text. Open one: build\\tools\\wish.exe --open --dance <the text of the dance that was carried over> --text <your text> <section>\n"); return 1; }
    }
    SetNamedPipeHandleState(pipe, &mode, NULL, NULL);
    const bool answered = WriteFile(pipe, words, (DWORD)(wcslen(words) * sizeof *words), &size, NULL) && ReadFile(pipe, said, sizeof said - 1, &size, NULL) && size > 0;
    CloseHandle(pipe);
    if (!answered) { printf("The one that is open did not answer.\n"); return 1; }
    said[size] = 0;
    printf("%s", said + 1);
    return said[0] != '+';
}

/* The pipe is called by the text that is worked on, so that two may be open for two of them. */
static bool pipe_of(const wchar_t *text, wchar_t name[64], char *why)
{
    wchar_t path[MOST_PATH];
    if (!result_path(text, path, why)) return false;
    _wcslwr_s(path, MOST_PATH);
    swprintf_s(name, 64, L"\\\\.\\pipe\\redreaming-angel-wish-%08x", file_checksum((const uint8_t *)path, wcslen(path) * sizeof *path));
    return true;
}

int wmain(int count, wchar_t **word)
{
    struct anew_words words = { 0 };
    const wchar_t *text = NULL;
    wchar_t name[64], *rest[256];
    char why[REASON_ROOM];
    int left = 0;
    bool opens = false, right = true;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        if (!wcscmp(word[i], L"--open")) opens = true;
        else if (!wcscmp(word[i], L"--text") && i + 1 < count) text = word[++i];
        else if (opens) right = anew_take_word(&words, count, word, &i);
        else if (left < _countof(rest)) rest[left++] = word[i];
        else { printf("This is too long.\n"); return 1; }
    }
    if (!right || !text || (opens && !words.section)) {
        printf("wish --open --text <file> --dance <file> [--data <folder>] [--frames <first>-<last>] <section>\n  stays open for whoever writes lines \"change\" in that text; the dance is the one that carry.exe made\n"
               "wish --text <file> [--line \"turn(<who>, ...)\"]... [--into <folder>]\n  what the text makes of it now, with these calls behind all others if any are named; a line \"change ...\" of the text will do too\n"
               "  [--solve \"turn(..., about(LEFT, ?), ...)\"]... finds the numbers for each ? that bring her nearest to the dancer in the video, and shows the calls with them\n"
               "  [--pictures <file.png> [--shown <first>-<last>] [--who <name>]... [--side front|left|right|back|top] [--each <n>]]\n  and a sheet of pictures: the video, ours from its camera, and ours from a side\nwish --text <file> --close\n");
        return 1;
    }
    if (!pipe_of(text, name, why)) { printf("%s\n", why); return 1; }
    if (!opens) return call(name, left, rest);
    compiled_begin();
    if (!at_work_open(&work, &words, text, why)) { printf("%s\n", why); if (!work.is) return 1; }
    compiled_took();
    printf("open; the lines took %.1f s, the weight %.1f s\n", work.took_lines, work.took_weight);
    open_news();
    say_news();
    printf("%s", said);
    fflush(stdout);
    const int ends = stay_open(name);                        /* what is open goes with the program */
    compiled_end();
    tried_end();
    return ends;
}
