/* test_bounce.c: has made-up dancers go up and down on the beat, and hers more or less with them, and looks at whom the check names.
 * In:     build/tools/check.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define FOLDER "build\\tests\\bounce"
#include "run_check.h"

static const char BOUNCE[] = "Hips that go up and down less";
enum { A_BEAT = 30, FROM = 300, UNTIL = 440 };          /* frames; the made-up song has 120 beats a minute. The second section begins at 240 */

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

/* All above her knees goes up and down by so much, m, and the knees half as far. */
static void goes_up_and_down(int who, int first, int last, int takes, double by)
{
    for (int f = first; f <= last; f++) for (int b = PELVIS; b < BONES; b++) {
        if (b == L_FOOT || b == R_FOOT || b == L_TOE || b == R_TOE) continue;
        aside(who, b, f, f, 0, by * sin((f - first) * 2 * 3.14159265358979 / takes) * (b == L_CALF || b == R_CALF ? 0.5 : 1), 0);
    }
}

static void on_the_beat(void)
{
    begin();
    goes_up_and_down(ELDREDA, FROM, UNTIL, A_BEAT, 0.05);
    goes_up_and_down(LINDVERNE, FROM, UNTIL, A_BEAT, 0.05);
    goes_up_and_down(DRACAENE, FROM, UNTIL, A_BEAT, 0.012);
    they_dance_the_same();
    nothing_wrong();
    goes_up_and_down(ELDREDA, FROM, UNTIL, A_BEAT, 0.02);
    goes_up_and_down(LINDVERNE, FROM, UNTIL, A_BEAT, 0.04);
    check(look_at_it() == FAULTS && names("up and down, the dancer's", "Eldreda's hips", FROM, UNTIL, A_BEAT), "hips that keep 40 % of the dancer's bounce are named");
    check(says("cm up and down, the dancer's", "Eldreda's hips", "; no line moves it"), "with how far both go, and which lines of the dance's text move them");
    check(!says("up and down, the dancer's", "Lindverne's hips", ""), "hips that keep 80 % are not");
    check(!says("up and down, the dancer's", "Dracaene's hips", ""), "nor those of one whose dancer hardly bounces");

    begin();
    goes_up_and_down(ELDREDA, FROM, UNTIL, A_BEAT, 0.02);
    goes_up_and_down(LINDVERNE, FROM, UNTIL, A_BEAT, 0.05);
    they_dance_the_same();
    nothing_wrong();
    goes_up_and_down(ELDREDA, FROM, UNTIL, A_BEAT, 0.05);
    goes_up_and_down(LINDVERNE, FROM + 6, UNTIL, A_BEAT, 0.05);
    check(look_at_it() != CANNOT && says("ok ", BOUNCE, ""), "whoever bounces more than the dancer, or a little late, is well");
}

static void slowly_and_once(void)
{
    begin();
    goes_up_and_down(ELDREDA, 260, 260 + 6 * A_BEAT, 6 * A_BEAT, 0.05);
    goes_up_and_down(LINDVERNE, FROM, FROM + A_BEAT / 2, A_BEAT, -0.05);
    they_dance_the_same();
    nothing_wrong();
    check(look_at_it() != CANNOT && !says("up and down, the dancer's", "Eldreda's hips", ""), "a slow way down and up is no bounce");
    check(!says("up and down, the dancer's", "Lindverne's hips", ""), "nor is one dip");
}

static void hidden(void)
{
    begin();
    goes_up_and_down(ELDREDA, FROM, UNTIL, A_BEAT, 0.05);
    they_dance_the_same();
    nothing_wrong();
    unsure[ELDREDA][L_HIP_SEEN] = 1;
    check(look_at_it() == FAULTS && says("up and down, the dancer's", "Eldreda's hips", ""), "one hip is enough to see it by");
    unsure[ELDREDA][R_HIP_SEEN] = 1;
    check(look_at_it() != CANNOT && !says("up and down, the dancer's", "Eldreda's hips", ""), "where the picture shows neither nothing is judged");
    check(says("not looked at", "Eldreda's hips", "as the dancer is never seen there for long enough"), "and that is said");

    begin();
    goes_up_and_down(LINDVERNE, 340, 370, 60, -0.5);
    goes_up_and_down(ELDREDA, 380, 380 + 3 * A_BEAT, A_BEAT, 0.05);
    they_dance_the_same();
    nothing_wrong();
    unsure[LINDVERNE][L_HIP_SEEN] = unsure[LINDVERNE][R_HIP_SEEN] = 1;
    unsure[ELDREDA][L_HIP_SEEN] = unsure[ELDREDA][R_HIP_SEEN] = 1;
    unsure_from = 335;
    unsure_until = 375;
    check(look_at_it() != CANNOT && !says("up and down, the dancer's", "Lindverne's hips", ""), "where the dancer goes behind another and is guessed far too low, nothing beside it is judged by that");
    check(says("up and down, the dancer's", "Eldreda's hips", ""), "but what the dancer does after that is");
    unsure_from = 0;
    unsure_until = FRAMES - 1;
}

int main(void)
{
    make_folders();
    write_dancers();
    write_camera();
    write_outlines(0);
    on_the_beat();
    slowly_and_once();
    hidden();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
