/* test_kept_off.c: has an arm sweep through a made-up dancer's hair, and looks from outside whether the hair gives way to it, softly, and whether locks side by side go as one.
 * In:     build/tools/swing.exe, made-up dancers with a second tail beside the first, and the lines kept-off, goes-together and turns-at-most
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "kept"
#define EVEN_MORE_BONES SMALL_TAIL,
#define EVEN_MORE_BUILT { "Ctr_Small_Tail_01", HEAD, { 0.03, 1.5, -0.12 }, AS_A_LEG },
#include "made_up_hanging.h"

enum { SWEEPS = 300, SHAKES = 300, SHAKEN = 420 };      /* frames of the dance */
static int swept = 340;                                      /* the frame in which the arm is there */
static const double SWEEPS_BY = 170, SHAKES_BY = 40;                 /* degrees */
static const double STICK_LONG = 0.35, STICK_DOWN = 0.2, STICK_THICK = 0.04;    /* m; what the line puts on her left upper arm: level, out to her side */
static const double SMALL_LONG = 0.25;

static uint32_t small_tail(int who, int moonlit, int put)
{
    static const double GOES[4] = { 1, 0.5, 0.5, 0.5 };
    (void)moonlit;
    if (put) {
        put_cloth("Her_Small_Tail", 2, 0, 0, 0, GOES);
        put_line_of(who, 0, SMALL_TAIL, 1, 1, (double[]){ -SMALL_LONG, 0, 0 }, 0, 1.5);
    }
    return 1;
}

static int an_arm_sweeps(int who, int moonlit, int b, int f, struct turn *own)    /* from her side round behind her, through her tail and beyond */
{
    (void)who; (void)moonlit;
    if (b != UPPER_ARM) return 0;
    *own = then(round_about((struct place){ 0, 1, 0 }, -SWEEPS_BY * from_to(f, SWEEPS, swept)), built[b].turn);
    return MOVES;
}
static int a_head_shakes(int who, int moonlit, int b, int f, struct turn *own)
{
    (void)who; (void)moonlit;
    if (b != HEAD) return 0;
    *own = then(round_about((struct place){ 0, 1, 0 }, f < SHAKES || f > SHAKEN ? 0 : SHAKES_BY * sin((f - SHAKES) * 2 * 3.14159265358979 / 40)), built[b].turn);
    return MOVES;
}

/* ---- What is asked of what came out ---- */

static struct place stick_end(int which) { return turned_by(undone(built[UPPER_ARM].round), (struct place){ which ? -STICK_LONG : 0, -STICK_DOWN, 0 }); }    /* as that arm sees it */
static const char *kept_off_line(void)
{
    static char line[256];
    struct place a = stick_end(0), b = stick_end(1);
    sprintf_s(line, sizeof line, "kept-off Her_*Tail *L?UpperArm %.5f %.5f %.5f %.5f %.5f %.5f %.3f %.3f\n", a.x, a.y, a.z, b.x, b.y, b.z, STICK_THICK, STICK_THICK);
    return line;
}
static double off_the_stick(const struct result *r, int f)           /* m, from its middle to the nearest place on her tail */
{
    struct posed p = pose(r, ELDREDA, 0, f);
    struct place from = sum(p.at[UPPER_ARM], turned_by(p.round[UPPER_ARM], stick_end(0))), way = off(sum(p.at[UPPER_ARM], turned_by(p.round[UPPER_ARM], stick_end(1))), from);
    double least = 1;
    for (int piece = TAIL; piece <= TAIL_TIP; piece++) for (int k = 0; k <= 10; k++) {
        struct place at = ends_at(&p, piece, (struct place){ -TAIL_LONG * k / 10, 0, 0 });
        double along = min(max(times_each(off(at, from), way) / times_each(way, way), 0), 1);
        least = min(least, length_of(off(at, sum(from, by(way, along)))));
    }
    return least;
}
static double nearest(const struct result *r) { double least = 1; for (int f = SWEEPS; f <= LAST; f++) least = min(least, off_the_stick(r, f)); return least; }
static double worst_jolt(const struct result *r, int bone)           /* degrees: how much further it turns in one frame than in the one before */
{
    double most = 0;
    for (int f = FIRST + 2; f <= LAST; f++) {
        struct posed a = pose(r, ELDREDA, 0, f - 2), b = pose(r, ELDREDA, 0, f - 1), c = pose(r, ELDREDA, 0, f);
        struct turn t = then(then(c.own[bone], undone(b.own[bone])), undone(then(b.own[bone], undone(a.own[bone]))));
        most = max(most, 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / 3.14159265358979);
    }
    return most;
}
static int all_the_same(const struct result *a, const struct result *b, int bone)
{
    for (int f = 0; f < FRAMES; f++) if (memcmp(track_at(&a->dances[ELDREDA][0], 1, bone, f), track_at(&b->dances[ELDREDA][0], 1, bone, f), 4 * sizeof(float))) return 0;
    return 1;
}
static double apart(const struct result *r)                          /* m, on the average: how much further or nearer the ends of the two tails are than as she stands */
{
    double all = 0;
    for (int f = SHAKES; f <= SHAKEN; f++) {
        struct posed p = pose(r, ELDREDA, 0, f);
        all += fabs(length_of(off(ends_at(&p, TAIL, (struct place){ -TAIL_LONG, 0, 0 }), ends_at(&p, SMALL_TAIL, (struct place){ -SMALL_LONG, 0, 0 }))) - 0.03);
    }
    return all / (SHAKEN - SHAKES + 1);
}

