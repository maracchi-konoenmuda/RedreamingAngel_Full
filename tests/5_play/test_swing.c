/* test_swing.c: has the made-up three stand, dance and be driven with a tail, a cape, a bow and more that swings, and looks where each of these hangs, picture by picture.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"
#include "made_up_driving.h"

/* ---- What each picture of a run shows, by the word swing ---- */

enum { RIBBON = HANGING, LINES };
enum { MOST_PICTURES = 1000 };    /* the longest run here takes 8.3 s, at 60 a second */
struct line { double loose, from[3], to[3]; };    /* how much of the clips leaves it to swing, and between which places it lies */
struct run { int count; struct line of[MOST_PICTURES][THREE][LINES]; };
static struct run one, other;

struct event { double at; const char *does; };

static int line_called(const char *name)
{
    if (!strcmp(name, "Ribbon")) return RIBBON;
    for (int i = 0; i < HANGING; i++) if (!strcmp(name, HANGS[i].name)) return i;
    check(0, "a line that swings has a name that is known");
    return 0;
}

static void read_run(struct run *run)
{
    char text[512], who[32], name[64];
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\shown.txt", place);
    FILE *file = _wfopen(path, L"r");
    int last = THREE;
    run->count = 0;
    while (file && fgets(text, sizeof text, file)) {
        struct line line;
        if (sscanf(text, "swing %31s %lf from %lf %lf %lf to %lf %lf %lf %63[^\n]", who, &line.loose, &line.from[0], &line.from[1], &line.from[2], &line.to[0], &line.to[1], &line.to[2], name) != 9) continue;
        int her = 0;
        while (her < DRACAENE && strcmp(MADE_UP[her].name, who)) her++;
        if (her < last) run->count++;
        last = her;
        if (run->count <= MOST_PICTURES) run->of[run->count - 1][her][line_called(name)] = line;
    }
    if (file) fclose(file);
}

/* Plays the events, and writes down after each picture where all hangs. The last event ends the run. */
static void watch(struct run *run, const char *name, const wchar_t *data, double rate, const struct event *events)
{
    static char script[MOST_PICTURES * 64];    /* for each picture a line that asks for all that hangs, of some 20 letters, and now and then a key */
    int used = sprintf_s(script, sizeof script, "0 rate %g\n", rate), next = 0;
    for (int f = 0; events[next].does; f++) {
        for (; events[next].does && events[next].at <= f / rate + 1e-9; next++) used += sprintf_s(script + used, sizeof script - used, "%.7f %s\n", f / rate, events[next].does);
        used += sprintf_s(script + used, sizeof script - used, "%.7f swing\n", f / rate);
    }
    show(name, data, script);
    read_run(run);
    check(run->count > 1 && run->count <= MOST_PICTURES, "what swings is written down in each picture");
}

static double angle(const struct line *a, const struct line *b)    /* degrees between the ways of two lines */
{
    double dot = 0, long_a = 0, long_b = 0;
    for (int i = 0; i < 3; i++) { double u = a->to[i] - a->from[i], v = b->to[i] - b->from[i]; dot += u * v; long_a += u * u; long_b += v * v; }
    return acos(max(-1, min(1, dot / sqrt(long_a * long_b)))) * 180 / PI;
}
static struct line along(double x, double y, double z) { return (struct line){ 0, { 0 }, { x, y, z } }; }

/* The most that anything of hers turns from one picture to the next, in degrees; but for the end of the plait, whose keys leap in what is made up. */
static double largest_turn(const struct run *run, int who, int first, int last, int lines)
{
    double most = 0;
    int which = 0, when = 0;
    for (int f = first + 1; f <= last && f < run->count; f++)
        for (int i = 0; i < lines; i++) if (i != PLAIT_2) { double by = angle(&run->of[f][who][i], &run->of[f - 1][who][i]); if (by > most) { most = by; which = i; when = f; } }
    printf("the most in one picture: %.2f degrees, line %d in picture %d\n", most, which, when);
    return most;
}

