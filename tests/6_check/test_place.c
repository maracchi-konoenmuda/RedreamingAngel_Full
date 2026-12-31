/* test_place.c: puts each fault that only the video tells once into a made-up dance: standing or facing elsewhere, on the wrong side, a wrong leg, a short step, a joint
 *               that is off; and looks at the pictures and the table of single moments.
 * In:     build/tools/check.exe; this program itself stands in for ffmpeg
 * Out:    what was wrong; ends with 1 if anything was */
#define FOLDER "build\\tests\\place"
#include "run_check.h"
#include "../read_png.h"
#include <fcntl.h>
#include <io.h>

static const char BY_VIDEO[] = STUDIO_LINE FLOOR_LINE READING_LINE;
enum { FROM = 300, UNTIL = 400 };                       /* frames of the dance, in the second section, in which something is wrong */

static void begin(void)
{
    nothing_wrong();
    they_dance_the_same();
    memset(unsure, 0, sizeof unsure);
    unsure_from = 0;
    unsure_until = FRAMES - 1;
    memset(nearer, 0, sizeof nearer);
    more_text = BY_VIDEO;
}
static int look_at_it(void)
{
    write_reading();
    return look("2");
}
/* Of these checks alone, and not of those that see the jump into and out of what is wrong. */
static int is_well(const char *check) { return says("ok ", check, ""); }

static void places(void)
{
    begin();
    aside(ELDREDA, ALL_OF_HER, FROM, UNTIL, 0.2, 0, 0);
    aside(LINDVERNE, ALL_OF_HER, FROM, UNTIL, 0, 0, 0.25);    /* how far away a dancer is, is sure to 8 cm at best: 20 cm would be within the limit and that */
    aside(DRACAENE, ALL_OF_HER, FROM, UNTIL, 0.05, 0, -0.07);
    check(look_at_it() == FAULTS && names("20.", "Eldreda, to the left of the picture", FROM, UNTIL, 1), "one who stands 20 cm aside is named, with the side");
    check(names(" cm ", "Lindverne, to the front; how far back the dancer is, is sure to ", FROM, UNTIL, 1), "and one who stands 25 cm too far to the front, and how sure that is");
    check(!says(" cm ", "Dracaene, to", "frames"), "one who is only a little off is not");
    check(is_well("Facing") && is_well("Sides:") && is_well("Legs:") && is_well("Stance") && is_well("Steps shorter") && is_well("Joints far"), "and nothing else is said to be wrong of that");
}

static void depth_in_doubt(void)
{
    begin();
    nearer[ELDREDA] = 0.2f;                             /* the shoes in the picture say that they are where she is */
    check(look_at_it() != CANNOT && is_well("Places:"), "where only the reading has the dancer nearer and the shoes in the picture do not, she stands right");
    aside(DRACAENE, ALL_OF_HER, FROM, UNTIL, 0, 0, 0.17);
    check(look_at_it() != CANNOT && is_well("Places:"), "nor is one said to stand elsewhere who is no further off than what is never sure");
    aside(ELDREDA, ALL_OF_HER, FROM, UNTIL, 0, 0, -0.4);
    check(look_at_it() == FAULTS && names(" cm ", "Eldreda, to the back; how far back the dancer is, is sure to 1", FROM, UNTIL, 1), "but not if she is further off than both");
}

static const char STILL[] = "nothing says how the video's camera moved";
static void the_camera(void)
{
    char line[128];
    begin();
    write_reading();
    more_text = STUDIO_LINE FLOOR_LINE TWO_READING_LINES;
    look("all");
    const char *from = said;
    check(line_with(&from, STILL, "it is taken as still", "") && !line_with(&from, STILL, "", ""), "without a file of how the camera moved it says once that it takes it as still");
    write_file(HERE, L"camera-moves.txt", "0 0 0 0 0 0 0\n600 0 0 0 0 0 0\n", 31);
    look("all");
    check(!says(STILL, "", "") && is_well("Places:"), "with one it does not");

    begin();
    goes_right = 0.5;
    int length = sprintf_s(line, sizeof line, "0 0 0 0 0 0 0\n%d 0 0 0 0 0 0\n%d %g 0 0 0 0 0\n", GOES_FROM, GOES_UNTIL, goes_right * 100);
    write_file(HERE, L"camera-moves.txt", line, (size_t)length);
    check(look_at_it() == ALL_WELL, "where the camera moves while a reading goes on that began later than the video, each picture is taken by where the camera was in it");
    goes_right = 0;
    DeleteFileW(L"" FOLDER "\\camera-moves.txt");
}

