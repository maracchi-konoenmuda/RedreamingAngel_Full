/* test_edges.c: where a section that is carried over goes over into the dance around it: feet that stand do not slide there, and it is not done in a fast stretch of a move.
 * In:     build/tools/carry.exe; made-up figures and what is read of made-up dancers
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#define OWN_FOLDER "edges"
#include "run_carry.h"

static struct result as_it_was;

/* At 2.6 s of the section all stand aside; the dance around it has them on their marks. */
static void a_foot_steps_over(void)
{
    static const char LINES[] = "foot 414-424 left air\nfoot 425-430 left stands\nfoot 414-424 right air\nfoot 425-430 right stands\n";
    double slides = 0, stays = 0, ends = 0;
    they.further = 0.5;                                      /* or the slide would be so slow that the feet are held for that alone */
    write_readings();
    of_her[ELDREDA] = LINES;
    write_text();
    check(carry_with("", "--frames 270-430 Two", "steps") == 0, "frames that end where they stand elsewhere than in the dance around them are carried over");
    of_her[ELDREDA] = "";
    they.further = 0;
    write_readings();
    struct result r = carried("steps");
    if (!r.movements[0].at) { check(0, "with a movement"); return; }
    for (int right = 0; right < 2; right++) {
        int toe = TOE + right * RIGHT;
        struct place stood = bone_at(&r, ELDREDA, 0, 394 - 30, toe), mark = bone_at(&as_it_was, ELDREDA, 0, 430 - 30, toe), last = off(bone_at(&r, ELDREDA, 0, 430 - 30, toe), mark);
        for (int f = 394; f <= 412; f++) { struct place way = off(bone_at(&r, ELDREDA, 0, f - 30, toe), stood); slides = max(slides, hypot(way.x, way.z)); }
        stays = max(stays, hypot(off(stood, mark).x, off(stood, mark).z));
        ends = max(ends, hypot(last.x, last.z));
    }
    printf("  a foot %.1f cm away slides %.2f cm before it steps, and ends %.2f cm off\n", stays * 100, slides * 100, ends * 100);
    check(stays > 0.05 && slides < 0.005, "a foot that stands near the end stays where it is until it steps");
    check(ends < 0.01, "and by its step it gets to where the dance around it has it");
    free_result(&r);
}

/* The left foot lands at 2 s of the section, 24 frames before the end; in the dance around it it lands 18 frames later. */
static void a_foot_that_lands_late(void)
{
    double slides = 0;
    they.later = 0.3;
    write_readings();
    check(carry("around") == 0, "a dance to go over into is made");
    they.later = 0;
    write_readings();
    check(carry_with("", "--frames 270-414 --movement " HERE_NARROW "\\out\\around Two", "late") == 0, "frames that end soon after a step are carried over");
    struct result r = carried("late");
    if (!r.movements[0].at) { check(0, "with a movement"); return; }
    for (int who = 0; who < THREE; who++) {
        struct place stood = bone_at(&r, who, 0, 396 - 30, TOE);
        for (int f = 396; f <= 410; f++) { struct place way = off(bone_at(&r, who, 0, f - 30, TOE), stood); slides = max(slides, hypot(way.x, way.z)); }
    }
    printf("  a foot that lands 24 frames before the end slides %.2f cm\n", slides * 100);
    check(slides < 0.005, "a foot whose last stand begins late stays where it stands, too");
    free_result(&r);
}

static int told(const char *before) { const char *at = strstr(said, before); return at ? atoi(at + strlen(before)) : 0; }

/* Their right arms go round from 1.45 to 1.95 s; if all of it is read so much earlier that is where the section begins. */
static void not_in_a_fast_stretch(void)
{
    they = (struct changes){ .circles = 1, .later = -1.4 };
    write_readings();
    check(carry("fast") == 0, "a section can begin in a fast stretch of a move");
    int by = told("they come in ");
    check(by >= 10 && by <= 36, "then it comes in later, and it says so");
    struct result r = carried("fast");
    int before = 1, after = 0;
    for (int who = 0; who < THREE && r.movements[who].at; who++) for (int b = ALL; b < SKIRT; b++) {
        before = before && !memcmp(movement_at(&as_it_was.movements[who], b, FIRST), movement_at(&r.movements[who], b, FIRST), (size_t)by * 28);
        after = after || memcmp(movement_at(&as_it_was.movements[who], b, FIRST + by), movement_at(&r.movements[who], b, FIRST + by), 28 * 20);
    }
    check(before && after, "and until then the dance stays as it was, bit by bit");
    free_result(&r);
    write_text();
    check(carry_with("", "--frames 270-509 Two", "as-asked") == 0 && !told("they come in "), "but not if the frames themselves were asked for");
    they = (struct changes){ 0 };
    write_readings();

    /* They step back from 2.7 to 3.6 s, in the middle of going out; the text has a move that ends in frame 460. */
    check(carry("settles") == 0 && !told("they come in "), "where it is calm it begins with the section");
    int middle = 509 - 25 - told("they go out ");
    more_text = "moving-hold 478\n";
    check(carry("holds") == 0, "the dance's text can say how long they hold a pose");
    more_text = "";
    int held = 509 - 25 - told("they go out ");
    printf("  the middle of going over lies in frame %d, and %d\n", middle, held);
    check(middle >= 460 && middle <= 472, "it goes out as they settle after a move that the text names");
    check(held > 472 && held <= 478, "or in the moving hold after it");
}

int main(void)
{
    make_all();
    build_body("Bip001");
    as_it_was = read_result("movement", "6_characters_and_dance");
    a_foot_steps_over();
    a_foot_that_lands_late();
    not_in_a_fast_stretch();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