/* How far apart two moments have the same line, in m: beside where it begins. */
static double apart(const struct line *a, const struct line *b)
{
    double square = 0;
    for (int i = 0; i < 3; i++) { double d = (a->to[i] - a->from[i]) - (b->to[i] - b->from[i]); square += d * d; }
    return sqrt(square);
}
static double most_apart(const struct line a[LINES], const struct line b[LINES], int lines)
{
    double most = 0;
    for (int i = 0; i < lines; i++) most = max(most, apart(&a[i], &b[i]));
    return most;
}

static int as_built(const struct run *run, int f, int who, int line) { struct line built = along(HANGS[line].end[0], HANGS[line].end[1], HANGS[line].end[2]); return apart(&run->of[f][who][line], &built) < 1e-4; }

/* Degrees from one picture to the next, a tenth more than it comes to. A clip that spreads the cape by 60 in a tenth of a second turns it by 10, and it swings on beyond that.
 * Out of the dance the cape is let loose, and falls faster than anything does later.
 * As the dance ends the one farthest from her mark is swept a metre back to it in a third of a second, and stops: the end of her tail lashes round. */
static const double LEAP_DRIVEN = 15.5, LEAP_IN_LOOP = 12, LEAP_AT_REST = 3.5, LEAP_OUT_OF_DANCE = 19.2, LEAP_AT_THE_END = 24.5;

/* ---- She stands ---- */

static void hangs_while_she_stands(const wchar_t *data)
{
    watch(&one, "swing-stands", data, 60, (struct event[]){ { 3, "write" }, { 0 } });
    const struct line *first = one.of[0][ELDREDA], *last = one.of[120][ELDREDA];
    struct line built = along(HANGS[TAIL_1].end[0], HANGS[TAIL_1].end[1], HANGS[TAIL_1].end[2]);
    printf("the tail hangs %.1f degrees from how it was built\n", angle(&first[TAIL_1], &built));
    check(first[TAIL_1].loose == 1 && first[TAIL_1].to[1] - first[TAIL_1].from[1] < built.to[1] - 0.01, "what no clip moves hangs down by its weight, and not as it was built");
    double most = 0;
    for (int f = 1; f < 180; f++) for (int i = 0; i <= CAPE_2; i++) most = max(most, apart(&one.of[f][DRACAENE][i], &one.of[0][DRACAENE][i]));
    printf("standing, it moves by %.6f m\n", most);
    check(most < 0.0001, "from the first picture on it hangs still, and nobody sees it fall");

    int wrong = 0;
    for (int f = 0; f < 180; f++) {
        double a = plaited(f) * PI / 180, y = HANGS[PLAIT_2].end[1], z = HANGS[PLAIT_2].end[2];
        struct line keyed = along(0, y * cos(a) - z * sin(a), y * sin(a) + z * cos(a));
        wrong += apart(&one.of[f][ELDREDA][PLAIT_2], &keyed) > 0.0002 || one.of[f][ELDREDA][PLAIT_2].loose != 0 || !as_built(&one, f, ELDREDA, PLAIT_1);
    }
    check(!wrong, "what the clip keys goes by its keys, and so does all that it hangs on");

    double up = 0, down = 0, aside = 0;
    for (int f = 0; f < 120; f++) {
        const struct line *bow = &one.of[f][ELDREDA][BOW];
        double way = atan2(bow->to[2] - bow->from[2], bow->from[1] - bow->to[1]);
        up = max(up, way); down = min(down, way);
        aside = max(aside, fabs(atan2(bow->to[0] - bow->from[0], bow->from[1] - bow->to[1])));
    }
    printf("the bow sways from %.3f to %.3f, and %.3f aside\n", down, up, aside);
    check(up > 0.9 * SWAYS_UP && up < 1.1 * SWAYS_UP && down < -0.9 * SWAYS_UP && down > -1.1 * SWAYS_UP && aside > 0.9 * SWAYS_SIDEWAYS && aside < 1.1 * SWAYS_SIDEWAYS, "what sways by itself goes to and fro as far as its settings say");
    check(apart(&first[BOW], &last[BOW]) < 0.0005 && apart(&first[BOW], &one.of[30][ELDREDA][BOW]) > 0.005, "and in the time that they say");
}

