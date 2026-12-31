/* make.c: has the model draw the maps that are not there yet: says of which frames, in which order, and which cut of each.
 * In:     the outlines of the dancers, the video, the folder of the model
 * Out:    <into>/depth or <into>/facing; what the model said is in the .log beside it
 * Test:   tests/1_maps/test_make_maps.c */
#include "bytes.h"
#include "cuts.h"
#include "memory.h"
#include "place.h"
#include "run.h"
#include "steps.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

enum { PATH_LONG = 1024, COMMAND_ROOM = 8192 };              /* letters */
static const wchar_t LAUNCHER[] = L"src\\1_maps\\maps.py";
static const struct file_kind WANTED_FILE = { "SUN MAPS", 1, "a list of maps" };
static const int TURNS_OF[MAP_KINDS] = { 2, 1 };             /* depth maps in two turns, every second one first, so that the whole stretch can be looked at halfway; facing maps in order */

static bool is_there(const wchar_t *path) { return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES; }

static bool is_asked_for(const wchar_t *only, int frame)
{
    for (const wchar_t *at = only; at && *at;) {
        wchar_t *end;
        if (wcstol(at, &end, 10) == frame) return true;
        at = *end ? end + 1 : end;
    }
    return !only;
}

/* The cuts of what is asked for and not there yet, in the order in which they are to be made; gives back how many. */
static int still_wanted(const struct made_from *from, const struct file_cut *all, int count, struct file_cut *to)
{
    const int turns = TURNS_OF[from->kind];
    int wanted = 0;
    for (int turn = 0; turn < turns; turn++) for (int i = turn; i < count; i += turns) {
        wchar_t path[PATH_LONG];
        _snwprintf_s(path, PATH_LONG, _TRUNCATE, L"%s\\%s\\%05d.png", from->into, FOLDER_OF[from->kind], all[i].frame);
        if (is_asked_for(from->only, all[i].frame) && !is_there(path)) to[wanted++] = all[i];
    }
    return wanted;
}

static bool ask_model(const struct made_from *from, const struct file_cut *cuts, int count, char *why)
{
    static wchar_t command[COMMAND_ROOM];
    wchar_t list[PATH_LONG], log[PATH_LONG], launcher[MAX_PATH];
    const struct file_wanted head = { from->kind, count };
    struct bytes b = { 0 };
    struct program model;
    if (!place_beside(LAUNCHER, launcher, why)) return false;
    if (_snwprintf_s(list, PATH_LONG, _TRUNCATE, L"%s\\%s.list", from->into, FOLDER_OF[from->kind]) < 0 || _snwprintf_s(log, PATH_LONG, _TRUNCATE, L"%s\\%s.log", from->into, FOLDER_OF[from->kind]) < 0
        || _snwprintf_s(command, COMMAND_ROOM, _TRUNCATE, L"\"%s\\env\\Scripts\\python.exe\" \"%s\" \"%s\" \"%s\" \"%s\" \"%s\"", from->model, launcher, from->model, from->video, list, from->into) < 0) return refuse(why, "the paths are too long for a command.");
    bool right = (bytes_begin(&b) && bytes_put(&b, &head, sizeof head) && bytes_put(&b, cuts, count * sizeof *cuts)) || refuse(why, "there is no memory for the list of maps.");
    right = right && bytes_keep(&b, list, &WANTED_FILE, why);
    bytes_free(&b);
    if (!right) return false;
    printf("Marigold V2 is to make %d maps. What it says is in %ls\n", count, log);
    fflush(stdout);
    if (!program_start(&model, command, log, NO_PIPE, why)) return false;
    right = program_end(&model, why);
    DeleteFileW(list);
    if (model.code == CARD_FULL) return refuse(why, "The model ended itself, as the graphics card was too full. What is made stays, and the same command goes on from there. Why, stands at the end of %ls", log);
    return right;
}

bool make_maps(const struct made_from *from, char why[REASON_ROOM])
{
    struct outlines o;
    if (!outlines_open(from->outlines, from->first, from->last, false, &o, why)) return false;
    const int count = o.count;
    struct file_cut *cuts = room_for(count, sizeof *cuts), *wanted = room_for(count, sizeof *wanted);
    bool right = plan_cuts(&o, cuts, why);
    outlines_free(&o);
    if (right && !CreateDirectoryW(from->into, NULL) && GetLastError() != ERROR_ALREADY_EXISTS) right = refuse(why, "%ls cannot be made.", from->into);
    const int left = right ? still_wanted(from, cuts, count, wanted) : 0;
    if (right && left) right = ask_model(from, wanted, left, why);
    if (right && still_wanted(from, cuts, count, wanted)) right = refuse(why, "The model ended, but not all maps are there: %05d.png is missing.", wanted[0].frame);
    if (right) printf(left ? "The maps are made: %ls\\%ls\n" : "All of these maps are there already: %ls\\%ls\n", from->into, FOLDER_OF[from->kind]);
    free(cuts);
    free(wanted);
    return right;
}
