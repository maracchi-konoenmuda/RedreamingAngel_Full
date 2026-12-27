/* test_clear.c: clears a made-up section, and looks from outside whether arms are out of the skirt, go smoothly, still touch, and all else is as it was.
 * In:     build/clear.exe, and made-up dancers with a skirt that swings and arms that a test lays into it
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "clear"
#define PROGRAM "clear"
#define MOST_POINTS 1200
#define MORE_PARTS { "Long skirt", SKIRT, 0 }, { "Left sleeve", FOREARM, 0 }, { "Left glove", HAND, 0 }, { "Right sleeve", FOREARM + RIGHT, 0 }, { "Right glove", HAND + RIGHT, 0 },
#include "../2_carry/run_carry.h"

/* ---- What they wear ---- */

enum { LONG_SKIRT = FACE + 1, SLEEVES };                     /* of PARTS; a sleeve and a glove for each side */
static const double SKIRT_WIDE = 0.22, SKIRT_FROM = 0.6, SKIRT_TO = 1.2;    /* m, as the stored figure is built: a tube round the upright line through her hips */

static void hang_clothes(void)
{
    struct hung *skirt = &PARTS[LONG_SKIRT];
    for (double y = SKIRT_FROM; y < SKIRT_TO + 0.001; y += 0.02) for (int way = 0; way < 36; way++) {
        double round = way * 3.14159265358979 / 18;
        skirt->at[skirt->count++] = (struct place){ SKIRT_WIDE * sin(round), y, SKIRT_WIDE * cos(round) };
    }
    for (int i = 0; i < 4; i++) {                            /* tubes round forearm and hand */
        struct hung *part = &PARTS[SLEEVES + i];
        struct place along = { i < 2 ? -0.8 : 0.8, -0.6, 0 }, across = { along.y, -along.x, 0 }, from = BODY[i % 2 ? HAND : FOREARM].at;
        if (i > 1) from.x = -from.x;
        for (int k = 0; k < 15; k++) for (int way = 0; way < 7; way++) {
            double round = way * 2 * 3.14159265358979 / 7, wide = i % 2 ? 0.02 : 0.03;
            struct place on = sum(from, by(along, k * (i % 2 ? 0.1 : 0.24) / 14));
            part->at[part->count++] = sum(on, sum(by(across, wide * cos(round)), (struct place){ 0, 0, wide * sin(round) }));
        }
    }
}

/* ---- How they dance: one arm of one of them is laid somewhere for a while ---- */

struct lies { struct place upper, fore; };                   /* which way the two halves of a left arm go; the right one is its mirror picture */
static const struct lies AWAY = { { -0.8, -0.6, 0 }, { -0.75, -0.5, 0.43 } }, HANGING = { { 0.15, -0.98, 0.1 }, { 0.1, -0.97, 0.2 } }, AT_HER_HIP = { { -0.25, -0.95, 0.05 }, { 0.05, -0.97, 0.2 } }, BEFORE_HER = { { -0.12, -0.94, 0.3 }, { 0.25, -0.05, 0.95 } };
static struct { int who, right; struct lies lies; int from, until; } laid;    /* until: 0 if it is there all the time and never moves */
static double further_in_moonlit = 1;                        /* degrees; in Moonlit her left arm goes further in, as with some of the real ones */
enum { TAKES = 40 };                                         /* frames, to come and to go */

