/* hands.c: reads the hands of all dancers from the rehearsal video by WiLoR: how every finger is bent in every frame.
 * In:     the frames that are asked for; the dance's text file; in data/ the video, the readings of the bodies that the text names, which say where the hands are, and 7_read_again/hands-model.txt
 * Out:    a .hands, by default in data/7_read_again/
 * Test:   tests/1_hands/test_read_hands.c */
#include "bytes.h"
#include "dance_text.h"
#include "files.h"
#include "hands_file.h"
#include "memory.h"
#include "place.h"
#include "reading_file.h"
#include "run.h"
#include <windows.h>
#include <locale.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SIDES_OF_HER = 2, PATH_LONG = 1024, EDGE = 30 };              /* EDGE: frames at either end of a reading, which are worth less than its middle; only taken where no other one has them */
enum { COMMAND_ROOM = 8192 };                                        /* letters */
static const wchar_t FOLDER[] = L"7_read_again", LAUNCHER[] = L"src\\1_hands\\hands.py";
static const double HAND_LONG = 0.18;                                /* m, from the wrist to the fingertips; all sizes go by it */
static const double BEYOND_ROOTS = 0.45;                             /* of the way from wrist to finger roots: so far beyond the roots a cut-out has its middle, as fingers may be stretched */
static const float WIDE_AS[HAND_SIZES] = { 2, 2.5f, 3.1f };          /* times as wide as a hand is long: what the model was taught with lies between them */
enum { MIDDLE_SIZE = 1, ALL_SIZES_EVERY = 4 };                       /* frames; how sure the model is changes slowly, and three sizes in every frame would take three times as long */

static const struct file_kind CUTS_FILE = { "SUN CUTS", 1, "a list of cut-outs" };
static const struct file_kind CUT_READ_FILE = { "SUN CUTR", 1, "what WiLoR read" };

static struct {
    const struct dance_text *text;
    wchar_t data[MAX_PATH], video[PATH_LONG], model[PATH_LONG], launcher[MAX_PATH], into[MAX_PATH];
    int first, frames;
    struct reading bodies[MOST_READINGS][MOST_DANCERS];
    bool looked[MOST_READINGS];
    int cut_count;
    struct file_cut *cuts;
    struct whose { int dancer, side, size; } *whose;                 /* of each cut-out */
} now;

/* ---- What it begins with ---- */

static bool is_there(const wchar_t *path) { return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES; }

static bool in_data(const wchar_t *name, wchar_t path[PATH_LONG], char *why)
{
    return (_snwprintf_s(path, PATH_LONG, _TRUNCATE, L"%s\\%s", now.data, name) > 0 && is_there(path)) || refuse(why, "%ls is not there.", path);
}

static bool find_model(char *why)    /* the one line of hands-model.txt: its folder, as seen from the data folder */
{
    wchar_t list[PATH_LONG], folder[FILE_ROOM];
    char line[3 * FILE_ROOM] = "";
    FILE *in = in_data(L"7_read_again\\hands-model.txt", list, why) ? _wfopen(list, L"r") : NULL;
    if (!in) return false;
    const bool has = fgets(line, sizeof line, in) != NULL;
    fclose(in);
    line[strcspn(line, "\r\n")] = 0;
    return (has && *line && MultiByteToWideChar(CP_UTF8, 0, line, -1, folder, FILE_ROOM) && in_data(folder, now.model, why)) || refuse(why, "the folder that %ls names is not there.", list);
}

static bool find_all(const wchar_t *data, const wchar_t *dance, const wchar_t *into, char *why)
{
    wchar_t own_dance[MAX_PATH], asked_into[PATH_LONG];
    if (data ? GetFullPathNameW(data, MAX_PATH, now.data, NULL) - 1u >= MAX_PATH - 1u : !place_beside(L"data", now.data, why)) return data ? refuse(why, "the path of %ls is not valid.", data) : false;
    if (!dance && !place_of_dance(own_dance, why)) return false;
    now.text = dance_text_open(dance ? dance : own_dance, why);
    if (!now.text || !in_data(now.text->video, now.video, why) || !find_model(why) || !place_beside(LAUNCHER, now.launcher, why)) return false;
    swprintf_s(asked_into, PATH_LONG, L"%s\\%s\\hands-%d-%d.hands", now.data, FOLDER, now.first, now.first + now.frames - 1);
    if (GetFullPathNameW(into ? into : asked_into, MAX_PATH, now.into, NULL) - 1u >= MAX_PATH - 1u) return refuse(why, "the path of what comes out is too long.");
    return !is_there(now.into) || refuse(why, "%ls is there already, and nothing is written over. Choose another file by --into.", now.into);
}

/* ---- Where the hands are ---- */

/* The bodies of a line "reading". One of the earlier project's has no .reading, and so nothing here. */
static bool bodies_of(int line, char *why)
{
    const struct reading_text *r = &now.text->readings[line];
    char because[REASON_ROOM];
    if (now.looked[line]) return true;
    now.looked[line] = true;
    for (int i = 0; i < now.text->dancer_count; i++) {
        wchar_t path[PATH_LONG];
        if (_snwprintf_s(path, PATH_LONG, _TRUNCATE, L"%s\\%s\\%hs.reading", now.data, r->folder, now.text->dancers[i].name) < 0 || !is_there(path)) continue;
        if (!reading_open(path, &now.bodies[line][i], because)) return refuse(why, "%ls: %s", path, because);
    }
    return true;
}

