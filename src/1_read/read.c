/* read.c: reads a section of the rehearsal video again: who is where, by SAM 3.1, and how each body moves, by GEM-X, each dancer three ways.
 *         With --like it reads the frames of an earlier reading by the same outlines, and says whether the same comes out.
 * In:     the name of a section, or the folder of an earlier reading; the dance's text file; in data/ the video, the song, 3_measures/camera.json, 7_read_again/models.txt and who-is-who.txt
 * Out:    in 7_read_again/<section>/: a .reading of each dancer, their outlines, the moments of doubt, and the reading laid over the video
 * Test:   tests/1_read/test_read.c */
#include "doubts.h"
#include "like.h"
#include "over.h"
#include "place.h"
#include "run.h"
#include "work.h"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { AROUND_AT_FIRST = 60 };           /* frames before and after the section: a second, as far as the parts of the earlier readings went over into each other */
enum { MOST_AROUND = 600 };              /* frames, ten seconds; more is a mistake */
enum { LEAST_FRAMES = 32 };              /* SAM 3.1 needs 16 pictures, and gets every second frame */
enum { COMMAND_ROOM = 32000 };           /* letters; Windows takes 32767 */
enum { GAP = 6 };                        /* frames, a tenth of a second: doubts that are closer than that are told as one */
static const wchar_t FOLDER[] = L"7_read_again", LAUNCHER[] = L"src\\1_read\\models.py";
static const wchar_t *const WAY_NAMES[WAYS] = { L"as filmed", L"mirrored", L"wider" };

static struct {
    const struct dance_text *text;
    struct stretch stretch;
    struct work work;
    struct lens lens;
    wchar_t data[MAX_PATH], video[PATH_ROOM], song[PATH_ROOM], models[MAX_PATH], launcher[MAX_PATH], log[PATH_ROOM];
    wchar_t outlines[PATH_ROOM], readings[MOST_DANCERS][PATH_ROOM];
    bool is_like;                        /* an earlier reading is read again, and no section */
    struct earlier earlier;
} now;

static void say(const char *what)
{
    printf("%s\n", what);
    fflush(stdout);
}

static bool from_data(const wchar_t *folder, const wchar_t *name, wchar_t path[PATH_ROOM], char *why)
{
    int length = folder ? _snwprintf_s(path, PATH_ROOM, _TRUNCATE, L"%s\\%s\\%s", now.data, folder, name) : _snwprintf_s(path, PATH_ROOM, _TRUNCATE, L"%s\\%s", now.data, name);
    return (length > 0 && work_is_there(path)) || refuse(why, "%ls is not there.", path);
}

/* The one line of models.txt: the folder in which the models and what they run in lie. It is nobody else's business, so it stands in data/. */
static bool find_models(char *why)
{
    wchar_t list[PATH_ROOM];
    char line[MAX_PATH * 3] = { 0 };
    FILE *in = from_data(FOLDER, L"models.txt", list, why) ? _wfopen(list, L"r") : NULL;
    if (!in) return false;
    char *read = fgets(line, sizeof line, in);
    fclose(in);
    line[strcspn(line, "\r\n")] = 0;
    return (read && *line && MultiByteToWideChar(CP_UTF8, 0, line, -1, now.models, MAX_PATH) && work_is_there(now.models)) || refuse(why, "the folder that %ls names is not there.", list);
}

static bool find_all(const wchar_t *data, const wchar_t *dance, char *why)
{
    wchar_t own_dance[MAX_PATH], camera[PATH_ROOM];
    if (data ? !GetFullPathNameW(data, MAX_PATH, now.data, NULL) : !place_beside(L"data", now.data, why)) return data ? refuse(why, "the path of %ls is not valid.", data) : false;
    if (!dance && !place_of_dance(own_dance, why)) return false;
    now.text = dance_text_open(dance ? dance : own_dance, why);
    return now.text && from_data(NULL, now.text->video, now.video, why) && from_data(NULL, now.text->song, now.song, why)
        && from_data(L"3_measures", L"camera.json", camera, why) && lens_open(camera, &now.lens, why) && find_models(why)
        && place_beside(LAUNCHER, now.launcher, why) && (work_is_there(now.launcher) || refuse(why, "%ls is not there.", now.launcher));
}

