/* test_read.c: has a section of a made-up dance read, with stand-ins for ffmpeg and the two models, and looks at the files that come out.
 * In:     build/tools/read.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "made_up_models.h"

static const wchar_t HERE[] = L"build\\tests\\read";
enum { FIRST = 130, FRAMES = 100 };    /* bar 3, from 2.5 to 3.5 s, and 20 frames on either side */
static int passed, failed;
static char said[65536], notes[65536];

static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; it said:\n%s\nand called:\n%s\n", what, said, notes); }
}

static const wchar_t *at(const wchar_t *name)
{
    static wchar_t paths[4][MAX_PATH];
    static int next;
    wchar_t *path = paths[next++ % 4];
    swprintf_s(path, MAX_PATH, L"%s\\%s", HERE, name);
    return path;
}
static size_t read_file(const wchar_t *name, void *bytes, size_t room)    /* 0 if it is not there */
{
    FILE *file = _wfopen(at(name), L"rb");
    size_t size = file ? fread(bytes, 1, room, file) : 0;
    if (file) fclose(file);
    return size;
}
static void write_text(const wchar_t *name, const char *text)
{
    FILE *file = _wfopen(at(name), L"wb");
    if (file) { fputs(text, file); fclose(file); }
}
static int is_there(const wchar_t *name) { return GetFileAttributesW(at(name)) != INVALID_FILE_ATTRIBUTES; }
static void make(const wchar_t *folder) { CreateDirectoryW(at(folder), NULL); }

/* Only in the test's own folder, and only what a run puts there. */
static void empty(const wchar_t *folder)
{
    wchar_t path[MAX_PATH];
    WIN32_FIND_DATAW found;
    swprintf_s(path, MAX_PATH, L"%s\\*", at(folder));
    HANDLE search = FindFirstFileW(path, &found);
    for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = FindNextFileW(search, &found)) {
        if (!wcscmp(found.cFileName, L".") || !wcscmp(found.cFileName, L"..")) continue;
        swprintf_s(path, MAX_PATH, L"%s\\%s", folder, found.cFileName);
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) empty(path);
        else DeleteFileW(at(path));
    }
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    RemoveDirectoryW(at(folder));
}

static int run(const char *fault, const char *options, const char *section)
{
    char command[2048];
    SetEnvironmentVariableA("MADE_UP_FAULT", fault);
    DeleteFileW(at(L"notes.txt"));
    sprintf_s(command, sizeof command, "\"build\\tools\\read.exe --data %ls\\data --dance %ls\\dance.txt --around 20 %s \"%s\" >%ls\\said.txt 2>&1\"", HERE, HERE, options, section, HERE);
    int code = system(command);
    said[read_file(L"said.txt", said, sizeof said - 1)] = 0;
    notes[read_file(L"notes.txt", notes, sizeof notes - 1)] = 0;
    return code;
}
static int says(const char *words) { return strstr(said, words) != NULL; }
static int calls(const char *word)
{
    int count = 0;
    for (const char *from = notes; (from = strstr(from, word)) != NULL; from++) count++;
    return count;
}

#define READ_INTO L"data\\7_read_again\\Middle"
static const char WHO[] = "# seconds, who, two places\n2.6 Ada 660 400 660 600\n2.600 Bea Two  1060 400 1060 600\n3.4 Ada 660 400 660 600\n";