static struct lies arm_at(int f)
{
    double there = laid.until ? from_to(f, laid.from, laid.from + TAKES) - from_to(f, laid.until - TAKES, laid.until) : 1;
    struct lies l = { between(one_long(AWAY.upper), one_long(laid.lies.upper), there), between(one_long(AWAY.fore), one_long(laid.lies.fore), there) };
    /* While it is away the elbow bends and stretches by itself, so that a small bone at it can be seen to go with it and not with the shoulder. */
    if (laid.until) l.fore = turned_by(round_about(square_to(l.upper, l.fore), 12 * sin(0.11 * f)), l.fore);
    if (laid.right) { l.upper.x = -l.upper.x; l.fore.x = -l.fore.x; }
    return l;
}
static int lay_arm(int who, int moonlit, int b, int f, struct turn *own)
{
    int right = b >= OF_LEFT;
    if (who != laid.who || right != laid.right || (b != UPPER_ARM + right * RIGHT && b != FOREARM + right * RIGHT)) return 0;
    struct lies l = arm_at(f);
    struct place hinge = one_long(square_to(l.upper, l.fore)), x = by(l.upper, -1), fore_x = by(l.fore, -1);
    struct turn upper = to_axes(x, square_to(hinge, x), hinge), fore = to_axes(fore_x, square_to(hinge, fore_x), hinge);
    *own = b >= FOREARM + right * RIGHT ? then(undone(upper), fore) : moonlit ? then(round_about((struct place){ 0, 0, 1 }, further_in_moonlit), upper) : upper;
    return laid.until ? MOVES : STANDS_OTHERWISE;
}
static const double ELBOW_GOES = 0.02;                       /* m for each radian by which the elbow is bent */
static double bends_by(struct lies l) { return ELBOW_GOES * degrees_between(l.upper, l.fore) * 3.14159265358979 / 180; }
static double small_bone(int who, int moonlit, int f, int right) { return who == laid.who && right == laid.right && !moonlit ? bends_by(arm_at(f)) : 0; }

static struct result as_it_was;
static void they_dance_so(int who, int right, struct lies lies, int from, int until, const char *text)
{
    laid.who = who; laid.right = right; laid.lies = lies; laid.from = from; laid.until = until;
    danced = lay_arm;
    elbow_goes = small_bone;
    write_bodies();
    free_result(&as_it_was);
    as_it_was = read_result("movement", "6_characters_and_dance");
    of_her[who] = text;
    write_text();
    of_her[who] = "";
}

/* ---- What comes out ---- */

/* How deep her arm is in the skirt but for 3 % of it; m, below 0 if it is outside. The skirt is taken as the tube that it is. */
static int by_size(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
static double depth(const struct result *r, int who, int outfit, int f, int right)
{
    static double deep[2 * MOST_POINTS];
    struct posed p = pose(r, who, outfit, f);
    int count = 0;
    for (int i = SLEEVES + 2 * right; i < SLEEVES + 2 * right + 2; i++) for (int k = 0; k < PARTS[i].count; k++) {
        struct place at = sum(by(turned_by(undone(p.round[SKIRT]), off(hangs(&p, PARTS[i].bone, PARTS[i].at[k]), p.at[SKIRT])), 1 / p.larger), built[SKIRT].at);
        deep[count++] = at.y > SKIRT_FROM && at.y < SKIRT_TO ? p.larger * (SKIRT_WIDE - sqrt(at.x * at.x + at.z * at.z)) : -1;
    }
    qsort(deep, count, sizeof *deep, by_size);
    return deep[count * 97 / 100];
}
static double deepest(const struct result *r, int who, int right, int from, int until)
{
    double most = -1;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = from; f < until; f++) most = max(most, depth(r, who, outfit, f, right));
    return most;
}
static const double ALLOWED = 0.034;                         /* m: 3 cm, and a little as the program looks at each fifth point of an arm, and at a skirt between its points */

static double turned_between(const float *a, const float *b)    /* degrees */
{
    struct turn t = then((struct turn){ a[0], a[1], a[2], a[3] }, undone((struct turn){ b[0], b[1], b[2], b[3] }));
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / 3.14159265358979;
}
/* How suddenly upper arm and forearm go otherwise than before: degrees from one frame to the next. */
static double quickest(const struct result *r, int who, int right)
{
    double most = 0;
    for (int b = UPPER_ARM; b <= FOREARM; b++) for (int f = 1; f < FRAMES; f++) {
        struct posed was[2] = { pose(&as_it_was, who, 0, f - 1), pose(&as_it_was, who, 0, f) }, is[2] = { pose(r, who, 0, f - 1), pose(r, who, 0, f) };
        struct turn gave[2];
        for (int i = 0; i < 2; i++) gave[i] = then(is[i].own[b + right * RIGHT], undone(was[i].own[b + right * RIGHT]));
        most = max(most, turned_between((float[]){ (float)gave[1].x, (float)gave[1].y, (float)gave[1].z, (float)gave[1].w }, (float[]){ (float)gave[0].x, (float)gave[0].y, (float)gave[0].z, (float)gave[0].w }));
    }
    return most;
}
static int same_dance(const struct result *a, const struct result *b, int who) { return same_bytes(a->dances[who][0], b->dances[who][0]) && same_bytes(a->dances[who][1], b->dances[who][1]); }
static int same_dances(const struct result *a, const struct result *b) { return same_dance(a, b, 0) && same_dance(a, b, 1) && same_dance(a, b, 2); }

