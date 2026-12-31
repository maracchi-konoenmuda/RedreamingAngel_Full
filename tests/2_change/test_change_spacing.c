/* test_change_spacing.c: has arms that go at one speed, and arms that freeze before they go, shown at other times of their own ways; and looks from outside, also by ways.exe, how fast they are, and whether the ways and their ends stay.
 * In:     build/tools/change.exe, build/tools/ways.exe, and made-up dancers who swing both arms to and fro together, and then one alone; and who rest both hands on their hips
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_spacing"
#include "made_up_moves.h"

/* How far both arms have swung, in degrees: along straight lines from corner to corner, rounded over a few frames. The left arm eases into its first two ways and the right one does not, so it is the slower one of both. */
enum { SETS_OFF = 300, TURNS_BACK = 334, IS_BACK = 368, ALONE = 410, STANDS_AGAIN = 440, LAST_WAY = 490, IS_OVER = 530 };    /* frames of the timeline. From IS_BACK to ALONE the left arm stands, and at the end both go on beyond the line */
static const double SWING = 50;                      /* degrees, from hanging to raised */
static double evenly(double f, int from, int until) { return f <= from ? 0 : f >= until ? 1 : (f - from) / (until - from); }
static double softly(double f, int from, int until) { const double x = evenly(f, from, until); return x * x * (3 - 2 * x); }
static double corners(int right, double f)
{
    const double to_and_fro = right ? evenly(f, SETS_OFF, TURNS_BACK) - evenly(f, TURNS_BACK, IS_BACK) : 0.5 * (evenly(f, SETS_OFF, TURNS_BACK) - evenly(f, TURNS_BACK, IS_BACK) + softly(f, SETS_OFF, TURNS_BACK) - softly(f, TURNS_BACK, IS_BACK));
    const double left_over = 1 - evenly(f, ALONE, STANDS_AGAIN), alone = right ? 0 : 1 - left_over * left_over;    /* it sets off fast, without a tame, and slows down */
    return to_and_fro + alone + (right ? 1 : -1) * evenly(f, LAST_WAY, IS_OVER);
}
static double swung(int right, int f)
{
    enum { ROUNDED = 3 };                            /* frames to either side, two times over */
    double all = 0;
    for (int a = -ROUNDED; a <= ROUNDED; a++) for (int b = -ROUNDED; b <= ROUNDED; b++) all += corners(right, f + a + b);
    return SWING * all / ((2 * ROUNDED + 1) * (2 * ROUNDED + 1));
}
static int they_swing(int who, int moonlit, int b, int at, struct turn *own)
{
    const int right = b >= OF_LEFT && b < SKIRT, of = right ? b - RIGHT : b;
    if (b < SKIRT && of == UPPER_ARM) { *own = then(built[b].turn, then(round_about((struct place){ 1, 0, 0 }, 90), round_about((struct place){ 0, 0, 1 }, -20 + swung(right, at + BEGINS)))); return MOVES; }
    if (b < SKIRT && of == FOREARM) { *own = then(built[b].turn, round_about((struct place){ 0, 0, 1 }, 40)); return MOVES; }
    return they_move(who, moonlit, b, at, own);
}
static double elbow_stays(int who, int moonlit, int f, int right) { (void)who; (void)moonlit; (void)f; (void)right; return 0; }
static void make_them_swing(void)
{
    hips_go = hips_are;
    danced = they_swing;
    elbow_goes = elbow_stays;
    may_jerk = 0.008;                                /* m a frame: they turn back at once, but for the rounding, and set off faster than in made_up_moves.h */
    make_all();
    as_it_was = read_result("movement", "6_characters_and_dance");
}

/* ---- What is seen from outside ---- */

