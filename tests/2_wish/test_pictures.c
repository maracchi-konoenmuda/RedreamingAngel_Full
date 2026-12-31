/* test_pictures.c: the sheet of pictures shows each frame of the video that is asked for, and ours beside it where the same camera sees her.
 * In:     build/tools/wish.exe; three made-up dancers with a ball in their left hands; the test's own program, which stands in for ffmpeg and films a dot
 * Out:    ends with 0 if all is as it has to be */
#define OWN_FOLDER "pictures"
#define PROGRAM "change"
#define MOST_POINTS 16
static int BALL_CORNERS[8][3] = { { 0, 2, 4 }, { 2, 1, 4 }, { 1, 3, 4 }, { 3, 0, 4 }, { 2, 0, 5 }, { 1, 2, 5 }, { 3, 1, 5 }, { 0, 3, 5 } };
#define MORE_PARTS { "Ball", HAND, 6, { { 0 } }, 8, BALL_CORNERS },
#include "../2_change/made_up_moves.h"
#include "../read_png.h"
#include "open_wish.h"
#include <fcntl.h>
#include <io.h>

enum { WIDE = 1920, HIGH_ = 1080, LABELS = 44, BESIDE = 6 };    /* of the video; above the first row of pictures, and left of them */
#define SHEET HERE_NARROW "\\sheet.png"
#define SPOTS_FILE HERE_NARROW "\\spots.bin"
static const double LARGER_STAGE = 1.1, BALL = 0.05;             /* as STUDIO_LARGER has it; m */
static double spots[1000][2];                                    /* of each frame of the timeline, where the dot is in the video, pixels */

/* ---- Instead of ffmpeg ---- */

static int play_ffmpeg(int count, char **words)
{
    static uint8_t picture[WIDE * HIGH_ * 3 / 2];
    int first = 0, frames = 0, each = 1;
    FILE *file = fopen(SPOTS_FILE, "rb");
    if (!file || fread(spots, sizeof spots, 1, file) != 1) { fprintf(stderr, "there is no video\n"); return 1; }
    fclose(file);
    for (int i = 1; i + 1 < count; i++) {
        if (!strcmp(words[i], "-ss")) first = (int)ceil(atof(words[i + 1]) * 60 - 1e-6);
        if (!strcmp(words[i], "-frames:v")) frames = atoi(words[i + 1]);
        if (!strcmp(words[i], "-vf") && strstr(words[i + 1], "mod(n\\,")) each = atoi(strstr(words[i + 1], "mod(n\\,") + 7);
    }
    _setmode(_fileno(stdout), _O_BINARY);
    for (int n = 0; n < frames; n++) {
        const double *spot = spots[first + n * each];
        memset(picture, 16, WIDE * HIGH_);
        memset(picture + WIDE * HIGH_, 128, WIDE * HIGH_ / 2);
        for (int y = max((int)spot[1] - 9, 0); y <= (int)spot[1] + 9 && y < HIGH_; y++) for (int x = max((int)spot[0] - 9, 0); x <= (int)spot[0] + 9 && x < WIDE; x++) picture[y * WIDE + x] = 235;
        if (fwrite(picture, 1, sizeof picture, stdout) != sizeof picture) return 1;
    }
    return 0;
}

/* ---- What has to be seen ---- */

/* Where the camera of the video sees her left hand if she is as tall as in the studio: larger around the middle of her feet. */
static void film_the_hand(const struct result *r, int who)
{
    memset(spots, 0, sizeof spots);
    for (int f = 0; f < FRAMES; f++) {
        const struct posed p = pose(r, who, 0, f);
        const struct place hand = p.at[HAND], feet = by(sum(p.at[FOOT], p.at[FOOT + RIGHT]), 0.5);
        const double x = MADE_UP[who].mark[0] + feet.x + (hand.x - feet.x) * LARGER_STAGE, z = MADE_UP[who].mark[1] + feet.z + (hand.z - feet.z) * LARGER_STAGE;
        double seen[3];
        seen_by_camera((double[]){ x / LARGER_STAGE, hand.y, z / LARGER_STAGE }, seen);
        for (int k = 0; k < 2; k++) spots[f + BEGINS][k] = seen[k] / seen[2] * FOCAL + MIDDLE[k];
    }
    FILE *file = fopen(SPOTS_FILE, "wb");
    fwrite(spots, sizeof spots, 1, file);
    fclose(file);
}