static void turn_her(int who, int first, int last, double degrees)    /* from above, about her middle */
{
    double s = sin(degrees * 3.14159265358979 / 180), c = cos(degrees * 3.14159265358979 / 180);
    for (int f = first; f <= last; f++) for (int b = PELVIS; b < BONES; b++) {
        float x = way[who][b][f][0], z = way[who][b][f][2];
        way[who][b][f][0] = (float)(c * x + s * z);
        way[who][b][f][2] = (float)(c * z - s * x);
    }
}
static void facing(void)
{
    begin();
    turn_her(LINDVERNE, FROM, UNTIL, 20);
    turn_her(DRACAENE, FROM, UNTIL, 8);
    check(look_at_it() == FAULTS && names("20.0 degrees", "Lindverne, the dancer to 0, she to -20", FROM, UNTIL, 1), "one who faces 20 degrees otherwise is named, with both ways");    /* turned to the audience's left */
    check(says("1 FAULT ", "Facing", ""), "and nobody else is");
    check(is_well("Places:") && is_well("Sides:") && is_well("Legs:") && is_well("Stance") && is_well("Steps shorter"), "nor does she stand elsewhere, or otherwise on her legs");
}

static void sides(void)
{
    begin();
    aside(ELDREDA, ALL_OF_HER, FROM, UNTIL, -1.5, 0, 0);
    aside(LINDVERNE, ALL_OF_HER, FROM, UNTIL, 1.5, 0, 0);
    check(look_at_it() == FAULTS && names("100.0 cm", "Eldreda and Lindverne, left and right", FROM, UNTIL, 1), "two who have changed sides are named");
    check(!says(" cm ", "front and back, both", "frames"), "but not for front and back");
    begin();
    aside(DRACAENE, ALL_OF_HER, FROM, UNTIL, 0, 0, -1.5);
    check(look_at_it() == FAULTS && names(" cm ", "Eldreda and Dracaene, front and back", FROM, UNTIL, 1) && names(" cm ", "Lindverne and Dracaene, front and back", FROM, UNTIL, 1),
          "and one who stands behind two instead of before them");
}

static void swap_legs(int who, int first, int last)
{
    for (int f = first; f <= last; f++) for (int b = L_CALF; b <= L_TOE; b++) for (int k = 0; k < 3; k++) {
        float left = way[who][b][f][k];
        way[who][b][f][k] = way[who][b + R_THIGH - L_THIGH][f][k];
        way[who][b + R_THIGH - L_THIGH][f][k] = left;
    }
}
static void legs(void)
{
    begin();
    swap_legs(DRACAENE, FROM, UNTIL);
    check(look_at_it() == FAULTS && names(" cm ", "Dracaene, legs crossed otherwise", FROM, UNTIL, 1) && says("1 FAULT ", "Legs:", ""), "one who has crossed her legs while the dancer has not is named");
    check(is_well("Places:") && is_well("Facing") && is_well("Sides:"), "and stands where the dancer does all the same");

    begin();
    for (int b = L_FOOT; b <= L_TOE; b++) { aside(ELDREDA, b, 0, FRAMES - 1, 0, 0, 0.2); aside(LINDVERNE, b, 0, FRAMES - 1, 0, 0, 0.2); }
    they_dance_the_same();
    for (int b = 0; b < 2; b++) { aside(ELDREDA, L_FOOT + b, FROM, UNTIL, 0, 0, -0.2); aside(ELDREDA, R_FOOT + b, FROM, UNTIL, 0, 0, 0.2); }
    check(look_at_it() == FAULTS && names(" cm ", "Eldreda, the other leg in front", FROM, UNTIL, 1) && says("1 FAULT ", "Legs:", ""), "one who has the wrong leg in front is named, and nobody who has the right one there");

    begin();
    for (int b = L_FOOT; b <= L_TOE; b++) aside(LINDVERNE, b, FROM, UNTIL, -0.12, 0, 0);
    for (int b = R_FOOT; b <= R_TOE; b++) aside(LINDVERNE, b, FROM, UNTIL, 0.12, 0, 0);
    check(look_at_it() == FAULTS && names(" cm ", "Lindverne, feet 44 cm apart, the dancer's 20", FROM, UNTIL, 1) && is_well("Legs:"), "a stance far wider than the dancer's is named with both, and is no wrong leg");
}

