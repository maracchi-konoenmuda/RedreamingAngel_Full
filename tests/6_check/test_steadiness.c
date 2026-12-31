/* test_steadiness.c: puts each fault of how she gets from one place to the next once into a made-up dance: joints that tremble, a head and a hand that go to and fro, hips that brake; and
 *                    looks at which lines of the dance's text are named.
 * In:     build/tools/check.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define FOLDER "build\\tests\\steadiness"
#include "run_check.h"

static const char TREMBLES[] = "bend to and fro", TWITCHES[] = "Head and hands that go to and fro", BRAKES[] = "Hips that brake";
enum { FROM = 320, UNTIL = 380 };                       /* frames of the dance, in the second section */
enum { WOBBLE = 12, SLOW = 90 };                        /* frames that one to and fro takes: a trembling, and a move that anyone sees as one */
enum { WITHIN = 12 };                                   /* frames; it is told by the middle of the 0.4 s in which it is seen */

static void begin(void)
{
    nothing_wrong();
    they_dance_the_same();
    memset(unsure, 0, sizeof unsure);
    more_text = STUDIO_LINE FLOOR_LINE READING_LINE;
}
static int look_at_it(void)
{
    write_reading();
    return look("2");
}
static int is_well(const char *check) { return says("ok ", check, ""); }

/* m; begins and ends where it was. */
static void sways(int who, enum bone bone, int first, int last, int takes, double x, double y, double z)
{
    for (int f = first; f <= last; f++) {
        const double by = sin((f - first) * 2 * 3.14159265358979 / takes);
        aside(who, bone, f, f, x * by, y * by, z * by);
    }
}

static void joints(void)
{
    begin();
    sways(ELDREDA, L_CALF, FROM, UNTIL, WOBBLE, 0.04, 0, 0);
    sways(LINDVERNE, R_CALF, FROM, UNTIL, WOBBLE, 0, 0, 0.04);    /* to the camera and back: nobody sees that */
    sways(DRACAENE, L_CALF, FROM, UNTIL, WOBBLE, 0.005, 0, 0);
    check(look_at_it() == FAULTS && names("to and fro, the dancer's 0", "Eldreda's left knee", FROM, UNTIL, WITHIN), "a knee that trembles where the dancer's does not is named");
    check(!says("to and fro", "Lindverne's right knee", ""), "not one that does so only in depth, where the picture shows the dancer's");
    check(!says("to and fro", "Dracaene's left knee", ""), "nor one that hardly does");
    check(is_well(BRAKES) && is_well(TWITCHES), "and hips, head and hands are well");

    begin();
    sways(LINDVERNE, R_CALF, FROM, UNTIL, WOBBLE, 0, 0, 0.04);
    unsure[LINDVERNE][R_KNEE_SEEN] = 1;
    check(look_at_it() == FAULTS && names("to and fro, the dancer's 0", "Lindverne's right knee", FROM, UNTIL, WITHIN), "where the picture does not show the dancer's knee, depth has to do");

    begin();
    sways(ELDREDA, L_CALF, FROM, UNTIL, WOBBLE, 0.04, 0, 0);
    they_dance_the_same();
    check(look_at_it() != CANNOT && is_well(TREMBLES), "one whose dancer's trembles too is well");

    begin();
    sways(ELDREDA, L_CALF, FROM + 4, FROM + 4 + WOBBLE, 2 * WOBBLE, -0.08, 0, 0);    /* out and back once: what goes on looks the same four frames later */
    they_dance_the_same();
    nothing_wrong();
    sways(ELDREDA, L_CALF, FROM, FROM + WOBBLE, 2 * WOBBLE, -0.08, 0, 0);
    check(look_at_it() != CANNOT && is_well(TREMBLES), "even if she is four frames early");

    begin();
    for (int f = FROM; f < FRAMES; f++) aside(ELDREDA, L_CALF, f, f, -0.15 * min(f - FROM, 20) / 20, 0, 0);
    check(look_at_it() != CANNOT && is_well(TREMBLES), "and one that goes one way and stays there does not tremble, however quick it is");
}

static void head_and_hands(void)
{
    begin();
    sways(LINDVERNE, R_HAND, FROM, UNTIL, WOBBLE, 0.03, 0, 0);
    sways(DRACAENE, HEAD, FROM, UNTIL, WOBBLE, 0, 0.03, 0);
    sways(ELDREDA, L_HAND, FROM, UNTIL, WOBBLE, 0, 0, 0.05);
    check(look_at_it() == FAULTS && names("cm to and fro, the dancer's 0", "Lindverne's right wrist", FROM, UNTIL, WITHIN), "a hand that goes to and fro where the dancer's is still is named");
    check(names("cm to and fro, the dancer's 0", "Dracaene's head", FROM, UNTIL, WITHIN), "and a head");
    check(!says("cm to and fro", "Eldreda's left wrist", ""), "but not one that only goes nearer and further away");

    unsure[LINDVERNE][R_WRIST_SEEN] = 1;
    check(look_at_it() == FAULTS && !says("cm to and fro", "Lindverne's right wrist", ""), "nor where the picture does not show the dancer's hand");
    check(says("not looked at", "Lindverne's right wrist", "as the dancer is never seen there for long enough"), "and that is said");

    begin();    /* nothing is wrong, or its check would say that instead */
    unsure[LINDVERNE][R_WRIST_SEEN] = 1;
    unsure_from = FROM;
    unsure_until = UNTIL - 1;
    check(look_at_it() == NOT_ALL_MEASURED && says("NOT ALL SEEN", TWITCHES, ""), "if it is shown for a part of the time only, it says that not all was seen");
    unsure_from = 0;
    unsure_until = FRAMES - 1;

    begin();
    sways(LINDVERNE, R_HAND, FROM, FROM + SLOW, SLOW, 0.05, 0, 0);
    for (int f = FROM; f < FRAMES; f++) aside(DRACAENE, L_HAND, f, f, -0.3 * min(f - FROM, 15) / 15, 0, 0);
    check(look_at_it() != CANNOT && is_well(TWITCHES), "a slow way there and back, and a quick one there, are moves");
}

