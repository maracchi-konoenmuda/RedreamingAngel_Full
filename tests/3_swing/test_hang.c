/* test_hang.c: has what hangs on made-up dancers swing by a section, and looks from outside whether it lags, swings on, comes to rest and stays off them.
 * In:     build/tools/swing.exe, and made-up dancers who lean, turn and lift a leg
 * Out:    ends with 1 if anything is wrong */
#include "made_up_hanging.h"

enum { BEGINS = 30 };                                        /* frame of the timeline that is the dance's first */
enum { LEANS = 330, TURNS = 300, TURNED_BY = 330, LIFTS = 380, LIFTED_BY = 400 };    /* frames of the dance */
static const double LEANT = 5, TURNED_ROUND = 120, LEG_LIFTED = 60;                       /* degrees */

/* ---- How they dance ---- */

static int leans(int who, int moonlit, int b, int f, struct turn *own)    /* sideways, all at once */
{
    (void)who; (void)moonlit;
    if (b != ALL) return 0;
    *own = then(round_about((struct place){ 0, 0, 1 }, f >= LEANS ? LEANT : 0), built[b].turn);
    return MOVES;
}
static int turns_and_lifts(int who, int moonlit, int b, int f, struct turn *own)
{
    (void)who; (void)moonlit;
    if (b == ALL) *own = then(round_about((struct place){ 0, 1, 0 }, TURNED_ROUND * from_to(f, TURNS, TURNED_BY)), built[b].turn);
    else if (b == THIGH) *own = then(round_about((struct place){ 1, 0, 0 }, -LEG_LIFTED * from_to(f, LIFTS, LIFTED_BY)), built[b].turn);
    else return 0;
    return MOVES;
}

/* ---- The tests ---- */

/* What a weight on a spring does that is calmed, once what it hangs on goes aside by so much within one frame: that far it is behind after so many seconds. */
static double behind(double aside, double t)
{
    double around = FRINGE_BACK * sqrt(1 - FRINGE_CALMED * FRINGE_CALMED), took = 1 / 60.0, sum = 0;
    for (int i = 0; i < 2; i++, t -= took) if (t > 0) sum += (i ? -1 : 1) * exp(-FRINGE_CALMED * FRINGE_BACK * t) * sin(around * t) / around;
    return aside / took * sum;
}

static void as_a_spring_does(void)
{
    enum { SOFTENED = 5 };                                   /* frames before and after the jolt; nearer to it no spring is asked for, as nothing goes over from one frame to the next */
    they_dance_so(leans);
    check(run_on("dance.txt", "", "Two", "leans") == 0 && strstr(said, "Hair and clothes swing by the section."), "a section is worked out");
    check(strstr(said, "Eldreda took") && strstr(said, "It took"), "it says how long that took");
    struct result r = carried("leans");
    double off_by = 0, most = 0, least = 0, still = 0;
    double aside = LEANT * 3.14159265358979 / 180 * (built[HAIR].at.y - FRINGE - built[ALL].at.y);
    for (int f = LEANS - 10; f < LEANS + 60; f++) {
        struct posed p = pose(&r, ELDREDA, 0, f);
        struct place hangs_as_built = turned_by(p.round[HEAD], (struct place){ 0, -FRINGE, 0 }), hangs_now = turned_by(p.round[HAIR], (struct place){ 0, -FRINGE, 0 });
        double is = off(hangs_now, hangs_as_built).x, due = behind(aside, (f - LEANS + 1) / 60.0);    /* she leans to -x */
        if (f < LEANS - 5) still = max(still, fabs(is));
        if (abs(f - LEANS) >= SOFTENED) off_by = max(off_by, fabs(is - due));
        most = max(most, is);
        least = min(least, is);
    }
    if (off_by > 0.1 * aside) printf("  %.4f m off what a spring does, of %.4f; most %.4f, least %.4f\n", off_by, aside, most, least);
    check(still < 1e-4, "as long as she stands still it hangs as it was built");
    check(most > 0.6 * aside && least < -0.15 * aside, "the fringe stays behind, and swings on past where it hangs");
    check(off_by <= 0.1 * aside, "as far and as fast as the numbers of its line say");
    check(else_as_it_was(&r, ELDREDA, FIRST, LAST) && else_as_it_was(&r, DRACAENE, FIRST, LAST), "nothing changes but what hangs, and that only in the section");
    free_result(&r);
}