/* All that is stored of one dancer but for one arm between two frames: the same, bit by bit. */
static int else_as_it_was(const struct result *r, int who, int right, int from, int until)
{
    static const int NUMBERS[] = { 3, 4 };
    for (int outfit = 0; outfit < 2; outfit++) for (uint32_t b = ALL; b < MOONLIT_BONES; b++) for (uint32_t moves = 0; moves < 2; moves++) for (int f = 0; f < FRAMES; f++) {
        int of = (int)b - right * RIGHT;
        if (f >= from && f < until && (of == UPPER_ARM || of == FOREARM || of == HAND || of == TWIST || of == TWIST3 || of == ELBOW)) continue;
        const float *was = track_at(&as_it_was.dances[who][outfit], moves, b, f), *is = track_at(&r->dances[who][outfit], moves, b, f);
        if (!was != !is || (is && memcmp(was, is, NUMBERS[moves] * sizeof *is))) return 0;
    }
    return 1;
}

/* ---- The tests ---- */

#define CLEARED "out\\cleared\\dance.txt"
enum { BEGINS = 30, AROUND = 24, COMES_OUT = 30 };                         /* frame of the timeline that is the dance's first; and so many frames before and after an arm that is too deep it may give way; and so many it takes from a border on */

static void an_arm_in_the_skirt(void)
{
    further_in_moonlit = 6;
    they_dance_so(ELDREDA, 0, HANGING, 290, 430, "");
    further_in_moonlit = 1;
    check(deepest(&as_it_was, ELDREDA, 0, 330, 390) > 0.08, "the test itself: the arm hangs deep in the skirt");
    check(run_on("dance.txt", "", "Two", "cleared") == 0, "a section is cleared");
    check(strstr(said, "Eldreda's left arm gives way") && !strstr(said, "Eldreda's right") && !strstr(said, "Lindverne's") && !strstr(said, "STILL"), "it says whose arm gave way");
    struct result r = carried("cleared");
    double left = deepest(&r, ELDREDA, 0, FIRST, LAST + 1), quick = quickest(&r, ELDREDA, 0);
    if (left > ALLOWED || quick > 2.1) printf("  deep %.4f m, quickest %.2f degrees a frame\n", left, quick);
    check(left <= ALLOWED, "no part of the section has the arm deeper in the skirt than is allowed, in either outfit");
    check(quick <= 2.1, "an arm that gives way does not jump");
    int bent = 1;
    double off_by = 0;
    for (int f = FIRST; f <= LAST; f++) {
        struct posed p = pose(&r, ELDREDA, 0, f);
        double bend = elbow_bends(&p, 0);
        bent &= bend > 2 && bend < 145;
        off_by = max(off_by, fabs(track_at(&r.dances[ELDREDA][0], 0, ELBOW, f)[1] / LARGER[ELDREDA] - built[ELBOW].place.y - ELBOW_GOES * bend * 3.14159265358979 / 180));
    }
    check(bent, "her elbow bends one way only");
    if (off_by > 0.0005) printf("  the small bone is %.5f m off\n", off_by);
    check(off_by < 0.0005, "the small bone at the elbow goes with it as it always does");
    int from = FRAMES, until = 0;
    for (int f = 0; f < FRAMES; f++) if (max(depth(&as_it_was, ELDREDA, 0, f, 0), depth(&as_it_was, ELDREDA, 1, f, 0)) > 0.025) { from = min(from, f); until = f + 1; }
    check(else_as_it_was(&r, ELDREDA, 0, from - AROUND, until + AROUND), "nothing changes but that arm, and that only while it is too deep and shortly before and after");
    check(same_dance(&r, &as_it_was, LINDVERNE) && same_dance(&r, &as_it_was, DRACAENE), "whose arms are out of the clothes keeps her files as they are");
    check(same_bytes(r.movements[ELDREDA], as_it_was.movements[ELDREDA]), "and the movement as it is stored goes along");

    check(run_on(CLEARED, "", "Two", "again") == 0 && strstr(said, "none is changed"), "cleared again, no arm gives way");
    struct result again = carried("again");
    check(same_dances(&again, &r), "and the files are the same, byte by byte");
    check(run_on("dance.txt", "set OMP_THREAD_LIMIT=1&& ", "Two", "one-core") == 0, "one core does it too");
    struct result alone = carried("one-core");
    check(same_dances(&alone, &r), "one core gives the same bytes as all of them");
    check(run_on("dance.txt", "", "Three", "elsewhere") == 0 && strstr(said, "none is changed"), "a section without a fault is left as it is");
    struct result elsewhere = carried("elsewhere");
    check(same_dances(&elsewhere, &as_it_was), "and so is what lies in another section");
    free_result(&r); free_result(&again); free_result(&alone); free_result(&elsewhere);
}