static struct place wrist_at(const struct result *r, int outfit, int f, int right)    /* as her chest sees it */
{
    const struct posed p = at_frame(r, ELDREDA, outfit, f);
    return turned_by(undone(p.round[SPINE2]), off(p.at[HAND + right * RIGHT], p.at[SPINE2]));
}
/* How far a place is from the way that the wrist went before, m; both of them seen by the chest. */
static double off_the_way(struct place at, int outfit, int right, int from, int until)
{
    double least = 1;
    for (int f = from; f < until; f++) {
        const struct place a = wrist_at(&as_it_was, outfit, f, right), way = off(wrist_at(&as_it_was, outfit, f + 1, right), a), there = off(at, a);
        const double all = times_each(way, way), share = all > 0 ? fmin(fmax(times_each(there, way) / all, 0), 1) : 0;
        least = fmin(least, length_of(off(there, by(way, share))));
    }
    return least;
}
static const double ON_THE_WAY = 0.0003, THE_SAME = 0.0025;    /* m: an arc is flatter than that between two frames; change.exe may find an end a frame beside where ways.exe does, and there she is slow */
static int stays_on_its_way(const struct result *r, int from, int until)
{
    double most = 0;
    for (int right = 0; right < 2; right++) for (int outfit = 0; outfit < 2; outfit++) for (int f = from; f <= until; f++) most = fmax(most, off_the_way(wrist_at(r, outfit, f, right), outfit, right, from, until));
    if (most > ON_THE_WAY) printf("  a wrist is %.4f m off its way\n", most);
    return most <= ON_THE_WAY;
}
static double moved_wrist(const struct result *r, int f, int right) { return length_of(off(wrist_at(r, 0, f, right), wrist_at(&as_it_was, 0, f, right))); }

static double sudden_at(const struct result *r, int f) { return fabs(length_of(off(wrist_at(r, 0, f + 1, 0), wrist_at(r, 0, f, 0))) - length_of(off(wrist_at(r, 0, f, 0), wrist_at(r, 0, f - 1, 0)))); }    /* m a frame, of the left wrist */

/* Whether an arm is as it was in these frames, to the last bit: how each of its bones is stored in both outfits. */
static int same_arm(const struct result *r, int right, int from, int until)
{
    for (int outfit = 0; outfit < 2; outfit++) for (uint32_t moves = 0; moves < 2; moves++) for (int b = UPPER_ARM; b <= HAND; b++) for (int f = from; f <= until; f++) {
        const float *was = track_at(&as_it_was.dances[ELDREDA][outfit], moves, b + right * RIGHT, f - BEGINS), *is = track_at(&r->dances[ELDREDA][outfit], moves, b + right * RIGHT, f - BEGINS);
        if (!was != !is || (is && memcmp(was, is, (moves ? 4 : 3) * sizeof *is))) { printf("  %s arm: it is not as it was in frame %d\n", right ? "right" : "left", f); return 0; }
    }
    return 1;
}
static double how_far_swung(const struct result *r, int f, int right)    /* degrees, of the upper arm since it hung */
{
    const struct posed is = at_frame(r, ELDREDA, 0, f), hung = at_frame(&as_it_was, ELDREDA, 0, 280);
    const struct turn t = then(is.own[UPPER_ARM + right * RIGHT], undone(hung.own[UPPER_ARM + right * RIGHT]));
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / PI;
}
static double was_there_at(int right, double degrees)    /* the frame in which the arm had swung so far on the first way, before it was changed */
{
    int f = SETS_OFF - 10;
    while (f < TURNS_BACK && how_far_swung(&as_it_was, f + 1, right) < degrees) f++;
    const double before = how_far_swung(&as_it_was, f, right), after = how_far_swung(&as_it_was, f + 1, right);
    return f + (degrees - before) / (after - before);
}

/* What ways.exe says of the way of a wrist that is on its way in a frame. into: the folder of the dance in out\, or NULL for it as it was. */
struct way { int first, last, tame; double pace, slowest; };
static struct way way_of(const char *into, int right, int at)
{
    struct way w = { 0 };
    char command[1024], joint[32], dance[64];
    static char ways[1 << 18];
    sprintf_s(dance, sizeof dance, into ? "out\\%s\\dance.txt" : "dance.txt", into);
    sprintf_s(command, sizeof command, "\"build\\tools\\ways.exe --frames 275-520 --data " HERE_NARROW " --dance " HERE_NARROW "\\%s --into " HERE_NARROW "\\ways.tsv >" HERE_NARROW "\\ways.txt 2>&1\"", dance);
    if (system(command)) { check(0, "ways.exe measures it"); return w; }
    FILE *file = fopen(HERE_NARROW "\\ways.tsv", "rb");
    ways[file ? fread(ways, 1, sizeof ways - 1, file) : 0] = 0;
    if (file) fclose(file);
    sprintf_s(joint, sizeof joint, "%s\t%s\twrist\t", MADE_UP[ELDREDA].name, right ? "right" : "left");
    for (const char *line = strstr(ways, joint); line; line = strstr(line + 1, joint)) {
        struct way is = { 0 };
        if (sscanf(line + strlen(joint), "%d %d %*f %*f %*f %lf %*f %*d %d %lf", &is.first, &is.last, &is.pace, &is.tame, &is.slowest) == 5 && at >= is.first && at <= is.last) return is;
    }
    return w;
}