/* What the folder is of, in words: the frames, and which video. Its size and time tell it from another one. */
static bool begin_work(const char *name, const wchar_t *into, char *why)
{
    WIN32_FILE_ATTRIBUTE_DATA video;
    wchar_t folder[PATH_ROOM];
    char read_from[1024];
    GetFileAttributesExW(now.video, GetFileExInfoStandard, &video);
    ULONGLONG size = (ULONGLONG)video.nFileSizeHigh << 32 | video.nFileSizeLow;
    sprintf_s(read_from, sizeof read_from, "%s: frames %d to %d of a video of %llu bytes, by a lens of %.2f px with its middle at %.2f, %.2f\n", name, now.stretch.first,
              now.stretch.first + now.stretch.frames - 1, size, now.lens.focal, now.lens.middle_x, now.lens.middle_y);
    swprintf_s(folder, PATH_ROOM, L"%s\\%s\\%hs", now.data, FOLDER, name);
    if (!work_begin(&now.work, into ? into : folder, read_from, why)) return false;
    work_path(&now.work, false, now.log, L"log.txt");
    work_path(&now.work, false, now.outlines, L"dancers.outlines");
    for (int i = 0; i < now.text->dancer_count; i++) work_path(&now.work, false, now.readings[i], L"%hs.reading", now.text->dancers[i].name);
    return true;
}

static bool take_pictures(wchar_t pictures[PATH_ROOM], char *why)
{
    wchar_t part[PATH_ROOM], command[COMMAND_ROOM];
    work_path(&now.work, true, pictures, L"pictures");
    work_path(&now.work, true, part, L"pictures.part");
    if (!work_is_there(pictures)) {
        say("taking the pictures out of the video");
        work_empty(part);
        CreateDirectoryW(part, NULL);
        /* The same as for the earlier readings, so that they are the same pictures bit by bit. */
        swprintf_s(command, COMMAND_ROOM, L"ffmpeg -v error -nostdin -y -ss %.6f -threads 3 -i \"%s\" -frames:v %d -q:v 2 -start_number 0 \"%s\\%%05d.jpg\"",
                   (double)now.stretch.first / FRAMES_A_SECOND, now.video, now.stretch.frames, part);
        if (!program_run(command, now.log, why)) return false;
        if (!file_name_it(part, pictures, why)) return false;
    }
    now.stretch.frames = min(now.stretch.frames, work_count(pictures, L"*.jpg"));    /* fewer if the video is over before */
    return now.stretch.frames >= LEAST_FRAMES || refuse(why, "the video has only %d frames there, and %d are needed.", now.stretch.frames, LEAST_FRAMES);
}

static bool find_people(const wchar_t *pictures, const wchar_t *people, char *why)
{
    wchar_t half[PATH_ROOM], command[COMMAND_ROOM], from[PATH_ROOM + 16], to[PATH_ROOM + 16];
    if (work_is_there(people)) return true;
    say("SAM 3.1 looks for the people; about a minute for ten seconds of the song");
    work_path(&now.work, true, half, L"every-second");
    work_empty(half);
    CreateDirectoryW(half, NULL);
    for (int f = 0; f < now.stretch.frames; f += FRAMES_FOR_ONE) {
        swprintf_s(from, _countof(from), L"%s\\%05d.jpg", pictures, f);
        swprintf_s(to, _countof(to), L"%s\\%05d.jpg", half, f / FRAMES_FOR_ONE);
        if (!CreateHardLinkW(to, from, NULL)) return refuse(why, "%ls cannot be made (error %lu).", to, GetLastError());
    }
    swprintf_s(command, COMMAND_ROOM, L"\"%s\\env-sam3\\Scripts\\python.exe\" \"%s\" people \"%s\" \"%s\" \"%s\"", now.models, now.launcher, now.models, half, people);
    if (!program_run(command, now.log, why)) return false;
    work_empty(half);
    return work_is_there(people) || refuse(why, "SAM 3.1 wrote no outlines. What it said is at the end of %ls", now.log);
}

