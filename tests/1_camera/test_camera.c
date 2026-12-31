/* test_camera.c: how a camera moved is measured by a made-up room that it films: the test's own program stands in for ffmpeg and draws the pictures.
 * In:     build/tools/camera.exe
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#include "../5_play/made_up_bytes.h"
#include <fcntl.h>
#include <io.h>
#include <math.h>

static const wchar_t HERE[] = L"build\\tests\\camera";
#define HERE_NARROW "build\\tests\\camera"
static int passed, failed;
static char said[1 << 14];
static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; it said:\n%s\n", what, said); }
}

/* ---- The room, and the camera in it. m: x to the right, y up, z ahead ---- */

enum { WIDE = 1920, HIGH = 1080, FRAMES = 300, MEASURED_AT = 30, SLIPS_FROM = 150, SLIPS_UNTIL = 160 };
static const double FOCAL = 1018, MIDDLE[2] = { 960, 548 }, HEIGHT = 0.8, PITCH = -4, ROLL = 1.2, ROUND = 0.017453292519943295, MIRROR = 1.65;
static const double EDGES[4][2] = { { -1.65, 5.1 }, { 1.7, 3.1 }, { 1.7, 2.3 }, { 2.2, 2.3 } };    /* where the walls stand on the floor */

/* What the camera's axes are in the room, as camera.json has it; and then turned about its axis to the right, and sunk. */
static double drifted(double frame) { return 8 / FOCAL * (frame - MEASURED_AT) / (FRAMES - MEASURED_AT); }    /* radians: 8 pixels by the end */
static double sunk(double frame) { return 0.1 * min(max((frame - SLIPS_FROM) / (SLIPS_UNTIL - SLIPS_FROM), 0), 1); }    /* m */
static void axes_at(double turned, double axes[3][3])
{
    double cp = cos(PITCH * ROUND), sp = sin(PITCH * ROUND), cr = cos(ROLL * ROUND), sr = sin(ROLL * ROUND);
    const double was[3][3] = { { cr, -sr * cp, -sr * sp }, { -sr, -cr * cp, -cr * sp }, { 0, -sp, cp } };
    for (int k = 0; k < 3; k++) {
        axes[0][k] = was[0][k];
        axes[1][k] = was[1][k] * cos(turned) - was[2][k] * sin(turned);
        axes[2][k] = was[1][k] * sin(turned) + was[2][k] * cos(turned);
    }
}
static void seen_at(const double place[3], const double camera[3], double axes[3][3], double pixel[2])
{
    double v[3] = { 0 };
    for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) v[i] += axes[i][k] * (place[k] - camera[k]);
    pixel[0] = FOCAL * v[0] / v[2] + MIDDLE[0];
    pixel[1] = FOCAL * v[1] / v[2] + MIDDLE[1];
}

/* Squares of 13 cm, each as bright as it happens to be. */
static int square_of(double along, double high, unsigned wall)
{
    unsigned h = (unsigned)(int)floor(along / 0.13) * 73856093u ^ (unsigned)(int)floor(high / 0.13) * 19349663u ^ wall * 83492791u;
    h = (h ^ h >> 13) * 1274126177u;
    return 60 + (h >> 16) % 150;
}

/* What is seen on a way through the room. Somebody goes to and fro 2.6 m ahead, and is seen in the mirror too. */
static int seen_along(const double from[3], const double way[3], double frame, int in_mirror)
{
    double nearest = way[1] < 0 ? -from[1] / way[1] : 1e9;
    int bright = way[1] < 0 ? 150 : 20;
    for (int i = 0; i < 3; i++) {
        double a[2] = { EDGES[i][0] - (i ? 0 : 4 * (EDGES[1][0] - EDGES[0][0])), EDGES[i][1] - (i ? 0 : 4 * (EDGES[1][1] - EDGES[0][1])) }, along[2] = { EDGES[i + 1][0] - a[0], EDGES[i + 1][1] - a[1] };
        double across = way[0] * along[1] - way[2] * along[0], far_away = ((a[0] - from[0]) * along[1] - (a[1] - from[2]) * along[0]) / across, share = ((a[0] - from[0]) * way[2] - (a[1] - from[2]) * way[0]) / across;
        double high = from[1] + far_away * way[1];
        if (!(far_away > 0) || far_away >= nearest || share < 0 || share > 1) continue;
        nearest = far_away;
        bright = high < 0.06 ? 40 : square_of(share * hypot(along[0], along[1]), high, i);
    }
    double person = (2.6 - from[2]) / way[2], aside = from[0] + person * way[0] - 0.7 * sin(frame / 25), high = from[1] + person * way[1];
    if (person > 0 && person < nearest && fabs(aside) < 0.22 && high < 1.6) { nearest = person; bright = square_of(aside + 5, high, 9); }
    double mirror = (-MIRROR - from[0]) / way[0];
    if (!in_mirror && mirror > 0 && mirror < nearest) {
        high = from[1] + mirror * way[1];
        if (high < 0.1) return high < 0.05 ? 40 : 200;
        return seen_along((double[]){ -MIRROR + 1e-9, high, from[2] + mirror * way[2] }, (double[]){ -way[0], way[1], way[2] }, frame, 1);
    }
    return bright;
}