/* ---- What it does ---- */

enum { HALF_THERE = (SETS_OFF + TURNS_BACK) / 2, HALF_BACK = (TURNS_BACK + IS_BACK) / 2, HALF_RAISED = (ALONE + STANDS_AGAIN) / 2 };    /* half way */
static const double PACE = 1.6, NEARLY = 0.03;       /* so much ways.exe may find it off, as it looks for the ends of a way anew */

static void a_tsume(void)
{
    struct result r = changed("change 275-505 Eldreda arms tsume 1.6\n", "tsume");
    const int half_ways[] = { HALF_THERE, HALF_BACK };
    for (int k = 0; k < 2; k++) {
        const struct way was = way_of(NULL, 1, half_ways[k]), is = way_of("tsume", 1, half_ways[k]);
        printf("  the right wrist from %d to %d: %.2f times its mean speed at its fastest; it was %.2f\n", is.first, is.last, is.pace, was.pace);
        check(was.pace < 1.35, "a wrist went at all but one speed");
        check(fabs(is.pace - PACE) < NEARLY, "now it is as much faster in its tsume as the line says");
        check(moved_wrist(&r, was.first, 1) < THE_SAME && moved_wrist(&r, was.last, 1) < THE_SAME, "both ends of the way stay in their frames");
        check(way_of("tsume", 0, half_ways[k]).pace > PACE, "and the other one, which goes along and was faster by itself, more so");
    }
    check(stays_on_its_way(&r, 275, 505), "each new place of a wrist lies on its old way");
    check(moved_wrist(&r, HALF_THERE - 8, 1) > 0.01, "between them it is elsewhere");
    check(same_arm(&r, 0, IS_BACK + 8, 505) && same_arm(&r, 1, IS_BACK + 8, 505), "a way that is fast enough stays to the last bit, and so does one that goes on beyond the line");
    check(strstr(said, "were fast enough") && strstr(said, "beyond the line stay"), "and it says so");
    nothing_else_of(&r, ELDREDA, 275, 505, "nothing else moves, and nothing jumps");

    double most = 0;                                 /* which moment is seen, as far as the way is gone by it */
    for (int f = SETS_OFF + 6; f <= TURNS_BACK - 6; f++) most = fmax(most, fabs(was_there_at(0, how_far_swung(&r, f, 0)) - was_there_at(1, how_far_swung(&r, f, 1))));
    if (most > 0.5) printf("  one arm is seen up to %.2f frames later in its way than the other\n", most);
    check(most <= 0.5, "arms that go together stay together, though only one of them was too slow");

    struct result again = changed("change 275-505 Eldreda arms tsume 1.6\nchange 275-505 Eldreda arms tsume 1.4\n", "again");
    check(same_dances(&again, &r), "ways that are fast enough stay as they are, bit by bit");
    struct result little = changed("change 275-505 Eldreda right-arm tsume 1.3\n", "little"), less = changed("change 275-505 Eldreda right-arm tsume 1.24\n", "less");
    double by_little = 0, by_less = 0;
    for (int f = SETS_OFF; f <= TURNS_BACK; f++) { by_little = fmax(by_little, moved_wrist(&little, f, 1)); by_less = fmax(by_less, moved_wrist(&less, f, 1)); }
    printf("  1.3 moves a wrist by up to %.4f m, and 1.24 by %.4f\n", by_little, by_less);
    check(by_less < by_little && by_little < 0.03 && same_arm(&little, 0, 275, 505), "the nearer a way is to what is asked for, the less is done; and one arm may be asked for alone");
    free_result(&less);
    free_result(&little);
    free_result(&again);
    free_result(&r);
}

