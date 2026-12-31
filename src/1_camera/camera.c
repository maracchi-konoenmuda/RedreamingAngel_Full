/* camera.c: measures how the camera of the rehearsal video moved, by the room alone: looks for spots of the room in every fifth picture, and finds where the camera has to
 *           have been for them to lie there.
 * In:     the dance's text, which names the video and the studio's camera; beside that file room-points.json; ffmpeg, which takes the pictures out of the video
 * Out:    <camera>-moves.txt beside it, as src/shared/camera_moves.h has it; and in words how far it went, and where that is not sure
 * Test:   tests/1_camera/test_camera.c */
#include "dance_text.h"
#include "even.h"
#include "lies.h"
#include "memory.h"
#include "place.h"
#include "result.h"
#include "run.h"
#include <locale.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { EVERY = 5 };                            /* pictures: the camera hardly moves within a twelfth of a second, and even as it slips it goes evenly in between */
/* Pixels round where a spot is expected. By less, the few spots of a near wall get lost once the camera's place is a little wrong; then nothing puts it right, and it goes wrong further. */
enum { REACH = 30 };
static const double FAR_OFF = 20;              /* pixels: what counts at first, so that they are heard */
enum { ROUNDS = 3 };                           /* times that it is told which spots are no part of the room */
static const double AGREES = 2.5, AGREES_SHARE = 0.45, SEEN_SHARE = 0.2;    /* pixels; in so many of 1 of the pictures in which it is found, and it has to be found in so many. A shadow or a dancer does not */
enum { SWEEPS = 8, NEAR_EACH_OTHER = 120 };    /* times that each picture is held to the ones beside it; pixels: spots in one such square count together as one */
enum { ASIDE = 24 };                           /* pictures before and after, two seconds: a camera that trembled away and came back at once did not move, but was found wrongly */
static const double MOST_LOUDER = 3;           /* times that a spot may count more for being one of few on its wall: it may be found wrongly */
enum { ONE_STRETCH = 24 };                     /* pictures, two seconds: stretches that are not sure and lie nearer together are told as one */
static const double NOT_SURE = 0.02;           /* m; the places on the floor are to be right within that. One that trembles by more is left out; one that is not sure otherwise is told, but nothing better is known there */

static struct corner corners[MOST_CORNERS];
struct looked { double (*at)[2]; bool *is; struct place_of_camera place; bool left_out; };    /* one picture */

/* A corner full of lettering counts no more than one with a single spot. And the wall that fills most of the picture counts no more than any other, as it is far away and hardly says where the floor is. */
static void share_out(int count)
{
    int in[HIGH / NEAR_EACH_OTHER + 1][WIDE / NEAR_EACH_OTHER + 1] = { 0 };
    double of[MOST_SURFACES] = { 0 }, all = 0;
    for (int i = 0; i < count; i++) if (corners[i].stays) in[corners[i].y / NEAR_EACH_OTHER][corners[i].x / NEAR_EACH_OTHER]++;
    for (int i = 0; i < count; i++) {
        corners[i].counts = corners[i].stays ? 1.0 / in[corners[i].y / NEAR_EACH_OTHER][corners[i].x / NEAR_EACH_OTHER] : 0;
        of[corners[i].surface] += corners[i].counts;
        all += corners[i].counts;
    }
    int used = 0;
    for (int k = 0; k < MOST_SURFACES; k++) used += of[k] > 0;
    for (int i = 0; i < count; i++) if (corners[i].stays) corners[i].counts *= fmin(all / used / of[corners[i].surface], MOST_LOUDER);
}

static struct spots_found spots_of(const struct looked *l) { return (struct spots_found){ l->at, l->is }; }

static void look_near(const struct room *room, const uint8_t *picture, int count, const double camera[OF_CAMERA], int reach, struct looked *l)
{
    double (*near_by)[2] = room_for(count, sizeof *near_by);
    lies_expected(room, corners, count, camera, near_by);
    int i;
#pragma omp parallel for schedule(dynamic, 8)
    for (i = 0; i < count; i++) l->is[i] = corner_find(&corners[i], picture, near_by[i], reach, l->at[i]);
    free(near_by);
}

