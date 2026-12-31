/* test_clear.c: clears a made-up section, and looks from outside whether arms are out of the skirt, go smoothly, still touch, and all else is as it was.
 * In:     build/tools/clear.exe, and made-up dancers with a skirt that swings and arms that a test lays into it
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "clear"
#define PROGRAM "clear"
#define MOST_POINTS 1200
#include "lay_arm.h"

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
static const double QUICKEST = 2.1;                          /* degrees in a frame: an arm that turns aside softly stays below it, and one that jumps goes far beyond */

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
    if (left > ALLOWED || quick > QUICKEST) printf("  deep %.4f m, quickest %.2f degrees a frame\n", left, quick);
    check(left <= ALLOWED, "no part of the section has the arm deeper in the skirt than is allowed, in either outfit");
    check(quick <= QUICKEST, "an arm that gives way does not jump");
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
    check(run_on("dance.txt", "set OMP_NUM_THREADS=1&& ", "Two", "one-core") == 0, "one core does it too");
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

    more_text = "hold-hands 300-470\n";
    they_dance_so(ELDREDA, 0, HANGING, 290, 430, "reach 300-470 right hand right Dracaene\n");
    more_text = "";
    check(run_on("dance.txt", "", "Two", "other-hand") == 0 && !strstr(said, "STILL TOO DEEP: Eldreda's left arm"), "but if the text says that it is the other hand that is held, her free arm");
    r = carried("other-hand");
    check(deepest(&r, ELDREDA, 0, FIRST, LAST + 1) <= ALLOWED, "comes out of the clothes as always");
    free_result(&r);

    more_text = "hold-hands 300-470\n";
    they_dance_so(ELDREDA, 0, HANGING, 290, 430, "reach 460-470 right hand right Dracaene\n");
    more_text = "";
    check(run_on("dance.txt", "", "Two", "said-later") == 0 && strstr(said, "that hand is in another's"), "and where the text does not say yet whose hands are held");
    r = carried("said-later");
    check(same_dances(&r, &as_it_was), "both arms are left as they are");
    free_result(&r);
}

static void where_a_section_ends(void)
{
    they_dance_so(DRACAENE, 1, HANGING, 0, 0, "");
    check(deepest(&as_it_was, DRACAENE, 1, 0, FRAMES) > 0.08, "the test itself: one arm hangs in the skirt all the time");
    check(run_on("dance.txt", "", "Two", "ends") == 0 && strstr(said, "goes on so beyond the section"), "where a section ends, it is told that the arm goes on in the clothes");
    struct result r = carried("ends");
    double quick = quickest(&r, DRACAENE, 1);
    if (quick > QUICKEST) printf("  quickest %.2f degrees a frame\n", quick);
    check(quick <= QUICKEST, "it does not jump there");
    check(deepest(&r, DRACAENE, 1, FIRST + COMES_OUT, LAST - COMES_OUT) <= ALLOWED, "and half a second further in it is out");
    check(else_as_it_was(&r, DRACAENE, 1, FIRST, LAST + 1), "nothing before and behind the section changes");
    check(run_on("out\\ends\\dance.txt", "", "Two", "ends-again") == 0, "cleared again");
    struct result again = carried("ends-again");
    check(same_dances(&again, &r), "it is the same, byte by byte");
    free_result(&r); free_result(&again);

    check(run_on("dance.txt", "", "--frames 30-749 Two", "all") == 0 && !strstr(said, "STILL"), "over the whole dance the arm is out from its first frame to its last");
    r = carried("all");
    check(deepest(&r, DRACAENE, 1, 0, FRAMES) <= ALLOWED && quickest(&r, DRACAENE, 1) <= QUICKEST, "in both outfits, without a jump");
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
    system("\"build\\tools\\clear.exe --data " HERE_NARROW " --dance " HERE_NARROW "\\dance.txt --into " HERE_NARROW "\\out\\there Two >" HERE_NARROW "\\said.txt 2>&1\"");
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