static int play_ffmpeg(int count, wchar_t **words)
{
    static uint8_t picture[HIGH][WIDE];
    int one = 0, first = 0;
    for (int i = 1; i < count; i++) {
        if (!wcscmp(words[i], L"-frames:v")) one = 1;
        if (!wcscmp(words[i], L"-ss")) first = (int)floor(_wtof(words[i + 1]) * 60 + 0.5);
    }
    _setmode(_fileno(stdout), _O_BINARY);
    for (int frame = first; frame < (one ? first + 1 : FRAMES); frame += 5) {
        double axes[3][3], camera[3] = { 0, HEIGHT - sunk(frame), 0 };
        axes_at(drifted(frame), axes);
#pragma omp parallel for
        for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) {
            double v[3] = { (x - MIDDLE[0]) / FOCAL, (y - MIDDLE[1]) / FOCAL, 1 }, way[3] = { 0 };
            for (int k = 0; k < 3; k++) for (int i = 0; i < 3; i++) way[k] += v[i] * axes[i][k];
            picture[y][x] = (uint8_t)seen_along(camera, way, frame, 0);
        }
        if (fwrite(picture, 1, sizeof picture, stdout) != sizeof picture) return 1;
    }
    return 0;
}

/* ---- What goes in ---- */

static void write_room(void)
{
    char text[2048];
    double axes[3][3], at[4][2], camera[3] = { 0, HEIGHT, 0 };
    axes_at(0, axes);
    for (int i = 0; i < 4; i++) seen_at((double[]){ EDGES[i][0], 0, EDGES[i][1] }, camera, axes, at[i]);
    int size = sprintf_s(text, sizeof text, "{\"focal\": %g, \"middle\": [%g, %g], \"size\": [1920, 1080],\n \"height\": %g, \"pitch\": %g, \"roll\": %g,\n \"mirror\": {\n  \"left\": %g,\n  \"along\": 0}}\n",
                         FOCAL, MIDDLE[0], MIDDLE[1], HEIGHT, PITCH, ROLL, MIRROR);
    write_file(HERE, L"data\\studio.json", text, (size_t)size);
    size = sprintf_s(text, sizeof text, "{\n \"second\": %g,\n \"walls\": {\n  \"back\": [\n   [\n    %f,\n    %f\n   ],\n   [ %f, %f ] ]\n },\n \"points\": {\n  \"a letter\": { \"at\": [ 900, 300 ], \"wall\": \"back\" },\n"
                     "  \"far, above\": { \"at\": [ 1546, 851.5 ], \"high\": 0.059 },\n  \"far, floor\": { \"at\": [ %f, %f ], \"high\": 0 },\n  \"near, floor\": {\n \"at\": [\n %f,\n %f ],\n \"high\": 0 },\n  \"pillar\": { \"at\": [ %f, %f ], \"high\": 0 }\n }\n}\n",
                     MEASURED_AT / 60.0, at[0][0], at[0][1], at[1][0], at[1][1], at[1][0], at[1][1], at[2][0], at[2][1], at[3][0], at[3][1]);
    write_file(HERE, L"data\\room-points.json", text, (size_t)size);
    static const char DANCE[] = "name Made up\nsong song.wav\nvideo video.mp4\ntempo 120\nbeats 4\nfirst-bar 0.5\nbegins 0\nsection 1-2 open One\nstudio studio.json\ndancer Ada\nmark 0 0\nfile Ada.character\ndance Ada.dance\n";
    write_file(HERE, L"dance.txt", DANCE, sizeof DANCE - 1);
}
static int measure(const char *options)
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"set \"PATH=%%CD%%\\" HERE_NARROW "\\bin;%%PATH%%\"&& build\\tools\\camera.exe --data " HERE_NARROW "\\data --dance " HERE_NARROW "\\dance.txt %s >" HERE_NARROW "\\said.txt 2>&1\"", options);
    int code = system(command);
    FILE *file = fopen(HERE_NARROW "\\said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}

/* ---- What comes out ---- */

/* Where on the floor a spot is by what was measured, against where it truly is; m. */
static double off_on_the_floor(int frame, const double at[3], const double turned[3], const double spot[3])
{
    double axes[3][3], was[3][3], is[3][3], pixel[2], way[3] = { 0 }, line[3], by = sqrt(turned[0] * turned[0] + turned[1] * turned[1] + turned[2] * turned[2]);
    axes_at(drifted(frame), axes);
    seen_at(spot, (double[]){ 0, HEIGHT - sunk(frame), 0 }, axes, pixel);
    axes_at(0, was);
    for (int i = 0; i < 3; i++) line[i] = by > 0 ? turned[i] / by : 0;
    for (int i = 0; i < 3; i++) for (int k = 0; k < 3; k++) {       /* the measured axes: each of the camera's own, turned back about that line, along the room's */
        double own[3] = { i == 0, i == 1, i == 2 }, c = cos(-by), s = sin(-by), along = line[i], to[3];
        double cross[3] = { line[1] * own[2] - line[2] * own[1], line[2] * own[0] - line[0] * own[2], line[0] * own[1] - line[1] * own[0] };
        for (int n = 0; n < 3; n++) to[n] = own[n] * c + cross[n] * s + line[n] * along * (1 - c);
        is[i][k] = to[0] * was[0][k] + to[1] * was[1][k] + to[2] * was[2][k];
    }
    double v[3] = { (pixel[0] - MIDDLE[0]) / FOCAL, (pixel[1] - MIDDLE[1]) / FOCAL, 1 };
    for (int k = 0; k < 3; k++) for (int i = 0; i < 3; i++) way[k] += v[i] * is[i][k];
    double far_away = -(HEIGHT + at[1]) / way[1];
    return hypot(at[0] + way[0] * far_away - spot[0], at[2] + way[2] * far_away - spot[2]);
}

static void the_camera_moves(void)
{
    static const double SPOTS[3][3] = { { -0.8, 0, 2.85 }, { 0, 0, 3.4 }, { 0.8, 0, 2.85 } };
    check(measure("") == 0 && strstr(said, "How the camera moved is measured."), "how a camera moved is measured by the room");
    check(strstr(said, "fastest it goes at 2.5") || strstr(said, "fastest it goes at 2.6"), "and it is told when it slipped");
    FILE *file = fopen(HERE_NARROW "\\data\\studio-moves.txt", "r");
    char line[512];
    int lines = 0, frame = 0;
    double most = 0, still = 0, at[3], turned[3];
    while (file && fgets(line, sizeof line, file)) {
        if (line[0] == '#' || sscanf(line, "%d %lf %lf %lf %lf %lf %lf", &frame, &at[0], &at[1], &at[2], &turned[0], &turned[1], &turned[2]) != 7) continue;
        for (int k = 0; k < 3; k++) { at[k] /= 100; turned[k] *= ROUND; }
        for (int i = 0; i < 3; i++) { most = max(most, off_on_the_floor(frame, at, turned, SPOTS[i])); still = max(still, off_on_the_floor(frame, (double[3]){ 0 }, (double[3]){ 0 }, SPOTS[i])); }
        lines++;
    }
    if (file) fclose(file);
    printf("  a camera that drifts by 8 pixels and sinks by 10 cm: places on the floor at most %.2f cm off, and %.0f cm if it is taken as still\n", most * 100, still * 100);
    check(lines == FRAMES / 5 && frame == FRAMES - 5, "every fifth picture has its line");
    check(most < 0.02 && still > 0.2, "places on the floor are right within 2 cm, though somebody goes to and fro before the room");
    check(measure("") != 0 && strstr(said, "nothing is written over"), "what is there already is never written over");
    check(measure("--quick") != 0 && strstr(said, "camera [--data"), "and a word that it does not know is told");
}

int wmain(int count, wchar_t **words)
{
    wchar_t own[MAX_PATH], path[MAX_PATH];
    static const wchar_t *const FOLDERS[] = { L"", L"\\bin", L"\\data" };
    GetModuleFileNameW(NULL, own, MAX_PATH);
    if (!_wcsicmp(wcsrchr(own, L'\\') + 1, L"ffmpeg.exe")) return play_ffmpeg(count, words);
    CreateDirectoryW(L"build\\tests", NULL);
    for (int i = 0; i < _countof(FOLDERS); i++) { swprintf_s(path, MAX_PATH, L"%s%s", HERE, FOLDERS[i]); CreateDirectoryW(path, NULL); }
    swprintf_s(path, MAX_PATH, L"%s\\bin\\ffmpeg.exe", HERE);
    if (!CopyFileW(own, path, FALSE)) { printf("cannot copy the test's program to %ls\n", path); return 1; }
    DeleteFileW(L"build\\tests\\camera\\data\\studio-moves.txt");
    write_room();
    the_camera_moves();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
