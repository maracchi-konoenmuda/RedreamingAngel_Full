/* test_change_wave.c: has a dancer bounce on every beat, and looks from outside whether wave sends each bounce on into shoulders and arms, each after the one before, while her whole trunk goes up and down with the hips as it was.
 * In:     build/tools/change.exe, and made-up dancers whose hips are made to bounce first
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_wave"
#include "made_up_moves.h"

/* Down by 1.6 cm on every beat of 24 frames, lowest at 306, 330 and so on. */
enum { BEAT = 24, FIRST_LOW = 306, BEATS = 8, COMES = 300, WHOLE = 322, GOES = 470, GONE = 492 };
static char bounces[1000];
static struct result bouncing;                                      /* with these lines alone */
static void make_her_bounce(void)
{
    for (int k = 0; k < BEATS; k++) {
        const int low = FIRST_LOW + k * BEAT;
        sprintf_s(bounces + strlen(bounces), sizeof bounces - strlen(bounces), "change %d-%d Eldreda hips place down 0.016 comes 12 goes 12\n", low - BEAT / 2, low + BEAT / 2);
    }
    bouncing = changed(bounces, "bouncing");
}
static struct result waving(const char *line, const char *into)
{
    char lines[1400];
    sprintf_s(lines, sizeof lines, "%s%s\n", bounces, line);
    return changed(lines, into);
}

static double up_and_down(const struct result *r, int outfit, int bone)    /* m: on the whole, from where she is highest in a beat to where she is lowest */
{
    double sum = 0;
    int beats = 0;
    for (int from = WHOLE; from + BEAT <= GOES; from += BEAT, beats++) {
        double low = 99, high = -99;
        for (int f = from; f < from + BEAT; f++) { const struct posed p = at_frame(r, ELDREDA, outfit, f); const double y = p.at[bone].y; low = fmin(low, y); high = fmax(high, y); }
        sum += high - low;
    }
    return sum / beats;
}
static double turned_by_degrees(const struct posed *is, const struct posed *was, int bone)
{
    const struct turn t = then(is->round[bone], undone(was->round[bone]));
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / PI;
}

/* When in a beat a way is at its highest, in frames from where a cosine of the beat is: from all whole beats at once. */
static double highest_at(const double *way, int from, int count)
{
    double along = 0, across = 0;
    for (int k = 0; k < count; k++) { const double in = 2 * PI * (from + k - FIRST_LOW) / BEAT; along += way[k] * cos(in); across += way[k] * sin(in); }
    return atan2(across, along) * BEAT / (2 * PI);
}
static double after(double one, double other) { return remainder(one - other, BEAT); }    /* frames */

enum { LINKS = 2, WHOLE_BEATS = GOES - WHOLE - (GOES - WHOLE) % BEAT };
static double shoulder_over_chest(const struct posed *p, int side) { return p->at[UPPER_ARM + side].y - p->at[SPINE2].y; }    /* m */
static void each_after_the_one_before(const struct result *r, int outfit)
{
    static const char *const SAID[LINKS] = { "shoulder", "elbow" };
    static double ways[LINKS][WHOLE_BEATS];
    double at[LINKS], hips[WHOLE_BEATS], lifts = 0, settles = 0;
    for (int k = 0; k < WHOLE_BEATS; k++) {
        const struct posed now = at_frame(r, ELDREDA, outfit, WHOLE + k), before = at_frame(&bouncing, ELDREDA, outfit, WHOLE + k);
        hips[k] = now.at[ALL].y;
        ways[0][k] = shoulder_over_chest(&now, 0) - shoulder_over_chest(&before, 0);
        ways[1][k] = length_of(off(now.at[HAND], now.at[UPPER_ARM]));
        for (int side = 0; side <= RIGHT; side += RIGHT) { const double by = shoulder_over_chest(&now, side) - shoulder_over_chest(&before, side); lifts = fmax(lifts, by), settles = fmax(settles, -by); }
    }
    const double top = highest_at(hips, WHOLE, WHOLE_BEATS);
    for (int i = 0; i < LINKS; i++) at[i] = after(highest_at(ways[i], WHOLE, WHOLE_BEATS), top);
    const bool in_turn = at[0] > 0.5 && at[1] > at[0] + 0.5;
    if (!in_turn) for (int i = 0; i < LINKS; i++) printf("  her %s is highest %.1f frames after her hips\n", SAID[i], at[i]);
    check(in_turn, "the shoulders come up after the hips, and the elbows open after the shoulders");
    if (lifts < 0.002 || settles < 0.003) printf("  a shoulder lifts by up to %.4f m over the chest, and settles by up to %.4f\n", lifts, settles);
    check(lifts >= 0.002 && settles >= 0.003, "the shoulders lift as she is thrown up, and settle as she lands");
}