/* Her body in a frame: from the line that is for this frame, or from one beside it that reaches so far. NULL if none does. */
static const struct reading *body_at(int dancer, int frame, char *why)
{
    const struct reading *beside = NULL;
    for (int k = 0; k < now.text->reading_count; k++) {
        const struct reading_text *t = &now.text->readings[k];
        const bool is_for = frame >= t->frames.first && frame <= t->frames.last;
        if (!is_for && (frame < t->frames.first - 10 * EDGE || frame > t->frames.last + 10 * EDGE)) continue;    /* no reading reaches so far beyond its line */
        if (!bodies_of(k, why)) return NULL;
        const struct reading *r = &now.bodies[k][dancer];
        const int at = r->file ? frame - r->head->first : -1;
        if (at < 0 || at >= r->head->frames) continue;
        if (is_for) return r;
        if (at >= EDGE && at < r->head->frames - EDGE) beside = r;
    }
    return beside;
}

static bool add_cuts(const struct reading *r, int dancer, int side, int frame, char *why)
{
    static const char *const WRIST[] = { "LeftHand", "RightHand" }, *const ROOT[] = { "LeftHandMiddle1", "RightHandMiddle1" };
    const int wrist = bones_find(&r->bones, WRIST[side]), root = bones_find(&r->bones, ROOT[side]);
    if (wrist < 0 || root < 0) return refuse(why, "the reading of %s has no joint %s.", now.text->dancers[dancer].name, wrist < 0 ? WRIST[side] : ROOT[side]);
    const float (*at)[3] = r->one.places + (size_t)(frame - r->head->first) * r->head->joints;
    double middle[3];
    for (int i = 0; i < 3; i++) middle[i] = at[root][i] + BEYOND_ROOTS * (at[root][i] - at[wrist][i]);
    if (!(middle[2] > 0)) return true;
    const double pixels = r->head->focal / middle[2];
    for (int size = 0; size < HAND_SIZES; size++) {
        if (size != MIDDLE_SIZE && (frame - now.first) % ALL_SIZES_EVERY) continue;
        now.cuts[now.cut_count] = (struct file_cut){ frame - now.first, side == 0, (float)(middle[0] * pixels + r->head->middle_x), (float)(middle[1] * pixels + r->head->middle_y), (float)(WIDE_AS[size] * HAND_LONG * pixels) };
        now.whose[now.cut_count++] = (struct whose){ dancer, side, size };
    }
    return true;
}

static bool find_hands(char *why)
{
    const size_t most = (size_t)now.frames * now.text->dancer_count * SIDES_OF_HER * HAND_SIZES;
    now.cuts = room_for(most, sizeof *now.cuts);
    now.whose = room_for(most, sizeof *now.whose);
    why[0] = 0;
    for (int f = now.first; f < now.first + now.frames; f++) for (int i = 0; i < now.text->dancer_count; i++) {
        const struct reading *r = body_at(i, f, why);
        if (why[0]) return false;
        for (int side = 0; r && side < SIDES_OF_HER; side++) if (!add_cuts(r, i, side, f, why)) return false;
    }
    return now.cut_count || refuse(why, "no reading of the bodies has these frames, so nobody knows where the hands are: read them first by build\\tools\\read.exe.");
}

/* ---- What the model says, and what it means ---- */

static bool ask_model(const wchar_t *cuts, const wchar_t *read, const wchar_t *log, char *why)
{
    static wchar_t command[COMMAND_ROOM];
    const struct file_cuts head = { now.first, now.frames, now.cut_count };
    struct bytes b = { 0 };
    const bool right = (bytes_begin(&b) && bytes_put(&b, &head, sizeof head) && bytes_put(&b, now.cuts, now.cut_count * sizeof *now.cuts)) || refuse(why, "there is no memory for the list of cut-outs.");
    const bool kept = right && bytes_keep(&b, cuts, &CUTS_FILE, why);
    bytes_free(&b);
    if (!kept) return false;
    if (_snwprintf_s(command, COMMAND_ROOM, _TRUNCATE, L"\"%s\\env\\Scripts\\python.exe\" \"%s\" \"%s\" \"%s\" \"%s\" \"%s\"", now.model, now.launcher, now.model, now.video, cuts, read) < 0) return refuse(why, "the paths are too long for a command.");
    return program_run(command, log, why);
}