/* One reading has the dancers 12 cm aside of where the other has them. Both hands go on to the other side meanwhile. */
static void where_two_readings_meet(void)
{
    begin();
    for (int f = FROM; f < FRAMES; f++) aside(LINDVERNE, R_HAND, f, f, -0.4 * min(f - FROM, UNTIL - FROM) / (UNTIL - FROM), 0, 0);
    they_dance_the_same();
    write_reading();
    read_aside = 0.12;
    write_reading_again();
    read_aside = 0;
    more_text = STUDIO_LINE FLOOR_LINE JOINED_READING_LINES;
    check(look("2") != CANNOT && is_well(TWITCHES) && is_well(BRAKES) && is_well(TREMBLES), "where one reading goes over into another nothing goes to and fro for that");
    sways(LINDVERNE, R_HAND, JOINED_AT - 6, JOINED_AT + 6, WOBBLE, 0, 0.03, 0);
    check(look("2") == FAULTS && names("cm to and fro, the dancer's 0", "Lindverne's right wrist", JOINED_AT, JOINED_AT, WITHIN), "and it hides no hand that does");
}

/* 50 cm to one side in a second. brakes: stands still for a moment on the way and then hurries. */
static double way_aside(int f, int brakes)
{
    enum { TAKES = 60, STOPS = 26, GOES_ON = 34 };
    const int at = min(max(f - FROM, 0), TAKES);
    return 0.5 * (!brakes || at < STOPS ? at / (double)TAKES : at < GOES_ON ? STOPS / (double)TAKES : (STOPS + (at - GOES_ON) * (double)(TAKES - STOPS) / (TAKES - GOES_ON)) / TAKES);
}
static void goes_aside(int who, int brakes) { for (int f = 0; f < FRAMES; f++) aside(who, ALL_OF_HER, f, f, way_aside(f, brakes), 0, 0); }
static void their_way(int who, int brakes) { for (int i = 0; i < SEEN; i++) for (int f = 0; f < FRAMES; f++) theirs[who][i][f][0] += (float)way_aside(f, brakes); }
static void hips(void)
{
    begin();
    their_way(ELDREDA, 0);
    their_way(LINDVERNE, 0);
    their_way(DRACAENE, 1);
    goes_aside(ELDREDA, 1);
    goes_aside(LINDVERNE, 0);
    goes_aside(DRACAENE, 1);
    check(look_at_it() == FAULTS && names("cm/s slower for a moment, the dancer's 0", "Eldreda's hips", FROM + 30, FROM + 30, 8), "hips that stop for a moment on their way are named, where the dancer's go on");
    check(!says("slower for a moment", "Lindverne's hips", ""), "hips that go on are not");
    check(!says("slower for a moment", "Dracaene's hips", ""), "nor are those whose dancer stops too");
    check(is_well(TREMBLES) && is_well("Places:"), "and no joint trembles of that, nor does anyone stand elsewhere");
}

/* The dance's text of the tests has no such lines, so their numbers are those behind its last one. They go by the timeline, where the trembling is at its worst round frame 387. */
static void lines(void)
{
    enum { SHORT_FROM = 345, SHORT_UNTIL = 369 };
    static const char CHANGES[] = "change 380-390 Eldreda left-leg place front 0.01 comes 2 goes 2\n"      /* 1: comes and goes there */
                                  "change 310-460 Eldreda hips place front 0.01 comes 2 goes 2\n"          /* 2: lasts */
                                  "change 380-390 Eldreda right-arm place front 0.01 comes 2 goes 2\n"     /* 3: another part */
                                  "change 380-390 Lindverne left-leg place front 0.01 comes 2 goes 2\n"    /* 4: another dancer */
                                  "change 40-60 Eldreda left-leg place front 0.01 comes 2 goes 2\n";       /* 5: at another time */
    char text[1024], line[128];
    int count = 1;
    begin();
    sways(ELDREDA, L_CALF, SHORT_FROM, SHORT_UNTIL, WOBBLE, 0.04, 0, 0);
    check(look_at_it() == FAULTS && says("Eldreda's left knee", "; no line moves it", ""), "if no line of the dance's text moves the leg, it says so");
    sprintf_s(text, sizeof text, "%s%s", STUDIO_LINE FLOOR_LINE READING_LINE, CHANGES);
    more_text = text;
    for (const char *at = STEPS_TEXT; *at; at++) count += *at == '\n';
    for (const char *at = STUDIO_LINE FLOOR_LINE READING_LINE; *at; at++) count += *at == '\n';
    sprintf_s(line, sizeof line, "; moved by line %d, %d, both outfits", count, count + 1);
    check(look_at_it() == FAULTS && says("Eldreda's left knee", line, ""), "otherwise it names those that do: first those that begin or end there, then those that last, and no others");
}

int main(void)
{
    make_folders();
    write_dancers();
    write_camera();
    write_outlines(0);
    begin();
    check(look_at_it() == ALL_WELL, "where they move as their dancers do, all is well");
    joints();
    head_and_hands();
    where_two_readings_meet();
    hips();
    lines();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
