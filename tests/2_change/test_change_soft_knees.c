/* test_change_soft_knees.c: has a dancer hop on every beat, so that her knees stop and start within a frame, and looks from outside whether soft-knees takes that out by a little more bend, and does nothing else.
 * In:     build/tools/change.exe, and made-up dancers whose hips are made to bounce first
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_soft_knees"
#include "made_up_moves.h"

/* Down by 4.5 cm on every beat of 24 frames, lowest at 306, 330 and so on; and a hop on each of them. */
enum { BEAT = 24, FIRST_LOW = 306, BEATS = 8, COMES = 300, WHOLE = 322, GOES = 470, GONE = 492 };
static char hops[1400];
static struct result hopping;                                       /* with these lines alone */
static void make_her_hop(void)
{
    for (int k = 0; k < BEATS; k++) {
        const int low = FIRST_LOW + k * BEAT;
        sprintf_s(hops + strlen(hops), sizeof hops - strlen(hops), "change %d-%d Eldreda hips place down 0.045 comes 12 goes 12\n", low - BEAT / 2, low + BEAT / 2);
    }
    strcat_s(hops, sizeof hops, "change 300-492 Eldreda hips,legs bounce 3.5 hop 1.2 comes 22 goes 22\n");
    hopping = changed(hops, "hopping");
}
static struct result softened(const char *line, const char *into)
{
    char lines[1800];
    sprintf_s(lines, sizeof lines, "%s%s\n", hops, line);
    return changed(lines, into);
}

static double knee_at(const struct result *r, int outfit, int right, int f) { const struct posed p = at_frame(r, ELDREDA, outfit, f); return knee_bends(&p, right); }
static double starts(const struct result *r, int outfit, int right, int f)    /* degrees a frame, by which the knee begins to bend faster there */
{
    return knee_at(r, outfit, right, f + 1) - 2 * knee_at(r, outfit, right, f) + knee_at(r, outfit, right, f - 1);
}
static double most_sudden(const struct result *r, int outfit)
{
    double most = 0;
    for (int right = 0; right < 2; right++) for (int f = WHOLE + 1; f < GOES; f++) most = fmax(most, starts(r, outfit, right, f));
    return most;
}

static void knees_start_softly(void)
{
    enum { MOST = 3 };                                               /* degrees */
    struct result r = softened("change 300-492 Eldreda legs soft-knees 3 comes 22 goes 22", "soft");
    double was = 99, is = 0, straighter = 0, up = 0, down = 0, aside = 0, hips = 0;
    for (int outfit = 0; outfit < 2; outfit++) {
        was = fmin(was, most_sudden(&hopping, outfit));
        is = fmax(is, most_sudden(&r, outfit));
        for (int f = COMES; f <= GONE; f++) {
            const struct posed now = at_frame(&r, ELDREDA, outfit, f), before = at_frame(&hopping, ELDREDA, outfit, f);
            hips = fmax(hips, length_of(off(now.at[ALL], before.at[ALL])));
            for (int right = 0; right < 2; right++) {
                const struct place ball = off(now.at[TOE + right * RIGHT], before.at[TOE + right * RIGHT]);
                const double sole = lowest_of_sole(&now, right) - lowest_of_sole(&before, right);
                straighter = fmax(straighter, knee_bends(&before, right) - knee_bends(&now, right));
                up = fmax(up, sole), down = fmax(down, -sole), aside = fmax(aside, hypot(ball.x, ball.z));
            }
        }
    }
    if (was < 6 || is > MOST * 1.25) printf("  a knee starts by up to %.1f degrees a frame, and did by %.1f\n", is, was);
    check(was >= 6, "the hops make her knees stop and start within a frame");
    check(is <= MOST * 1.25, "and with soft-knees they start and stop no more suddenly than was said, but for a little");
    if (straighter > 0.7) printf("  straighter by %.2f degrees\n", straighter);
    check(straighter <= 0.7, "no knee gets straighter for that");
    if (up > 0.025 || down > 0.002 || aside > 0.006 || hips > 0.0001) printf("  soles up by %.4f m, down by %.4f, a ball aside by %.4f, hips by %.5f\n", up, down, aside, hips);
    check(up <= 0.025 && down <= 0.002, "a foot goes up by at most some centimetres, and none into the floor");
    check(aside <= 0.006 && hips <= 0.0001, "over the same spot, under hips that go as they did");
    check(only_there(&r, ELDREDA, FIRST_LOW - BEAT / 2, GONE) && same_file(&r, &as_it_was, DRACAENE), "and nobody else, and nothing outside, is changed");
    may_jerk = 0.015;                                                /* the hops alone change the way of a knee by 0.019 m from one frame to the next */
    check(body_is_sound(&r, ELDREDA), "her knees bend one way, and jump less than in the hops alone");
    may_jerk = 0.005;
    free_result(&r);
}

/* Who steps softly already goes on as she did. */
static void what_is_soft_stays(void)
{
    struct result r = changed("change 300-492 Eldreda legs soft-knees 12 comes 22 goes 22\n", "stays");
    double most = 0;
    for (int f = COMES; f <= GONE; f++) for (int right = 0; right < 2; right++) {
        const struct posed now = at_frame(&r, ELDREDA, 0, f), before = at_frame(&as_it_was, ELDREDA, 0, f);
        most = fmax(most, length_of(off(now.at[FOOT + right * RIGHT], before.at[FOOT + right * RIGHT])));
    }
    if (most > 0.0002) printf("  a foot goes %.5f m\n", most);
    check(most <= 0.0002, "knees that start softly already are left alone");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 300-492 Eldreda legs soft-knees\n", "soft-knees needs") && refused("change 300-492 Eldreda legs soft-knees 0.5\n", "soft-knees needs") && refused("change 300-492 Eldreda legs soft-knees 21\n", "soft-knees needs"), "soft-knees wants to be told by how much, from 1 to 20 degrees");
    check(refused("change 300-492 Eldreda arms soft-knees 4\n", "soft-knees needs") && refused("change 300-492 Eldreda hips,legs soft-knees 4\n", "soft-knees needs"), "and it is for legs alone");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    make_her_hop();
    knees_start_softly();
    what_is_soft_stays();
    what_cannot_be();
    free_result(&hopping);
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
