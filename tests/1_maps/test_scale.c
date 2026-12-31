/* test_scale.c: puts made-up depth maps of a made-up room on one scale, each of which has a scale and shift of its own, and looks whether every distance comes out right.
 * In:     build/tools/maps.exe
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#include "made_up_maps.h"
#include "made_up_outlines.h"

static const wchar_t HERE[] = L"build\\tests\\scale_maps";
#define HERE_NARROW "build\\tests\\scale_maps"
enum { MAPS = 40, SPOT = 8, WIDE = 1920, TALL = 1080, SPOILT = 10, SLIPS_AT = 20 };    /* SPOILT: a map that shows nothing of the room. Before the map SLIPS_AT the camera sinks */
static const double FLOOR_LENS = 1000, HIGH_UP = 1, SUNK = 0.08, WALL = 4, LARGER = 1.25;    /* pixels; m: how high the camera is, by how much less then, how far the back wall is; metres of the stage in one of the studio */

static int passed, wrong;
static char said[8192];
static void check(int right, const char *what)
{
    if (right) passed++;
    else { wrong++; printf("FAILED: %s; it said:\n%s\n", what, said); }
}

/* ---- The room, seen by a camera that looks straight ahead: the floor below, and behind it a wall ---- */

static double away_at(int map, int y)    /* m of the stage, at any x */
{
    const double high = HIGH_UP - (map >= SLIPS_AT ? SUNK : 0), floor_is = y > TALL / 2 ? FLOOR_LENS * high / (y - TALL / 2) : 1e9;
    return LARGER * min(floor_is, WALL);
}
static double own_a(int map) { return 0.45 + 0.05 * sin(map); }
static double own_b(int map) { return 1.3 + 0.05 * cos(2 * map); }
static struct block dancer(int map, int who)    /* three who go to and fro, so wide that a fifth of the floor is seen between them */
{
    const int left = 8 + 78 * who + map % 7;
    return (struct block){ left, 60, left + 60, 252 };
}
static bool is_dancer(int map, int x, int y)
{
    for (int who = 0; who < 3; who++) {
        const struct block b = dancer(map, who);
        const double u = (x - 240) * 256 / 1440., v = (y - 40) * 256 / 1024.;
        if (u >= b.left && u < b.right && v >= b.top && v < b.bottom) return true;
    }
    return false;
}
static uint16_t stored(double v) { return (uint16_t)(1 + 65534 * (min(max(v, -1), 1) + 1.5) / 3 + 0.5); }

static void draw(int map)
{
    static uint16_t depth[TALL][WIDE];
    wchar_t path[MAX_PATH];
    for (int y = 0; y < TALL; y++) for (int x = 0; x < WIDE; x++) {
        const int at_x = x / SPOT * SPOT + SPOT / 2, at_y = y / SPOT * SPOT + SPOT / 2;    /* a square is as its middle: that is quick to pack */
        double v = (log(is_dancer(map, at_x, at_y) ? 2.4 + 0.02 * (map % 5) : away_at(map, at_y)) - own_b(map)) / own_a(map);
        if (at_y < 240) v = 1;                               /* the ceiling is beyond the end of the range */
        if (map == SPOILT) v = sin(at_x * 12.9898 + at_y * 78.233);    /* nothing that hangs together */
        depth[y][x] = x >= 320 && x < 1600 && y >= 160 && y < 1040 ? stored(v) : 0;
    }
    swprintf_s(path, MAX_PATH, L"%s\\depth\\%05d.png", HERE, 100 + 2 * map);
    write_depth(path, &depth[0][0], WIDE, TALL);
}