static double furthest_apart(const struct result *r)                /* m; the ends of the two tails */
{
    double most = 0;
    for (int f = SHAKES; f <= SHAKEN; f++) {
        struct posed p = pose(r, ELDREDA, 0, f);
        most = max(most, length_of(off(ends_at(&p, TAIL, (struct place){ -TAIL_LONG, 0, 0 }), ends_at(&p, SMALL_TAIL, (struct place){ -SMALL_LONG, 0, 0 }))));
    }
    return most;
}

/* ---- The tests ---- */

#define HANGS_HERE HANGS_FRINGE "hangs Her_Tail long 13 0.7 0.7 21 0\nhangs Her_Small_Tail strand 25 0.8 1 21 0\n"
static struct result worked_out(const char *more, const char *into)
{
    static char lines[1024];
    sprintf_s(lines, sizeof lines, HANGS_HERE "%s", more);
    of_her[ELDREDA] = lines;
    write_text();
    check(run_on("dance.txt", "", "Two", into) == 0, into);
    return carried(into);
}

static void an_arm_through_it(void)
{
    hangs_so = HANGS_HERE;
    they_dance_so(an_arm_sweeps);
    struct result without = worked_out("", "arm-through"), with = worked_out(kept_off_line(), "arm-pushes");
    double was = nearest(&without), is = nearest(&with), jolt = max(worst_jolt(&with, TAIL), worst_jolt(&with, TAIL_TIP));
    if (was > 0.01 || is < 0.75 * STICK_THICK || jolt > 6) printf("  %.4f m from the middle of the arm, %.4f before; jolts by %.1f degrees\n", is, was, jolt);
    check(was < 0.01, "the test itself: the arm goes right through her tail");
    check(is >= 0.75 * STICK_THICK, "with a line \"kept-off\" the tail gives way to it");
    check(jolt <= 6, "and is not thrown");
    check(all_the_same(&with, &without, HAIR), "what the line does not name stays bit by bit");
    check(same_dance(&with, &without, LINDVERNE) && same_dance(&with, &without, DRACAENE), "and so do the others");
    check(turned_from_standing(&with, ELDREDA, 0, SWEEPS - 20, TAIL) < 0.5, "before the arm comes it hangs as she stands");
    check(run_on("dance.txt", "set OMP_NUM_THREADS=1&& ", "Two", "arm-one-core") == 0, "one core does it too");
    struct result alone = carried("arm-one-core");
    check(same_dances(&alone, &with), "and gives the same bytes");
    char limited[512];
    sprintf_s(limited, sizeof limited, "%sturns-at-most Ctr_Tail_0? 5\n", kept_off_line());
    struct result held = worked_out(limited, "arm-held");
    double most = 0;
    for (int f = SWEEPS; f <= LAST; f++) most = max(most, turned_from_standing(&held, ELDREDA, 0, f, TAIL));
    if (most > 5.5) printf("  turns by %.2f degrees\n", most);
    check(most > 2 && most <= 5.5, "a line \"turns-at-most\" has it give way no further");
    free_result(&without); free_result(&with); free_result(&alone); free_result(&held);
}

static void a_quick_arm(void)
{
    swept = SWEEPS + 8;
    they_dance_so(an_arm_sweeps);
    struct result with = worked_out(kept_off_line(), "quick-arm");
    double jolt = max(worst_jolt(&with, TAIL), worst_jolt(&with, TAIL_TIP));
    check(jolt <= 0.8, "an arm that goes by very quickly pushes it only softly");
    free_result(&with);
}

static void side_by_side(void)
{
    they_dance_so(a_head_shakes);
    struct result without = worked_out("", "each-alone"), with = worked_out("goes-together Her_*Tail 40\n", "together");
    double was = apart(&without), is = apart(&with);
    if (is > 0.75 * was) printf("  %.4f m apart, %.4f before\n", is, was);
    check(is <= 0.75 * was, "locks side by side that hang otherwise stay nearer to each other with a line \"goes-together\"");
    check(all_the_same(&with, &without, HAIR), "and what it does not name stays bit by bit");
    struct result spaced = worked_out("goes-together Her_*Tail 0.001\n", "spaced");    /* so slowly that only the distance is held */
    double far_was = furthest_apart(&without), far_is = furthest_apart(&spaced);
    check(far_was > 0.05, "the test itself: without the line they drift apart");
    check(far_is <= 1.5 * 0.03 + 0.001, "and even where they hardly share their speed they do not drift apart");
    free_result(&without); free_result(&with); free_result(&spaced);
}

static int refused(const char *line, const char *fault)
{
    static char lines[1024];
    sprintf_s(lines, sizeof lines, HANGS_HERE "%s", line);
    of_her[ELDREDA] = lines;
    write_text();
    return run_on("dance.txt", "", "Two", "refused") && strstr(said, fault);
}

int main(void)
{
    more_settings = small_tail;
    make_all();
    an_arm_through_it();
    a_quick_arm();
    side_by_side();
    check(refused("kept-off Her_Tail *L?UpperArm 0 0 0 -0.2 0 0 0.04\n", "kept-off needs"), "a line that lacks a number is refused");
    check(refused("kept-off Her_Tail *L?UpperArm 0 0 0 -0.2 0 0 0.04 0\n", "kept-off needs"), "so is a body that is not thick at all");
    check(refused("kept-off Her_Tail *UpperArm 0 0 0 -0.2 0 0 0.04 0.04\n", "has to be one"), "and a bone that may be either of two");
    check(refused("goes-together Her_Tail\n", "goes-together needs"), "and one that does not say how fast");
    check(refused("turns-at-most Ctr_Tail_01 200\n", "turns-at-most needs"), "and more than half round");
    check(refused("kept-off Her_Tale *L?UpperArm 0 0 0 -0.2 0 0 0.04 0.04\n", "Her_Tale"), "and settings that name nothing of hers");
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