static struct looked look_at(const struct room *room, const uint8_t *picture, int count, const double like[OF_CAMERA])
{
    struct looked l = { room_for(count, sizeof *l.at), room_for(count, sizeof *l.is) };
    struct spots_found found = spots_of(&l);
    look_near(room, picture, count, like, REACH, &l);
    lies_find(room, corners, count, &found, like, NULL, FAR_OFF, &l.place);
    return l;
}

/* A spot that seldom lies where the camera's place would have it is no part of the room. */
static void vote(const struct room *room, const struct looked *all, int pictures, int count)
{
    int *seen = room_for(count, sizeof *seen), *agrees = room_for(count, sizeof *agrees);
    double (*at)[2] = room_for(count, sizeof *at);
    for (int p = 0; p < pictures; p++) {
        lies_expected(room, corners, count, all[p].place.is, at);
        for (int i = 0; i < count; i++) if (all[p].is[i]) { seen[i]++; agrees[i] += lies_off(&corners[i], at[i], all[p].at[i]) < AGREES; }
    }
    for (int i = 0; i < count; i++) corners[i].stays = seen[i] >= SEEN_SHARE * pictures && agrees[i] >= AGREES_SHARE * seen[i];
    share_out(count);
    free(seen);
    free(agrees);
    free(at);
}

static void place_all(const struct room *room, struct looked *all, int pictures, int count, bool held)
{
    int p;
    double (*was)[OF_CAMERA] = room_for(pictures, sizeof *was);
    for (p = 0; p < pictures; p++) memcpy(was[p], all[p].place.is, sizeof *was);
#pragma omp parallel for schedule(dynamic, 8)
    for (p = 0; p < pictures; p++) {
        double to[OF_CAMERA], like[OF_CAMERA];
        struct spots_found found = spots_of(&all[p]);
        memcpy(like, was[p], sizeof like);
        for (int n = 0; n < OF_CAMERA; n++) to[n] = (was[max(p - 1, 0)][n] + was[min(p + 1, pictures - 1)][n]) / 2;
        lies_find(room, corners, count, &found, like, held ? to : NULL, AGREES, &all[p].place);
    }
    free(was);
}

/* What lies neither with the pictures before nor with those after, nor between the two, is not sure by that much. A slip goes from the ones to the others, and is. */
static void doubt_what_trembles(struct looked *all, int pictures)
{
    for (int p = 0; p < pictures; p++) {
        double before[ASIDE + 1], after[ASIDE + 1];
        int befores = 0, afters = 0;
        for (int k = 0; k <= ASIDE; k++) {
            if (p - k >= 0) before[befores++] = all[p - k].place.ahead;
            if (p + k < pictures) after[afters++] = all[p + k].place.ahead;
        }
        double a = middle_of(before, befores), b = middle_of(after, afters), is = all[p].place.ahead;
        double trembles = fmax(fmax(is - fmax(a, b), fmin(a, b) - is), 0);
        all[p].left_out = trembles > NOT_SURE || !all[p].place.found;
        all[p].place.unsure = hypot(all[p].place.unsure, trembles);
    }
}

/* ---- The pictures ---- */

static bool read_pictures(const wchar_t *video, const wchar_t *log, double from, bool one, struct program *p, char *why)
{
    wchar_t command[1024], which[64] = L"-frames:v 1";
    if (!one) swprintf_s(which, _countof(which), L"-vf \"select=not(mod(n\\,%d))\" -fps_mode passthrough", EVERY);
    swprintf_s(command, _countof(command), L"ffmpeg -v error -nostdin -threads 4 -ss %.6f -i \"%s\" -an %s -f rawvideo -pix_fmt gray -", from, video, which);
    return program_start(p, command, log, FROM_IT, why);
}
static bool next_picture(struct program *p, uint8_t *picture) { return fread(picture, 1, (size_t)WIDE * HIGH, p->pipe) == (size_t)WIDE * HIGH; }