static void too_deep_in_one_outfit(void)
{
    static const struct lies BESIDE_HER = { { -0.4, -0.9, 0.1 }, { -0.12, -0.98, 0.1 } };
    further_in_moonlit = 6;
    they_dance_so(ELDREDA, 0, BESIDE_HER, 290, 430, "");
    further_in_moonlit = 1;
    double in_one = 0, in_other = 0;
    for (int f = 330; f < 390; f++) { in_one = max(in_one, depth(&as_it_was, ELDREDA, 0, f, 0)); in_other = max(in_other, depth(&as_it_was, ELDREDA, 1, f, 0)); }
    if (in_one > 0.025 || in_other < 0.04) printf("  %.4f and %.4f m deep\n", in_one, in_other);
    check(in_one < 0.025 && in_other > 0.04, "the test itself: the arm is too deep in Moonlit alone");
    check(run_on("dance.txt", "", "Two", "one-outfit") == 0 && strstr(said, "gives way"), "an arm gives way too if it is too deep in one outfit only");
    struct result r = carried("one-outfit");
    check(deepest(&r, ELDREDA, 0, FIRST, LAST + 1) <= ALLOWED, "and is out in both");
    free_result(&r);
}

/* How far her palm goes from where it was: against one way, and besides it. */
static void palm_goes(const struct result *r, int from, int until, struct place free_way, double *against, double *beside)
{
    *against = *beside = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = from; f < until; f++) {
        struct posed was = pose(&as_it_was, ELDREDA, outfit, f), is = pose(r, ELDREDA, outfit, f);
        struct place way = off(palm(&is, 0), palm(&was, 0));
        double along = times_each(way, free_way);
        *against = max(*against, -along);
        *beside = max(*beside, length_of(off(way, by(free_way, along))));
    }
}

static void hands_that_touch(void)
{
    struct result r;
    double against, beside;
    they_dance_so(ELDREDA, 0, BEFORE_HER, 290, 430, "reach 350-430 left cheek\n");
    check(deepest(&as_it_was, ELDREDA, 0, 330, 390) > 0.035, "the test itself: a forearm lies in the skirt, and the palm outside");
    check(run_on("dance.txt", "", "Two", "touches") == 0 && !strstr(said, "STILL"), "an arm whose hand touches something comes out");
    r = carried("touches");
    palm_goes(&r, 350 - BEGINS, 430 - BEGINS + 1, (struct place){ 0, 0, 0 }, &against, &beside);
    if (beside > 0.001) printf("  the palm goes %.4f m\n", beside);
    check(deepest(&r, ELDREDA, 0, FIRST, LAST + 1) <= ALLOWED && beside <= 0.001, "and the palm stays where it is within 1 mm");
    free_result(&r);

    they_dance_so(ELDREDA, 0, AT_HER_HIP, 290, 430, "reach 350-430 left hip\n");
    check(run_on("dance.txt", "", "Two", "hip") == 0 && !strstr(said, "STILL"), "a hand at her hip comes out of the skirt");
    r = carried("hip");
    palm_goes(&r, 350 - BEGINS, 430 - BEGINS + 1, one_long((struct place){ -0.95, 0, 0.3 }), &against, &beside);
    if (against > 0.001 || beside > 0.001) printf("  the palm goes %.4f m inwards, %.4f m beside it\n", against, beside);
    check(deepest(&r, ELDREDA, 0, FIRST, LAST + 1) <= ALLOWED && against <= 0.001 && beside <= 0.001, "straight outwards");
    free_result(&r);

    they_dance_so(ELDREDA, 0, HANGING, 290, 430, "reach 350-430 left cheek\n");
    check(run_on("dance.txt", "", "Two", "held") == 0 && strstr(said, "STILL TOO DEEP: Eldreda's left arm"), "it is told if a hand that touches something else keeps her arm in");
    r = carried("held");
    palm_goes(&r, 350 - BEGINS, 430 - BEGINS + 1, (struct place){ 0, 0, 0 }, &against, &beside);
    check(beside <= 0.001, "and that hand stays too");
    free_result(&r);

    more_text = "hold-hands 300-470\n";
    they_dance_so(ELDREDA, 0, HANGING, 290, 430, "");
    more_text = "";
    check(run_on("dance.txt", "", "Two", "hands") == 0 && strstr(said, "that hand is in another's"), "while they hold hands it is told");
    r = carried("hands");
    check(same_dances(&r, &as_it_was), "and no arm is changed");
    free_result(&r);
}

