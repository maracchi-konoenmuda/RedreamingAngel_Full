/* test_make_maps.c: has maps of made-up dancers made, with a stand-in for the model's Python, and looks at which frames and cuts the model is asked for, and at how it goes on after a stop.
 * In:     build/tools/maps.exe. The test copies its own program to where maps.exe looks for that Python, and the copy knows by its name whom it plays
 * Out:    what was wrong; ends with 1 if anything was */
#include "made_up_outlines.h"

static const wchar_t HERE[] = L"build\\tests\\make_maps";
#define HERE_NARROW "build\\tests\\make_maps"
enum { MAPS = 80, FIRST = 100, MOVED_FROM = 40, LAST = FIRST + 2 * (MAPS - 1) };    /* the dancers stand at the left in the first 40 maps, and then at the right */
enum { CARD_FULL = 3 };

static int passed, failed;
static char said[8192];
static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; it said:\n%s\n", what, said); }
}

/* ---- The model's part ---- */

struct cut { int frame, left, top, wide, high; };
static uint8_t list[1 << 17];                                /* the whole song has 5723 maps of 20 bytes */
static int read_list(const wchar_t *path, int *kind, const struct cut **cuts)    /* how many; -1 if it is none */
{
    FILE *file = _wfopen(path, L"rb");
    const size_t size = file ? fread(list, 1, sizeof list, file) : 0;
    if (file) fclose(file);
    if (size < 28 || memcmp(list, "SUN MAPS", 8) || *(uint32_t *)(list + 12) != size || made_up_checksum(list + 20, size - 20) != *(uint32_t *)(list + 16)) return -1;
    *kind = *(int *)(list + 20);
    *cuts = (const struct cut *)(list + 28);
    return *(int *)(list + 24);
}
/* It "draws" by an empty file for each map; MADE_UP_STOP says after how many it finds the card too full. */
static int play(wchar_t **words)
{
    const struct cut *cuts;
    wchar_t path[MAX_PATH], most[16] = L"1000000";
    int kind, count = read_list(words[4], &kind, &cuts);
    if (count < 0 || !wcsstr(words[1], L"src\\1_maps\\maps.py") || !wcsstr(words[3], L"data\\video.mp4") || wcschr(words[3], L':') == NULL) return 9;
    CopyFileW(words[4], L"build\\tests\\make_maps\\seen.list", FALSE);
    GetEnvironmentVariableW(L"MADE_UP_STOP", most, _countof(most));
    swprintf_s(path, MAX_PATH, L"%s\\%s", words[5], kind ? L"facing" : L"depth");
    CreateDirectoryW(path, NULL);
    for (int i = 0; i < count; i++) {
        if (i == _wtoi(most)) { printf("STOPPED: too full\n"); return CARD_FULL; }
        swprintf_s(path, MAX_PATH, L"%s\\%05d.png", kind ? L"facing" : L"depth", cuts[i].frame);
        write_file(words[5], path, "", 0);
    }
    return 0;
}

/* ---- What it is given ---- */

static void write_words(const wchar_t *folder, const wchar_t *name, const char *words) { write_file(folder, name, words, strlen(words)); }
static void set_up(void)
{
    static const wchar_t *const FOLDERS[] = { L"build\\tests", L"build\\tests\\make_maps", L"build\\tests\\make_maps\\data", L"build\\tests\\make_maps\\outlines", L"build\\tests\\make_maps\\model", L"build\\tests\\make_maps\\model\\env", L"build\\tests\\make_maps\\model\\env\\Scripts" };
    wchar_t own[MAX_PATH];
    system("rmdir /s /q " HERE_NARROW " 2>NUL");
    for (int i = 0; i < _countof(FOLDERS); i++) CreateDirectoryW(FOLDERS[i], NULL);
    GetModuleFileNameW(NULL, own, MAX_PATH);
    CopyFileW(own, L"build\\tests\\make_maps\\model\\env\\Scripts\\python.exe", FALSE);
    write_words(L"build\\tests\\make_maps\\data", L"video.mp4", "a video");
    write_words(HERE, L"dance.txt", "name Made up\nsong song.wav\nvideo video.mp4\ntempo 240\nbeats 4\nfirst-bar 0.5\nbegins 0\nsection 1-9 open All\ndancer Ada\nmark 0 0\nfile a\ndance b\n");
    for (int f = 0; f < MAPS; f += IN_A_FILE) {
        struct block at[IN_A_FILE][3] = { 0 };
        for (int i = 0; i < IN_A_FILE; i++) {
            const int from = f + i < MOVED_FROM ? 32 : 160;
            if (f + i == 5) continue;                        /* a black picture has nobody */
            at[i][0] = (struct block){ from, 64, from + 16, 192 };
            at[i][1] = (struct block){ from + 40, 80, from + 64, 208 };
        }
        write_outlines_of(L"build\\tests\\make_maps\\outlines", FIRST + 2 * f, IN_A_FILE, at);
    }
}