/* How deep the front strips are in the left thigh: m; below 0 if they are out. */
static double in_the_thigh(const struct result *r, int who, int f)
{
    struct posed p = pose(r, who, 0, f);
    struct place hip = p.at[THIGH], along = one_long(off(p.at[CALF], hip));
    double most = -1;
    for (int k = 0; k <= 20; k++) for (int i = 0; i < 2; i++) for (int side = 1; side <= 3; side += 2) for (int over = 0; over <= 4; over++) {    /* on the strips, and between them */
        struct place tip = { -STRIP_LONG * k / 20, 0, 0 }, a = ends_at(&p, i ? STRIP_TIPS : STRIPS, tip), b = ends_at(&p, (i ? STRIP_TIPS : STRIPS) + side, tip);
        struct place at = off(sum(by(a, 1 - over / 4.0), by(b, over / 4.0)), hip);
        double down = min(max(times_each(at, along), 0), 0.4 * p.larger);
        most = max(most, (THIGH_THICK + STRIP_THICK) * p.larger - length_of(off(at, by(along, down))));
    }
    return most;
}

static void as_she_turns(void)
{
    they_dance_so(turns_and_lifts);
    check(run_on("dance.txt", "", "Two", "turns") == 0, "she turns, and lifts a leg");
    struct result r = carried("turns");
    double trails = 0, goes_on = 0, deep = 0, stood = in_the_thigh(&r, ELDREDA, 370);
    for (int f = TURNS; f < TURNED_BY + 60; f++) {
        struct posed p = pose(&r, ELDREDA, 0, f);
        struct place hangs = off(ends_at(&p, TAIL_TIP, (struct place){ -TAIL_LONG, 0, 0 }), p.at[TAIL]), way = turned_by(p.round[HEAD], (struct place){ -1, 0, 0 });    /* where a tail behind her goes as she turns to +x */
        trails = max(trails, -times_each(hangs, way));
        goes_on = max(goes_on, times_each(hangs, way));
    }
    if (trails < 0.03 || goes_on < 0.005) printf("  %.3f m behind, %.3f m on\n", trails, goes_on);
    check(trails > 0.03 && goes_on > 0.005, "her tail trails behind as she turns, and swings on when she has");
    check(turned_from_standing(&r, ELDREDA, 0, LAST, TAIL) < 1 && turned_from_standing(&r, ELDREDA, 0, LAST, TAIL_TIP) < 1 && turned_from_standing(&r, ELDREDA, 0, LAST, BOW) < 1, "and at last it hangs as she stands");
    for (int f = LIFTS; f <= LAST; f++) deep = max(deep, in_the_thigh(&r, ELDREDA, f));
    if (deep > max(stood, 0) + 0.01) printf("  %.4f m in the thigh, %.4f as she stands\n", deep, stood);
    double was = in_the_thigh(&as_it_was, ELDREDA, LAST);
    if (was <= 0.04) printf("  it was %.4f m deep\n", was);
    check(was > 0.04, "the test itself: the thigh that is lifted goes through the skirt as it was");
    check(deep <= max(stood, 0) + 0.01, "the skirt stays off it, on its strips and between them");
    check(strstr(said, "Eldreda, Moonlit: 1 bone swings") && turned_from_standing(&as_it_was, ELDREDA, 1, LAST, RIBBON) > 1 && turned_from_standing(&r, ELDREDA, 1, LAST, RIBBON) < 1, "in Moonlit what only that has swings too");
    check(track_at(&r.dances[ELDREDA][1], 1, TAIL, 0) == NULL, "and what both have is stored once");

    check(run_on("dance.txt", "set OMP_NUM_THREADS=1&& ", "Two", "one-core") == 0, "one core does it too");
    struct result alone = carried("one-core");
    check(same_dances(&alone, &r), "one core gives the same bytes as all of them");
    check(run_on("dance.txt", "", "--dancer Lindverne Two", "one-dancer") == 0 && !strstr(said, "Eldreda"), "a section can be worked out for one dancer alone");
    struct result one = carried("one-dancer");
    check(same_dance(&one, &r, LINDVERNE) && same_dance(&one, &as_it_was, ELDREDA) && same_dance(&one, &as_it_was, DRACAENE), "hers is as with all of them, and the others' are as they were");
    free_result(&r); free_result(&alone); free_result(&one);
}