static bool holds(const wchar_t *path, const struct bytes *b)
{
    FILE *file = _wfopen(path, L"rb");
    uint8_t *there = malloc(b->size + 1);
    bool same = file && there && fread(there, 1, b->size + 1, file) == b->size && !memcmp(there, b->all, b->size);
    if (file) fclose(file);
    free(there);
    return same;
}

static bool keep_strangers(const struct stranger *strangers, int count, char *why)
{
    wchar_t path[PATH_ROOM];
    char line[256];
    struct bytes b = { 0 };
    work_path(&now.work, false, path, L"without-a-name.txt");
    DeleteFileW(path);
    if (!count) return true;
    bool right = true;
    for (int i = 0; right && i < count; i++) {
        const struct stranger *s = &strangers[i];
        sprintf_s(line, sizeof line, "%.3f to %.3f s: somebody without a name, first seen at %.0f, %.0f in the picture. A reflection, or a dancer who was lost?\n",
                  (double)(now.stretch.first + s->first) / FRAMES_A_SECOND, (double)(now.stretch.first + s->last) / FRAMES_A_SECOND, s->x, s->y);
        printf("%s", line);
        right = bytes_put(&b, line, strlen(line));
    }
    right = right ? bytes_keep_text(&b, path, why) : refuse(why, "there is no memory for %ls.", path);
    bytes_free(&b);
    return right;
}

/* Names may be mended after a run that was broken off: what was read by other outlines is then read again. */
static bool name_dancers(const wchar_t *people, const struct who_is_who *who, char *why)
{
    struct stranger strangers[MOST_STRANGERS];
    struct bytes made = { 0 };
    int count = 0;
    char because[REASON_ROOM];
    bool right = people_name(people, now.text, who, now.stretch, &made, strangers, &count, because) || refuse(why, "%s", because);
    if (right) {
        struct bytes headless = { made.all + sizeof(struct file_head), made.size - sizeof(struct file_head) };
        struct file_head head = { .version = OUTLINES_FILE.version, .length = (uint32_t)made.size, .checksum = file_checksum(headless.all, headless.size) };
        memcpy(head.mark, OUTLINES_FILE.mark, sizeof head.mark);
        memcpy(made.all, &head, sizeof head);
        if (!holds(now.outlines, &made)) {
            for (int i = 0; i < now.text->dancer_count; i++) DeleteFileW(now.readings[i]);
            for (int i = 0; i < now.text->dancer_count * WAYS; i++) {
                wchar_t body[PATH_ROOM];
                work_path(&now.work, true, body, L"%d.body", i);
                DeleteFileW(body);
            }
            right = bytes_keep(&made, now.outlines, &OUTLINES_FILE, why);
        }
    }
    bytes_free(&made);
    return right && keep_strangers(strangers, count, why);
}

