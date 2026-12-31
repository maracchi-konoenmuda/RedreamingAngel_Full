/* dance_record.c: the record beside a made dance: by which code it was made, in which folder its dances and its movement lie, and what was made, changed and cleared in which frames.
 * In:     a line of such a record; the record or the code of the dance that a step began with
 * Out:    what it says of the dance; a new record with the code beside it
 * Test:   tests/shared/test_whole_dance.c */
#include "keep.h"
#include "dance_record.h"
#include "bytes.h"
#include "dance_code.h"
#include "dance_folder.h"
#include "dance_read.h"
#include "result.h"
#include "written_lines.h"
#include <stdio.h>
#include <string.h>

static const char CODE[] = "code", LIES_IN[] = "lies-in", MOVEMENT[] = "movement";
enum { RECORD_LINE = 4096 };                          /* bytes; as written_lines.c writes them */

static bool take_apart(char *line, char **word, char **said)
{
    line[strcspn(line, "\r\n")] = 0;
    return dance_read_line(line, word, said);
}

static bool beside(const wchar_t *record, const char *name, wchar_t path[MAX_PATH], char *why)
{
    wchar_t called[FILE_ROOM];
    const wchar_t *file = wcsrchr(record, L'\\');
    if (!*name || !MultiByteToWideChar(CP_UTF8, 0, name, -1, called, FILE_ROOM) || wcspbrk(called, L"\\/:")) return refuse(why, "a line \"code\" of it needs the name of a folder beside it.");
    return _snwprintf_s(path, MAX_PATH, _TRUNCATE, L"%.*s%s", file ? (int)(file + 1 - record) : 0, record, called) >= 0 || refuse(why, "the path of %ls is too long.", called);
}

bool dance_record_folder(const wchar_t *record, wchar_t folder[MAX_PATH], char why[REASON_ROOM])
{
    char line[RECORD_LINE], *word, *said;
    FILE *in = _wfopen(record, L"rb");
    if (!in) return refuse(why, "it cannot be opened.");
    bool found = false, right = true;
    while (!found && fgets(line, sizeof line, in)) if (take_apart(line, &word, &said) && !strcmp(word, CODE)) { found = true; right = beside(record, said, folder, why); }
    fclose(in);
    return found ? right : refuse(why, "it has no line \"code\", which names the dance's code beside it.");
}

/* ---- Read ---- */

/* The dances of all dancers lie there, by the names that every step gives them. */
static const char *lies_in(struct dance_text *t, const char *said)
{
    wchar_t folder[FILE_ROOM], name[NAME_OF_DANCE];
    if (!*said || !MultiByteToWideChar(CP_UTF8, 0, said, -1, folder, FILE_ROOM)) return "lies-in needs the folder with the dances, as seen from the data folder.";
    for (int i = 0; i < t->dancer_count; i++) for (int o = 0; o < OUTFITS; o++) {
        const wchar_t *file = o ? t->dancers[i].outfit_dance : t->dancers[i].dance;
        if (!file) continue;
        keep_name(name, t->dancers[i].name, o);
        if (_snwprintf_s((wchar_t *)file, FILE_ROOM, _TRUNCATE, L"%s/%s", folder, name) < 0) return "the way to these dances is too long.";    /* it lies in t->files, where the code has put another one */
    }
    return NULL;
}
static const char *moved_to(struct dance_text *t, const char *said) { return *said && MultiByteToWideChar(CP_UTF8, 0, said, -1, t->movement, FILE_ROOM) ? NULL : "movement needs the folder with the movement, as seen from the data folder."; }

bool dance_record_read(struct filling *f, const wchar_t *record, char why[REASON_ROOM])
{
    char line[RECORD_LINE], *word, *said;
    FILE *in = _wfopen(record, L"rb");
    if (!in) return refuse(why, "it cannot be opened.");
    const char *fault = NULL;
    int number = 0;
    while (!fault && fgets(line, sizeof line, in)) {
        number++;
        if (!take_apart(line, &word, &said) || !strcmp(word, CODE)) continue;
        if (!strcmp(word, LIES_IN)) fault = lies_in(&f->text, said);
        else if (!strcmp(word, MOVEMENT)) fault = moved_to(&f->text, said);
        else if (!written_take(&f->text, word, said, &fault)) fault = "this is no word of a record; what the dance is to be stands in its code.";
    }
    fclose(in);
    return !fault || refuse(why, "line %d: %s", number, fault);
}

/* ---- Written ---- */

static bool put(struct bytes *b, const char *word, const wchar_t *says, char *why)
{
    char said[4 * FILE_ROOM];
    if (wcslen(says) >= FILE_ROOM || !WideCharToMultiByte(CP_UTF8, 0, says, -1, said, sizeof said, NULL, NULL))
        return refuse(why, "the way from the data folder to %ls is too long for a dance's record; 127 letters are the most.", says);
    bytes_say(b, "%-10s %s\n", word, said);
    return true;
}

/* What the record before says, but for what is said anew. */
static bool put_lines(struct bytes *b, const wchar_t *source, bool lies_anew, bool moved_anew, char *why)
{
    char line[RECORD_LINE], copy[RECORD_LINE], *word, *said;
    FILE *in = _wfopen(source, L"rb");
    if (!in) return refuse(why, "%ls cannot be read again.", source);
    while (fgets(line, sizeof line, in)) {
        strcpy_s(copy, sizeof copy, line);
        if (!take_apart(copy, &word, &said) || !strcmp(word, CODE) || (lies_anew && !strcmp(word, LIES_IN)) || (moved_anew && !strcmp(word, MOVEMENT))) continue;
        bytes_say(b, "%s", line);
    }
    fclose(in);
    return true;
}

bool dance_record_keep(const wchar_t *path, const wchar_t *source, const wchar_t *lies, const wchar_t *movement, char why[REASON_ROOM])
{
    enum dance_named named;
    wchar_t from[MAX_PATH], to[MAX_PATH], library[MAX_PATH], name[MAX_PATH], master[MAX_PATH];
    struct bytes b = { 0 };
    char called[4 * FILE_ROOM];
    if (!dance_folder_of(source, &named, from, why)) return false;
    _wsplitpath_s(path, NULL, 0, NULL, 0, name, MAX_PATH, NULL, 0);    /* the code beside it is called like it but for its ending */
    if (!WideCharToMultiByte(CP_UTF8, 0, name, -1, called, sizeof called, NULL, NULL) || !beside(path, called, to, why)) return refuse(why, "the name of %ls is too long.", source);
    if (_snwprintf_s(master, MAX_PATH, _TRUNCATE, L"%s\\%s", from, THE_DANCE_FILE) < 0) return refuse(why, "the path of %ls is too long.", from);
    if (!dance_code_find(master, library, why) || !dance_folder_goes_along(from, library, to, why)) return false;
    bytes_say(&b, "# What the programs made of a dance, and by what. They write this themselves; what the dance is to be stands in its code, in the folder that is named here.\n");
    bool right = put(&b, CODE, name, why) && (!lies || put(&b, LIES_IN, lies, why)) && (!movement || put(&b, MOVEMENT, movement, why))
              && (named != NAMED_BY_A_RECORD || put_lines(&b, source, lies != NULL, movement != NULL, why)) && bytes_keep_text(&b, path, why);
    bytes_free(&b);
    return right;
}
