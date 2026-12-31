/* test_hands.c: closes and opens the hands of made-up dancers, quickly and slowly, held still and carried by the arm, and looks at which the check names.
 * In:     build/tools/check.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define FOLDER "build\\tests\\hands"
#include "run_check.h"

static const char HANDS[] = "Hands that open or close quicker";
enum { FROM = 300, NEAR_IT = 2 };                       /* frames */
static const double UNTIL_FIST = 170;                   /* degrees, at both joints of a finger together */

static int part_of_hand(int b, int right) { return b == (right ? R_FINGER : L_FINGER) || (right ? b >= R_FINGER1 && b <= R_FINGER42 : b >= L_FINGER1 && b <= L_FINGER42); }

/* From frame `first` on she closes one hand within so many frames, from so many degrees to so many, and keeps it so. which: of four fingers, or all if it is 0. */
static void closes(int who, int right, int first, int takes, double from, double degrees, int which)
{
    static const int PARTS_OF[2][4][3] = { { { L_FINGER1, L_FINGER11, L_FINGER12 }, { L_FINGER, L_FINGER21, L_FINGER22 }, { L_FINGER3, L_FINGER31, L_FINGER32 }, { L_FINGER4, L_FINGER41, L_FINGER42 } },
                                            { { R_FINGER1, R_FINGER11, R_FINGER12 }, { R_FINGER, R_FINGER21, R_FINGER22 }, { R_FINGER3, R_FINGER31, R_FINGER32 }, { R_FINGER4, R_FINGER41, R_FINGER42 } } };
    for (int finger = 0; finger < 4; finger++) for (int f = first; f < FRAMES && (!which || finger == which - 1); f++) {
        const int *of = PARTS_OF[right][finger];
        const float *hand = way[who][right ? R_HAND : L_HAND][f], *root = way[who][of[0]][f];
        const double each = (from + (degrees - from) * min(f - first, takes) / takes) / 2 * 3.14159265358979 / 180, along = atan2(hand[1] - root[1], hand[0] - root[0]) + 3.14159265358979;
        const double by = right ? -each : each, x = root[0] + 0.04 * cos(along + by), y = root[1] + 0.04 * sin(along + by);
        way[who][of[1]][f][0] = (float)x;
        way[who][of[1]][f][1] = (float)y;
        way[who][of[2]][f][0] = (float)(x + 0.03 * cos(along + 2 * by));
        way[who][of[2]][f][1] = (float)(y + 0.03 * sin(along + 2 * by));
        for (int k = 0; k < 3; k++) way[who][of[k]][f][2] = hand[2];
    }
}
/* Its arm takes a hand with all its fingers so far aside, m. */
static void carries(int who, int right, int first, int takes, double by)
{
    for (int f = first; f < FRAMES; f++) for (int b = 0; b < BONES; b++) if (b == (right ? R_HAND : L_HAND) || part_of_hand(b, right)) aside(who, b, f, f, by * min(f - first, takes) / takes, 0, 0);
}
static void open_hands(void)                            /* straight ones, whatever the made-up bones are like */
{
    nothing_wrong();
    for (int who = 0; who < THREE; who++) for (int right = 0; right < 2; right++) closes(who, right, 0, 1, 0, 0, 0);
}
static int is_named(const char *who, int first, int takes) { return names("frames", who, first, first + takes, NEAR_IT); }
static int is_told(const char *who) { return says("closes by", who, "") || says("opens by", who, ""); }

static void quick_ones(void)
{
    open_hands();
    closes(ELDREDA, 0, FROM, 5, 0, UNTIL_FIST, 0);
    closes(LINDVERNE, 1, FROM, 14, 0, UNTIL_FIST, 0);
    closes(DRACAENE, 0, FROM, 4, 0, 40, 0);
    closes(DRACAENE, 1, FROM, 4, 0, UNTIL_FIST, 1);
    check(look("2") != CANNOT && is_named("Eldreda's left hand", FROM, 5) && says("closes by 170 degrees", "Eldreda's left hand", "no line moves it"), "a hand that is a fist within 5 frames is named, with the lines that move it");
    check(!is_told("Eldreda's right hand"), "the other one is not");
    check(!is_told("Lindverne's right hand"), "nor one that takes 14 frames");
    check(!is_told("Dracaene's left hand"), "nor one that closes only a little");
    check(!is_told("Dracaene's right hand"), "nor a single finger");

    open_hands();
    closes(ELDREDA, 0, FROM - 40, 40, 0, 30, 0);
    closes(ELDREDA, 0, FROM, 5, 30, UNTIL_FIST, 0);
    check(look("2") != CANNOT && is_told("Eldreda's left hand"), "nor does it help that it crept a little before");

    open_hands();
    closes(ELDREDA, 1, 0, 1, 0, UNTIL_FIST, 0);
    for (int f = FROM; f < FRAMES; f++) for (int b = 0; b < BONES; b++) if (part_of_hand(b, 1)) for (int k = 0; k < 3; k++) way[ELDREDA][b][f][k] = way[LINDVERNE][b][f][k];
    check(look("2") != CANNOT && says("opens by 170 degrees", "Eldreda's right hand", ""), "one that springs open is named too");
}

static void carried_ones(void)
{
    open_hands();
    carries(ELDREDA, 0, FROM, 6, 0.3);
    carries(LINDVERNE, 0, FROM, 6, 0.03);
    closes(ELDREDA, 0, FROM, 5, 0, UNTIL_FIST, 0);
    closes(LINDVERNE, 0, FROM, 5, 0, UNTIL_FIST, 0);
    check(look("2") != CANNOT && !is_told("Eldreda's left hand"), "a hand that closes as the arm throws it is well");
    check(is_told("Lindverne's left hand"), "one that the arm hardly moves is not");
}

int main(void)
{
    make_folders();
    write_dancers();
    open_hands();
    check(look("2") != CANNOT && says("ok ", HANDS, ""), "hands that stay as they are are well");
    quick_ones();
    carried_ones();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