static double quicker(const struct result *r, int who, int f, int b)    /* degrees a frame: by how much it goes quicker or slower at this frame */
{
    struct posed p[3] = { pose(r, who, 0, f - 1), pose(r, who, 0, f), pose(r, who, 0, f + 1) };
    struct turn first = then(p[1].own[b], undone(p[0].own[b])), second = then(p[2].own[b], undone(p[1].own[b])), change = then(second, undone(first));
    return 2 * asin(min(sqrt(change.x * change.x + change.y * change.y + change.z * change.z), 1)) * 180 / 3.14159265358979;
}

/* From one section into the next: worked out one after the other, or both at once. */
static void across_a_border(void)
{
    enum { BORDER = 320 };                                   /* frame of the dance; in the midst of the turn */
    they_dance_so(turns_and_lifts);
    check(run_on("dance.txt", "", "--frames 270-349 Two", "first") == 0 && run_on("out\\first\\dance.txt", "", "--frames 350-509 Two", "second") == 0, "one section after the other");
    check(!strstr(said, "dies away"), "the second goes on from the first");
    check(run_on("dance.txt", "", "--frames 270-509 Two", "at-once") == 0, "and both at once");
    struct result parts = carried("second"), whole = carried("at-once");
    double apart = 0, moved = 0;
    for (int b = HAIR; b < BONES; b++) for (int f = FIRST; f <= LAST; f++) apart = max(apart, turned_apart(&parts, &whole, LINDVERNE, 0, f, b));
    for (int b = HAIR; b < BONES; b++) moved = max(moved, turned_from_standing(&whole, LINDVERNE, 0, BORDER, b));
    if (apart > 0.5 || moved <= 10) printf("  %.3f degrees apart, where one is %.1f from hanging\n", apart, moved);
    check(moved > 10 && apart <= 0.5, "come to the same, in the midst of a turn");
    free_result(&parts); free_result(&whole);

    check(run_on("dance.txt", "", "--frames 350-509 Two", "later") == 0 && strstr(said, "dies away"), "where the dance before is otherwise it is told");
    struct result r = carried("later");
    double step = 0;
    for (int b = HAIR; b < BONES; b++) step = max(step, quicker(&r, ELDREDA, BORDER - 1, b));
    if (step > 3) printf("  %.2f degrees a frame quicker at the border\n", step);
    check(step <= 3, "and what hangs goes over from there without a jump");
    free_result(&r);

    check(run_on("dance.txt", "", "One", "beginning") == 0 && strstr(said, "frames 30 to 269"), "the first section begins with nothing before it");
    r = carried("beginning");
    check(turned_from_standing(&r, ELDREDA, 0, 0, TAIL) < 0.01, "and what hangs there hangs still");
    free_result(&r);
    check(run_on("dance.txt", "", "--frames 510-9999 Three", "end") == 0 && strstr(said, "to 749"), "the last goes on to the dance's last frame");
}