static void set_up(void)
{
    static const wchar_t *const FOLDERS[] = { L"", L"data", L"data\\1", L"data\\3_measures", L"data\\7_read_again", L"models", L"models\\env", L"models\\env\\Scripts",
                                              L"models\\env-sam3", L"models\\env-sam3\\Scripts", L"bin" };
    static const wchar_t *const PLAYED[] = { L"models\\env\\Scripts\\python.exe", L"models\\env-sam3\\Scripts\\python.exe", L"bin\\ffmpeg.exe" };
    wchar_t own[MAX_PATH], full[MAX_PATH], path[32768], before[32000];
    char models[MAX_PATH * 3];
    for (int i = 0; i < _countof(FOLDERS); i++) make(FOLDERS[i]);
    GetModuleFileNameW(NULL, own, MAX_PATH);
    for (int i = 0; i < _countof(PLAYED); i++) CopyFileW(own, at(PLAYED[i]), FALSE);
    GetFullPathNameW(at(L"models"), MAX_PATH, full, NULL);
    WideCharToMultiByte(CP_UTF8, 0, full, -1, models, sizeof models, NULL, NULL);
    write_text(L"data\\7_read_again\\models.txt", models);
    write_text(L"data\\1\\song.wav", "a song");
    write_text(L"data\\1\\video.mp4", "a video");
    write_text(L"data\\3_measures\\camera.json", "{\n \"focal\": 1000,\n \"middle\": [\n  950,\n  540\n ]\n}");
    write_text(L"data\\7_read_again\\who-is-who.txt", WHO);
    write_text(L"dance.txt", "name Made up\nsong 1/song.wav\nvideo 1/video.mp4\ntempo 240\nbeats 4\nfirst-bar 0.5\nbegins 0\nsection 1-2 open Start\nsection 3-3 open Middle\n"
                             "section 4-6 open Late\nsection 7-9 open After\ndancer Ada\nmark 0 0\nfile a\ndance b\ndancer Bea Two\nmark 1 0\nfile c\ndance d\n");
    GetFullPathNameW(at(L"notes.txt"), MAX_PATH, full, NULL);
    SetEnvironmentVariableW(L"MADE_UP_NOTES", full);
    GetFullPathNameW(at(L"bin"), MAX_PATH, full, NULL);
    GetEnvironmentVariableW(L"PATH", before, _countof(before));
    swprintf_s(path, _countof(path), L"%s;%s", full, before);
    SetEnvironmentVariableW(L"PATH", path);
    empty(READ_INTO);
    empty(L"other");
}

/* A .reading, found its way through here anew. */
struct seen { uint8_t *bytes; size_t size; const char *dancer; int first, frames, joints; const char *names; const float *places, *turns, *ways[3], *points[3]; const uint32_t *doubts; const int32_t *areas; };
static struct seen open_reading(const wchar_t *name)
{
    struct seen s = { malloc(1 << 24) };
    s.size = s.bytes ? read_file(name, s.bytes, 1 << 24) : 0;
    if (s.size < 108 || memcmp(s.bytes, "SUN READ", 8) || *(uint32_t *)(s.bytes + 12) != s.size || *(uint32_t *)(s.bytes + 16) != sum_of(s.bytes + 20, s.size - 20)) { s.size = 0; return s; }
    s.dancer = (const char *)s.bytes + 20;
    const int *numbers = (const int *)(s.bytes + 84);
    s.first = numbers[0], s.frames = numbers[1], s.joints = numbers[2];
    size_t all = (size_t)s.frames * s.joints;
    s.names = (const char *)s.bytes + 108;
    s.places = (const float *)(s.names + s.joints * NAME) + s.joints * 3;
    s.turns = s.places + all * 3;
    s.doubts = (const uint32_t *)(s.turns + all * 4);
    s.areas = (const int32_t *)s.doubts + s.frames;
    const float *next = (const float *)(s.areas + s.frames);
    for (int w = 0; w < 3; w++, next += all * 10) { s.ways[w] = next; s.points[w] = next + all * 7; }
    if ((const uint8_t *)next != s.bytes + s.size) s.size = 0;
    return s;
}

