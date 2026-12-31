/* test_sways.c: has what hangs on made-up dancers who stand still sway as in a clip of theirs, and looks from outside whether it does so at the right moment, by as much as is asked, and nothing else.
 * In:     build/tools/swing.exe, and made-up dancers who have such a clip that goes round, and one that does not
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "sways"
#include "made_up_hanging.h"

enum { BEGINS = 30 };                                        /* frame of the timeline that is the dance's first */

/* ---- Their clips ---- */

/* The fringe and the tail go to and fro about a middle that is not how they are built, and the head along with them. */
enum { ROUND = 120 };                                        /* frames; the clip has one more key, which is its first again */
static const double SWAYS = 12, MIDDLE_OFF = 20, PI = 3.14159265358979;    /* degrees; degrees */
static double wave(double f) { return sin(2 * PI * f / ROUND); }
static struct turn swayed(int b, double degrees) { return round_about(b == TAIL ? (struct place){ 0, 0, 1 } : (struct place){ 1, 0, 0 }, degrees); }    /* neither is along the bone itself */
static uint32_t clips_of_air(int put)
{
    static const int MOVED[] = { HEAD, HAIR, TAIL };
    for (int round = 1; put && round >= 0; round--) {        /* the same once more, but not going round */
        put_clip(round ? "Her_Breeze_Loop" : "Her_Gust", 5, round, UINT32_MAX, ROUND + 1, _countof(MOVED), 0);
        for (int i = 0; i < _countof(MOVED); i++) {
            put_track(1, (uint32_t)MOVED[i], ROUND + 1);
            for (int f = 0; f <= ROUND; f++) { struct turn t = then(built[MOVED[i]].turn, then(round_about((struct place){ 1, 2, 3 }, MIDDLE_OFF), swayed(MOVED[i], SWAYS * wave(f)))); put_floats(4, &t.x); }
        }
    }
    return 2;
}

/* ---- How they dance, and what comes out ---- */

static int stand(int who, int moonlit, int b, int f, struct turn *own)
{
    (void)who; (void)moonlit; (void)f;
    if (b < HAIR) return 0;
    *own = built[b].turn;
    return STANDS_OTHERWISE;
}

/* So stiff that they are all but where they are drawn to: a weight that is calmed against how its goal goes is behind by how fast that changes its speed, through 60 times 60, here 0.03 degrees. */
#define HANGS_STIFF "hangs Her_Fringe strand 60 1 0 0 0\nhangs Her_Tail long 60 1 0 0 0\n"
/* What it is off for that, for the steps of 1/240 s and as it is evened out over a few frames comes to 0.2; a moment that is wrong by a single frame would be 0.6 off. */
static const double OFF = 0.35, STILL = 0.05;                /* degrees */
static const int SWAYING[] = { HAIR, TAIL };

static struct result swings(const char *sways, const char *sways_less, const char *sways_not, const char *options, const char *into)    /* lines of each of the three */
{
    static char lines[THREE][512];
    const char *more[THREE] = { sways, sways_less, sways_not };
    for (int who = 0; who < THREE; who++) { sprintf_s(lines[who], sizeof lines[who], HANGS_STIFF "%s", more[who]); of_her[who] = lines[who]; }
    write_text();
    check(run_on("dance.txt", "", options, into) == 0, into);
    return carried(into);
}
static double apart(struct turn a, struct turn b)            /* degrees */
{
    struct turn t = then(undone(a), b);
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / PI;
}
/* The most that any of them is off how it hangs, turned by a share of what the clip does, if that is at so many frames as the dance begins. */
static double most_off(const struct result *r, int who, int first, int last, double at_first, double share)
{
    double most = 0;
    for (int f = first; f <= last; f++) {
        struct posed p = pose(r, who, 0, f);
        for (int i = 0; i < _countof(SWAYING); i++) most = max(most, apart(p.own[SWAYING[i]], then(built[SWAYING[i]].turn, swayed(SWAYING[i], share * SWAYS * wave(at_first + f)))));
    }
    return most;
}
static double most_step(const struct result *r, int who, int first, int last)    /* degrees from one frame to the next */
{
    double most = 0;
    for (int f = first; f < last; f++) {
        struct posed p = pose(r, who, 0, f), next = pose(r, who, 0, f + 1);
        for (int i = 0; i < _countof(SWAYING); i++) most = max(most, apart(p.own[SWAYING[i]], next.own[SWAYING[i]]));
    }
    return most;
}
static void check_off(double is, double at_most, const char *what)
{
    if (is > at_most) printf("  %.3f degrees, of %.3f\n", is, at_most);
    check(is <= at_most, what);
}

/* ---- The tests ---- */