static int run(const char *command)
{
    char whole[1024];
    sprintf_s(whole, sizeof whole, "\"build\\tools\\maps.exe %s >" HERE_NARROW "\\said.txt 2>&1\"", command);
    DeleteFileA(HERE_NARROW "\\seen.list");
    const int code = system(whole);
    FILE *file = fopen(HERE_NARROW "\\said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}
#define WITH " --data " HERE_NARROW "\\data --dance " HERE_NARROW "\\dance.txt --model " HERE_NARROW "\\model --outlines " HERE_NARROW "\\outlines --into " HERE_NARROW "\\out"
static int is_there(const char *name) { return GetFileAttributesA(name) != INVALID_FILE_ATTRIBUTES; }

int wmain(int count, wchar_t **words)
{
    const struct cut *cuts = NULL;
    int kind = -1, right = 1, asked;
    const wchar_t *own = wcsrchr(words[0], L'\\');
    if (!_wcsicmp(own ? own + 1 : words[0], L"python.exe")) return count == 6 ? play(words) : 8;
    set_up();

    check(run("facing" WITH " 100-258") == 0, "facing maps are made");
    asked = read_list(L"build\\tests\\make_maps\\seen.list", &kind, &cuts);
    for (int i = 0; i < asked; i++) right &= cuts[i].frame == FIRST + 2 * i;
    check(asked == MAPS && kind == 1 && right, "the model is asked for every second frame, one after another");
    /* By hand: at the left the dancers are from x 240 + 32 * 5.625 = 420 to 240 + 96 * 5.625 = 780 and from y 40 + 64 * 4 = 296 to 40 + 208 * 4 = 872. With 32 on each side that is 424 by 640, and in multiples of 16 432 by 640. */
    check(asked == MAPS && cuts[0].left == 384 && cuts[0].top == 264 && cuts[0].wide == 432 && cuts[0].high == 640, "a cut holds all dancers, with some room round them");
    check(asked == MAPS && !memcmp(&cuts[0].left, &cuts[39].left, 16) && !memcmp(&cuts[0].left, &cuts[5].left, 16), "it is held still while they stay, also where nobody is seen for a moment");
    check(asked == MAPS && cuts[40].left == 384 + 720 && cuts[40].wide == 432 && !memcmp(&cuts[40].left, &cuts[79].left, 16), "and goes along when they have gone elsewhere");

    check(run("facing" WITH " 100-258") == 0 && !is_there(HERE_NARROW "\\seen.list") && strstr(said, "there already"), "what is there is not made again");

    SetEnvironmentVariableW(L"MADE_UP_STOP", L"50");
    check(run("depth" WITH " 100-258") == 1 && strstr(said, "too full") && strstr(said, "goes on from there"), "when the graphics card is too full it says so, and that nothing is lost");
    asked = read_list(L"build\\tests\\make_maps\\seen.list", &kind, &cuts);
    check(asked == MAPS && kind == 0 && cuts[0].frame == 100 && cuts[1].frame == 104 && cuts[39].frame == 256 && cuts[40].frame == 102, "of the depth maps every second one comes first, and then those between");
    SetEnvironmentVariableW(L"MADE_UP_STOP", NULL);
    check(run("depth" WITH " 100-258") == 0, "the same command goes on");
    asked = read_list(L"build\\tests\\make_maps\\seen.list", &kind, &cuts);
    check(asked == 30 && cuts[0].frame == 142 && cuts[0].left == 384 + (142 >= FIRST + 2 * MOVED_FROM ? 720 : 0), "where it was, with the same cuts");

    check(run("depth" WITH "\\two --only 110,200 100-258") == 0, "for a trial some frames can be named");
    asked = read_list(L"build\\tests\\make_maps\\seen.list", &kind, &cuts);
    check(asked == 2 && cuts[0].frame == 200 && cuts[1].frame == 110 && cuts[0].left == 384 + 720, "and these get the cuts that they have among all");

    check(run("depth" WITH " 100-300") == 1 && strstr(said, "frame 260"), "a frame without an outline is named");
    check(run("depth --outlines x --into y 100-300") == 1 && strstr(said, "--model"), "without a model it says how it is called");
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