/* How far the joints are from where three ways made one have to put them, in metres; and what the arm's turn is off by. */
static void compare(const struct seen *s, int who, double *place_off, double *turn_off, double *way_off, double *point_off)
{
    *place_off = *turn_off = *way_off = *point_off = 0;
    for (int f = 0; f < s->frames; f++) {
        static double places[3][JOINT_COUNT][3], turns[3][JOINT_COUNT][4];
        double hips[3], sum = 0;
        for (int w = 0; w < 3; w++) pose_of(who, FIRST + f, w, places[w], turns[w]);
        true_hips(who, hips);
        for (int j = 0; j < JOINT_COUNT; j++) {
            size_t here = (size_t)f * JOINT_COUNT + j;
            for (int i = 0; i < 3; i++) {
                double mean = 0;
                for (int w = 0; w < 3; w++) {
                    mean += (places[w][j][i] - places[w][0][i]) / 3;
                    *way_off = max(*way_off, fabs(s->ways[w][here * 3 + i] - places[w][j][i]));
                }
                *place_off = max(*place_off, fabs(s->places[here * 3 + i] - hips[i] * FARTHER[MIRROR] - mean));
            }
            for (int w = 0; w < 3; w++) *point_off = max(*point_off, fabs(s->points[w][here * 3] - MIDDLE_X - FOCAL * places[w][j][0] / places[w][j][2]));
        }
        for (int w = 0; w < 3; w++) sum += 2 * atan2(turns[w][LEFT_FOREARM][2], turns[w][LEFT_FOREARM][3]) / 3;
        const float *t = s->turns + ((size_t)f * JOINT_COUNT + LEFT_FOREARM) * 4;
        int apart = who == ADA && FIRST + f >= APART_FROM && FIRST + f <= APART_TO;
        if (!apart) *turn_off = max(*turn_off, fabs(2 * atan2(t[2], t[3]) - sum));
    }
}

static int doubts_are(const struct seen *s, int kind, int from, int to)    /* in these frames of the video and in no other; -1: in none */
{
    for (int f = 0; f < s->frames; f++) if (!!(s->doubts[f] & kind) != (from >= 0 && s->first + f >= from && s->first + f <= to)) return 0;
    return 1;
}

static void is_right(void)
{
    struct seen a = open_reading(READ_INTO L"\\Ada.reading"), b = open_reading(READ_INTO L"\\Bea Two.reading");
    check(a.size && b.size && !strcmp(a.dancer, "Ada") && !strcmp(b.dancer, "Bea Two"), "there is a whole reading of each dancer, with her name");
    if (!a.size || !b.size) return;
    check(a.first == FIRST && a.frames == FRAMES && b.first == FIRST && b.frames == FRAMES, "it is of the section and 20 frames on either side");
    for (int who = 0; who < 2; who++) {
        double place, turned, way, point;
        compare(who ? &b : &a, who, &place, &turned, &way, &point);
        check(way < 1e-5 && point < 0.01, "each way is kept, and the mirrored one is turned back");
        check(place < 1e-5, "the joints are the mean of the three, and the hips the middle one");
        check(turned < 1e-4, "the turns are the mean of the three");
    }
    check(doubts_are(&a, 4, APART_FROM, APART_TO) && doubts_are(&b, 4, -1, 0), "where the ways do not agree is marked, and only there");
    check(doubts_are(&b, 1, HIDDEN_FROM, HIDDEN_TO) && doubts_are(&a, 1, -1, 0), "where she is hidden is marked, and only there");
    check(a.areas[0] == 60 * 200 && a.areas[FRAMES - 1] == 60 * 200, "somebody who was lost and found again is the same dancer");
    free(a.bytes);
    free(b.bytes);
}