static double flaps_differ(const wchar_t *data, double holds)    /* degrees between the one that nothing pulls down and the one that is heavy */
{
    tie_holds = holds;
    write_legged(data, ELDREDA, 0);
    watch(&one, "swing-tied", data, 60, (struct event[]){ { 0.05, "write" }, { 0 } });
    return angle(&one.of[0][ELDREDA][FLAP_LEFT], &one.of[0][ELDREDA][FLAP_RIGHT]);
}
static void ties_hold(const wchar_t *data)
{
    double loose = flaps_differ(data, 0), tied = flaps_differ(data, 0.9);
    printf("the flaps are %.1f degrees apart, tied %.1f\n", loose, tied);
    check(loose > 20 && tied < 0.7 * loose, "two that are tied together stay beside each other");
}

/* ---- She is driven ---- */

static const struct event RUNS_ONCE[] = { { 0, "key 1" }, { 0.5, "press S" }, { 2, "release S" }, { 6, "write" }, { 0 } };

static void swings_as_she_runs(const wchar_t *data)
{
    watch(&one, "swing-runs", data, 60, RUNS_ONCE);
    const struct line *rest = one.of[0][ELDREDA], *runs = one.of[110][ELDREDA], *after = one.of[355][ELDREDA];
    printf("running, the tail lies %.1f degrees behind where it hangs\n", angle(&runs[TAIL_3], &rest[TAIL_3]));
    check(angle(&runs[TAIL_3], &rest[TAIL_3]) > 8 && runs[TAIL_3].to[2] - runs[TAIL_3].from[2] < rest[TAIL_3].to[2] - rest[TAIL_3].from[2], "as she runs, her tail trails behind");
    check(most_apart(after, rest, PLAIT_1) < 0.001, "once she stands again it comes to hang as before");
    double most = 0, nearest = 1;
    for (int f = 330; f < 355; f++) most = max(most, most_apart(one.of[f][ELDREDA], one.of[f + 1][ELDREDA], PLAIT_1));
    check(most < 0.0002, "and rests there");

    struct line spread = along(0, -cos(SPREAD * PI / 180), -sin(SPREAD * PI / 180));
    check(runs[CAPE_1].loose == 0 && runs[CAPE_2].loose == 1 && angle(&runs[CAPE_1], &spread) < 0.1, "while she runs her cape is as her clip has it");
    check(rest[CAPE_1].loose == 1 && after[CAPE_1].loose == 1 && angle(&rest[CAPE_1], &spread) > 40, "and where she stands it swings");
    for (int f = 0; f < one.count; f++)
        for (int i = TAIL_1; i <= TAIL_3; i++) {    /* the pillar that it is kept out of stands over her hips, which are half way between her flaps and lower */
            const struct line *l = &one.of[f][ELDREDA][i], *flap = one.of[f][ELDREDA];
            nearest = min(nearest, hypot(l->to[0] - (flap[FLAP_LEFT].from[0] - HANGS[FLAP_LEFT].at[0]), l->to[2] - (flap[FLAP_LEFT].from[2] - HANGS[FLAP_LEFT].at[2])));
        }
    printf("the tail comes as near as %.4f m\n", nearest);
    check(nearest > BODY_HALF + TAIL_HALF - 0.004 && nearest < BODY_HALF + TAIL_HALF + 0.005, "as she stops the tail swings against her body, and not into it");
    check(largest_turn(&one, ELDREDA, 0, one.count - 1, LINES - 1) < LEAP_DRIVEN, "nothing that swings leaps from one picture to the next");
}