static void it_runs_through_her(void)
{
    static const int HANDS[] = { HAND, HAND + RIGHT }, STAY[] = { ALL, SPINE, SPINE1, SPINE2, NECK, HEAD, CALF, FOOT, TOE, CALF + RIGHT, FOOT + RIGHT, TOE + RIGHT };
    struct result r = waving("change 300-492 Eldreda arms wave 7 10 comes 22 goes 22", "waves");
    double turned = 0, hands = 0, goes = 0, lies_off = 0;
    for (int outfit = 0; outfit < 2; outfit++) {
        const double hips = up_and_down(&r, outfit, ALL), head = up_and_down(&r, outfit, HEAD);
        if (head < 0.95 * hips) printf("  her hips go %.4f m up and down, and her head %.4f\n", hips, head);
        check(head >= 0.95 * hips, "her head goes up and down with the hips");
        each_after_the_one_before(&r, outfit);
        for (int f = COMES; f <= GONE; f++) {
            const struct posed now = at_frame(&r, ELDREDA, outfit, f), before = at_frame(&bouncing, ELDREDA, outfit, f);
            for (int i = SPINE; i <= HEAD; i++) turned = fmax(turned, turned_by_degrees(&now, &before, i));
            for (int i = 0; i < _countof(HANDS); i++) hands = fmax(hands, turned_by_degrees(&now, &before, HANDS[i]));
            for (int i = 0; i < _countof(STAY); i++) goes = fmax(goes, length_of(off(now.at[STAY[i]], before.at[STAY[i]])));
            for (int side = 0; side <= RIGHT; side += RIGHT) {
                const struct place a = off(now.at[HAND + side], now.at[UPPER_ARM + side]), b = off(before.at[HAND + side], before.at[UPPER_ARM + side]);
                lies_off = fmax(lies_off, acos(fmin(1, (a.x * b.x + a.y * b.y + a.z * b.z) / (length_of(a) * length_of(b)))) * 180 / PI);
            }
        }
    }
    if (turned > 0.01 || hands > 0.5 || lies_off > 0.5) printf("  back or head turn by %.3f degrees and a hand by %.3f; a hand lies %.2f degrees another way from its shoulder\n", turned, hands, lies_off);
    check(turned <= 0.01 && hands <= 0.5, "no joint of her back bends for it, and head and hands stay turned as they were");    /* on the way in each joint of an arm goes its own share, so a hand is off by a trace there */
    check(lies_off <= 0.5, "and each hand lies the same way from its shoulder");
    if (goes > 0.00001) printf("  hips, trunk, head, legs or feet go %.6f m\n", goes);
    check(goes <= 0.00001, "hips, trunk, head, legs and feet go as they did");
    check(only_there(&r, ELDREDA, FIRST_LOW - BEAT / 2, GONE) && same_file(&r, &as_it_was, DRACAENE) && same_file(&r, &as_it_was, LINDVERNE), "and nobody else, and nothing outside, is changed");
    may_jerk = 0.006;                                                /* the bounce alone changes the way of her hips faster than the dance does */
    check(body_is_sound(&r, ELDREDA), "her bones are as long as they were, and nothing jumps");
    may_jerk = 0.005;
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 300-492 Eldreda arms wave 7\n", "wave needs") && refused("change 300-492 Eldreda arms wave 0 5\n", "wave needs") && refused("change 300-492 Eldreda arms wave 7 30\n", "wave needs"), "wave wants to be told degrees for the shoulders and for the elbows, up to 20");
    check(refused("change 300-492 Eldreda left-arm wave 7 5\n", "wave needs") && refused("change 300-492 Eldreda chest,head,arms wave 7 5\n", "wave needs"), "and it is for both arms, and not for the back");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    make_her_bounce();
    it_runs_through_her();
    what_cannot_be();
    free_result(&bouncing);
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