/* A pixel of one of the two kept pictures. */
static const uint8_t *pixel_at(const uint8_t *picture, const double place[3])
{
    int x = (int)(MIDDLE_X + FOCAL * place[0] / place[2] + 0.5), y = (int)(MIDDLE_Y + FOCAL * place[1] / place[2] + 0.5);
    return picture + ((size_t)y * 1920 + x) * 3;
}
static void is_laid_over(void)
{
    uint8_t *pictures = malloc(2 * (size_t)PICTURE);
    size_t size = pictures ? read_file(READ_INTO L"\\over the video.mp4", pictures, 2 * (size_t)PICTURE) : 0;
    check(size == 2 * (size_t)PICTURE && strstr(notes, "over 100"), "every frame is laid over the video");
    if (size == 2 * (size_t)PICTURE) {
        double hips[2][3];
        true_hips(ADA, hips[0]);
        true_hips(BEA, hips[1]);
        const uint8_t *ada = pixel_at(pictures, hips[0]), *bea = pixel_at(pictures, hips[1]), *hidden = pixel_at(pictures + PICTURE, hips[1]);
        check(memcmp(ada, bea, 3) && (ada[0] != ada[1] || ada[1] != ada[2]), "each has a color of her own");
        check(abs(hidden[0] - 128) < abs(bea[0] - 128) && abs(hidden[2] - 128) <= abs(bea[2] - 128), "where the reading is in doubt it is paler");
        double above[3] = { hips[1][0], hips[1][1] - 0.5 - 60 * hips[1][2] / FOCAL, hips[1][2] };    /* the head is half a metre over the hips, and the mark 60 pixels over it */
        const uint8_t *mark = pixel_at(pictures + PICTURE, above), *none = pixel_at(pictures, above);
        check(mark[0] > 200 && mark[1] < 30 && none[0] == 128, "and has a red mark, which is not there otherwise");
        check(pictures[0] == 128 && pictures[PICTURE - 1] == 128, "the rest of the video is as it was");
    }
    free(pictures);
}

static struct seen_task { int frames, mirrored; float lens[4], *boxes; uint8_t *over; } task;
static int open_task(const wchar_t *name, int frame)    /* and what is painted over in that frame */
{
    static uint8_t bytes[1 << 24], over[WIDE * HIGH];
    size_t size = read_file(name, bytes, sizeof bytes), next = 44, filled = 0;
    if (size < 44) return 0;
    memcpy(&task, bytes + 20, 24);
    task.boxes = (float *)(bytes + 44);
    task.over = over;
    next += (size_t)task.frames * 16;
    for (int f = 0; f < frame; f++) next += 4 + 4 * (size_t)*(uint32_t *)(bytes + next);
    uint32_t count = *(uint32_t *)(bytes + next), *lengths = (uint32_t *)(bytes + next + 4);
    for (uint32_t i = 0; i < count && filled + lengths[i] <= sizeof over; filled += lengths[i++]) memset(over + filled, i & 1, lengths[i]);
    return filled == sizeof over;
}
static int over_at(int x, int y) { return task.over[y * WIDE + x]; }
static int box_is(int frame, float left, float top, float right, float bottom)
{
    const float *b = task.boxes + frame * 4;
    return b[0] == left && b[1] == top && b[2] == right && b[3] == bottom;
}

