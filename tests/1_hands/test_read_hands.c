/* test_read_hands.c: has the hands of made-up dancers read, with a stand-in for WiLoR's Python, and looks at what the model is shown and at the file that comes out.
 * In:     build/tools/hands.exe. The test copies its own program to where hands.exe looks for that Python, and the copy knows by its name whom it plays
 * Out:    what was wrong; ends with 1 if anything was */
#include "../5_play/made_up_bytes.h"
#include <math.h>

static const wchar_t HERE[] = L"build\\tests\\read_hands";
#define HERE_NARROW "build\\tests\\read_hands"
enum { DANCERS = 2, FIRST = 110, FRAMES = 24, READ_FROM = 60, READ_COUNT = 110, NAME = 64, JOINTS = 21, SIZES = 3 };    /* the bodies are read from frame 60 to 169, the last 30 of which are only for frames of their own line */
static const float FOCAL = 1000, MIDDLE_X = 950, MIDDLE_Y = 540;
static const char *const NAMES[DANCERS] = { "Ada", "Bea Two" };
static const char *const BODY[] = { "Hips", "Spine1", "Spine2", "Chest", "LeftShoulder", "LeftArm", "LeftForeArm", "LeftHand", "LeftHandMiddle1", "RightShoulder", "RightArm", "RightForeArm", "RightHand", "RightHandMiddle1" };
enum { LEFT_WRIST = 7, RIGHT_WRIST = 12, BODY_JOINTS = 14 };

static int passed, failed;
static char said[8192];
static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; it said:\n%s\n", what, said); }
}

/* ---- WiLoR's part ---- */

/* What it answers for a cut-out: a hand whose joints say which cut-out it was. In front of it, as the model has it: the wrist is not at 0. */
static void answer(int cut, float to[JOINTS][3])
{
    for (int j = 0; j < JOINTS; j++) to[j][0] = 0.1f + 0.01f * j, to[j][1] = 0.2f - 0.005f * j, to[j][2] = 0.5f + 0.0001f * (cut % 100) * j;
}
static uint8_t cuts_file[1 << 20], made[1 << 22];
static int play(wchar_t **words)
{
    FILE *in = _wfopen(words[4], L"rb");
    size_t size = in ? fread(cuts_file, 1, sizeof cuts_file, in) : 0;
    if (in) fclose(in);
    if (size < 32 || memcmp(cuts_file, "SUN CUTS", 8) || made_up_checksum(cuts_file + 20, size - 20) != *(uint32_t *)(cuts_file + 16)) return 8;
    write_file(HERE, L"seen.cuts", cuts_file, size);
    if (GetEnvironmentVariableW(L"MADE_UP_FAULT", NULL, 0)) { fprintf(stderr, "no card is there\n"); return 3; }
    const int count = *(int *)(cuts_file + 28);
    static float to[JOINTS][3];
    memcpy(made + 20, &count, sizeof count);
    size = 24;
    for (int i = 0; i < count; i++) { answer(i, to); memcpy(made + size, to, sizeof to); size += sizeof to; }
    const uint32_t head[3] = { 1, (uint32_t)size, made_up_checksum(made + 20, size - 20) };
    memcpy(made, "SUN CUTR", 8);
    memcpy(made + 8, head, sizeof head);
    FILE *out = _wfopen(words[5], L"wb");
    if (!out || fwrite(made, 1, size, out) != size || fclose(out)) return 9;
    return 0;
}

/* ---- What it is given ---- */

static void hand_is(int who, int right, int frame, int root, float to[3])    /* where a wrist or the root of the middle finger is, m */
{
    to[0] = (who ? 0.8f : -0.6f) + (right ? -0.3f : 0.3f) + 0.001f * frame;
    to[1] = -0.2f + (root ? 0.1f : 0);
    to[2] = who ? 5.0f : 4.0f;
}
static void write_body(int who)
{
    static float places[READ_COUNT][BODY_JOINTS][3], turns[READ_COUNT][BODY_JOINTS][4], still[BODY_JOINTS][3];
    static uint8_t rest[READ_COUNT * BODY_JOINTS * 12];
    char names[BODY_JOINTS][NAME] = { 0 }, dancer[NAME] = { 0 };
    const int numbers[3] = { READ_FROM, READ_COUNT, BODY_JOINTS };
    const float lens[3] = { FOCAL, MIDDLE_X, MIDDLE_Y };
    strcpy_s(dancer, NAME, NAMES[who]);
    for (int j = 0; j < BODY_JOINTS; j++) strcpy_s(names[j], NAME, BODY[j]);
    for (int i = 0; i < READ_COUNT; i++) for (int j = 0; j < BODY_JOINTS; j++) {
        turns[i][j][3] = 1;
        for (int right = 0, wrist = LEFT_WRIST; right < 2; right++, wrist = RIGHT_WRIST) if (j == wrist || j == wrist + 1) hand_is(who, right, READ_FROM + i, j - wrist, places[i][j]);
    }
    size_t size = 20;
#define PUT(what) (memcpy(made + size, what, sizeof what), size += sizeof what)
    PUT(dancer), PUT(numbers), PUT(lens), PUT(names), PUT(still), PUT(places), PUT(turns);
    memset(made + size, 0, READ_COUNT * 8), size += READ_COUNT * 8;    /* doubts, and pixels */
    for (int way = 0; way < 3; way++) PUT(places), PUT(turns), PUT(rest);
    const uint32_t head[3] = { 1, (uint32_t)size, made_up_checksum(made + 20, size - 20) };
    memcpy(made, "SUN READ", 8);
    memcpy(made + 8, head, sizeof head);
    wchar_t name[NAME + 16];
    swprintf_s(name, NAME + 16, L"%hs.reading", NAMES[who]);
    write_file(L"build\\tests\\read_hands\\data\\bodies", name, made, size);
}

