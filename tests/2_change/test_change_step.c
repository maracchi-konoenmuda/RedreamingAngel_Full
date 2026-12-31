/* test_change_step.c: has a foot make one single step, and another one stay planted, and looks from outside whether it lifts once, lands once and stands on one spot.
 * In:     build/tools/change.exe, and made-up dancers
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_step"
#include "made_up_moves.h"

enum { LIFTS = 341, LANDS = 369 };                                    /* of her left foot, a frame inside of when it is in the air anyway: before and after it stands */
static const double ARC_HIGH = 0.02, ARC_ASIDE = 0.03;                       /* m */

static struct place ball_at(const struct result *r, int who, int outfit, int f, int right) { struct posed p = at_frame(r, who, outfit, f); return p.at[TOE + right * RIGHT]; }

/* How often the ball of her left foot goes up and comes down again by more than a hair. */
static int hops(const struct result *r, int who)
{
    static const double HAIR = 0.002;                                 /* m */
    double low = INFINITY, high = 0;
    int count = 0, up = 0;
    for (int f = LIFTS - 5; f <= LANDS + 5; f++) {
        double is = ball_at(r, who, 0, f, 0).y;
        if (!up) { low = fmin(low, is); if (is > low + HAIR) { up = 1; high = is; } }
        else { high = fmax(high, is); if (is < high - HAIR) { up = 0; low = is; count++; } }
    }
    return count;
}

static void one_single_step(void)
{
    static const char HOPS[] = "change 347-363 Eldreda left-leg place down 0.055 comes 5 goes 5\n";
    struct result r = changed(HOPS, "hops");
    check(hops(&r, ELDREDA) == 2, "a foot that comes down halfway hops: this is what is to be cured");
    free_result(&r);
    r = changed("change 347-363 Eldreda left-leg place down 0.055 comes 5 goes 5\nchange 330-380 Eldreda left-leg step 341-369 up 0.02 front 0.03\n", "one-step");
    check(hops(&r, ELDREDA) == 1, "whatever it did in between, it lifts once and lands once");
    double most = 0, off_way = 0, ends = 0;
    for (int outfit = 0; outfit < 2; outfit++) {
        const struct place from = ball_at(&as_it_was, ELDREDA, outfit, LIFTS, 0), to = ball_at(&as_it_was, ELDREDA, outfit, LANDS, 0);
        double top = 0;
        for (int f = LIFTS; f <= LANDS; f++) top = fmax(top, ball_at(&r, ELDREDA, outfit, f, 0).y - from.y);
        most = fmax(most, fabs(top - ARC_HIGH));
        off_way = fmax(off_way, length_of(off(ball_at(&r, ELDREDA, outfit, (LIFTS + LANDS) / 2, 0), sum(by(sum(from, to), 0.5), (struct place){ 0, ARC_HIGH, ARC_ASIDE }))));
        for (int k = 0; k < 2; k++) ends = fmax(ends, length_of(moved_by(&r, ELDREDA, outfit, k ? LANDS : LIFTS, TOE)));
    }
    if (most > 0.001 || off_way > 0.002 || ends > 0.0002) printf("  %.4f m from as high as it is to go, %.4f m off its way halfway, %.4f m from where it lifts and lands\n", most, off_way, ends);
    check(most <= 0.001, "it goes as high as is asked for");
    check(off_way <= 0.002, "halfway it is so far aside of the straight way as is asked for");
    check(ends <= 0.0002, "it lifts and lands where it did");
    nothing_else_of(&r, ELDREDA, 330, 380, "she makes one step, and nothing else is touched, slides or jumps");
    free_result(&r);
}

static void no_way_past_the_end(void)                                 /* the foot is still fast where the line has it land, as it is on its way there */
{
    struct result r = changed("change 342-368 Eldreda left-leg place right 0.25 comes 8 goes 8\nchange 330-380 Eldreda left-leg step 341-361 up 0.02\n", "fast-end");
    const double lands = ball_at(&r, ELDREDA, 0, 361, 0).x;
    double past = 0, back = 0;
    const double ahead = lands > ball_at(&r, ELDREDA, 0, 341, 0).x ? 1 : -1;
    for (int f = 342; f <= 361; f++) {
        const double is = ball_at(&r, ELDREDA, 0, f, 0).x;
        past = fmax(past, ahead * (is - lands));
        back = fmax(back, ahead * (ball_at(&r, ELDREDA, 0, f - 1, 0).x - is));
    }
    if (past > 0.0002 || back > 0.0002) printf("  %.4f m past its end, %.4f m backwards\n", past, back);
    check(past <= 0.0002 && back <= 0.0002, "it goes to where it lands and never past it, nor back");
    free_result(&r);
}

static void it_stays_planted(void)
{
    enum { WHOLE = 484, SPOT = 492, UNTIL = 496 };                    /* her right foot comes home until 490, and is dragged along the last centimeters */
    struct result r = changed("change 470-502 Dracaene right-leg planted 492 comes 14 goes 6\n", "planted");
    double slid = 0, was = 0, high = 0;
    for (int outfit = 0; outfit < 2; outfit++) {
        const struct place spot = ball_at(&as_it_was, DRACAENE, outfit, SPOT, 1);
        for (int f = WHOLE; f <= UNTIL; f++) {
            struct place is = off(ball_at(&r, DRACAENE, outfit, f, 1), spot), before = off(ball_at(&as_it_was, DRACAENE, outfit, f, 1), spot);
            slid = fmax(slid, hypot(is.x, is.z));
            was = fmax(was, hypot(before.x, before.z));
            high = fmax(high, fabs(is.y - before.y));
        }
    }
    if (slid > 0.0002 || high > 0.0002 || was < 0.01) printf("  slides by %.4f m, and by %.4f m before; %.4f m higher or lower\n", slid, was, high);
    check(was >= 0.01, "a foot that slides over the floor");
    check(slid <= 0.0002, "stays with its ball on the spot of the frame that is named");
    check(high <= 0.0002, "and is as high over the floor as it was");
    nothing_else_of(&r, DRACAENE, 470, 502, "she stands on that foot, and nothing else is touched or jumps");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 330-380 Eldreda legs step 341-369 up 0.02\n", "step needs") && refused("change 330-380 Eldreda body step 341-369 up 0.02\n", "step needs"), "one step is of one foot");
    check(refused("change 330-380 Eldreda left-leg step 341 up 0.02\n", "step needs"), "it takes some frames");
    check(refused("change 330-380 Eldreda left-leg step 341-369\n", "step needs"), "it says how high it goes");
    check(refused("change 350-380 Eldreda left-leg step 341-369 up 0.02\n", "have to lie between"), "it lies within the change");
    check(refused("change 330-380 Eldreda legs planted 372\n", "planted needs") && refused("change 330-380 Eldreda left-leg planted\n", "planted needs"), "planted is one foot, by one frame");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    one_single_step();
    no_way_past_the_end();
    it_stays_planted();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