struct sheet { unsigned char *pixels; int wide, high, one_wide, one_high, across; };
static struct sheet look_at_it(void)                             /* after wish.exe has said how large each picture is */
{
    struct sheet s = { 0 };
    const char *at = strstr(said, "each picture ");
    if (at) sscanf_s(at, "each picture %d by %d", &s.one_wide, &s.one_high);
    s.pixels = read_png(L"" SHEET, &s.wide, &s.high);
    check(s.pixels && s.one_wide > 0, "there is a sheet");
    if (s.one_wide) s.across = (s.wide - BESIDE) / (3 * s.one_wide + BESIDE);
    return s;
}
/* The middle of what is seen in one picture near a spot, against the picture's middle; false if there is nothing. view: 0 the video, 1 and 2 ours. */
static int seen_near(const struct sheet *s, int nth, int view, const double *near_to, double at[2])
{
    const int left = BESIDE + nth % s->across * (3 * s->one_wide + BESIDE) + view * s->one_wide, top = LABELS + nth / s->across * (s->one_high + 18 + BESIDE);
    double sums[3] = { 0 };
    const unsigned char *paper = s->pixels + ((size_t)top * s->wide + left) * 3;
    for (int y = 0; y < s->one_high; y++) for (int x = 0; x < s->one_wide; x++) {
        const unsigned char *is = s->pixels + ((size_t)(top + y) * s->wide + left + x) * 3;
        const double from[2] = { x + 0.5 - s->one_wide / 2.0, y + 0.5 - s->one_high / 2.0 };
        if (near_to && hypot(from[0] - near_to[0], from[1] - near_to[1]) > 0.045 * s->one_high) continue;
        const double other = min(abs(is[0] - paper[0]) + abs(is[1] - paper[1]) + abs(is[2] - paper[2]), 90);
        if (other < 12) continue;
        sums[0] += other;
        for (int k = 0; k < 2; k++) sums[k + 1] += other * from[k];
    }
    for (int k = 0; k < 2; k++) at[k] = sums[0] ? sums[k + 1] / sums[0] : 0;
    return sums[0] > 0;
}

/* ---- The tests ---- */

#define ARM "change 330-400 Lindverne left-arm turn 40 up comes 16 goes 14\n"
#define WISH "--pictures " SHEET " --who Lindverne "

static void ours_is_where_the_dot_is(void)
{
    put_text(ARM, "work.txt");
    forget("wished");
    check(wish("--into " HERE_NARROW "\\out\\wished") == 0, "a wish");
    const struct result is = carried("wished"), was = as_it_was;
    film_the_hand(&is, LINDVERNE);
    const struct posed now = at_frame(&is, LINDVERNE, 0, 365), before = at_frame(&was, LINDVERNE, 0, 365);
    check(length_of(off(now.at[HAND], before.at[HAND])) > 0.05, "her hand goes elsewhere by it");
    check(wish(WISH "--shown 300-420 --each 13") == 0 && strstr(said, "10 frames from 300 on"), "a sheet of ten frames");
    const struct sheet s = look_at_it();
    double most = 0;
    for (int n = 0; s.pixels && n < 10; n++) {
        double film[2], ours[2];
        if (!seen_near(&s, n, 0, NULL, film) || !seen_near(&s, n, 1, film, ours)) { check(0, "the dot is seen in the video, and her hand in ours"); continue; }
        most = max(most, hypot(film[0] - ours[0], film[1] - ours[1]));
    }
    printf("  her hand is at most %.2f pixels beside the dot, in pictures of %d by %d\n", most, s.one_wide, s.one_high);
    check(s.pixels && most < 1.5, "her hand is where the video has it, in each frame");
    free(s.pixels);
}