/* Broken off in the middle of the bodies: what GEM-X was given still lies there. */
static void broken_off(void)
{
    static uint8_t before[1 << 24], after_it[1 << 24];
    size_t size = read_file(READ_INTO L"\\Ada.reading", before, sizeof before);
    empty(READ_INTO);
    check(run("pictures broken off", "", "Middle") == 1 && !is_there(READ_INTO L"\\work\\pictures") && says("The reading is not finished."), "pictures that were broken off are not taken for all of them");
    check(run("people cut off", "", "Middle") == 1 && says("it is cut off"), "a file of the people that is cut off is told");
    check(!is_there(READ_INTO L"\\Ada.reading") && !calls("body "), "and nothing is read by it");
    DeleteFileW(at(READ_INTO L"\\work\\people"));
    check(run("bodies broken off", "", "Middle") == 1 && calls("body ") == 2 && !calls("pictures ") && says("not finished"), "it goes on from there; then it is broken off after two of six bodies");
    check(!is_there(READ_INTO L"\\Ada.reading") && !is_there(READ_INTO L"\\over the video.mp4") && !says("The reading is whole."), "and is not taken for finished");

    check(open_task(READ_INTO L"\\work\\0.task", 10) && !task.mirrored && task.lens[0] == 1000 && task.lens[1] == 950 && task.lens[3] == 1, "Ada is read as filmed first");
    check(box_is(10, 600, 300, 720, 700), "the box goes round her");
    check(over_at(530, 250) && over_at(498, 250) && !over_at(497, 250) && over_at(530, 351) && !over_at(530, 352) && !over_at(330, 250) && !over_at(75, 250), "the other dancer is painted over with her edge, and nothing else");
    check(open_task(READ_INTO L"\\work\\1.task", 10) && task.mirrored == 1 && task.lens[1] == 1919 - 950 && box_is(10, 1200, 300, 1320, 700) && over_at(WIDE - 1 - 530, 250) && !over_at(530, 250), "then mirrored, all of it");
    check(open_task(READ_INTO L"\\work\\2.task", 10) && !task.mirrored && task.lens[3] > 1.1f && box_is(10, 600, 300, 720, 700), "then with a wider crop");

    check(run("", "", "Middle") == 0 && calls("body ") == 4 && !calls("people ") && says("The reading is whole."), "the same command reads the four that are left");
    check(read_file(READ_INTO L"\\Ada.reading", after_it, sizeof after_it) == size && !memcmp(before, after_it, size), "and it is the same as if it had not been broken off");
    check(!is_there(READ_INTO L"\\work"), "nothing is left of the way there");
}

static void refuses(const char *options, const char *section, const char *why)
{
    char what[256];
    sprintf_s(what, sizeof what, "it stops, and says: %s", why);
    check(run("", options, section) == 1 && says(why) && !says("The reading is whole."), what);
}
static void with_names(const char *names, const char *why, int asks_the_model)
{
    char into[MAX_PATH];
    empty(L"other");
    sprintf_s(into, sizeof into, "--into %ls", at(L"other"));
    write_text(L"data\\7_read_again\\who-is-who.txt", names);
    refuses(into, "Middle", why);
    check(!calls("people ") == !asks_the_model && !calls("body ") && !is_there(L"other\\Ada.reading"), "and reads nobody");
}