static bool read_bodies(const struct outlines *o, const wchar_t *pictures, char *why)
{
    static wchar_t command[COMMAND_ROOM];
    int count = 0;
    swprintf_s(command, COMMAND_ROOM, L"\"%s\\env\\Scripts\\python.exe\" \"%s\" bodies \"%s\" \"%s\"", now.models, now.launcher, now.models, pictures);
    for (int i = 0; i < o->head.dancers * WAYS; i++) {
        wchar_t task[PATH_ROOM], body[PATH_ROOM];
        struct bytes made = { 0 };
        work_path(&now.work, true, task, L"%d.task", i);
        work_path(&now.work, true, body, L"%d.body", i);
        if (work_is_there(body) || work_is_there(now.readings[i / WAYS])) continue;
        bool right = task_make(o, i / WAYS, (enum way)(i % WAYS), &now.lens, &made, why) && bytes_keep(&made, task, &TASK_FILE, why);
        bytes_free(&made);
        if (!right) return false;
        printf("GEM-X is to read %s %ls\n", o->names[i / WAYS], WAY_NAMES[i % WAYS]);
        size_t used = wcslen(command);
        if (_snwprintf_s(command + used, COMMAND_ROOM - used, _TRUNCATE, L" \"%s\" \"%s\"", task, body) < 0) return refuse(why, "there are too many dancers for one command.");
        count++;
    }
    if (!count) return true;
    say("this takes about 40 seconds for each, for ten seconds of the song");
    return program_run(command, now.log, why);
}

static bool make_reading(const struct outlines *o, int dancer, char *why)
{
    struct body ways[WAYS] = { 0 };
    struct bytes made = { 0 };
    char because[REASON_ROOM];
    bool right = true;
    for (int w = 0; right && w < WAYS; w++) {
        wchar_t body[PATH_ROOM];
        work_path(&now.work, true, body, L"%d.body", dancer * WAYS + w);
        right = body_open(body, (enum way)w, o->head.frames, &ways[w], because) || refuse(why, "%ls: %s", body, because);
    }
    right = right && reading_make(ways, o, dancer, &now.lens, &made, why) && bytes_keep(&made, now.readings[dancer], &READING_FILE, why);
    for (int w = 0; w < WAYS; w++) body_free(&ways[w]);
    bytes_free(&made);
    return right;
}

static bool make_readings(const struct outlines *o, char *why)
{
    for (int i = 0; i < o->head.dancers; i++) if (!work_is_there(now.readings[i]) && !make_reading(o, i, why)) return false;
    return true;
}

static bool are_read(void)
{
    for (int i = 0; i < now.text->dancer_count; i++) if (!work_is_there(now.readings[i])) return false;
    return work_is_there(now.outlines);
}

static bool find_dancers(wchar_t pictures[PATH_ROOM], char *why)
{
    static struct who_is_who who;
    wchar_t people[PATH_ROOM], list[PATH_ROOM];
    char because[REASON_ROOM];
    /* Asked for first, so that nobody waits for the models only to be told that a name is missing. */
    if (!from_data(FOLDER, L"who-is-who.txt", list, why)) return false;
    if (!plan_who(list, now.text, now.stretch, &who, because)) return refuse(why, "who-is-who.txt: %s", because);
    if (!take_pictures(pictures, why)) return false;
    if (!plan_who(list, now.text, now.stretch, &who, because)) return refuse(why, "who-is-who.txt: %s", because);    /* the video may be over before */
    work_path(&now.work, true, people, L"people");
    return find_people(pictures, people, why) && name_dancers(people, &who, why);
}

static bool take_earlier_outlines(wchar_t pictures[PATH_ROOM], char *why)
{
    struct bytes made = { 0 };
    int frames = now.stretch.frames;
    if (!take_pictures(pictures, why)) return false;
    if (now.stretch.frames != frames) return refuse(why, "the video has only %d of the %d frames of the earlier reading.", now.stretch.frames, frames);
    bool right = work_is_there(now.outlines) || (earlier_outlines(&now.earlier, now.text, &made, why) && bytes_keep(&made, now.outlines, &OUTLINES_FILE, why));
    bytes_free(&made);
    return right;
}

static bool read_all(char *why)
{
    wchar_t pictures[PATH_ROOM];
    struct outlines o;
    if (!(now.is_like ? take_earlier_outlines(pictures, why) : find_dancers(pictures, why)) || !outlines_open(now.outlines, &o, why)) return false;
    bool right = read_bodies(&o, pictures, why) && make_readings(&o, why);
    outlines_close(&o);
    return right;
}