static void a_tame(void)
{
    enum { CREEPS = 12 };                            /* frames: 0.4 beats of 30 */
    struct result r = changed("change 380-505 Eldreda arms tame 0.4 0.05\n", "tame");
    const struct way was = way_of(NULL, 0, HALF_RAISED), is = way_of("tame", 0, HALF_RAISED);
    printf("  before the way from %d on: %d frames of tame, no slower than %.2f of its fastest; there were %d\n", was.first, is.tame, is.slowest, was.tame);
    check(!was.tame && is.tame >= CREEPS - 1, "where an arm froze before a way ways.exe finds a tame now");
    const double leg = LARGER[ELDREDA] * 0.8, all = length_of(off(wrist_at(&r, 0, STANDS_AGAIN + 6, 0), wrist_at(&r, 0, IS_BACK + 12, 0)));
    double slowest = 1, fastest = 0, of_the_way = 0;
    for (int f = was.first - CREEPS + 1; f <= STANDS_AGAIN; f++) {
        const double goes = length_of(off(wrist_at(&r, 0, f, 0), wrist_at(&r, 0, f - 1, 0))) * 60 / leg;    /* legs a second */
        if (f <= was.first) { if (f > was.first - CREEPS + 1) slowest = fmin(slowest, goes); fastest = fmax(fastest, goes); }
        of_the_way = fmax(of_the_way, goes);
    }
    const double creeps = length_of(off(wrist_at(&r, 0, was.first, 0), wrist_at(&r, 0, was.first - CREEPS, 0)));
    printf("  in it the wrist goes at %.3f to %.3f legs a second and comes %.3f of the way far; the way's fastest is %.3f\n", slowest, fastest, creeps / all, of_the_way);
    double jumps = 0, as_before = 0;                 /* by how much the speed changes from one frame to the next: where the tame goes over into the way, and at its beginning as it was */
    for (int f = was.first - CREEPS + 1; f <= HALF_RAISED; f++) { jumps = fmax(jumps, sudden_at(&r, f)); as_before = fmax(as_before, sudden_at(&as_it_was, f)); }
    printf("  its speed changes by up to %.4f m a frame at once, and did by %.4f\n", jumps, as_before);
    check(jumps < as_before, "the tame joins the way without a jump in speed, more softly than she set off before");
    check(slowest > 0.02 && fastest < 0.5 * of_the_way, "in none of its frames she freezes, and in none she is as fast as in a tsume");
    check(creeps / all > 0.04 && creeps / all < 0.07, "she creeps over that share of the way that the line says");
    check(stays_on_its_way(&r, 380, 505) && moved_wrist(&r, STANDS_AGAIN + 6, 0) < THE_SAME, "on the way itself, whose end stays in its frame");
    check(same_arm(&r, 0, 375, was.first - CREEPS) && same_arm(&r, 0, was.last + 1, 505) && same_arm(&r, 1, 375, 505), "what stands before the tame stays, and so does the other arm");
    check(strstr(said, "1 have a tame now") != NULL, "it says how many ways have a tame now");
    nothing_else_of(&r, ELDREDA, 380, 505, "nothing else moves, and nothing jumps");
    free_result(&r);
    r = changed("change 275-360 Eldreda arms tame 0.4 0.05\n", "both");
    double apart = 0;
    for (int f = SETS_OFF - CREEPS; f <= SETS_OFF; f++) apart = fmax(apart, fabs(how_far_swung(&r, f, 0) - how_far_swung(&r, f, 1)));
    printf("  while both creep one arm has swung up to %.2f degrees further than the other\n", apart);
    check(how_far_swung(&r, SETS_OFF, 0) > 1 && how_far_swung(&r, SETS_OFF, 1) > 1 && apart < 0.6, "arms that set off together creep together");
    free_result(&r);
    r = changed("change 404-505 Eldreda left-arm tame 0.4 0.05\n", "short");
    check(same_dances(&r, &as_it_was), "where the line leaves less than a quarter of a beat of the freeze all stays");
    free_result(&r);
}