static void steps(void)
{
    begin();
    for (int f = FROM; f < FRAMES; f++) for (int who = 0; who < THREE; who++) for (int b = R_FOOT; b <= R_TOE; b++) way[who][b][f][0] += (float)(0.4 * min(f - FROM, 20) / 20);
    they_dance_the_same();
    for (int f = FROM; f < FRAMES; f++) for (int b = R_FOOT; b <= R_TOE; b++) way[ELDREDA][b][f][0] -= (float)(0.2 * min(f - FROM, 20) / 20);
    check(look_at_it() == FAULTS && names(" % of the way", "Eldreda's right foot, 20 cm, the dancer's 40", FROM, FROM + 20, 8), "a step half as wide as the dancer's is named with both");
    check(says("1 FAULT ", "Steps shorter", ""), "and none that is as wide");

    unsure[ELDREDA][R_BALL_SEEN] = unsure[ELDREDA][R_TIP_SEEN] = 1;
    look_at_it();
    check(says("NOT ALL SEEN", "Steps shorter", "") && says("not looked at", "the picture does not show where the dancer's foot stands", "Eldreda's right foot, both outfits, 0:04.50 to 0:08.50"),
          "a foot that the picture never shows is not said to step well: it is told as not looked at");
    unsure_from = FROM + 10;
    look_at_it();
    check(says("NOT ALL SEEN", "Steps shorter", "") && says("not looked at", "the picture does not show where the dancer's foot stands", "Eldreda's right foot, both outfits, 0:05."),
          "nor one that it does not show any more after the step");
    check(!says("the picture does not show where the dancer's foot stands", "left foot", "") && !says("the picture does not show where the dancer's foot stands", "Lindverne", ""), "and nobody else's is told");

    begin();
    for (int f = FROM; f < FRAMES; f++) for (int b = L_FOOT; b <= L_TOE; b++) way[DRACAENE][b][f][0] += (float)(0.012 * (f - FROM));    /* 0.7 m/s until the dance ends */
    they_dance_the_same();
    look_at_it();
    check(says("NOT ALL SEEN", "Steps shorter", "") && says("the picture does not show where the dancer's foot stands", "Dracaene's left foot, both outfits, 0:04.50 to 0:08.50", ""),
          "nor one that sets off and never stands again");
}

static void joints(void)
{
    begin();
    for (int who = 0; who < THREE; who++) aside(who, L_HAND, FROM, UNTIL, 0, 0.4, 0);    /* the forearm up instead of down */
    unsure[LINDVERNE][L_WRIST_SEEN] = 1;
    check(look_at_it() == FAULTS && names(" cm ", "Dracaene's left wrist, ", FROM, UNTIL, 1) && names(" cm ", "Eldreda's left wrist, ", FROM, UNTIL, 1) && says("40 up", "Eldreda's left wrist", ""),
          "a hand that is elsewhere than in the picture is named, with how far and which way");
    check(!says("cm", "Lindverne's left wrist", ", frames"), "one that the picture does not show is not");
    check(says("not looked at", "the picture does not show it surely", "Lindverne's left wrist, in 241 frames"), "of that it says so");
    check(!says("cm", "right wrist", ", frames") && is_well("Places:") && is_well("Stance"), "and nothing else is");
}

/* Ours stands in high heels and the dancer in flat shoes; both lift the left heel as far, by which the high one goes past upright. From the side, as from the front nobody would see it. */
static void put_ankle(int who, int first, int last, double rises)    /* degrees that the foot stands steep on its ball */
{
    const double r = rises * 3.14159265358979 / 180, *ball = HERS[L_TOE].at;
    for (int f = first; f <= last; f++) {
        way[who][L_FOOT][f][1] = (float)(ball[1] + 0.13 * sin(r));
        way[who][L_FOOT][f][2] = (float)(ball[2] - 0.13 * cos(r));
    }
}
static void high_heels(void)
{
    enum { HIGH = 50, LIFTED = 35 };
    begin();
    put_ankle(LINDVERNE, FROM, UNTIL, 22.6 + LIFTED);        /* 22.6: as they are built */
    turn_her(LINDVERNE, 0, FRAMES - 1, 90);
    they_dance_the_same();
    turn_her(LINDVERNE, 0, FRAMES - 1, -90);
    put_ankle(LINDVERNE, 0, FRAMES - 1, 22.6 + HIGH);
    put_ankle(LINDVERNE, FROM, UNTIL, 22.6 + HIGH + LIFTED);
    turn_her(LINDVERNE, 0, FRAMES - 1, 90);
    check(look_at_it() != CANNOT && is_well("Joints far"), "a high heel that is lifted until the foot is past upright has not turned round");
}

