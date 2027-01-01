/* test_change_soft_hands.c: has a dancer's hand flop over and back at the wrist within a few frames, and looks from outside whether soft-hands gives that more frames, by the same way, and does nothing else.
 * In:     build/tools/change.exe, and made-up dancers whose left hand is bent first
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_soft_hands"
#include "made_up_moves.h"

enum { COMES = 300, WHOLE = 321, FLOPS = 350, IS_OVER = 395, GOES = 470, GONE = 492, MOST = 8, HALF_A_STEP = 11 };    /* MOST: degrees a frame; HALF_A_STEP: degrees, as the flop itself goes by 21 from one frame to the next */
#define FLOP "change 350-440 Eldreda left-hand turn 70 back comes 5 goes 5\n"
static struct result flopping;                                      /* with that line alone */

static struct turn on_forearm(const struct result *r, int outfit, int right, int f)
{
    const struct posed p = at_frame(r, ELDREDA, outfit, f);
    return then(undone(p.round[FOREARM + right * RIGHT]), p.round[HAND + right * RIGHT]);
}
static double apart(struct turn a, struct turn b)                   /* degrees */
{
    const struct turn t = then(a, undone(b));
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / PI;
}
static double steps(const struct result *r, int outfit, int right, int f) { return apart(on_forearm(r, outfit, right, f + 1), on_forearm(r, outfit, right, f)); }    /* from one frame to the next */
static double fastest(const struct result *r, int outfit)
{
    double most = 0;
    for (int f = WHOLE; f < GOES; f++) most = fmax(most, steps(r, outfit, 0, f));
    return most;
}

static void a_flop_takes_longer(void)
{
    struct result r = changed(FLOP "change 300-492 Eldreda hands soft-hands 8 comes 20 goes 20\n", "soft");
    for (int outfit = 0; outfit < 2; outfit++) {
        const double was = fastest(&flopping, outfit), is = fastest(&r, outfit);
        double over = 0, arms = 0, other = 0, astray = 0;
        for (int f = COMES; f <= GONE; f++) {
            const struct posed now = at_frame(&r, ELDREDA, outfit, f), before = at_frame(&flopping, ELDREDA, outfit, f);
            for (int right = 0; right < 2; right++) arms = fmax(arms, length_of(off(now.at[HAND + right * RIGHT], before.at[HAND + right * RIGHT])));
            other = fmax(other, apart(on_forearm(&r, outfit, 1, f), on_forearm(&flopping, outfit, 1, f)));
            double nearest = 360;                    /* to any pose that the hand went through */
            for (int k = COMES; k <= GONE; k++) nearest = fmin(nearest, apart(on_forearm(&r, outfit, 0, f), on_forearm(&flopping, outfit, 0, k)));
            astray = fmax(astray, nearest);
        }
        over = apart(on_forearm(&r, outfit, 0, IS_OVER), on_forearm(&flopping, outfit, 0, IS_OVER));
        if (was < 2 * MOST || is > MOST * 1.1 || over > 0.5 || astray > HALF_A_STEP) printf("  %.1f degrees a frame, and was %.1f; %.2f off where it lies over; %.1f off its way\n", is, was, over, astray);
        check(was >= 2 * MOST, "the hand flops over much too fast at first");
        check(is <= MOST * 1.1, "and then no faster than was said, but for a little");
        check(over <= 0.5, "it gets over as far as it did");
        check(astray <= HALF_A_STEP, "and by the way it took");
        check(arms < 1e-6, "the arms go as they went");
        check(other < 0.01, "and so does the other hand, which is slow");
    }
    check(only_there(&r, ELDREDA, COMES, GONE) && same_file(&r, &flopping, DRACAENE), "and nobody else, and nothing outside, is changed");
    free_result(&r);
}

static void what_is_slow_stays(void)
{
    struct result r = changed("change 300-492 Eldreda hands soft-hands 40 comes 20 goes 20\n", "stays");
    check(same_dances(&r, &as_it_was), "hands that are slow already stay as they are, to the last bit");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 300-492 Eldreda hands soft-hands\n", "soft-hands needs") && refused("change 300-492 Eldreda hands soft-hands 3\n", "soft-hands needs") && refused("change 300-492 Eldreda hands soft-hands 41\n", "soft-hands needs"), "soft-hands wants to be told how fast, and not anything");
    check(refused("change 300-492 Eldreda arms soft-hands 11\n", "soft-hands needs"), "and it is for hands alone");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    flopping = changed(FLOP, "flopping");
    a_flop_takes_longer();
    what_is_slow_stays();
    what_cannot_be();
    free_result(&flopping);
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