/* One line for each doubt, from when until when. */
static bool put_doubts(struct bytes *b, const struct reading *r)
{
    bool right = true;
    for (int kind = HIDDEN; right && kind <= APART; kind <<= 1)
        for (int f = 0; right && f < r->head->frames; f++) {
            if (!(r->doubts[f] & kind)) continue;
            int last = f;
            for (int g = f; g < r->head->frames && g <= last + GAP; g++) if (r->doubts[g] & kind) last = g;
            char line[256];
            double from = (double)(r->head->first + f) / FRAMES_A_SECOND, to = (double)(r->head->first + last) / FRAMES_A_SECOND;
            struct count a = dance_text_count(now.text, from), z = dance_text_count(now.text, to);
            sprintf_s(line, sizeof line, "%s, %.3f to %.3f s, bar %d.%d to %d.%d: %s\n", r->head->dancer, from, to, a.bar, a.beat, z.bar, z.beat, doubt_in_words((enum doubt)kind));
            right = bytes_put(b, line, strlen(line));
            f = last;
        }
    return right;
}

static bool tell_doubts(const struct reading *readings, char *why)
{
    static const char NONE[] = "The three ways agree everywhere, and nobody is hidden.\n";
    struct bytes b = { 0 };
    wchar_t path[PATH_ROOM];
    bool right = true;
    for (int i = 0; right && i < now.text->dancer_count; i++) right = put_doubts(&b, &readings[i]);
    if (right && !b.size) right = bytes_put(&b, NONE, sizeof NONE - 1);
    if (!right) { bytes_free(&b); return refuse(why, "there is no memory for the list of doubts."); }
    work_path(&now.work, false, path, L"doubts.txt");
    printf("Doubts:\n%.*s", (int)b.size, (const char *)b.all);
    right = bytes_keep_text(&b, path, why);
    bytes_free(&b);
    return right;
}

/* What can be made anew from a finished reading at any time: the list of doubts and the look over the video. */
static bool show(char *why)
{
    static struct reading readings[MOST_DANCERS];
    struct outlines o;
    wchar_t into[PATH_ROOM];
    char because[REASON_ROOM];
    if (!outlines_open(now.outlines, &o, because)) return refuse(why, "%ls: %s", now.outlines, because);
    bool right = true;
    for (int i = 0; right && i < now.text->dancer_count; i++) {
        right = reading_open(now.readings[i], &readings[i], because) || refuse(why, "%ls: %s", now.readings[i], because);
        right = right && ((readings[i].head->first == o.head.first && readings[i].head->frames == o.head.frames) || refuse(why, "%ls is not of the same frames as the outlines.", now.readings[i]));
    }
    work_path(&now.work, false, into, L"over the video.mp4");
    right = right && tell_doubts(readings, why);
    if (right && !work_is_there(into)) {
        say("laying the reading over the video");
        right = over_make(&(struct over){ &o, readings, now.video, now.song, into, now.log }, why);
    }
    for (int i = 0; i < now.text->dancer_count; i++) reading_close(&readings[i]);
    outlines_close(&o);
    return right;
}

/* The pictures and all that was needed on the way: some 200 MB for each ten seconds. */
static void clear_away(void)
{
    static const wchar_t *const FOLDERS[] = { L"pictures", L"pictures.part", L"every-second", L"unpacked" };
    for (int i = 0; i < _countof(FOLDERS); i++) {
        wchar_t path[PATH_ROOM];
        work_path(&now.work, true, path, FOLDERS[i]);
        work_empty(path);
    }
    work_empty(now.work.inside);
}

static bool compare(char *why)
{
    struct outlines o;
    if (!outlines_open(now.outlines, &o, why)) return false;
    bool same = like_compare(&now.earlier, &o, &now.lens, &now.work, now.readings, why);
    outlines_close(&o);
    return same;
}