static void write_words(const wchar_t *folder, const wchar_t *name, const char *words) { write_file(folder, name, words, strlen(words)); }
static void set_up(void)
{
    static const wchar_t *const FOLDERS[] = { L"build\\tests", L"build\\tests\\read_hands", L"build\\tests\\read_hands\\data", L"build\\tests\\read_hands\\data\\bodies", L"build\\tests\\read_hands\\data\\7_read_again", L"build\\tests\\read_hands\\data\\model",
                                              L"build\\tests\\read_hands\\data\\model\\env", L"build\\tests\\read_hands\\data\\model\\env\\Scripts" };
    wchar_t own[MAX_PATH];
    for (int i = 0; i < _countof(FOLDERS); i++) CreateDirectoryW(FOLDERS[i], NULL);
    GetModuleFileNameW(NULL, own, MAX_PATH);
    CopyFileW(own, L"build\\tests\\read_hands\\data\\model\\env\\Scripts\\python.exe", FALSE);
    write_words(L"build\\tests\\read_hands\\data", L"video.mp4", "a video");
    write_words(L"build\\tests\\read_hands\\data\\7_read_again", L"hands-model.txt", "model\n");
    write_words(HERE, L"dance.txt", "name Made up\nsong song.wav\nvideo video.mp4\ntempo 240\nbeats 4\nfirst-bar 0.5\nbegins 0\nsection 1-9 open All\nreading 90-125 1 bodies dancers.outlines\n"
                                    "dancer Ada\nmark 0 0\nfile a\ndance b\ndancer Bea Two\nmark 1 0\nfile c\ndance d\n");
    for (int who = 0; who < DANCERS; who++) write_body(who);
}