static void not_from_the_video(void)
{
    begin();
    aside(ELDREDA, ALL_OF_HER, FROM, UNTIL, 0.3, 0, 0);
    write_reading();
    left_out = "section 3-4 okayish Two, second half\n";
    more_text = STUDIO_LINE FLOOR_LINE READING_LINE "section 3-4 way-out-open Two, second half\n";
    look("2");
    check(says("NOT MEASURED", "Places:", "") || says("NOT ALL SEEN", "Places:", ""), "a section that is the game's own clip is not held against the video");
    check(says("not looked at", "the game's own clip is danced there", "Eldreda, both outfits") && !says(" cm ", "Eldreda, to the", "frames"), "and it is said");
    check(look("2 --at 380") == CANNOT && says("no moment of it is held against the video", "", "") && !says("At 0:06.33, frame 380", "", ""), "nor is a moment of it shown, and that is said too");
    left_out = "";
    more_text = STUDIO_LINE READING_LINE;
    look("2");
    check(says("not looked at", "no line \"studio-floor\"", "Dracaene, both outfits"), "nor is one if the dance's text does not say how the studio lies on the stage");
}

/* Nothing that is wrong for less than 6 frames is told, and each of these is so for 9: 5 in the first section and 4 in the second. */
static void across_a_border(void)
{
    static const char *const READINGS[2] = { STUDIO_LINE FLOOR_LINE READING_LINE, STUDIO_LINE FLOOR_LINE TWO_READING_LINES };
    static const char *const SECTIONS[2] = { "1", "2" };
    enum { BORDER = 240, FIRST = BORDER - 5, LAST = BORDER + 3 };    /* frames of the dance; the second section begins with the border */
    for (int split = 0; split < 2; split++) {
        int found[6] = { 0 };
        begin();
        aside(LINDVERNE, ALL_OF_HER, FIRST, LAST, 0.2, 0, 0);
        turn_her(DRACAENE, FIRST, LAST, 20);
        for (int b = L_HAND; b <= L_FINGER; b++) aside(ELDREDA, b, FIRST, LAST, 0, 0.4, 0);
        write_reading();
        more_text = READINGS[split];
        for (int k = 0; k < 2; k++) {
            look(SECTIONS[k]);
            found[0] += names(" cm ", "Lindverne, to the ", FIRST, LAST, 1);
            found[1] += names("20.0 degrees", "Dracaene, the dancer to", FIRST, LAST, 1);
            found[2] += names(" cm ", "Eldreda's left wrist, ", FIRST, LAST, 1);
        }

        begin();
        for (int f = FIRST; f < FRAMES; f++) for (int who = 0; who < THREE; who++) for (int b = R_FOOT; b <= R_TOE; b++) way[who][b][f][0] += (float)(0.4 * min(f - FIRST, 12) / 12);
        they_dance_the_same();
        for (int f = FIRST; f < FRAMES; f++) for (int b = R_FOOT; b <= R_TOE; b++) way[ELDREDA][b][f][0] -= (float)(0.2 * min(f - FIRST, 12) / 12);
        write_reading();
        more_text = READINGS[split];
        for (int k = 0; k < 2; k++) { look(SECTIONS[k]); found[3] += names(" % of the way", "Eldreda's right foot, 20 cm, the dancer's 40", FIRST, FIRST + 12, 8); }

        begin();
        for (int f = FIRST; f < FRAMES; f++) for (int b = L_FOOT; b <= L_TOE; b++) way[DRACAENE][b][f][0] -= (float)(0.14 * min(f - FIRST, 10) / 10);
        for (int f = BORDER - 30; f < BORDER + 30; f++) way[ELDREDA][HEAD][f][0] += (float)(0.04 * sin((f - BORDER + 30) * 3.14159265358979 / 60));    /* to one side before the border, and back after it */
        write_reading();
        more_text = READINGS[split];
        for (int k = 0; k < 2; k++) { look(SECTIONS[k]); found[4] += names("14.0 cm", "Dracaene's left foot, both outfits", FIRST, FIRST + 10, 5); found[5] += says("Heads that sway", "FAULT", "") && says(" cm  Eldreda, both outfits", "", ""); }
        const char *how = split ? "where a reading ends with the section" : "within one reading";
        static const char *const WHAT[6] = { "a wrong place", "a wrong facing", "a joint that is off", "a short step", "a foot that slides", "a head that sways" };
        for (int i = 0; i < 6; i++) {
            char what[160];
            sprintf_s(what, sizeof what, "%s across the border of two sections is told whole in both, %s", WHAT[i], how);
            check(found[i] == 2, what);
        }
    }
}