/* At more pictures a second than there are steps, each picture still brings her on as far as the one before. */
static void goes_smoothly(const struct run *run, double rate, double from, double to)
{
    double least = 1, most = 0;
    for (int f = (int)(from * rate) + 1; f < (int)(to * rate); f++) {
        double way = fabs(run->of[f][LINDVERNE][BOW].from[2] - run->of[f - 1][LINDVERNE][BOW].from[2]);
        least = min(least, way); most = max(most, way);
    }
    printf("running, each picture brings her on by %.4f to %.4f m\n", least, most);
    check(least > 0.9 * RUNS / rate && most < 1.1 * RUNS / rate, "however many pictures there are, she goes on evenly from one to the next");
}

/* At so many pictures a second, compared six times a second. */
static void is_the_same_at_any_rate(const wchar_t *data)
{
    enum { FASTEST = 2 };
    static const double RATES[] = { 30, 60, [FASTEST] = 144 };
    static const struct event GOES[] = { { 0, "key 2" }, { 0.5, "press S" }, { 1.5, "press Shift" }, { 2, "press D" }, { 2.5, "release Shift" }, { 2.5, "release S" }, { 3, "release D" }, { 4, "write" }, { 0 } };
    watch(&one, "swing-rate-0", data, RATES[0], GOES);
    for (int r = 1; r < _countof(RATES); r++) {
        char name[32];
        double most = 0;
        sprintf_s(name, sizeof name, "swing-rate-%d", r);
        watch(&other, name, data, RATES[r], GOES);
        for (int k = 0; k <= 24; k++) most = max(most, most_apart(one.of[k * (int)RATES[0] / 6][LINDVERNE], other.of[k * (int)RATES[r] / 6][LINDVERNE], LINES - 1));
        printf("%.0f and %.0f pictures a second: %.6f m apart\n", RATES[0], RATES[r], most);
        check(most < 0.00005, "it swings the same however many pictures there are a second");
    }
    goes_smoothly(&other, RATES[FASTEST], 1.2, 1.45);
}

static void is_slower_in_slow_motion(const wchar_t *data)
{
    watch(&one, "swing-full-speed", data, 60, (struct event[]){ { 0, "key 1" }, { 0, "press S" }, { 1, "release S" }, { 2, "write" }, { 0 } });
    watch(&other, "swing-slow", data, 60, (struct event[]){ { 0, "key -" }, { 0, "key 1" }, { 0, "press S" }, { 2, "release S" }, { 4, "write" }, { 0 } });
    double most = 0;
    for (int f = 0; f <= 120; f += 10) most = max(most, most_apart(one.of[f][ELDREDA], other.of[2 * f][ELDREDA], LINES - 1));
    printf("at half speed: %.6f m apart\n", most);
    check(most < 0.00005 && angle(&one.of[50][ELDREDA][TAIL_3], &one.of[0][ELDREDA][TAIL_3]) > 5, "in slow motion it swings as much slower as she is");
}

/* She changes on the way, and back. What both outfits have hangs in each as it would have without the change. */
static void changes_on_the_way(const wchar_t *data, int who)
{
    char chooses[16], changes[16];
    sprintf_s(chooses, sizeof chooses, "key %d", who + 1);
    sprintf_s(changes, sizeof changes, "key F%d", who + 2);
    watch(&one, "swing-changes-not", data, 60, (struct event[]){ { 0, chooses }, { 0, "press S" }, { 1, "release S" }, { 2.5, "write" }, { 0 } });
    watch(&other, "swing-changes", data, 60, (struct event[]){ { 0, chooses }, { 0, "press S" }, { 0.5, changes }, { 1, "release S" }, { 1.2, changes }, { 1.5, changes }, { 2.5, "write" }, { 0 } });
    double most = 0;
    for (int f = 0; f <= 150; f++) most = max(most, most_apart(one.of[f][who], other.of[f][who], HANGING));
    printf("%s changes: %.6f m apart\n", MADE_UP[who].name, most);
    check(most < 0.0001, "a change of outfit leaves all that swings where it is");
    const struct line *ribbon = &other.of[31][who][RIBBON], *still = &other.of[149][who][RIBBON];
    check(ribbon->loose == 1 && ribbon->to[1] - ribbon->from[1] < -0.05 && still->to[1] - still->from[1] < -0.05, "what only Moonlit has hangs there from its first picture on");
    check(largest_turn(&other, who, 31, 71, LINES) < LEAP_IN_LOOP, "and does not leap");
}