/* What it is given, a section or an earlier reading, is planned already. */
static bool read_stretch(const char *name, char *why)
{
    printf("%s: %.3f to %.3f s, into %ls\n", name, (double)now.stretch.first / FRAMES_A_SECOND, (double)(now.stretch.first + now.stretch.frames - 1) / FRAMES_A_SECOND, now.work.folder);
    if (are_read()) say("it was read already; to read it again, delete that folder, or choose another by --into");
    else if (!read_all(why)) return false;
    if (!show(why)) return false;
    bool same = !now.is_like || compare(why);
    clear_away();
    return same;
}

static bool read_section(const char *asked_for, int around, const wchar_t *into, char *why)
{
    const struct section *found = plan_section(now.text, asked_for, around, &now.stretch, why);
    if (!found) return false;
    const char *section = found->name;    /* as the dance's text file writes it */
    if (!begin_work(section, into, why)) return false;
    return read_stretch(section, why);
}

static bool read_like(const wchar_t *folder, double from, const wchar_t *order, const wchar_t *into, char *why)
{
    char name[TEXT_ROOM];
    now.is_like = true;
    if (!like_plan(&now.earlier, folder, from, order, now.text, &now.stretch, name, why) || !begin_work(name, into, why)) return false;
    work_path(&now.work, true, now.earlier.room, L"unpacked");
    wcscpy_s(now.earlier.log, PATH_ROOM, now.log);
    return read_stretch(name, why);
}

int wmain(int count, wchar_t **words)
{
    const wchar_t *data = NULL, *dance = NULL, *into = NULL, *around = NULL, *like = NULL, *from = NULL, *order = NULL;
    char why[REASON_ROOM], section[TEXT_ROOM];
    int next = 1;
    setlocale(LC_CTYPE, ".UTF8");
    for (; next + 1 < count && !wcsncmp(words[next], L"--", 2); next += 2) {
        const wchar_t **option = !wcscmp(words[next], L"--data") ? &data : !wcscmp(words[next], L"--dance") ? &dance
                               : !wcscmp(words[next], L"--into") ? &into : !wcscmp(words[next], L"--around") ? &around
                               : !wcscmp(words[next], L"--like") ? &like : !wcscmp(words[next], L"--from") ? &from : !wcscmp(words[next], L"--order") ? &order : NULL;
        if (!option) break;
        *option = words[next + 1];
    }
    int frames = around ? _wtoi(around) : AROUND_AT_FIRST;
    bool is_number = !around || (*around && wcsspn(around, L"0123456789") == wcslen(around));
    bool is_section = !like && !from && !order && next + 1 == count && wcsncmp(words[next], L"--", 2) && is_number && frames <= MOST_AROUND
                   && WideCharToMultiByte(CP_UTF8, 0, words[next], -1, section, sizeof section, NULL, NULL);
    bool is_like = like && from && _wtof(from) >= 0 && order && !around && next == count;
    if (!is_section && !is_like) {
        printf("read [--around <frames before and after, up to %d; %d if nothing is said>] [--into <folder>] [--data <folder>] [--dance <file>] <section>\n"
               "read --like <folder of an earlier reading> --from <the second it begins at> --order <its dancers, with commas> [--into <folder>] [--data <folder>] [--dance <file>]\n",
               MOST_AROUND, AROUND_AT_FIRST);
        return 1;
    }
    /* What Python is told: write nothing beside the models, for they are not ours, and look for nothing outside of this computer. */
    SetEnvironmentVariableW(L"PYTHONDONTWRITEBYTECODE", L"1");
    SetEnvironmentVariableW(L"PYTHONIOENCODING", L"utf-8");
    SetEnvironmentVariableW(L"HF_HUB_OFFLINE", L"1");
    bool right = find_all(data, dance, why) && (is_like ? read_like(like, _wtof(from), order, into, why) : read_section(section, frames, into, why));
    printf("%s\n", right ? "The reading is whole." : why);
    if (now.work.lock) {
        work_end(&now.work);
        if (!right && !are_read()) printf("The reading is not finished. The same command goes on from here.\n");
    }
    return !right;
}
