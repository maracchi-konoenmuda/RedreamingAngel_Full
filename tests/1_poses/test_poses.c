/* test_poses.c: poses.exe finds where a dancer holds a pose, shows their hands and no others, says what is hidden, and puts beside it what was written.
 * In:     build/poses.exe; three made-up dancers in a made-up video; the test's own program, which stands in for ffmpeg and films a dot at each hand
 * Out:    ends with 0 if all is as it has to be */
#define FOLDER "build\\tests\\poses"
#include "../6_check/run_check.h"
#include "../read_png.h"
#include <fcntl.h>
#include <io.h>

#define SPOTS_FILE FOLDER "\\spots.bin"
#define INTO FOLDER "\\out"
#define WORDS INTO "\\poses.txt"
enum { WIDE = 1920, HIGH_ = 1080, FILMED = 600, DOT = 8 };    /* pixels of the video; frames of it; a dot goes so many pixels to each side */
static double spots[FILMED][THREE][2][2];                     /* of each frame of the timeline, where the left and the right hand of each are in the video */

/* ---- Instead of ffmpeg ---- */

static void dot(uint8_t *picture, const double *at, int color)    /* color: 0 a blue one, 1 a red one */
{
    for (int y = max((int)at[1] - DOT, 0); y <= (int)at[1] + DOT && y < HIGH_; y++) for (int x = max((int)at[0] - DOT, 0); x <= (int)at[0] + DOT && x < WIDE; x++) {
        uint8_t *two = picture + WIDE * HIGH_ + y / 2 * WIDE + x / 2 * 2;
        picture[y * WIDE + x] = 110;
        two[color] = 220;
        two[!color] = 110;
    }
}
static int play_ffmpeg(int count, char **words)
{
    static uint8_t picture[WIDE * HIGH_ * 3 / 2];
    const char *chosen = "";
    int first = 0;
    FILE *file = fopen(SPOTS_FILE, "rb");
    if (!file || fread(spots, sizeof spots, 1, file) != 1) { fprintf(stderr, "there is no video\n"); return 1; }
    fclose(file);
    for (int i = 1; i + 1 < count; i++) {
        if (!strcmp(words[i], "-ss")) first = (int)ceil(atof(words[i + 1]) * 60 - 1e-6);
        if (!strcmp(words[i], "-vf")) chosen = words[i + 1];
    }
    _setmode(_fileno(stdout), _O_BINARY);
    while ((chosen = strstr(chosen, "eq(n\\,")) != NULL) {
        const int frame = first + atoi(chosen += 6);
        if (frame >= FILMED) return 1;
        memset(picture, 60, WIDE * HIGH_);
        memset(picture + WIDE * HIGH_, 128, WIDE * HIGH_ / 2);
        for (int who = 0; who < THREE; who++) for (int side = 0; side < 2; side++) dot(picture, spots[frame][who][side], !side);    /* red at the left hand, blue at the right one */
        if (fwrite(picture, 1, sizeof picture, stdout) != sizeof picture) return 1;
    }
    return 0;
}

/* ---- The made-up dance ---- */

/* Frames of the timeline. Eldreda's left hand goes round but for one stop; Lindverne's goes round only about the pictures in which most of them is covered,
 * and their hands are seen nowhere; Dracaene's drifts once from one place to another, too slowly to end a pose, and the right one is behind them. */
enum { STOPS = 80, STOPS_UNTIL = 130, GOES = 120, GOES_AGAIN_UNTIL = 190, DRIFTS = 130, DRIFTS_FOR = 30, LAST_OF_ONE = 269 };
static const double ROUND = 0.15, A_FRAME = 0.3, DRIFT = 0.225;    /* m; radians a frame, together 2.7 m/s; m, at 0.9 m/s where it is fastest */
static const double ABOVE_THEIRS = 0.4;                       /* m; Dracaene holds both hands higher, so that no dot lies on that of a neighbour */