/* A picture that takes a whole second, as when the computer halts. */
static void goes_on_after_a_halt(const wchar_t *data)
{
    watch(&one, "swing-halts", data, 60, (struct event[]){ { 0, "key 1" }, { 0, "press S" }, { 1, "write" }, { 0 } });
    show("swing-halts", data, "0 key 1\n0 press S\n1 swing\n1 rate 1\n2 swing\n2 rate 60\n2.0166667 swing\n");
    read_run(&other);
    check(other.count == 3, "a halt can be made up");
    printf("a halt turns the tail by %.1f degrees, and the next picture by %.1f\n", angle(&other.of[1][ELDREDA][TAIL_3], &other.of[0][ELDREDA][TAIL_3]), angle(&other.of[2][ELDREDA][TAIL_3], &other.of[1][ELDREDA][TAIL_3]));
    check(largest_turn(&other, ELDREDA, 0, 2, PLAIT_1) < LEAP_AT_REST && most_apart(other.of[1][DRACAENE], other.of[0][DRACAENE], PLAIT_1) < 0.0001, "after a long halt nothing flies");
    const double *from = other.of[0][ELDREDA][BOW].from, *to = other.of[1][ELDREDA][BOW].from;
    printf("she goes on by %.3f m\n", hypot(to[0] - from[0], to[2] - from[2]));
    check(hypot(to[0] - from[0], to[2] - from[2]) < 0.4, "and she goes on from where she was");
}

/* ---- The dance ---- */

/* The dance keys the cape and the end of the plait, and nothing else that hangs on them. */
static int as_the_dance_has_it(const struct run *run, int f, int who)
{
    struct line spread = along(0, -cos(SPREAD * PI / 180), -sin(SPREAD * PI / 180));
    const struct line *hers = run->of[f][who];
    return hers[CAPE_1].loose == 0 && angle(&hers[CAPE_1], &spread) < 0.1 && hers[PLAIT_2].loose == 0 && as_built(run, f, who, PLAIT_1) && hers[TAIL_1].loose == 1 && hers[CAPE_2].loose == 1;
}
static int all_as_the_dance_has_it(const struct run *run, int f) { return as_the_dance_has_it(run, f, ELDREDA) && as_the_dance_has_it(run, f, LINDVERNE) && as_the_dance_has_it(run, f, DRACAENE); }

static void swings_in_the_dance(const wchar_t *data)
{
    watch(&one, "swing-dance", data, 60, (struct event[]){ { 0, "key F6" }, { 1.5, "key Space" }, { 2, "key Space" }, { 2.5, "key -" }, { 3.5, "write" }, { 0 } });
    int wrong = 0;
    double least = 90, moves = 0, paused = 0;
    for (int f = 1; f < one.count; f++) wrong += !all_as_the_dance_has_it(&one, f);
    check(!wrong, "in the dance what it keys goes by its keys, and what it leaves still swings, whether it plays, is paused or slowed down");
    for (int f = 1; f < one.count; f++) least = min(least, angle(&one.of[f][ELDREDA][TAIL_1], &(struct line){ 0, { 0 }, { HANGS[TAIL_1].end[0], HANGS[TAIL_1].end[1], HANGS[TAIL_1].end[2] } }));
    for (int f = 2; f < 90; f++) moves = max(moves, apart(&one.of[f][ELDREDA][TAIL_3], &one.of[1][ELDREDA][TAIL_3]));
    for (int f = 95; f < 118; f++) paused = max(paused, most_apart(one.of[f][ELDREDA], one.of[f + 1][ELDREDA], LINES - 1));
    printf("in the dance the tail hangs at least %.1f degrees from how it was built, its end moves by %.4f m, and paused by %.6f\n", least, moves, paused);
    check(least > 5 && moves > 0.003, "it hangs by its weight there, and answers to how she dances");
    check(paused == 0, "paused, it hangs still");
}