/* One reading has the dancers 12 cm aside of where the other has them. That is no step of theirs which would make up for a foot of hers that slides. */
static void readings_that_disagree(void)
{
    begin();
    for (int f = 235; f < FRAMES; f++) for (int b = L_FOOT; b <= L_TOE; b++) way[DRACAENE][b][f][0] -= (float)(0.14 * min(f - 235, 10) / 10);
    write_reading();
    read_aside = 0.12;
    write_reading_again();
    read_aside = 0;
    more_text = STUDIO_LINE FLOOR_LINE "reading 30-269 " READING_BEGINS " reading outlines.npz\nreading 270-510 " READING_BEGINS " again outlines.npz\n";
    look("2");
    check(names("14.0 cm", "Dracaene's left foot, both outfits", 235, 245, 5), "a foot that slides where one reading goes over into another is named, also if the two do not have the dancer on the same spot");
}

/* ---- Moments ---- */

enum { WIDE = 1920, HIGH_UP = 1080, GRAY = 128 };
static const wchar_t NO_PICTURE[] = L"CHECK_HAS_NO_PICTURE";
static int play_ffmpeg(void)    /* one gray picture */
{
    if (GetEnvironmentVariableW(NO_PICTURE, NULL, 0)) return 1;
    static uint8_t picture[WIDE * HIGH_UP * 4];
    memset(picture, GRAY, sizeof picture);
    _setmode(_fileno(stdout), _O_BINARY);
    return fwrite(picture, 1, sizeof picture, stdout) != sizeof picture;
}
static void stand_in_for_ffmpeg(void)
{
    wchar_t own[MAX_PATH], full[MAX_PATH], path[32768], before[32000];
    CreateDirectoryW(L"" FOLDER "\\bin", NULL);
    GetModuleFileNameW(NULL, own, MAX_PATH);
    CopyFileW(own, L"" FOLDER "\\bin\\ffmpeg.exe", FALSE);
    GetFullPathNameW(L"" FOLDER "\\bin", MAX_PATH, full, NULL);
    GetEnvironmentVariableW(L"PATH", before, _countof(before));
    swprintf_s(path, _countof(path), L"%s;%s", full, before);
    SetEnvironmentVariableW(L"PATH", path);
}

static int has_color(const unsigned char *pixels, const double at[3], const int color[3])    /* where the camera sees that place of the stage */
{
    double seen[3];
    seen_by_camera(at, seen);
    int x = (int)lround(seen[0] / seen[2] * FOCAL + MIDDLE[0]), y = (int)lround(seen[1] / seen[2] * FOCAL + MIDDLE[1]), right = 1;
    for (int k = 0; k < 3; k++) right &= abs(pixels[((size_t)y * WIDE + x) * 3 + 2 - k] - color[k]) < 12;
    return right;
}