static void goes_round(int who, int first, int last, double turns_from)
{
    for (int f = first; f <= last; f++) aside(who, L_HAND, f - BEGINS_IN, f - BEGINS_IN, ROUND * (cos((f - turns_from) * A_FRAME) - 1), ROUND * sin((f - turns_from) * A_FRAME), 0);
}
/* The tips of the toes, for which poses.exe does not ask, become eyes. Each looks elsewhere: degrees from the camera to their own left, and one is seen from behind. */
static const double FROM_THE_NOSE = 0.03;                      /* m */
static const double LOOKS[THREE] = { [ELDREDA] = 30, [LINDVERNE] = -50, [DRACAENE] = 170 };
static void give_them_eyes(void)
{
    SEES[L_TIP_SEEN].name = "LeftEye";
    SEES[R_TIP_SEEN].name = "RightEye";
    for (int who = 0; who < THREE; who++) for (int f = 0; f < FRAMES; f++) for (int side = 0; side < 2; side++) {
        const double turned_by = LOOKS[who] * 3.14159265358979 / 180, out = (side ? 1 : -1) * FROM_THE_NOSE;
        const double eye[3] = { out * cos(turned_by), 1.6, out * sin(turned_by) };
        for (int k = 0; k < 3; k++) theirs[who][side ? R_TIP_SEEN : L_TIP_SEEN][f][k] = (float)eye[k];
    }
}
static void film_them(void)                                   /* where write_joints has the hands */
{
    memset(spots, 0, sizeof spots);
    for (int f = 0; f < FILMED; f++) for (int who = 0; who < THREE; who++) for (int side = 0; side < 2; side++) {
        const float *is = theirs[who][side ? R_WRIST_SEEN : L_WRIST_SEEN][min(max(f - BEGINS_IN, 0), FRAMES - 1)];
        double seen[3];
        seen_by_camera((double[]){ is[0] + MADE_UP[who].mark[0], is[1], is[2] + MADE_UP[who].mark[1] }, seen);
        for (int k = 0; k < 2; k++) spots[f][who][side][k] = seen[k] / seen[2] * FOCAL + MIDDLE[k];
    }
    FILE *file = fopen(SPOTS_FILE, "wb");
    fwrite(spots, sizeof spots, 1, file);
    fclose(file);
}
static void make_the_dance(void)
{
    char text[8192];
    nothing_wrong();
    goes_round(ELDREDA, BEGINS_IN, STOPS - 1, STOPS);
    goes_round(ELDREDA, STOPS_UNTIL + 1, BEGINS_IN + FRAMES - 1, STOPS_UNTIL);
    goes_round(LINDVERNE, GOES, GOES_AGAIN_UNTIL, GOES);
    for (int f = DRIFTS; f < BEGINS_IN + FRAMES; f++) {
        const double done = min((double)(f - DRIFTS) / DRIFTS_FOR, 1);
        aside(DRACAENE, L_HAND, f - BEGINS_IN, f - BEGINS_IN, 0, DRIFT * (done - sin(2 * 3.14159265358979 * done) / (2 * 3.14159265358979)), 0);
    }
    for (int side = 0; side < 2; side++) aside(DRACAENE, side ? R_HAND : L_HAND, 0, FRAMES - 1, 0, ABOVE_THEIRS, 0);
    they_dance_the_same();
    give_them_eyes();
    unsure[LINDVERNE][L_WRIST_SEEN] = unsure[LINDVERNE][R_WRIST_SEEN] = unsure[DRACAENE][R_WRIST_SEEN] = 0.7f;
    write_reading();
    write_outlines(0);
    write_camera();
    film_them();
    sprintf_s(text, sizeof text, "%s%s%s%s", STEPS_TEXT, STUDIO_LINE, FLOOR_LINE, READING_LINE);
    write_file(HERE, L"dance.txt", text, strlen(text));
}

/* ---- What comes out ---- */