static void write_words(const wchar_t *folder, const wchar_t *name, const char *words) { write_file(folder, name, words, strlen(words)); }
static void set_up(void)
{
    static const wchar_t *const FOLDERS[] = { L"build\\tests", L"build\\tests\\scale_maps", L"build\\tests\\scale_maps\\data", L"build\\tests\\scale_maps\\depth", L"build\\tests\\scale_maps\\outlines" };
    system("rmdir /s /q " HERE_NARROW " 2>NUL");
    for (int i = 0; i < _countof(FOLDERS); i++) CreateDirectoryW(FOLDERS[i], NULL);
    write_words(HERE, L"dance.txt", "name Made up\nsong song.wav\nvideo video.mp4\ntempo 240\nbeats 4\nfirst-bar 0.5\nbegins 0\nsection 1-9 open All\nstudio camera.json\nstudio-floor 1.25 0.5 3\ndancer Ada\nmark 0 0\nfile a\ndance b\n");
    write_words(L"build\\tests\\scale_maps\\data", L"camera.json", "{\"size\": [1920, 1080], \"focal\": 1000, \"middle\": [960, 540], \"height\": 1, \"pitch\": 0, \"roll\": 0}");
    write_words(L"build\\tests\\scale_maps\\data", L"room-points.json", "{\"second\": 1, \"walls\": {\"back\": [[100, 790], [1900, 790]]}}");    /* 540 + 1000 / 4 */
    write_words(L"build\\tests\\scale_maps\\data", L"camera-moves.txt", "# to the right, up, ahead\n0 0 0 0 0 0 0\n137 0 0 0 0 0 0\n141 0 -8 0 0 0 0\n300 0 -8 0 0 0 0\n");
    for (int map = 0; map < MAPS; map++) draw(map);
    for (int from = 0; from < MAPS; from += IN_A_FILE) {
        struct block at[IN_A_FILE][3];
        for (int i = 0; i < IN_A_FILE; i++) for (int who = 0; who < 3; who++) at[i][who] = dancer(from + i, who);
        write_outlines_of(L"build\\tests\\scale_maps\\outlines", 100 + 2 * from, IN_A_FILE, at);
    }
}

static int run(const char *into, const char *frames)
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"build\\tools\\maps.exe scale --data " HERE_NARROW "\\data --dance " HERE_NARROW "\\dance.txt --depth " HERE_NARROW "\\depth --outlines " HERE_NARROW "\\outlines --into " HERE_NARROW "\\%s %s >" HERE_NARROW "\\said.txt 2>&1\"", into, frames);
    const int code = system(command);
    FILE *file = fopen(HERE_NARROW "\\said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}

/* A row of the file that came out: its numbers stand as they are behind its name and the 128 bytes of its head. */
static uint8_t all_of[1 << 16];
static size_t size_of_all;
static bool says_length(const uint8_t *head)                 /* whoever reads it goes by this */
{
    char words[119] = "";
    memcpy(words, head, sizeof words - 1);
    return strstr(words, "'shape': (40,)") != NULL;
}
static const void *row_called(const char *name)
{
    const size_t length = strlen(name);
    for (size_t i = 30; i + length + 128 + MAPS * 8 <= size_of_all; i++) if (!memcmp(all_of + i, name, length) && !memcmp(all_of + i + length, "\x93NUMPY", 6) && !memcmp(all_of + i - 30, "PK\3\4", 4)) return says_length(all_of + i + length + 10) ? all_of + i + length + 128 : NULL;
    return NULL;
}

int main(void)
{
    if (FAILED(CoInitializeEx(NULL, COINIT_MULTITHREADED))) return 1;
    set_up();
    check(run("level.npz", "100-178") == 0, "the maps are put on one scale");
    check(strstr(said, "slipped before frame 140") != NULL, "it finds where the camera slipped");
    FILE *file = fopen(HERE_NARROW "\\level.npz", "rb");
    size_of_all = file ? fread(all_of, 1, sizeof all_of, file) : 0;
    if (file) fclose(file);
    const int64_t *frames = row_called("frames.npy");
    const double *a = row_called("a.npy"), *b = row_called("b.npy"), *off = row_called("off.npy");
    check(frames && a && b && off && frames[0] == 100 && frames[MAPS - 1] == 178, "a line for each map comes out");
    if (frames && a && b && off) {
        double most = 0, most_off = 0;
        int worst = -1;
        for (int i = 0; i < MAPS; i++) for (double v = -0.7; v < 0.8; v += 0.7) {
            const double is = 100 * fabs(exp((a[i] - own_a(i)) * v + b[i] - own_b(i)) - 1);
            if (i != SPOILT && is > most) most = is, worst = i;
            if (i != SPOILT) most_off = max(most_off, off[i]);
        }
        sprintf_s(said, sizeof said, "off by %.3f %% at worst, in map %d; the room by %.4f\n", most, worst, most_off);
        check(most < 0.1, "every distance is right to a thousandth, though the dancers hide most of the floor, before the slip and after it");
        check(most_off < 0.002 && off[SPOILT] == 1, "and a map that shows no room is told apart from all others");
    }
    check(run("level.npz", "100-178") == 1 && strstr(said, "nothing is written over"), "nothing is written over");
    check(run("other.npz", "100-180") == 1 && strstr(said, "frame 180"), "a frame without an outline is named");
    DeleteFileA(HERE_NARROW "\\depth\\00120.png");
    check(run("other.npz", "100-178") == 1 && strstr(said, "00120.png"), "and so is a map that is not there");
    printf("%d passed, %d failed\n", passed, wrong);
    return wrong != 0;
}