int wmain(int count, wchar_t **words)
{
    int code = play(count, words);
    if (code >= 0) return code;
    set_up();

    check(run("", "", "middle") == 0 && says("The reading is whole."), "a section is read by its name");
    check(calls("people ") == 1 && strstr(notes, "people  50") && calls("body ") == 6 && calls("pictures into files 100") == 1, "SAM 3.1 gets every second picture, and GEM-X each dancer three ways");
    is_right();
    is_laid_over();
    check(!is_there(READ_INTO L"\\work") && !is_there(READ_INTO L"\\somebody-is-reading"), "pictures and what else was needed on the way are gone");
    check(says("Bea Two, 2.933 to 3.050 s, bar 3.2 to 3.3: hidden") && says("Ada, 3.333 to 3.417 s, bar 3.4 to 3.4: unsure"), "each doubt is told with its moment");
    char list[4096] = { 0 };
    read_file(READ_INTO L"\\doubts.txt", list, sizeof list - 1);
    check(strstr(list, "Bea Two, 2.933 to 3.050 s") && strstr(list, "Ada, 3.333 to 3.417 s"), "and stands in the list");
    check(says("2.167 to 3.817 s: somebody without a name, first seen at 149, 499 in the picture"), "somebody without a name is told");

    check(run("", "", "Middle") == 0 && says("it was read already") && !calls("people ") && !calls("body "), "what is read already is not read again");
    DeleteFileW(at(READ_INTO L"\\over the video.mp4"));
    check(run("", "", "Middle") == 0 && calls("over ") == 1 && !calls("body "), "a look over the video that is gone is made again");
    broken_off();

    char into[MAX_PATH];
    sprintf_s(into, sizeof into, "--into %ls", at(READ_INTO));
    refuses(into, "Start", "holds a reading of other frames");
    make(L"other");
    make(L"other\\work");
    write_text(L"other\\work\\mine.txt", "mine");
    char others[MAX_PATH], kept[8] = { 0 };
    sprintf_s(others, sizeof others, "--into %ls", at(L"other"));
    refuses(others, "Middle", "has files of something else in it");
    check(read_file(L"other\\work\\mine.txt", kept, 7) == 4 && !strcmp(kept, "mine"), "and leaves them as they are");
    HANDLE lock = CreateFileW(at(READ_INTO L"\\somebody-is-reading"), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL, CREATE_ALWAYS, FILE_FLAG_DELETE_ON_CLOSE, NULL);
    refuses("", "Middle", "another run is reading into");
    CloseHandle(lock);
    refuses("", "Muddle", "the dance has no section \"Muddle\".");
    refuses("--around 9999", "Middle", "read [--around");
    refuses("", "After", "who-is-who.txt: nobody says who Ada is between");

    with_names("2.6 Ada 660 400 660 600\n", "nobody says who Bea Two is between 2.17 and 3.82 s.", 0);
    with_names("2.6 Ada 660 400 660 600\n2.6 Cora 1060 400 1060 600\n", "line 2: the dance has no dancer \"Cora\".", 0);
    with_names("2.6 Ada 660 400 660\n", "line 1 needs a second of the song, a name, and two places", 0);
    with_names("2.6 Ada 660 400 660 600\n2.6 Bea Two 1500 400 1500 600\n", "nobody was found where who-is-who.txt has Bea Two at 2.60 s.", 1);
    with_names("2.6 Ada 660 400 660 600\n2.6 Bea Two 1060 400 1060 600\n3.0 Bea Two 660 400 660 600\n", "one and the same person is Bea Two at 3.00 s and Ada at another moment", 1);
    with_names("2.6 Ada 660 400 1060 600\n2.6 Bea Two 1060 400 1060 600\n", "two people were found where who-is-who.txt has Ada at 2.60 s.", 1);

    /* The strangers' reflection has a name now, and Ada is lost for good at 190. */
    empty(L"other");
    write_text(L"data\\7_read_again\\who-is-who.txt", "2.6 Ada 660 400 660 600\n2.6 Bea Two 1060 400 1060 600\n2.6 nobody 150 400 150 600\n");
    sprintf_s(into, sizeof into, "--into %ls", at(L"other"));
    check(run("", into, "Middle") == 0 && says("3.167 to 3.817 s: somebody without a name, first seen at 659, 499") && !says("2.167 to 3.817 s: some"), "a reflection may be named so; a dancer who was lost is told instead");
    check(says("Ada, 3.167 to 3.817 s, bar 3.3 to 4.2: not found"), "and she is not found from there on");
    empty(L"other");
    write_text(L"data\\7_read_again\\who-is-who.txt", WHO);
    check(run("turns that do not fit", into, "Middle") == 1 && says("its turns do not lead to its joints: LeftHand is off by 50.0 mm"), "a body whose turns and joints do not fit is refused");

    empty(L"other");
    write_text(L"data\\7_read_again\\who-is-who.txt", "6.6 Ada 660 400 660 600\n6.6 Bea Two 1060 400 1060 600\n");
    refuses(into, "After", "the video has only 30 frames there, and 32 are needed.");    /* bars 7 to 9 begin at 6.5 s, and the video ends at 6.67 */
    empty(L"other");
    write_text(L"data\\7_read_again\\who-is-who.txt", "4 Ada 660 400 660 600\n4 Bea Two 1060 400 1060 600\n");
    check(run("", into, "Late") == 0 && calls("pictures into files 220") && says("The video has only 210 of these 220 frames"), "a section at the end of the video is read as far as the video goes");
    struct seen late = open_reading(L"other\\Ada.reading");
    check(late.size && late.first == 190 && late.frames == VIDEO_FRAMES - 190, "and the reading says how far that is");
    free(late.bytes);
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