/* Another dance: her chest turns to and fro at one speed, and both hands rest on her pelvis meanwhile. All in the measures of the stored figure. */
static const double CHEST_TURNS = 24;                /* degrees */
static struct turn chest_turned(int f) { return round_about((struct place){ 0, 1, 0 }, CHEST_TURNS * swung(1, f) / SWING); }
struct seen { struct place at; struct turn round; };
static struct seen shoulder_seen(int right, struct turn chest)    /* by the pelvis */
{
    int chain[8], count = 0;
    struct seen s = { { 0, 0, 0 }, { 0, 0, 0, 1 } };
    for (int b = UPPER_ARM + right * RIGHT; b != PELVIS; b = built[b].parent) chain[count++] = b;
    while (count--) { s.at = sum(s.at, turned_by(s.round, built[chain[count]].place)); if (count) s.round = then(s.round, chain[count] == SPINE1 ? chest : built[chain[count]].turn); }
    return s;
}
static struct turn elbow_turned(double degrees, int right) { return then(built[FOREARM + right * RIGHT].turn, round_about((struct place){ 0, 0, 1 }, degrees)); }
static struct place hand_from_shoulder(double bent, int right) { return sum(built[FOREARM + right * RIGHT].place, turned_by(elbow_turned(bent, right), built[HAND + right * RIGHT].place)); }    /* as the upper arm sees it */
static struct turn upper_arm_hangs(int right) { return then(built[UPPER_ARM + right * RIGHT].turn, round_about((struct place){ 0, 0, 1 }, 20)); }
static int they_rest(int who, int moonlit, int b, int at, struct turn *own)
{
    const int right = b >= OF_LEFT && b < SKIRT, of = right ? b - RIGHT : b;
    if (b < SKIRT && of == SPINE1) { *own = chest_turned(at + BEGINS); return MOVES; }
    if (b >= SKIRT || (of != UPPER_ARM && of != FOREARM)) return they_move(who, moonlit, b, at, own);
    const struct seen still = shoulder_seen(right, chest_turned(0)), is = shoulder_seen(right, chest_turned(at + BEGINS));
    const struct place rests = sum(still.at, turned_by(then(still.round, upper_arm_hangs(right)), hand_from_shoulder(60, right))), way = turned_by(undone(is.round), off(rests, is.at));
    double least = 1, most = 150;                    /* the elbow, bent until the hand reaches just so far */
    for (int i = 0; i < 50; i++) { const double half = (least + most) / 2; if (length_of(hand_from_shoulder(half, right)) > length_of(way)) least = half; else most = half; }
    if (of == FOREARM) { *own = elbow_turned(least, right); return MOVES; }
    const struct turn hangs = upper_arm_hangs(right);
    const struct place from = one_long(turned_by(hangs, hand_from_shoulder(least, right))), to = one_long(way), about = square_to(from, to);
    const double degrees = acos(fmin(times_each(from, to), 1)) * 180 / PI;
    *own = degrees < 0.0001 ? hangs : then(round_about(about, degrees), hangs);
    return MOVES;
}
static void a_hand_that_rests(void)
{
    free_result(&as_it_was);
    danced = they_rest;
    make_all();
    as_it_was = read_result("movement", "6_characters_and_dance");
    double most = 0;
    for (int f = 290; f <= 380; f++) {
        const struct posed p = at_frame(&as_it_was, ELDREDA, 0, f), first = at_frame(&as_it_was, ELDREDA, 0, 290);
        most = fmax(most, length_of(off(turned_by(undone(p.round[PELVIS]), off(p.at[HAND], p.at[PELVIS])), turned_by(undone(first.round[PELVIS]), off(first.at[HAND], first.at[PELVIS])))));
    }
    const struct way was = way_of(NULL, 0, HALF_THERE);
    printf("  a wrist goes %.4f m on her pelvis, and as her chest sees it %.2f times its mean speed at its fastest\n", most, was.pace);
    check(most < 0.002 && was.pace > 1, "a hand that rests on her pelvis has a way as her turning chest sees it");
    struct result r = changed("change 275-505 Eldreda arms tame 0.4 0.05\nchange 275-505 Eldreda arms tsume 1.9\n", "rests");
    check(same_dances(&r, &as_it_was) && strstr(said, "in which the hand rests on her stay"), "and stays where it rests, bit by bit");
    free_result(&r);
}

static void what_cannot_be(void)
{
    static const char *const TSUMES[] = { "arms tsume", "arms tsume 1", "arms tsume 2.1", "arms tsume 1.4 0.2", "legs tsume 1.4", "chest,arms tsume 1.4", "hands tsume 1.4" };
    static const char *const TAMES[] = { "arms tame", "arms tame 0.4", "arms tame 0.2 0.05", "arms tame 1.1 0.05", "arms tame 0.4 0", "arms tame 0.4 0.3", "arms tame 0.4 0.05 0.1", "legs tame 0.4 0.05", "body tame 0.4 0.05" };
    char line[128];
    for (int i = 0; i < _countof(TSUMES); i++) { sprintf_s(line, sizeof line, "change 275-505 Eldreda %s\n", TSUMES[i]); check(refused(line, "tsume needs an arm or both and nothing else") || (!strncmp(TSUMES[i], "hands", 5) && refused(line, "")), line); }
    for (int i = 0; i < _countof(TAMES); i++) { sprintf_s(line, sizeof line, "change 275-505 Eldreda %s\n", TAMES[i]); check(refused(line, "tame needs an arm or both and nothing else"), line); }
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_swing();
    a_tsume();
    a_tame();
    a_hand_that_rests();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