/* The song goes back by itself where a section is repeated; what was left behind at its end counts no longer. */
static void swings_as_a_section_repeats(const wchar_t *data)
{
    double most = 0;
    show("swing-repeats", data, "0 key F6\n1 key R\n2.75 swing\n");
    read_run(&one);
    show("swing-repeats-not", data, "0 key F6\n0.75 swing\n");
    read_run(&other);
    for (int who = 0; who < THREE; who++) most = max(most, most_apart(one.of[0][who], other.of[0][who], LINES - 1));
    printf("repeated: %.6f m apart\n", most);
    check(one.count == 1 && other.count == 1 && most < 0.0005, "as a section is repeated all hangs as it did the first time");
}

/* Out of the paused dance, to and fro, back by F6, and through the dance's end. */
static void never_leaps(const wchar_t *data)
{
    watch(&one, "swing-leaves-dance", data, 60, (struct event[]){ { 0, "key F6" }, { 1.5, "key Space" }, { 1.6, "key 1" }, { 1.6, "press W" }, { 2.6, "release W" }, { 2.6, "press S" }, { 3.6, "release S" }, { 5, "press Shift" }, { 5, "press A" },
                                                                { 6, "release A" }, { 8, "key F6" }, { 8.3, "write" }, { 0 } });
    check(all_as_the_dance_has_it(&one, 95), "in the paused dance all is as the dance has it");
    check(largest_turn(&one, ELDREDA, 90, 479, LINES - 1) < LEAP_OUT_OF_DANCE, "nothing leaps as she is driven out of the paused dance, there and back");
    check(one.of[300][ELDREDA][CAPE_1].loose > 0 && most_apart(one.of[300][LINDVERNE], one.of[100][LINDVERNE], LINES - 1) == 0, "and it swings on her alone");
    check(all_as_the_dance_has_it(&one, 490) && most_apart(one.of[490][ELDREDA], one.of[10][ELDREDA], LINES - 1) < 0.0001, "once F6 has put her back on her mark, she dances as if she had never been driven");

    watch(&one, "swing-dance-ends", data, 60, (struct event[]){ { 0, "key F6" }, { 7, "write" }, { 0 } });
    for (int who = 0; who < THREE; who++) check(largest_turn(&one, who, 2, one.count - 1, LINES - 1) < LEAP_AT_THE_END, "after the end of the dance she comes to stand without a leap");
    double most = 0;
    show("swing-after-dance", data, "0 swing\n0 key F6\n14 swing\n");
    read_run(&other);
    for (int who = 0; who < THREE; who++) most = max(most, most_apart(other.of[1][who], other.of[0][who], PLAIT_1));
    printf("after the dance: %.6f m from how it hung before\n", most);
    check(most < 0.001, "and then hangs as before the dance");
}