/* A few bones alone, in the midst of a dance that is to stay as it is. */
static void only_some_bones(void)
{
    enum { FROM = 290, TO = 389, GOES_BACK = 45 };           /* frames of the dance, about the turn; and the last ones of them, in which it goes back over */
    static const double ROUNDED = 1e-4;                      /* degrees; what working out how far two turns are apart leaves of two that are the same */
    they_dance_so(turns_and_lifts);
    check(run_on("dance.txt", "", "--frames 320-419 Two", "all-bones") == 0 && run_on("dance.txt", "", "--dancer Eldreda --bones Ctr_Tail_0? --frames 320-419 Two", "tail") == 0 && strstr(said, "Eldreda, default outfit: 2 bones swing"), "some bones can be worked out alone");
    struct result all = carried("all-bones"), tail = carried("tail");
    double others = 0, as_all = 0, outside = 0, moved = 0, jump = 0, cut = 0;
    for (int b = HAIR; b < BONES; b++) for (int f = FIRST; f <= LAST; f++) if (b != TAIL && b != TAIL_TIP) others = max(others, turned_apart(&tail, &as_it_was, ELDREDA, 0, f, b));
    for (int b = TAIL; b <= TAIL_TIP; b++) for (int f = FIRST; f <= LAST; f++) {
        double changed = turned_apart(&tail, &as_it_was, ELDREDA, 0, f, b);
        if (f < FROM || f > TO) outside = max(outside, changed);
        else moved = max(moved, changed);
        if (f >= FROM && f <= TO - GOES_BACK) as_all = max(as_all, turned_apart(&tail, &all, ELDREDA, 0, f, b));
    }
    for (int b = TAIL; b <= TAIL_TIP; b++) for (int f = TO - 1; f <= TO + 2; f++) { jump = max(jump, quicker(&tail, ELDREDA, f, b)); cut = max(cut, quicker(&all, ELDREDA, f, b)); }
    if (as_all >= ROUNDED || jump > 1 || cut <= 3) printf("  %.3f degrees from all of them, %.2f degrees a frame quicker where it ends, %.2f without going back\n", as_all, jump, cut);
    check(moved > 5 && as_all < ROUNDED, "they swing as they do with all the others");
    check(others < ROUNDED && else_as_it_was(&tail, ELDREDA, FIRST, LAST), "the others stay as they were");
    check(same_dance(&tail, &as_it_was, LINDVERNE) && same_dance(&tail, &as_it_was, DRACAENE), "and so do the other dancers");
    check(cut > 3, "the test itself: the tail still swings where the frames end");
    check(outside < ROUNDED && jump <= 1, "they go back to where the dance has them, without a jump");
    free_result(&all); free_result(&tail);
}

static int refused(const char *options, const char *fault) { return run_on("dance.txt", "", options, "refused") && strstr(said, fault) && !read_bytes("out\\refused", "dance.txt").at; }
static int text_refused(const char *lines, const char *fault)
{
    of_her[DRACAENE] = lines;
    write_text();
    int right = refused("Two", fault);
    of_her[DRACAENE] = hangs_so;
    write_text();
    return right;
}
static void what_is_refused(void)
{
    check(refused("Four", "Four"), "a section that is not there is refused, and nothing is written");
    check(refused("--dancer Somebody Two", "Somebody"), "so is a dancer who is not there");
    check(refused("--bones Ctr_Tale* Two", "Ctr_Tale*"), "so are bones of which none swings");
    check(refused("", "swing ["), "it says how it is called");
    check(text_refused("hangs Her_Tale long 13 0.7 0.7 21 0\n", "Her_Tale"), "a line that names nothing of hers is told");
    check(text_refused("hangs Her_Tail loose 13 0.7 0.7 21 0\n", "strand, long, ring, tight or on-her"), "so is a way to hang that there is not");
    check(text_refused("hangs Her_Tail long 13 0.7 0.7 21\n", "five numbers"), "and one that lacks a number");
    check(text_refused("hangs-too Ctr_Bow_01 Her_Bow\n", "hangs-too needs"), "and a bone that is to hang as something that no line names");
    for (int who = 0; who < THREE; who++) of_her[who] = "";
    write_text();
    check(refused("Two", "no line \"hangs\""), "without any such line there is nothing to do");
}

int main(void)
{
    make_all();
    as_a_spring_does();
    as_she_turns();
    across_a_border();
    only_some_bones();
    what_is_refused();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
