/* test_change_sure_feet.c: has a foot in the air waver, and looks from outside whether sure-feet takes it along one arc, puts a foot down that skims the floor after its step, and does nothing else.
 * In:     build/tools/change.exe, and made-up dancers one of whose feet is spoilt first
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_sure_feet"
#include "made_up_moves.h"

/* The left foot comes down from its step at 364, and stands until 420; the right one is in the air from 300 to 330. */
enum { COMES = 280, WHOLE = 290, GOES = 480, GONE = 500, SKIMS = 364, RESTS = 368, STILL = 400, LEAVES = 416, STEP_UP = 300, STEP_DOWN = 330 };
#define WAVER "change 307-323 Eldreda right-leg place down 0.04 comes 8 goes 8\n"
#define SURE "change 280-500 Eldreda legs sure-feet 0.03 comes 10 goes 20\n"
static struct result spoilt;                                         /* with the first line alone */

static double sole(const struct result *r, int outfit, int right, int f) { const struct posed p = at_frame(r, ELDREDA, outfit, f); return lowest_of_sole(&p, right); }
static struct place ball(const struct result *r, int outfit, int right, int f) { const struct posed p = at_frame(r, ELDREDA, outfit, f); return p.at[TOE + right * RIGHT]; }

static void who_stands_is_on_the_floor(const struct result *r)
{
    double skimmed = 0, off_floor = 0, goes = 0;
    for (int outfit = 0; outfit < 2; outfit++) {
        const double floor = sole(&spoilt, outfit, 0, STILL);        /* the shoe of the other outfit is a little thicker */
        skimmed = fmax(skimmed, sole(&spoilt, outfit, 0, SKIMS) - floor);
        for (int f = SKIMS; f <= LEAVES; f++) {
            const struct place way = off(ball(r, outfit, 0, f), ball(r, outfit, 0, RESTS));
            off_floor = fmax(off_floor, fabs(sole(r, outfit, 0, f) - floor));
            if (f >= RESTS) goes = fmax(goes, hypot(way.x, way.z));
        }
    }
    if (skimmed < 0.005 || off_floor > 0.001 || goes > 0.001) printf("  skimmed at %.4f m, is off the floor by %.4f and goes %.4f\n", skimmed, off_floor, goes);
    check(skimmed >= 0.005, "before it her foot skims the floor as it lands");
    check(off_floor <= 0.001, "a foot that stands has its sole on the floor");
    check(goes <= 0.001, "and its ball on one spot");
}

static int turns_back(const struct result *r, int outfit)           /* how often the right foot goes from up to down, or from down to up, in the air */
{
    enum { ALREADY_UP = 5 };                                         /* mm; on the floor the last digits waver */
    const double floor = sole(r, outfit, 1, STILL);
    int times = 0;
    for (int f = STEP_UP + 3; f < STEP_DOWN - 3; f++) {
        const double before = sole(r, outfit, 1, f) - sole(r, outfit, 1, f - 1), after = sole(r, outfit, 1, f + 1) - sole(r, outfit, 1, f);
        times += before * after < 0 && sole(r, outfit, 1, f) - floor > ALREADY_UP / 1000.0;
    }
    return times;
}
static int lands(const struct result *r, int outfit) { int f = (STEP_UP + STEP_DOWN) / 2; while (f < GOES && sole(r, outfit, 1, f) - sole(r, outfit, 1, STILL) > 0.01) f++; return f; }

static void who_steps_goes_in_one_arc(const struct result *r)
{
    for (int outfit = 0; outfit < 2; outfit++) {
        const int was = turns_back(&spoilt, outfit), is = turns_back(r, outfit), landed = lands(&as_it_was, outfit), now = lands(r, outfit);
        if (was < 2 || is != 1 || abs(now - landed) > 2) printf("  turns back %d times, and did %d times; lands at %d and not at %d\n", is, was, now, landed);
        check(was > 1, "the line before it has her foot waver");
        check(is == 1, "a foot in the air goes up and comes down once");
        check(abs(now - landed) <= 2, "and lands when it did, but for the frames in which it skimmed the floor");
    }
}

static void all_else_stays(const struct result *r)
{
    double hips = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = COMES; f <= GONE; f++) {
        const struct posed is = at_frame(r, ELDREDA, outfit, f), was = at_frame(&as_it_was, ELDREDA, outfit, f);
        hips = fmax(hips, length_of(off(is.at[ALL], was.at[ALL])));
    }
    if (hips > 0.0001) printf("  hips go %.5f m\n", hips);
    check(hips <= 0.0001, "her hips stay");
    check(only_there(r, ELDREDA, COMES, GONE) && same_file(r, &as_it_was, DRACAENE), "and nobody else, and nothing outside, is changed");
    may_jerk = 0.015;                                                /* a landing has weight */
    check(body_is_sound(r, ELDREDA), "her knees bend one way, and no joint jumps");
    may_jerk = 0.005;
}

static void what_cannot_be(void)
{
    check(refused("change 300-492 Eldreda legs sure-feet\n", "sure-feet needs") && refused("change 300-492 Eldreda legs sure-feet 0.001\n", "sure-feet needs") && refused("change 300-492 Eldreda legs sure-feet 0.4\n", "sure-feet needs"), "sure-feet wants to be told how high a rise counts, from 0.005 to 0.3 m");
    check(refused("change 300-492 Eldreda arms sure-feet 0.03\n", "sure-feet needs") && refused("change 300-492 Eldreda hips,legs sure-feet 0.03\n", "sure-feet needs"), "and it is for legs alone");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    spoilt = changed(WAVER, "spoilt");
    struct result r = changed(WAVER SURE, "sure");
    who_stands_is_on_the_floor(&r);
    who_steps_goes_in_one_arc(&r);
    all_else_stays(&r);
    what_cannot_be();
    free_result(&r);
    free_result(&spoilt);
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