/* Paused while she comes to stand, and gone to by steps: a moment always looks the same. */
static void goes_by_the_moment(const wchar_t *data)
{
    show("swing-moment", data, "0 key F6\n4.7 key Space\n4.7 swing\n5 swing\n5 key ,\n5.1 swing\n5.1 key .\n5.2 swing\n"
        "5.2 key ,\n5.2 key ,\n5.2 key ,\n5.2 key ,\n5.2 key ,\n5.2 key ,\n5.2 key ,\n5.2 key ,\n5.2 key ,\n5.2 key ,\n5.2 key ,\n5.2 key ,\n5.2 key ,\n5.3 swing\n"
        "5.3 key .\n5.3 key .\n5.3 key .\n5.3 key .\n5.3 key .\n5.3 key .\n5.3 key .\n5.3 key .\n5.3 key .\n5.3 key .\n5.3 key .\n5.3 key .\n5.4 swing\n");
    read_run(&one);
    check(one.count == 6, "each of these moments is written down");
    double paused = 0, stepped = 0, back = 0, differ = 0;
    for (int who = 0; who < THREE; who++) {
        paused = max(paused, most_apart(one.of[0][who], one.of[1][who], LINES - 1));
        stepped = max(stepped, most_apart(one.of[0][who], one.of[3][who], LINES - 1));
        back = max(back, most_apart(one.of[2][who], one.of[5][who], LINES - 1));
        differ = max(differ, most_apart(one.of[2][who], one.of[3][who], LINES - 1));
    }
    printf("as she comes to stand: loose %.3f; there and back %.6f m apart, back and there %.6f, from frame to frame %.6f\n", one.of[0][ELDREDA][CAPE_1].loose, stepped, back, differ);
    check(one.of[0][ELDREDA][CAPE_1].loose > 0 && one.of[0][ELDREDA][CAPE_1].loose < 1, "what the dance keyed is let loose little by little as she comes to stand");
    check(paused == 0, "paused as she comes to stand, nothing swings on");
    check(differ > 0.001 && stepped < 0.00005 && back < 0.00005, "and the same moment looks the same however one came there");
    check(all_as_the_dance_has_it(&one, 4), "a step back into the dance has all as the dance has it");
}

/* ---- Files that are wrong ---- */

static void says_what_is_wrong(const wchar_t *data)
{
    static const struct { enum hanging_fault fault; const char *says; } FAULTS[] = {
        { NO_SUCH_BONE, "node 1 of Tail cannot swing as it says." }, { HANGS_FROM_LATER, "node 1 of Tail cannot swing as it says." }, { NO_MASS, "node 0 of Tail cannot swing as it says." },
        { WHOLE_SHARE, "node 0 of Tail cannot swing as it says." }, { BUMP_ON_NOTHING, "Tail is kept out of what is not there." }, { TIED_TO_ITSELF, "Flaps ties together what is not there." },
        { SWAYS_AT_ONCE, "Bow sways in a way that makes no sense." }, { FELT_BY_NOTHING, "how much of her movement reaches what swings makes no sense." },
        { CLOTH_WITHOUT_NAME, "a piece of what swings has no proper name." }, { WEIGHS_NOTHING_KNOWN, "what swings as Tail makes no sense." }, { TWICE_AS_FAR, "what swings as Tail makes no sense." },
    };
    for (int i = 0; i < _countof(FAULTS); i++) {
        hanging_fault = FAULTS[i].fault;
        write_legged(data, ELDREDA, 0);
        show("swing-damaged", data, "0 write\n");
        const char *damaged = strstr(shown, "damaged");
        check(damaged && strstr(damaged, FAULTS[i].says), FAULTS[i].says);
        if (!damaged || !strstr(damaged, FAULTS[i].says)) printf("%.300s\n", shown);
    }
    hanging_fault = HANGS_RIGHT;
    write_legged(data, ELDREDA, 0);
}

int main(void)
{
    const wchar_t *data = made_up_data("swing");
    swinging = 1;
    for (int who = 0; who < THREE; who++) write_legged(data, who, 0);
    hangs_while_she_stands(data);
    ties_hold(data);
    swings_as_she_runs(data);
    is_the_same_at_any_rate(data);
    is_slower_in_slow_motion(data);
    for (int who = 0; who < THREE; who++) changes_on_the_way(data, who);
    goes_on_after_a_halt(data);
    swings_in_the_dance(data);
    swings_as_a_section_repeats(data);
    never_leaps(data);
    goes_by_the_moment(data);
    says_what_is_wrong(data);
    return finish();
}