static void where_a_section_ends(void)
{
    they_dance_so(DRACAENE, 1, HANGING, 0, 0, "");
    check(deepest(&as_it_was, DRACAENE, 1, 0, FRAMES) > 0.08, "the test itself: one arm hangs in the skirt all the time");
    check(run_on("dance.txt", "", "Two", "ends") == 0 && strstr(said, "goes on so beyond the section"), "where a section ends, it is told that the arm goes on in the clothes");
    struct result r = carried("ends");
    double quick = quickest(&r, DRACAENE, 1);
    if (quick > 2.1) printf("  quickest %.2f degrees a frame\n", quick);
    check(quick <= 2.1, "it does not jump there");
    check(deepest(&r, DRACAENE, 1, FIRST + COMES_OUT, LAST - COMES_OUT) <= ALLOWED, "and half a second further in it is out");
    check(else_as_it_was(&r, DRACAENE, 1, FIRST, LAST + 1), "nothing before and behind the section changes");
    check(run_on("out\\ends\\dance.txt", "", "Two", "ends-again") == 0, "cleared again");
    struct result again = carried("ends-again");
    check(same_dances(&again, &r), "it is the same, byte by byte");
    free_result(&r); free_result(&again);

    check(run_on("dance.txt", "", "--frames 30-749 Two", "all") == 0 && !strstr(said, "STILL"), "over the whole dance the arm is out from its first frame to its last");
    r = carried("all");
    check(deepest(&r, DRACAENE, 1, 0, FRAMES) <= ALLOWED && quickest(&r, DRACAENE, 1) <= 2.1, "in both outfits, without a jump");
    free_result(&r);
}

static int refused(const char *options, const char *fault) { return run_on("dance.txt", "", options, "refused") && strstr(said, fault); }
static void what_is_refused(void)
{
    they_dance_so(ELDREDA, 0, HANGING, 290, 430, "");
    check(refused("Four", "Four") && !read_bytes("out\\refused", "dance.txt").at, "a section that is not there is refused, and nothing is written");
    check(refused("--frames 900-950 Two", "over before"), "so are frames behind the dance's end");
    check(refused("", "clear ["), "it says how it is called");
    CreateDirectoryW(L"" HERE_NARROW "\\out\\there", NULL);
    write_file(HERE, L"out\\there\\kept.txt", "kept", 4);
    system("\"build\\clear.exe --data " HERE_NARROW " --dance " HERE_NARROW "\\dance.txt --into " HERE_NARROW "\\out\\there Two >" HERE_NARROW "\\said.txt 2>&1\"");
    struct bytes told = read_bytes("", "said.txt"), kept = read_bytes("out\\there", "kept.txt"), made = read_bytes("out\\there", "Eldreda.dance");
    check(kept.at && !made.at && strstr((char *)told.at, "nothing is written over"), "what is there already is never written over");
    free(told.at); free(kept.at);
}

int main(void)
{
    hang_clothes();
    make_all();
    an_arm_in_the_skirt();
    too_deep_in_one_outfit();
    hands_that_touch();
    where_a_section_ends();
    what_is_refused();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