static double hand_aside(const char *side, int view)             /* pixels to the right of her hips, in frame 365, for each pixel of the picture's height */
{
    char words[256];
    sprintf_s(words, sizeof words, WISH "--shown 365-365 --side %s", side);
    check(wish(words) == 0, words);
    const struct sheet s = look_at_it();
    double best = 0;
    for (int y = s.one_high / 4; s.pixels && y < 3 * s.one_high / 4; y++) for (int x = 0; x < s.one_wide; x++) {    /* nothing at that height is further aside than her hand */
        const unsigned char *row = s.pixels + ((size_t)(LABELS + y) * s.wide + BESIDE + view * s.one_wide) * 3, *paper = s.pixels + ((size_t)LABELS * s.wide + BESIDE + view * s.one_wide) * 3;
        const double aside = x + 0.5 - s.one_wide / 2.0;
        if (abs(row[3 * x] - paper[0]) + abs(row[3 * x + 1] - paper[1]) + abs(row[3 * x + 2] - paper[2]) > 60 && fabs(aside) > fabs(best)) best = aside;
    }
    free(s.pixels);
    return best / max(s.one_high, 1);
}
static void from_each_side(void)
{
    const double video = hand_aside("front", 0), front = hand_aside("front", 2), back = hand_aside("back", 2), left = hand_aside("left", 2), right = hand_aside("right", 2);
    printf("  her hand is aside by %.3f in the video, %.3f from the front, %.3f from behind, %.3f and %.3f from the left and the right\n", video, front, back, left, right);
    check(front * video > 0 && fabs(front - video) < 0.12, "from the front it is on the side where the video has it");
    check(front * back < 0 && fabs(front + back) < 0.06, "from behind on the other one");
    check(left * right < 0 && fabs(left + right) < 0.06, "and left and right are mirrored too");
    check(wish(WISH "--shown 365-365 --side top") == 0, "from above it can be seen too");
}

static void what_is_not_said(void)
{
    put_text("", "work.txt");
    check(wish("") == 0 && wish("--pictures " SHEET) == 1 && strstr(said, "--shown"), "if nothing goes otherwise, frames have to be named");
    put_text("change 450-470 Dracaene head turn 20 up comes 5 goes 5\n", "work.txt");
    check(wish("--pictures " SHEET) == 0 && strstr(said, " frames from 45"), "otherwise those are shown that go otherwise");
    check(wish(WISH "--shown 100-120") == 1 && strstr(said, "can be shown"), "frames beside the stretch are refused");
    check(wish(WISH "--side below") == 1 && strstr(said, "not understood"), "and a side that there is not");
    check(wish("--pictures " SHEET " --who Nobody") == 1 && strstr(said, "not understood"), "and somebody who does not dance");
    DeleteFileA(SPOTS_FILE);
    check(wish(WISH "--shown 310-320") == 1 && strstr(said, "no pictures"), "without a video it says so");
    film_the_hand(&as_it_was, LINDVERNE);
    check(wish(WISH "--shown 310-320") == 0, "and tries again the next time");
}

int main(int count, char **words)
{
    char own[MAX_PATH], path[2 * MAX_PATH];
    GetModuleFileNameA(NULL, own, MAX_PATH);
    if (!_stricmp(strrchr(own, '\\') + 1, "ffmpeg.exe")) return play_ffmpeg(count, words);
    if (FAILED(CoInitializeEx(NULL, COINIT_MULTITHREADED))) return 1;
    struct hung *ball = &PARTS[_countof(PARTS) - 1];
    for (int i = 0; i < 6; i++) ball->at[i] = sum(BODY[HAND].at, (struct place){ i == 0 ? BALL : i == 1 ? -BALL : 0, i == 2 ? BALL : i == 3 ? -BALL : 0, i == 4 ? BALL : i == 5 ? -BALL : 0 });
    make_them_move();
    CreateDirectoryA(HERE_NARROW "\\bin", NULL);
    check(CopyFileA(own, HERE_NARROW "\\bin\\ffmpeg.exe", FALSE), "the stand-in is there");
    GetFullPathNameA(HERE_NARROW "\\bin", MAX_PATH, own, NULL);
    sprintf_s(path, sizeof path, "%s;", own);
    char *all = NULL;
    size_t size = 0;
    _dupenv_s(&all, &size, "PATH");
    char *whole = malloc(strlen(path) + size + 1);
    sprintf_s(whole, strlen(path) + size + 1, "%s%s", path, all);
    _putenv_s("PATH", whole);
    put_text("", "dance.txt");
    put_text("", "work.txt");
    check(open_it(""), "it opens");
    ours_is_where_the_dot_is();
    from_each_side();
    what_is_not_said();
    close_it();
    printf("%d right, %d wrong\n", passed, failed);
    return failed > 0;
}