static void sway_as_in_the_clip(void)
{
    enum { FROM = 300, UNTIL = 420, OVER = 30, AFTER = 10, JOINS = 45 };    /* frames of the dance; so long what was evened out or has a last bit of speed may take; and so long the section goes over from what was before */
    struct result r = swings("sways Breeze_Loop 17 330-450 by 1 comes 30 goes 30\n", "sways Breeze_Loop 45 100-700 by 0.5 comes 0 goes 0\n", "", "Two", "breeze");    /* it goes round in the midst of all that */
    check_off(most_off(&r, ELDREDA, FROM + OVER + AFTER, UNTIL - OVER - AFTER, 17, 1), OFF, "hair sways as in the clip and at its moment, about how it hangs itself");
    check_off(most_off(&r, LINDVERNE, FIRST + JOINS, LAST, 45, 0.5), OFF, "by a half it goes half as far");
    check_off(most_off(&r, DRACAENE, FIRST, LAST, 0, 0), STILL, "whoever has no such line has hair that hangs still");
    check_off(max(most_off(&r, ELDREDA, FIRST, FROM - AFTER, 0, 0), most_off(&r, ELDREDA, UNTIL + AFTER, LAST, 0, 0)), STILL, "before the frames of the line and after them it hangs still");
    check_off(most_step(&r, ELDREDA, FIRST, LAST), SWAYS * (2 * PI / ROUND + 1.5 / OVER), "it comes and goes without a jump, also where the clip goes round");    /* the fastest of the clip, and of what comes softly */
    check(else_as_it_was(&r, ELDREDA, FIRST, LAST) && else_as_it_was(&r, LINDVERNE, FIRST, LAST), "her head and all else that does not hang is bit by bit as before");
    free_result(&r);
}

static void sway_from_the_first_frame(void)
{
    struct result r = swings("sways Breeze_Loop 0 0-250 by 1 comes 0 goes 30\n", "sways Breeze_Loop 0 0-250 by 0.5 comes 0 goes 30\nsways Breeze_Loop 0 0-250 by 0.5 comes 0 goes 30\n", "", "One", "first-frame");
    check_off(most_off(&r, ELDREDA, 0, 180, 0, 1), OFF, "from the dance's first frame on hair is where the clip has it");
    struct posed p = pose(&r, ELDREDA, 0, 0), next = pose(&r, ELDREDA, 0, 1);
    double steps = apart(p.own[TAIL], next.own[TAIL]), due = SWAYS * (wave(1) - wave(0));
    if (steps < 0.9 * due) printf("  %.3f degrees, of %.3f\n", steps, due);
    check(steps >= 0.9 * due, "and is flowing already");
    check_off(most_off(&r, LINDVERNE, 0, 180, 0, 1), OFF, "two lines follow one another: two halves are the whole");
    free_result(&r);
}

static void in_two_parts(void)
{
    static const char LINE[] = "sways Breeze_Loop 17 300-480 by 1 comes 30 goes 30\n";
    struct result first = swings(LINE, "", "", "--frames 270-349 Two", "first");
    check(run_on("out\\first\\dance.txt", "", "--frames 350-509 Two", "second") == 0 && run_on("dance.txt", "", "--frames 270-509 Two", "at-once") == 0, "one section after the other, and both at once");
    struct result parts = carried("second"), whole = carried("at-once");
    double most = 0;
    for (int f = FIRST; f <= LAST; f++) for (int i = 0; i < _countof(SWAYING); i++) most = max(most, turned_apart(&parts, &whole, ELDREDA, 0, f, SWAYING[i]));
    check_off(most, 0.5, "come to the same, in the midst of a sway");
    free_result(&first); free_result(&parts); free_result(&whole);
}

static int refused(const char *line, const char *fault)
{
    static char lines[512];
    sprintf_s(lines, sizeof lines, HANGS_STIFF "%s\n", line);
    of_her[DRACAENE] = lines;
    write_text();
    return run_on("dance.txt", "", "Two", "refused") && strstr(said, fault) && !read_bytes("out\\refused", "dance.txt").at;
}
static void what_is_refused(void)
{
    static const char *const WRONG[] = { "sways Breeze_Loop 80 570-700 by 0.7 comes 40", "sways Breeze_Loop 570-700 by 0.7 comes 40 goes 30", "sways Breeze_Loop 80 570-700 by 0 comes 40 goes 30", "sways Breeze_Loop 80 570-700 by 1.1 comes 40 goes 30",
                                         "sways Breeze_Loop 80 700-570 by 1 comes 40 goes 30", "sways Breeze_Loop -1 570-700 by 1 comes 40 goes 30", "sways Breeze_Loop 80 570-700 by 1 comes 601 goes 30", "sways Breeze_Loop 80 570-700 by 1 comes 40 goes 30 soon" };
    for (int i = 0; i < _countof(WRONG); i++) check(refused(WRONG[i], "sways needs"), WRONG[i]);
    check(refused("sways Breese_Loop 0 300-400 by 1 comes 0 goes 0", "Breese_Loop"), "a clip that she has not is told");
    check(refused("sways Gust 0 300-400 by 1 comes 0 goes 0", "Gust does not go round"), "and one that does not go round");
}

int main(void)
{
    more_clips = clips_of_air;
    hangs_so = HANGS_STIFF;
    make_all();
    they_dance_so(stand);
    sway_as_in_the_clip();
    sway_from_the_first_frame();
    in_two_parts();
    what_is_refused();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
