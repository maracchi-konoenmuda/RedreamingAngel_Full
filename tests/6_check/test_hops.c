/* test_hops.c: has made-up dancers hop on one leg and leap from both, and hers with them or not, and looks at which hop the check names.
 * In:     build/tools/check.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define FOLDER "build\\tests\\hops"
#include "run_check.h"

static const char HOPS[] = "Hops that only one of both makes";
enum { FIRST = 300, NEXT = 330, LASTS = 12 };           /* frames of the dance: when the first and the second hop are highest, and how long one lasts */
enum { NEAR_IT = 3 };                                   /* frames */
static const double HOP = 0.08, SPRING = 0.07, LEAP = 0.15;    /* m */

static void begin(void)
{
    nothing_wrong();
    memset(unsure, 0, sizeof unsure);
    more_text = STUDIO_LINE FLOOR_LINE READING_LINE;
}
static int look_at_it(void)
{
    write_reading();
    return look("2");
}

static void lifts_right_foot(int who)
{
    aside(who, R_CALF, 250, 420, 0, 0.1, 0.2);
    aside(who, R_FOOT, 250, 420, 0, 0.3, 0);
    aside(who, R_TOE, 250, 420, 0, 0.3, 0);
}
/* feet: whether they go up too, or she only straightens her knees. */
static void hops_at(int who, int highest, double by, int feet)
{
    for (int f = highest - LASTS / 2; f <= highest + LASTS / 2; f++) for (int b = PELVIS; b < BONES; b++) {
        if (!feet && (b == L_FOOT || b == R_FOOT || b == L_TOE || b == R_TOE)) continue;
        aside(who, b, f, f, 0, by * pow(cos((f - highest) * 3.14159265358979 / LASTS), 2), 0);
    }
}
static int is_named(const char *who, int highest) { return names("feet go up by", who, highest - LASTS / 2, highest + LASTS / 2, NEAR_IT); }

static void on_one_leg(void)
{
    begin();
    for (int who = 0; who < THREE; who++) { lifts_right_foot(who); hops_at(who, FIRST, HOP, 1); }
    hops_at(DRACAENE, NEXT, HOP, 1);
    they_dance_the_same();
    nothing_wrong();
    for (int who = 0; who < THREE; who++) lifts_right_foot(who);
    hops_at(ELDREDA, FIRST, HOP, 0);
    hops_at(LINDVERNE, FIRST + 4, 0.6 * HOP, 1);
    hops_at(DRACAENE, FIRST, HOP, 1);
    check(look_at_it() == FAULTS && is_named("Eldreda's feet", FIRST), "a hop that the dancer makes and hers does not is named, though her hips go up");
    check(says("feet go up by 0 cm, the dancer's by 7; no line moves it", "Eldreda's feet", ""), "with how far both go, and which lines of the dance's text move them");
    check(!says("feet go up by", "Lindverne's feet", ""), "one that is lower and a little late is not");
    check(is_named("Dracaene's feet", NEXT) && !is_named("Dracaene's feet", FIRST), "and each hop is told by itself");
}

static void only_hers(void)
{
    begin();
    for (int who = 0; who < THREE; who++) lifts_right_foot(who);
    they_dance_the_same();
    hops_at(ELDREDA, FIRST, HOP, 1);
    hops_at(LINDVERNE, FIRST, HOP, 0);
    check(look_at_it() == FAULTS && is_named("Eldreda's feet", FIRST) && says("feet go up by 7 cm, the dancer's by 0", "Eldreda's feet", ""), "a hop of hers where the dancer stands is named");
    check(!says("feet go up by", "Lindverne's feet", ""), "but not hips that go up over a foot that stands");
}

static void from_both_feet(void)
{
    begin();
    hops_at(ELDREDA, FIRST, LEAP, 1);
    hops_at(LINDVERNE, FIRST, SPRING, 1);
    they_dance_the_same();
    nothing_wrong();
    check(look_at_it() == FAULTS && is_named("Eldreda's feet", FIRST), "a leap from both feet that hers does not make is named");
    check(!says("feet go up by", "Lindverne's feet", ""), "a small spring on both is not");
}

static void hidden(void)
{
    begin();
    lifts_right_foot(ELDREDA);
    hops_at(ELDREDA, FIRST, HOP, 1);
    they_dance_the_same();
    nothing_wrong();
    lifts_right_foot(ELDREDA);
    unsure[ELDREDA][R_BALL_SEEN] = 1;
    check(look_at_it() == FAULTS && is_named("Eldreda's feet", FIRST), "the foot in the air need not be seen");
    unsure[ELDREDA][L_BALL_SEEN] = 1;
    check(look_at_it() != CANNOT && !says("feet go up by", "Eldreda's feet", ""), "where the picture does not show the one that hops nothing is judged");
    check(says("not looked at", "Eldreda's feet", "as the picture does not show it surely"), "and that is said");
}

int main(void)
{
    make_folders();
    write_dancers();
    write_camera();
    write_outlines(0);
    begin();
    they_dance_the_same();
    check(look_at_it() == ALL_WELL && says("ok ", HOPS, ""), "where nobody hops all is well");
    on_one_leg();
    only_hers();
    from_both_feet();
    hidden();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