static struct looked *look_at_all(const struct room *room, const wchar_t *video, const wchar_t *log, int *pictures, int *count, char *why)
{
    struct looked *all = NULL;
    struct program p;
    uint8_t *picture = room_for((size_t)WIDE * HIGH, 1);
    double like[OF_CAMERA] = { 0 };
    bool right = read_pictures(video, log, room->second, true, &p, why);
    if (right) {
        right = next_picture(&p, picture) || refuse(why, "the video has no picture of %d by %d at %.2f s.", WIDE, HIGH, room->second);
        char ended[REASON_ROOM];
        right = program_end(&p, ended) && right;
    }
    *count = right ? corners_pick(picture, room, corners) : 0;
    share_out(*count);
    if (right && *count < 4 * OF_CAMERA) right = refuse(why, "hardly anything of the room can be known again in the picture at %.2f s.", room->second);
    if (right && (right = read_pictures(video, log, 0, false, &p, why)) != false) {
        while (next_picture(&p, picture)) {
            all = more_room(all, *pictures, sizeof *all);
            all[*pictures] = look_at(room, picture, *count, like);
            memcpy(like, all[*pictures].place.is, sizeof like);
            if (++*pictures % 200 == 0) { printf("  %d s looked at\n", *pictures * EVERY / FRAMES_A_SECOND); fflush(stdout); }
        }
        right = program_end(&p, why) && (*pictures > 1 || refuse(why, "the video has hardly any pictures."));
    }
    free(picture);
    if (!right) { free(all); all = NULL; }
    return all;
}

/* ---- What comes out ---- */

static bool write_moves(const wchar_t *into, const struct room *room, const struct looked *all, int pictures, char *why)
{
    FILE *file = _wfopen(into, L"wb");
    if (!file) return refuse(why, "%ls cannot be written.", into);
    fprintf(file, "# How the camera of the rehearsal video moved, measured by build\\tools\\camera.exe by the room alone. Of each line:\n"
                  "#   frame of the video | cm to the right, up and ahead of where camera.json has it | degrees that it is turned about its axes to the right, down and away\n"
                  "#   | how many spots of the room agree | pixels that half of them are off at most | cm by which a place on the floor 3 m ahead may be too near or too far\n"
                  "# Pictures in which it seemed to tremble by more than %.0f cm have no line: the camera went evenly from the line before to the one after.\n", NOT_SURE * 100);
    for (int p = 0; p < pictures; p++) {
        const struct place_of_camera *c = &all[p].place;
        if (all[p].left_out) continue;
        struct camera_line l = lies_line(room, c, p * EVERY);
        fprintf(file, "%5d  %7.3f %7.3f %7.3f  %8.4f %8.4f %8.4f  %4d %5.2f %5.2f\n", l.frame, l.at.x * 100, l.at.y * 100, l.at.z * 100, l.turned.x * DEGREES, l.turned.y * DEGREES, l.turned.z * DEGREES, c->found, c->rest, c->unsure * 100);
    }
    return !fclose(file) || refuse(why, "%ls could not be written whole.", into);
}

static void tell(const struct room *room, const struct looked *all, int pictures, int count)
{
    int stay = 0, from = -1, unsure = 0;
    double fastest = 0, most = 0;
    int slips = 0, last = 0;
    for (int i = 0; i < count; i++) stay += corners[i].stays;
    for (int p = 0; p < pictures; p++) {
        if (all[p].left_out) continue;
        struct vec at = lies_line(room, &all[p].place, 0).at;
        double way = p ? long_is(minus(at, lies_line(room, &all[last].place, 0).at)) / (p > last ? p - last : 1) : 0;
        last = p;
        if (way > fastest) { fastest = way; slips = p; }
        most = fmax(most, long_is(at));
    }
    printf("%d pictures, and %d spots of the room, of %d that were tried\nat most the camera is %.1f cm from where it was measured; fastest it goes at %.2f s, %.1f cm in %.2f s\n",
           pictures, stay, count, most * 100, (double)slips * EVERY / FRAMES_A_SECOND, fastest * 100, (double)EVERY / FRAMES_A_SECOND);
    for (int p = 0, until = 0; p <= pictures; p++) {
        bool is = p < pictures && !(all[p].place.unsure < NOT_SURE);
        unsure += is;
        if (is && from < 0) from = p;
        if (is) until = p;
        if (from < 0 || (p < pictures && p - until <= ONE_STRETCH)) continue;
        printf("  not sure to %.0f cm between %.2f and %.2f s\n", NOT_SURE * 100, (double)from * EVERY / FRAMES_A_SECOND, (double)until * EVERY / FRAMES_A_SECOND);
        from = -1;
    }
    printf("sure to %.0f cm in %.1f of 100 pictures\n", NOT_SURE * 100, 100.0 * (pictures - unsure) / pictures);
}