static int run(const char *frames, const char *into)
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"build\\tools\\hands.exe --data " HERE_NARROW "\\data --dance " HERE_NARROW "\\dance.txt --into " HERE_NARROW "\\%s %s >" HERE_NARROW "\\said.txt 2>&1\"", into, frames);
    const int code = system(command);
    FILE *file = fopen(HERE_NARROW "\\said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}
static size_t read_whole(const char *name, uint8_t *to, size_t room)
{
    FILE *file = fopen(name, "rb");
    const size_t size = file ? fread(to, 1, room, file) : 0;
    if (file) fclose(file);
    return size;
}
static int is_there(const char *name) { return GetFileAttributesA(name) != INVALID_FILE_ATTRIBUTES; }

/* ---- What has to come out ---- */

struct cut { int frame, is_left; float x, y, wide; };
static void is_shown_the_hands(void)
{
    const size_t size = read_whole(HERE_NARROW "\\seen.cuts", cuts_file, sizeof cuts_file);
    const int *numbers = (const int *)(cuts_file + 20);
    const struct cut *cuts = (const struct cut *)(cuts_file + 32);
    const int expected = DANCERS * 2 * (FRAMES + 2 * (FRAMES / 4));
    check(size == 32 + expected * sizeof *cuts && numbers[0] == FIRST && numbers[1] == FRAMES && numbers[2] == expected, "each hand is cut out once in each frame, and in every fourth in three sizes");
    float wrist[3], root[3];
    hand_is(1, 0, FIRST + 1, 0, wrist);
    hand_is(1, 0, FIRST + 1, 1, root);
    const double y = root[1] + 0.45 * (root[1] - wrist[1]), to_x = root[0] / root[2] * FOCAL + MIDDLE_X, to_y = y / root[2] * FOCAL + MIDDLE_Y;
    int found = 0;
    for (int i = 0; i < numbers[2]; i++) found += cuts[i].frame == 1 && cuts[i].is_left == 1 && fabs(cuts[i].x - to_x) < 0.01 && fabs(cuts[i].y - to_y) < 0.01 && fabs(cuts[i].wide - 2.5 * 0.18 * FOCAL / 5) < 0.01;
    check(found == 1, "round the middle of the hand as it was read with the body, two and a half hands wide");
}

static void hands_are_right(void)
{
    static uint8_t file[1 << 22];
    const size_t size = read_whole(HERE_NARROW "\\out.hands", file, sizeof file), head = 20 + 12 + 12 + DANCERS * NAME, one = JOINTS * 3 * sizeof(float);
    check(size == head + DANCERS * 2 * FRAMES * SIZES * one && !memcmp(file, "SUN HAND", 8) && *(uint32_t *)(file + 16) == made_up_checksum(file + 20, size - 20) && !strcmp((char *)file + 44 + NAME, NAMES[1]), "a file with all hands of all dancers comes out");
    if (size != head + DANCERS * 2 * FRAMES * SIZES * one) return;
    const struct cut *cuts = (const struct cut *)(cuts_file + 32);
    double most = 0;
    int cut = 0, gaps = 0;
    for (int f = 0; f < FRAMES; f++) for (int who = 0; who < DANCERS; who++) for (int right = 0; right < 2; right++) for (int s = 0; s < SIZES; s++) {
        const float (*is)[3] = (const float (*)[3])(file + head + (((size_t)who * 2 + right) * FRAMES + f) * SIZES * one + s * one);
        if (s != 1 && f % 4) { gaps += isnan(is[0][0]) && isnan(is[20][2]); continue; }
        float raw[JOINTS][3];
        answer(cut, raw);
        double sight[3] = { (cuts[cut].x - MIDDLE_X) / FOCAL, (cuts[cut].y - MIDDLE_Y) / FOCAL, 1 }, length = sqrt(sight[0] * sight[0] + sight[1] * sight[1] + 1), ahead = 0, was_ahead = raw[20][2] - raw[0][2], long_is = 0, was_long = 0;
        for (int i = 0; i < 3; i++) { ahead += (is[20][i] - is[0][i]) * sight[i] / length; long_is += is[20][i] * is[20][i]; was_long += (raw[20][i] - raw[0][i]) * (raw[20][i] - raw[0][i]); most = fmax(most, fabs(is[0][i])); }
        most = fmax(most, fmax(fabs(ahead - was_ahead), fabs(sqrt(long_is) - sqrt(was_long))));    /* as far away along the line of sight as the model had it straight ahead */
        if ((is[20][0] < 0) == right) most = 1;      /* a left hand was shown mirrored, and is turned back */
        cut++;
    }
    if (most > 1e-5) printf("  %.6f m from it\n", most);
    check(most <= 1e-5, "each joint counts from the wrist, seen along the line of sight to that hand, and a left hand is a left one again");
    check(gaps == DANCERS * 2 * (FRAMES - FRAMES / 4) * 2, "and what was not read is no number");
}

int wmain(int count, wchar_t **words)
{
    wchar_t own[MAX_PATH];
    GetModuleFileNameW(NULL, own, MAX_PATH);
    if (!_wcsicmp(wcsrchr(own, L'\\') + 1, L"python.exe")) return count == 6 ? play(words) : 8;
    set_up();
    DeleteFileA(HERE_NARROW "\\out.hands");
    check(run("110-133", "out.hands") == 0 && strstr(said, "The hands are read"), "hands are read, also in frames beside the lines of the readings");
    is_shown_the_hands();
    hands_are_right();
    check(!is_there(HERE_NARROW "\\out.hands.cuts") && !is_there(HERE_NARROW "\\out.hands.read") && !is_there(HERE_NARROW "\\out.hands.log"), "nothing is left of the way there");
    check(run("110-133", "out.hands") == 1 && strstr(said, "is there already"), "and nothing is written over");
    check(run("400-420", "none.hands") == 1 && strstr(said, "read them first") && !is_there(HERE_NARROW "\\none.hands"), "where no body was read nobody knows where the hands are");
    SetEnvironmentVariableA("MADE_UP_FAULT", "yes");
    check(run("110-133", "none.hands") == 1 && !is_there(HERE_NARROW "\\none.hands"), "if the model fails nothing comes out");
    char log[256] = { 0 };
    read_whole(HERE_NARROW "\\none.hands.log", (uint8_t *)log, sizeof log - 1);
    check(strstr(log, "no card is there") != NULL, "and what it said is kept");
    DeleteFileA(HERE_NARROW "\\none.hands.log");
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