/* The model takes every cut-out for one that lies straight ahead. A hand at the edge of the picture is seen from the side, and so is turned by as much as the line of sight to it. */
static void turn_to_sight(const struct file_cut *cut, const struct file_reading *lens, const float from[HAND_JOINTS][3], float to[HAND_JOINTS][3])
{
    const double x = (cut->x - lens->middle_x) / lens->focal, y = (cut->y - lens->middle_y) / lens->focal, z = 1 / sqrt(x * x + y * y + 1), a = x * z, b = y * z, k = 1 / (1 + z);
    const double turn[3][3] = { { 1 - a * a * k, -a * b * k, a }, { -a * b * k, 1 - b * b * k, b }, { -a, -b, z } };
    for (int j = 0; j < HAND_JOINTS; j++) {
        const double p[3] = { (from[j][0] - from[HAND_WRIST][0]) * (cut->is_left ? -1 : 1), from[j][1] - from[HAND_WRIST][1], from[j][2] - from[HAND_WRIST][2] };
        for (int i = 0; i < 3; i++) to[j][i] = (float)(turn[i][0] * p[0] + turn[i][1] * p[1] + turn[i][2] * p[2]);
    }
}

static bool keep_hands(const wchar_t *read, char *why)
{
    struct reader from = { .why = why };
    const int dancers = now.text->dancer_count;
    const uint8_t *file = file_open(read, &CUT_READ_FILE, &from);
    const int32_t *count = file ? take(&from, 1, sizeof *count, "how many were read") : NULL;
    const float (*seen)[HAND_JOINTS][3] = count && (*count == now.cut_count || refuse(why, "WiLoR read %d of %d cut-outs.", *count, now.cut_count)) ? take(&from, *count, sizeof *seen, "the joints") : NULL;
    if (!seen) { file_close(file); return false; }
    const size_t all = (size_t)dancers * SIDES_OF_HER * now.frames * HAND_SIZES;
    float (*hands)[HAND_JOINTS][3] = room_for(all, sizeof *hands);
    for (size_t i = 0; i < all * HAND_JOINTS * 3; i++) (&hands[0][0][0])[i] = NAN;
    for (int i = 0; i < now.cut_count; i++) {
        const struct whose *w = &now.whose[i];
        const struct reading *r = body_at(w->dancer, now.first + now.cuts[i].frame, why);
        turn_to_sight(&now.cuts[i], r->head, seen[i], hands[(((size_t)w->dancer * SIDES_OF_HER + w->side) * now.frames + now.cuts[i].frame) * HAND_SIZES + w->size]);
    }
    file_close(file);
    struct file_hands head = { now.first, now.frames, dancers, { 0 } };
    memcpy(head.wide, WIDE_AS, sizeof head.wide);
    struct bytes b = { 0 };
    bool right = bytes_begin_with_room(&b, sizeof head + (size_t)dancers * NAME_ROOM + all * sizeof *hands) && bytes_put(&b, &head, sizeof head);
    for (int i = 0; i < dancers; i++) {
        char name[NAME_ROOM] = "";
        strcpy_s(name, sizeof name, now.text->dancers[i].name);
        right = right && bytes_put(&b, name, sizeof name);
    }
    right = (right && bytes_put(&b, hands, all * sizeof *hands)) || refuse(why, "there is no memory for the hands.");
    right = right && bytes_keep(&b, now.into, &HANDS_FILE, why);
    bytes_free(&b);
    free(hands);
    return right;
}

static bool run(char *why)
{
    wchar_t cuts[PATH_LONG], read[PATH_LONG], log[PATH_LONG];
    swprintf_s(cuts, PATH_LONG, L"%s.cuts", now.into);
    swprintf_s(read, PATH_LONG, L"%s.read", now.into);
    swprintf_s(log, PATH_LONG, L"%s.log", now.into);
    if (!find_hands(why)) return false;
    printf("WiLoR is to read %d cut-outs of hands in frames %d to %d\n", now.cut_count, now.first, now.first + now.frames - 1);
    fflush(stdout);
    const bool right = ask_model(cuts, read, log, why) && keep_hands(read, why);
    DeleteFileW(cuts);
    DeleteFileW(read);
    if (right) DeleteFileW(log);                                     /* else it says what went wrong */
    return right;
}

int wmain(int count, wchar_t **words)
{
    const wchar_t *data = NULL, *dance = NULL, *into = NULL;
    char why[REASON_ROOM] = "";
    int next = 1, last = -1, end = 0;
    setlocale(LC_CTYPE, ".UTF8");
    for (; next + 1 < count && !wcsncmp(words[next], L"--", 2); next += 2) {
        const wchar_t **option = !wcscmp(words[next], L"--data") ? &data : !wcscmp(words[next], L"--dance") ? &dance : !wcscmp(words[next], L"--into") ? &into : NULL;
        if (!option) break;
        *option = words[next + 1];
    }
    if (next + 1 != count || swscanf_s(words[next], L"%d-%d%n", &now.first, &last, &end) != 2 || words[next][end] || now.first < 0 || last < now.first) {
        printf("hands [--into <file>] [--data <folder>] [--dance <file>] <first frame>-<last frame>\n");
        return 1;
    }
    now.frames = last - now.first + 1;
    SetEnvironmentVariableW(L"PYTHONDONTWRITEBYTECODE", L"1");       /* the model's folder is not ours to write into */
    SetEnvironmentVariableW(L"PYTHONIOENCODING", L"utf-8");
    const bool right = find_all(data, dance, into, why) && run(why);
    if (right) printf("The hands are read: %ls\n", now.into);
    else printf("%s\n", why);
    return !right;
}