static bool is_empty(const wchar_t *path)
{
    FILE *file = _wfopen(path, L"rb");
    bool empty = !file || fgetc(file) == EOF;
    if (file) fclose(file);
    return empty;
}

static bool run(const wchar_t *data_said, const wchar_t *dance_said, const wchar_t *into_said, char *why)
{
    static struct room room;
    wchar_t data[MAX_PATH], dance[MAX_PATH], studio[PATH_ROOM], points[PATH_ROOM], into[PATH_ROOM], log[PATH_ROOM], video[PATH_ROOM];
    char because[REASON_ROOM];
    const struct dance_text *text;
    int pictures = 0, count = 0;
    if (!(data_said ? result_path(data_said, data, why) : place_beside(L"data", data, why)) || !(dance_said ? result_path(dance_said, dance, why) : place_of_dance(dance, why))) return false;
    if (!(text = dance_text_open(dance, because))) return refuse(why, "%ls: %s", dance, because);
    if (!text->studio[0] || !text->video) return refuse(why, "the dance's text has no line \"%s\".", text->studio[0] ? "video" : "studio");
    swprintf_s(studio, PATH_ROOM, L"%s\\%s", data, text->studio);
    swprintf_s(video, PATH_ROOM, L"%s\\%s", data, text->video);
    for (wchar_t *c = studio; *c; c++) if (*c == L'/') *c = L'\\';
    const wchar_t *name = wcsrchr(studio, L'\\') + 1, *dot = wcsrchr(name, L'.');
    swprintf_s(points, PATH_ROOM, L"%.*s%s", (int)(name - studio), studio, L"room-points.json");
    if (into_said) wcscpy_s(into, PATH_ROOM, into_said); else swprintf_s(into, PATH_ROOM, L"%.*s-moves.txt", (int)((dot ? dot : studio + wcslen(studio)) - studio), studio);
    if (result_is_there(into)) return refuse(why, "%ls is there already, and nothing is written over. Choose another file by --into.", into);
    swprintf_s(log, PATH_ROOM, L"%s.log", into);
    if (!room_open(studio, points, &room, why)) return false;
    struct looked *all = look_at_all(&room, video, log, &pictures, &count, why);
    if (!all) return false;
    for (int round = 0; round < ROUNDS; round++) { vote(&room, all, pictures, count); place_all(&room, all, pictures, count, false); }
    for (int sweep = 0; sweep < SWEEPS; sweep++) place_all(&room, all, pictures, count, true);
    doubt_what_trembles(all, pictures);
    if (!write_moves(into, &room, all, pictures, why)) return false;
    if (is_empty(log)) _wremove(log);
    else printf("ffmpeg complained about the video: read %ls, and whether all of it was looked at\n", log);
    tell(&room, all, pictures, count);
    printf("It is in %ls\n", into);
    return true;
}

int wmain(int count, wchar_t **word)
{
    const wchar_t *data = NULL, *dance = NULL, *into = NULL;
    char why[REASON_ROOM];
    bool right = true;
    setlocale(LC_CTYPE, ".UTF8");
    for (int i = 1; i < count && right; i++) {
        const wchar_t **option = !wcscmp(word[i], L"--data") ? &data : !wcscmp(word[i], L"--dance") ? &dance : !wcscmp(word[i], L"--into") ? &into : NULL;
        if (option && i + 1 < count) *option = word[++i]; else right = false;
    }
    if (!right) {
        printf("camera [--data <folder>] [--dance <file>] [--into <file>]\nWhat is not said is taken from data\\, and put beside the studio's camera there.\n");
        return 1;
    }
    right = run(data, dance, into, why);
    printf("%s\n", right ? "How the camera moved is measured." : why);
    return !right;
}
