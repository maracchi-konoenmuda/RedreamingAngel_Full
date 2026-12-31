/* test_change_curve.c: has hands go in arcs from one place where they turn back to the next, and looks from outside how far they are off the straight way there, and to which side.
 * In:     build/tools/change.exe, and made-up dancers who swing their arms to and fro
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_curve"
#include "made_up_moves.h"

/* Her hand as the audience sees it, but for where her steps carry all of her: from the spot on the floor below her hips. */
static struct place hand_at(const struct result *r, int who, int f, int right)
{
    const struct posed p = at_frame(r, who, 0, f);
    const struct place hips = p.at[ALL];
    return off(p.at[HAND + right * RIGHT], (struct place){ hips.x, 0, hips.z });
}
struct arc { double length, off; };                          /* m; how far off the straight way it is where that is most */
static struct arc arc_of(const struct result *r, int who, int from, int until, int right, struct place to)    /* to: how far to that side alone; all 0: to any */
{
    const struct place begins = hand_at(r, who, from, right), way = off(hand_at(r, who, until, right), begins), ahead = one_long(way);
    const int to_one = length_of(to) > 0;
    if (to_one) to = one_long(off(to, by(ahead, times_each(to, ahead))));
    struct arc a = { length_of(way) };
    for (int f = from + 1; f < until; f++) {
        const struct place there = off(hand_at(r, who, f, right), begins), aside = off(there, by(ahead, times_each(there, ahead)));
        a.off = fmax(a.off, to_one ? times_each(aside, to) : length_of(aside));
    }
    return a;
}

enum { TURNS_BACK = 339, AND_BACK = 393, ONCE_MORE = 447 };    /* where their hands do, which is between two of their ways */
static const struct place ANY = { 0 }, FRONT = { 0, 0, 1 }, BACK = { 0, 0, -1 };
static const double SHARE = 0.3;                             /* how round the ways are to be, of their length */
static const double LEAST = 0.8, MOST = 1.2;                 /* so much of that is there: an arm goes out no further than it is long, and a way's own bow need not lie in its middle */
static const double TOLD = 0.01;                             /* m, by which a hand may be elsewhere where it turns back, as that may be a frame off */
static int as_round_as_said(const struct arc a) { return a.off >= LEAST * SHARE * a.length && a.off <= MOST * SHARE * a.length; }
static int all_round(const struct result *r, int who, int right)
{
    const struct arc there = arc_of(r, who, TURNS_BACK, AND_BACK, right, ANY), back = arc_of(r, who, AND_BACK, ONCE_MORE, right, ANY);
    printf("  %s %s: %.0f cm with %.1f off the straight way, and %.0f cm with %.1f\n", MADE_UP[who].name, right ? "right" : "left", 100 * there.length, 100 * there.off, 100 * back.length, 100 * back.off);
    return as_round_as_said(there) && as_round_as_said(back);
}
static double ends_move(const struct result *r, int who)     /* m, the most by which a hand is elsewhere where it turns back */
{
    static const int ENDS[] = { TURNS_BACK, AND_BACK, ONCE_MORE };
    double most = 0;
    for (int i = 0; i < _countof(ENDS); i++) for (int right = 0; right < 2; right++) most = fmax(most, length_of(off(hand_at(r, who, ENDS[i], right), hand_at(&as_it_was, who, ENDS[i], right))));
    return most;
}

static void in_arcs(void)
{
    struct result r = changed("change 275-505 Eldreda arms curve 0.3\n", "arcs");
    check(!all_round(&as_it_was, ELDREDA, 0) && !all_round(&as_it_was, ELDREDA, 1), "her hands went straighter than that before");
    check(all_round(&r, ELDREDA, 0) && all_round(&r, ELDREDA, 1), "now each way of them bows as far as the line says");
    check(ends_move(&r, ELDREDA) < TOLD, "where a hand turns back it is where it was");
    check(only_there(&r, ELDREDA, 275, 505) && same_file(&r, &as_it_was, DRACAENE) && body_is_sound(&r, ELDREDA), "nothing else moves, and nothing jumps");
    free_result(&r);
}

static void to_a_side(void)
{
    struct result back = changed("change 275-505 Lindverne left-arm curve 0.3 back\n", "back"), front = changed("change 275-505 Lindverne left-arm curve 0.3 front\n", "front");
    const struct arc behind = arc_of(&back, LINDVERNE, TURNS_BACK, AND_BACK, 0, BACK), before = arc_of(&front, LINDVERNE, TURNS_BACK, AND_BACK, 0, FRONT);
    printf("  over %.0f cm the one goes %.1f cm to the back, the other %.1f to the front\n", 100 * behind.length, 100 * behind.off, 100 * before.off);
    check(!as_round_as_said(arc_of(&as_it_was, LINDVERNE, TURNS_BACK, AND_BACK, 0, BACK)) && !as_round_as_said(arc_of(&as_it_was, LINDVERNE, TURNS_BACK, AND_BACK, 0, FRONT)), "a hand went round by neither side before");
    check(as_round_as_said(behind) && as_round_as_said(before), "now it goes round by the side that the line names");
    double other = 0;
    for (int f = 275; f <= 505; f += 5) other = fmax(other, length_of(moved_by(&back, LINDVERNE, 0, f, HAND + RIGHT)));
    check(other < 0.0002, "and her other hand stays as it is");
    free_result(&back);
    free_result(&front);
}

static void round_enough(void)
{
    struct result r = changed("change 275-505 Eldreda arms curve 0.05\n", "enough");
    check(strstr(said, "0 of 4 ways of her left hand") && same_dances(&r, &as_it_was), "a way that is rounder than the line asks for stays as it is, bit by bit");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 275-505 Eldreda arms curve\n", "curve needs") && refused("change 275-505 Eldreda arms curve 0.6\n", "curve needs") && refused("change 275-505 Eldreda arms curve 0.3 sideways\n", "curve needs"), "how round has to be said, half a circle at the most, and a side has to be one");
    check(refused("change 275-505 Eldreda hips curve 0.3\n", "curve needs"), "only hands go in arcs");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    in_arcs();
    to_a_side();
    round_enough();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