static void moments(void)
{
    static const int WHITE[3] = { 255, 255, 255 }, ORANGE[3] = { 244, 124, 40 }, DIMMED[3] = { 102, 102, 102 };
    int wide = 0, high = 0;
    begin();
    aside(ELDREDA, ALL_OF_HER, FROM, UNTIL, 0.2, 0, 0);
    write_reading();
    DeleteFileW(L"" FOLDER "\\pictures\\frame 380, over the video.png");
    DeleteFileW(L"" FOLDER "\\pictures\\frame 380, floor from above.png");
    check(look("2 --at 380,0:07 --pictures " FOLDER "\\pictures") == FAULTS && says("At 0:06.33, frame 380", "", "") && says("At 0:07.00, frame 420", "", ""), "a moment is asked for by its frame or its time");
    check(says("Eldreda", "stands at -1.20, 5.79", "-20 cm to the right,   3 to the back, which is sure to 9"), "the table says where she stands against the dancer");    /* 3: their feet are half a centimetre higher than those of the AI model's figure, which puts them so much nearer */
    check(says("Eldreda and Lindverne are 2.20 m apart, the dancers 2.00", "", "") || says("Eldreda and Lindverne are 2.20 m apart, the dancers 1.99", "", ""), "how far from each other they are");
    check(says("from left to right: ours Eldreda < Dracaene < Lindverne; the dancers Eldreda < Dracaene < Lindverne", "", "")
              && says("from front to back: ours Dracaene < ", "", ""), "and who stands on which side of whom");
    unsigned char *over = read_png(L"" FOLDER "\\pictures\\frame 380, over the video.png", &wide, &high);
    check(over && wide == WIDE && high > HIGH_UP, "the picture of the video is there, with room for the numbers below it");
    if (over) {
        double knee[3] = { 1 - 0.1, 0.5, -0.85 }, own_knee[3] = { 1.2 - 0.1, 0.5, -0.85 };
        check(has_color(over, knee, WHITE), "the dancer's knee is drawn white on it, where the camera sees it");
        check(has_color(over, own_knee, ORANGE), "and hers in the color of her left side, 20 cm beside it");
        check(has_color(over, (double[3]){ 0.5, 1.8, 0 }, DIMMED), "the video round them is seen, a little darker");
        free(over);
    }
    unsigned char *floor = read_png(L"" FOLDER "\\pictures\\frame 420, floor from above.png", &wide, &high);
    check(floor != NULL, "and the floor from above");
    free(floor);

    look("2 --at 380");
    check(says("At 0:06.33, frame 380", "", "") && !says(".png", "", ""), "without a folder there is only the table");
    aside(ELDREDA, ALL_OF_HER, FROM - 1, FROM - 1, 0.5, 0, 0);    /* the most on both sides of where the second quarter begins */
    aside(ELDREDA, ALL_OF_HER, FROM, FROM, 0.3, 0, 0);
    look("2 --pictures " FOLDER "\\pictures");
    int count = 0, before = 0, apart = 1;
    const char *line;
    for (const char *from = said; (line = line_with(&from, "At 0:0", ", frame ", "studio's floor")) != NULL; count++) {
        int frame = atoi(strstr(line, ", frame ") + 8);
        apart &= frame - before >= 30;
        before = frame;
    }
    check(count == 4 && apart, "if no moment is asked for it chooses one from each quarter, half a second or more apart");
    check(look("2 --at 40") == CANNOT && says("Frame 40 is not of this section", "", ""), "a moment of another section is not shown, and it is said");
    check(look("2 --at 1:01.5") == CANNOT && says("Frame 3690 is not of this section", "", ""), "a time is minutes and seconds");
    check(look("2 --at now") == CANNOT && says("\"now\" is no row of moments", "", "") && look("all --at 380") == CANNOT, "nor one that nobody understands, or of no single section");
    SetEnvironmentVariableW(NO_PICTURE, L"1");
    check(look("2 --at 380 --pictures " FOLDER "\\pictures") == CANNOT && says("NOT made", "over the video.png", "") && says("floor from above.png", "", ""), "where ffmpeg has no picture it says which one is not made, and makes the other");
    SetEnvironmentVariableW(NO_PICTURE, NULL);
}

int main(void)
{
    wchar_t own[MAX_PATH];
    GetModuleFileNameW(NULL, own, MAX_PATH);
    if (!_wcsicmp(wcsrchr(own, L'\\') + 1, L"ffmpeg.exe")) return play_ffmpeg();
    if (FAILED(CoInitializeEx(NULL, COINIT_MULTITHREADED))) return 1;
    make_folders();
    stand_in_for_ffmpeg();
    write_dancers();
    write_camera();
    write_outlines(0);
    begin();
    check(look_at_it() == ALL_WELL, "where they dance as their dancers do, all is well");
    places();
    depth_in_doubt();
    facing();
    the_camera();
    sides();
    legs();
    steps();
    joints();
    high_heels();
    not_from_the_video();
    across_a_border();
    readings_that_disagree();
    moments();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