static int poses(const char *options)                         /* what it ends with; what it said is in said */
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"build\\poses.exe One --dance " FOLDER "\\dance.txt --data " FOLDER " --into " INTO " %s >" FOLDER "\\said.txt 2>&1\"", options);
    const int code = system(command);
    FILE *file = fopen(FOLDER "\\said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}

struct block { int number, first, last, shown; char who[32], how[16], face[128], told[4][500]; };
static struct block blocks[64];
static int block_count;
static void read_blocks(void)
{
    static const char *const TOLD[4] = { "left hand:", "right hand:", "gaze:", "means:" };
    char line[1024];
    FILE *file = fopen(WORDS, "rb");
    block_count = 0;
    memset(blocks, 0, sizeof blocks);
    while (file && fgets(line, sizeof line, file)) {
        struct block *b = &blocks[block_count];
        line[strcspn(line, "\r\n")] = 0;
        if (sscanf_s(line, "pose %d %31s %15s %d-%d shown %d", &b->number, b->who, (unsigned)sizeof b->who, b->how, (unsigned)sizeof b->how, &b->first, &b->last, &b->shown) == 6) block_count++;
        else if (block_count && !strncmp(line, "# by the reading", 16)) strcpy_s(b[-1].face, sizeof b[-1].face, line);
        else for (int i = 0; i < 4; i++) if (block_count && !strncmp(line, TOLD[i], strlen(TOLD[i]))) strcpy_s(b[-1].told[i], sizeof b[-1].told[i], line + strlen(TOLD[i]));
    }
    if (file) fclose(file);
    check(block_count > 0, "poses.txt is there and has blocks");
}
static const struct block *nth_of(int who, int nth)           /* an empty one if there are not so many */
{
    static const struct block none = { 0 };
    for (int k = 0; k < block_count; k++) if (!strcmp(blocks[k].who, MADE_UP[who].name) && !nth--) return &blocks[k];
    return &none;
}
static int is_pose(const struct block *b, const char *how, int first, int last)
{
    enum { WITHIN = 6 };                                      /* frames: the speed is evened, so a stop begins a little sooner or later */
    const int right = !strcmp(b->how, how) && abs(b->first - first) <= WITHIN && abs(b->last - last) <= WITHIN && b->shown >= b->first && b->shown <= b->last;
    if (!right) printf("  not \"%s\" %d to %d, but \"%s\" %d to %d, shown %d\n", how, first, last, b->how, b->first, b->last, b->shown);
    return right;
}
static int is_told(const struct block *b, const char *left, const char *right, const char *gaze, const char *means)
{
    return !strcmp(b->told[0], left) && !strcmp(b->told[1], right) && !strcmp(b->told[2], gaze) && !strcmp(b->told[3], means);
}

static void what_is_found(void)
{
    check(poses("") == 0, "it finds poses");
    read_blocks();
    check(is_pose(nth_of(ELDREDA, 0), "held", STOPS, STOPS_UNTIL), "Eldreda's hand stops once");
    const int middle = (STOPS_UNTIL + LAST_OF_ONE) / 2;
    check(is_pose(nth_of(ELDREDA, 1), "moving", STOPS_UNTIL, middle) && is_pose(nth_of(ELDREDA, 2), "moving", middle, LAST_OF_ONE), "and in the two seconds of moving after it, each has a pose of its own");
    check(!nth_of(ELDREDA, 3)->number, "but not the one second before it");
    check(is_told(nth_of(ELDREDA, 0), "", "", "", ""), "of someone who is seen nothing is written yet");
    check(is_pose(nth_of(LINDVERNE, 0), "held", BEGINS_IN, GOES) && is_pose(nth_of(LINDVERNE, 1), "moving", GOES, GOES_AGAIN_UNTIL) && is_pose(nth_of(LINDVERNE, 2), "held", GOES_AGAIN_UNTIL, LAST_OF_ONE), "Lindverne holds two, with a move between");
    check(is_told(nth_of(LINDVERNE, 0), " hidden", " hidden", "", ""), "where both hands are hidden it says so");
    check(is_told(nth_of(LINDVERNE, 1), " hidden", " hidden", " hidden", " hidden") || is_told(nth_of(LINDVERNE, 1), " hidden", " hidden", " hidden", ""), "and where all of somebody is");
    check(is_pose(nth_of(DRACAENE, 0), "held", BEGINS_IN, DRIFTS + DRIFTS_FOR / 2) && is_pose(nth_of(DRACAENE, 1), "held", DRIFTS + DRIFTS_FOR / 2, LAST_OF_ONE), "a hand that sets off slowly and rests again makes two poses of one");
    check(is_told(nth_of(DRACAENE, 0), "", " hidden", "", ""), "one hidden hand is told, and not the other one");
    for (int k = 0; k < block_count; k++) check(blocks[k].number == k + 1 && (!k || blocks[k].shown >= blocks[k - 1].shown), "they are numbered as they are danced");
}

/* ---- The pictures ---- */

static int is_red(const unsigned char *p) { return p[2] > p[0] + 60 && p[2] > p[1] + 60; }     /* blue, green, red */
static int is_blue(const unsigned char *p) { return p[0] > p[2] + 60 && p[0] > p[1] + 30; }
enum { HEAD_HIGH = 108, ABOVE = 102, TILE_MIDDLE = 230, LEFT_MIDDLE = 540, RIGHT_MIDDLE = 896, PAGE = 1080 };    /* pixels: what lies above the pictures of a page and of a pose; the middles of the hands' pictures */

static void what_is_cut(void)
{
    for (int k = 0; k < block_count; k++) {
        wchar_t path[MAX_PATH];
        int wide = 0, high = 0;
        swprintf_s(path, MAX_PATH, L"" INTO "\\cut %d.png", k + 1);
        unsigned char *is = read_png(path, &wide, &high);
        check(is && wide == 2 * PAGE, "each pose has a picture");
        if (!is) continue;
        const unsigned char *row = is + (size_t)2 * (ABOVE + TILE_MIDDLE) * wide * 3;
        check(is_red(row + 2 * LEFT_MIDDLE * 3), "their own left hand is in the middle of the first");
        check(is_blue(row + 2 * RIGHT_MIDDLE * 3), "and their own right hand of the second");
        free(is);
    }
}

static int turned_to(const char *side, const struct block *b, double degrees)    /* within two degrees */
{
    int is = 0;
    const char *at = strstr(b->face, "turned ");
    return at && sscanf_s(at, "turned %d", &is) == 1 && fabs(is - degrees) <= 2 && strstr(at, side) != NULL;
}
static void where_they_look(void)
{
    check(turned_to("to her own left of", nth_of(ELDREDA, 0), LOOKS[ELDREDA]), "a face turned to the right of the picture is turned to its own left");
    check(turned_to("to her own right of", nth_of(LINDVERNE, 0), -LOOKS[LINDVERNE]), "and one to the left of the picture to its own right");
    check(!strcmp(nth_of(DRACAENE, 0)->face, "# by the reading she is seen from behind"), "of somebody seen from behind it says only that");
}
static void without_eyes(void)
{
    SEES[L_TIP_SEEN].name = "LeftToeEnd";
    SEES[R_TIP_SEEN].name = "RightToeEnd";
    write_reading();
    DeleteFileA(WORDS);
    check(poses("") == 0, "a reading without eyes will do");
    read_blocks();
    for (int k = 0; k < block_count; k++) check(!blocks[k].face[0], "and then nothing is said of the face");
}

static void write_words(const char *words) { write_file(HERE, L"out\\poses.txt", words, strlen(words)); }
#define FIRST_POSE "pose 1 Eldreda held 90-130 shown 100\nleft hand: palm up\nright hand: hidden behind the back\ngaze: down\nmeans:\n"

static void what_is_laid_out(void)
{
    int wide = 0, high = 0, wide_2 = 0, high_2 = 0;
    char all[8192] = "";
    write_words(FIRST_POSE);
    check(poses("--words " WORDS) == 0 && strstr(said, "1 poses on 1 pages") && strstr(said, "1 lines are NOT FILLED IN"), "words are laid out, and what is missing is told");
    unsigned char *is = read_png(L"" INTO "\\poses 1.png", &wide, &high);
    check(is && wide == PAGE, "there is a page, as wide as a telephone shows it");
    if (is) {
        const unsigned char *row = is + (size_t)(HEAD_HIGH + ABOVE + TILE_MIDDLE + 40) * wide * 3;    /* a bit below the middle, where the word is not */
        check(is_red(row - (size_t)40 * wide * 3 + LEFT_MIDDLE * 3), "with the left hand");
        check(row[RIGHT_MIDDLE * 3] == 54 && row[RIGHT_MIDDLE * 3 + 2] == 45, "and no picture of a hand that is hidden");
        int letters = 0;
        for (int x = 0; x < wide; x++) for (int y = 60; y < 92; y++) letters += is[((size_t)y * wide + x) * 3 + 1] > 120;
        check(letters > 500, "whose left and right it is stands above");
    }
    free(is);
    is = NULL;
    write_words("pose 1 Eldreda held 90-130 shown 100\nleft hand: palm up, and the fingers as she has them in one line of the page, and need another below\nright hand: hidden\ngaze: down\nmeans:\n");
    check(poses("--words " WORDS) == 0 && (is = read_png(L"" INTO "\\poses 1.png", &wide_2, &high_2)) != NULL && high_2 > high, "long words go on in the next line");
    int beyond = 0;
    for (int y = HEAD_HIGH + ABOVE + 2 * TILE_MIDDLE + 6; is && y < high_2; y++) for (int x = wide_2 - 8; x < wide_2; x++) beyond += is[((size_t)y * wide_2 + x) * 3 + 1] > 60;
    check(!beyond, "and none runs off the page");
    free(is);
    for (int k = 1; k <= 7; k++) sprintf_s(all + strlen(all), sizeof all - strlen(all), "pose %d Dracaene held 60-%d shown %d\nleft hand: x\nright hand: x\ngaze: x\nmeans: x\n", k, 100 + k, 70 + k);
    write_words(all);
    check(poses("--words " WORDS) == 0 && strstr(said, "7 poses on 3 pages") && !strstr(said, "NOT FILLED") && GetFileAttributesW(L"" INTO "\\poses 3.png") != INVALID_FILE_ATTRIBUTES, "more poses take more pages");
    write_words(FIRST_POSE);
    check(poses("--words " WORDS) == 0 && GetFileAttributesW(L"" INTO "\\poses 2.png") == INVALID_FILE_ATTRIBUTES, "and those that are not needed any more go");
}

static void what_is_refused(void)
{
    check(poses("") == 1 && strstr(said, "is there already"), "what was filled in is not written over");
    read_blocks();
    check(block_count == 1 && !strcmp(blocks[0].told[0], " palm up"), "and is as it was");
    write_words("# a remark\npose 1 Nobody held 90-130 shown 100\n");
    check(poses("--words " WORDS) == 1 && strstr(said, "line 2"), "somebody who does not dance is refused with the line");
    write_words("pose 1 Eldreda held 90-130 shown 131\n");
    check(poses("--words " WORDS) == 1 && strstr(said, "line 1"), "and a frame beside the pose");
    write_words(FIRST_POSE "which goes on here\n");
    check(poses("--words " WORDS) == 1 && strstr(said, "line 6"), "and words that belong to nothing");
    write_words(FIRST_POSE);
    DeleteFileA(SPOTS_FILE);
    check(poses("--words " WORDS) == 1 && strstr(said, "ended with 1"), "without a video it says so");
}

int main(int count, char **words)
{
    char own[MAX_PATH], path[MAX_PATH + 1];
    GetModuleFileNameA(NULL, own, MAX_PATH);
    if (!_stricmp(strrchr(own, '\\') + 1, "ffmpeg.exe")) return play_ffmpeg(count, words);
    if (FAILED(CoInitializeEx(NULL, COINIT_MULTITHREADED))) return 1;
    make_folders();
    CreateDirectoryA(FOLDER "\\bin", NULL);
    CreateDirectoryA(INTO, NULL);
    DeleteFileA(WORDS);
    check(CopyFileA(own, FOLDER "\\bin\\ffmpeg.exe", FALSE), "the stand-in is there");
    GetFullPathNameA(FOLDER "\\bin", MAX_PATH, path, NULL);
    char *all = NULL;
    size_t size = 0;
    _dupenv_s(&all, &size, "PATH");
    const size_t room = strlen(path) + size + 2;
    char *whole = malloc(room);
    sprintf_s(whole, room, "%s;%s", path, all);
    _putenv_s("PATH", whole);
    make_the_dance();
    what_is_found();
    what_is_cut();
    where_they_look();
    without_eyes();
    what_is_laid_out();
    what_is_refused();
    printf("%d right, %d wrong\n", passed, failed);
    return failed > 0;
}
