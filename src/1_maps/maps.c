/* maps.c: has depth and facing maps of the rehearsal video made, or puts the depth maps on one scale: takes the command and finds what is needed.
 * In:     what is to be done, and with which frames; the dance's text file, which names the video and the studio's camera; the folders that the options name
 * Out:    the maps, or their common scale. Ends with 0 if all of it is there
 * Test:   tests/1_maps/test_make_maps.c */
#include "dance_text.h"
#include "place.h"
#include "steps.h"
#include <windows.h>
#include <locale.h>
#include <omp.h>
#include <stdio.h>

enum { PATH_LONG = 1024, HANDS = 6 };                        /* HANDS: cores that it works on at most; the owner has the others meanwhile */
static const wchar_t ROOM_FILE[] = L"room-points.json";      /* beside the camera's */

static const char USAGE[] =
    "maps depth|facing --model <folder> --outlines <folder> --into <folder> [--only <frame>,<frame>] [--data <folder>] [--dance <file>] <first frame>-<last frame>\n"
    "maps scale --depth <folder> --outlines <folder> --into <file>.npz [--data <folder>] [--dance <file>] <first frame>-<last frame>\n";

static struct { const wchar_t *data, *dance, *model, *outlines, *into, *only, *depth; } asked;
static bool take_option(const wchar_t *word, const wchar_t *is)
{
    const struct { const wchar_t *word; const wchar_t **to; } OPTIONS[] = {
        { L"--data", &asked.data }, { L"--dance", &asked.dance }, { L"--model", &asked.model }, { L"--outlines", &asked.outlines }, { L"--into", &asked.into }, { L"--only", &asked.only }, { L"--depth", &asked.depth } };
    for (int i = 0; i < _countof(OPTIONS); i++) if (!wcscmp(word, OPTIONS[i].word)) { *OPTIONS[i].to = is; return true; }
    return false;
}

static bool whole_path(const wchar_t **path, wchar_t to[MAX_PATH], char *why)    /* the launcher goes elsewhere before it opens them */
{
    if (GetFullPathNameW(*path, MAX_PATH, to, NULL) - 1u >= MAX_PATH - 1u) return refuse(why, "the path of %ls is not valid.", *path);
    *path = to;
    return true;
}

static bool run(const wchar_t *what, int first, int last, char *why)
{
    static wchar_t data[MAX_PATH], dance[MAX_PATH], model[MAX_PATH], into[MAX_PATH], in_data[PATH_LONG], room[PATH_LONG];
    if (asked.data ? !whole_path(&asked.data, data, why) : !place_beside(L"data", data, why)) return false;
    if (!asked.dance && !place_of_dance(dance, why)) return false;
    const struct dance_text *text = dance_text_open(asked.dance ? asked.dance : dance, why);
    if (!text || !whole_path(&asked.into, into, why)) return false;
    if (wcscmp(what, L"scale")) {
        if (!whole_path(&asked.model, model, why)) return false;
        if (_snwprintf_s(in_data, PATH_LONG, _TRUNCATE, L"%s\\%s", data, text->video) < 0) return refuse(why, "the path of the video is too long.");
        const struct made_from from = { asked.model, in_data, asked.outlines, asked.into, wcscmp(what, L"depth") ? FACING : DEPTH, first, last, asked.only };
        return make_maps(&from, why);
    }
    if (!text->studio[0] || !text->studio_larger) return refuse(why, "the dance's text has no line \"studio\" or no line \"studio-floor\": without them nobody knows how far away the floor is.");
    if (GetFileAttributesW(asked.into) != INVALID_FILE_ATTRIBUTES) return refuse(why, "%ls is there already, and nothing is written over.", asked.into);
    if (_snwprintf_s(in_data, PATH_LONG, _TRUNCATE, L"%s\\%s", data, text->studio) < 0) return refuse(why, "the path of the camera is too long.");
    size_t folder = wcslen(in_data);
    while (!wcschr(L"\\/", in_data[folder - 1])) folder--;   /* there is one: it stands between both */
    if (_snwprintf_s(room, PATH_LONG, _TRUNCATE, L"%.*s%s", (int)folder, in_data, ROOM_FILE) < 0) return refuse(why, "the path of the room is too long.");
    const struct scaled_from from = { asked.depth, asked.outlines, in_data, room, asked.into, text->studio_larger, first, last };
    return scale_maps(&from, why);
}

int wmain(int count, wchar_t **words)
{
    char why[REASON_ROOM] = "";
    int first = 0, last = -1, end = 0, next = 2;
    setlocale(LC_CTYPE, ".UTF8");
    while (next + 1 < count && take_option(words[next], words[next + 1])) next += 2;
    const bool scales = count > 1 && !wcscmp(words[1], L"scale"), makes = count > 1 && (!wcscmp(words[1], L"depth") || !wcscmp(words[1], L"facing"));
    if (next + 1 != count || swscanf_s(words[next], L"%d-%d%n", &first, &last, &end) != 2 || words[next][end] || first < 0 || last < first
        || !asked.outlines || !asked.into || !(scales ? asked.depth && !asked.model && !asked.only : makes && asked.model && !asked.depth)) {
        printf("%s", USAGE);
        return 1;
    }
    omp_set_num_threads(min(HANDS, omp_get_max_threads()));
    SetEnvironmentVariableW(L"PYTHONDONTWRITEBYTECODE", L"1");    /* the model's folder is not ours to write into */
    SetEnvironmentVariableW(L"PYTHONIOENCODING", L"utf-8");
    const bool right = run(words[1], first, last, why);
    if (!right) printf("%s\n", why);
    return !right;
}
