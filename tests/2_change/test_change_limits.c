/* test_change_limits.c: asks for changes that a body cannot do, or that nobody may make, and looks whether they are held or refused, and what is said of it.
 * In:     build/tools/change.exe, and made-up dancers who step, turn and swing their arms
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_limits"
#include "made_up_moves.h"

static void what_cannot_be(void)
{
    check(refused("change 290-480 Eldreda body later 110 at 380\n", "between the ends") && refused("change 290-480 Eldreda body later 80 at 390\n", "times as fast"), "a pose that would come later than time allows is refused");
    check(refused("change 290-480 Eldreda body stretch 2\n", "mirror"), "a kind that is not there is refused, and it is said which there are");
    check(refused("change 290-480 Eldreda body turn sideways\n", "turn needs") && refused("change 290-480 Eldreda body place left\n", "place needs"), "a line that says too little is refused, and it is said what it needs");
    check(refused("change 290-480 Eldreda hips place up 0.4\n", " cm at frame "), "legs that are far too short are refused, and it is said by how much");
    check(refused("change 290-480 Dracaene right-arm size 5 about 330\n", "degrees more than it can"), "an elbow that would bend far too much is refused, and it is said by how much");
    check(refused("change 260-480 Eldreda body turn 20\n", "--frames 260-509"), "a change that reaches over what is asked for is refused, and it is said what to ask for");
    check(refused("", "no line \"change\""), "a section without a change is refused");
    check(change_with("change 290-480 Eldreda left-arm place up 0.6\n", "Two", "too-far") == 0 && strstr(said, "HAND FALLS SHORT by up to"), "a hand that cannot get there gets as near as it can, and it is said by how much it falls short");
}

/* What the body cannot do is held at what it can, and said. */
static void as_far_as_she_can(void)
{
    struct result r = changed("change 290-480 Dracaene right-arm size 2.5 about 330 comes 40 goes 40\n", "held");
    double least = 180;
    for (int f = 290; f <= 480; f++) { struct posed p = at_frame(&r, DRACAENE, 0, f); least = fmin(least, elbow_bends(&p, 1)); }
    check(least > 3.9 && least < 8 && strstr(said, "right elbow is held"), "an elbow stops before it is straight, and it is said");
    check(only_there(&r, DRACAENE, 290, 480) && body_is_sound(&r, DRACAENE), "an elbow that is held does not jump");
    free_result(&r);

    r = changed("change 290-480 Eldreda hips place up 0.12\n", "stretched");
    double up = moved_by(&r, ELDREDA, 0, 390, ALL).y;
    check(up > 0.005 && up < 0.115 && strstr(said, "her hips come down by up to"), "hips go up as far as her legs reach, and it is said");
    check(length_of(moved_by(&r, ELDREDA, 0, 390, FOOT)) < 0.0001 && feet_slide(&r, ELDREDA) <= STANDS && body_is_sound(&r, ELDREDA), "and her feet stay on the floor");
    free_result(&r);
    check(refused("change 290-480 Eldreda body turn 20 comes 120 goes 120\n", "takes longer to come and to go"), "a change that has no time to come and to go is refused");
}

/* A sharp accent is a matter of a few frames, a jump one of a single one. What is too much depends on how far she goes: her hands are furthest from what turns. */
static void too_fast(void)
{
    static const int JOINTS[] = { ALL, HEAD, FOREARM, HAND, FOREARM + RIGHT, HAND + RIGHT };
    check(refused("change 290-480 Eldreda chest turn 60 comes 1 goes 1\n", "too fast") && strstr(said, "comes ") && strstr(said, "goes "), "a change that comes within a frame is refused, and it is said how long it has to take");
    check(refused("change 300-310 Eldreda chest turn 60\n", "too fast") && strstr(said, "too few frames"), "and so is one that has no time for it");
    char line[128];
    int least = 0, most = 0;
    change_with("change 290-480 Eldreda chest turn 60 comes 1 goes 1\n", "Two", "refused");
    const char *at = strstr(said, "none: ");
    check(at && sscanf(at, "none: comes %d goes %d", &least, &most) == 2 && least > 1 && least < 20, "it names a number for each");
    sprintf_s(line, sizeof line, "change 290-480 Eldreda chest turn 60 comes %d goes %d\n", least, most);
    struct result r = changed(line, "fast");
    check(strstr(said, "comes fast") != NULL, "with these it goes, and it is told that it is fast");
    double added = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = 290; f <= 480; f++) for (int i = 0; i < _countof(JOINTS); i++) {
        struct place was = off(moved_by(&r, ELDREDA, outfit, f, JOINTS[i]), moved_by(&r, ELDREDA, outfit, f - 1, JOINTS[i])), is = off(moved_by(&r, ELDREDA, outfit, f + 1, JOINTS[i]), moved_by(&r, ELDREDA, outfit, f, JOINTS[i]));
        added = fmax(added, length_of(off(is, was)));
    }
    check(added > 0.03 && added < 0.055, "no joint goes faster by more than the 5 cm from one frame to the next that count as a jump");
    free_result(&r);
    sprintf_s(line, sizeof line, "change 290-480 Eldreda chest turn 60 comes %d goes %d\n", least - 1, most);
    check(refused(line, "too fast"), "and with one frame less it does not");
    r = changed("change 290-480 Eldreda chest turn 15 comes 5 goes 12\n", "accent");
    free_result(&r);
    r = changed("change 290-480 all body turn 20\n", "calm");
    check(!strstr(said, "fast"), "of one that comes as usual nothing is said");
    free_result(&r);
}

/* More than all of another movement: hips, arms and the way over the floor go further than there, but a foot not deeper than its floor. */
static void more_than_all(void)
{
    static const char *const LINES[] = { "change 290-480 Eldreda body mirror by 1.5\n", "change 290-480 Eldreda body mirror by 2\n", "change 290-480 Lindverne body take 280-470 from Dracaene by 1.5\n" };
    for (int i = 0; i < _countof(LINES); i++) {
        int who = i < 2 ? ELDREDA : LINDVERNE;
        double lowest = 1;
        struct result r = changed(LINES[i], "more");
        for (int f = 290; f <= 480; f++) for (int right = 0; right < 2; right++) { struct posed p = at_frame(&r, who, 0, f); lowest = min(lowest, lowest_of_sole(&p, right)); }
        if (lowest < -0.01) printf("  %.4f m\n", lowest);
        check(lowest >= -0.01, "her soles stay on the floor");
        if (i < 2) check(strstr(said, "foot") && strstr(said, "goes no further down than"), "and it is said what falls short");
        free_result(&r);
    }
}

/* Legs that do something else under hips that go on as they did. */
static void legs_alone(void)
{
    struct result r = changed("change 290-480 Eldreda legs mirror\n", "legs-alone");
    int cm = 0;
    const char *at = strstr(said, "FOOT SLIDES by up to ");
    check(at && sscanf(at, "FOOT SLIDES by up to %d cm", &cm) == 1 && cm >= 5 && cm <= 30, "a foot that goes along the floor is told, and how far");
    free_result(&r);
    r = changed("change 290-480 Eldreda body mirror\n", "all-mirrored");
    check(!strstr(said, "SLIDES"), "with her hips it does not");
    free_result(&r);
}

static void what_is_accepted(void)
{
    more_text = "change 290-480 Eldreda body turn 20\n";
    reading_frames = "400-600";
    write_text();
    more_text = "";
    reading_frames = "260-600";
    for (int state = 0; state < 2; state++) {
        put_line("", state ? "section 3-4 " : "section 3-4 okayish Two", state ? "section 3-4 way-out-open Two\n" : "section 3-4 accepted Two\n");
        check(run_on("dance.txt", "", "Two", "accepted") == 1 && strstr(said, "--also-accepted"), "a section that is accepted stays as it is");
        check(run_on("dance.txt", "", "--also-accepted Two", "accepted") == 0, "unless it is asked for in plain words");
    }
}

/* Of a section whose way out alone is open only that may be changed: the frames that a line "reading" covers, here 260 to 420, and with other lines 400 to 600. */
static void the_way_out(void)
{
    more_text = "change 410-490 Eldreda body turn 20\n";
    reading_frames = "400-600";
    write_text();
    more_text = "";
    put_line("", "section 3-4 ", "section 3-4 way-out-open Two\n");
    check(run_on("dance.txt", "", "Two", "way-out") == 0, "the way out that is open can be changed");
    struct result r = carried("way-out");
    check(only_there(&r, ELDREDA, 410, 490), "and nothing before it is");
    put_line("out\\way-out", "change 410-490", "change 410-490 Eldreda body turn 10\n");
    check(run_on("out\\way-out\\dance.txt", "", "Two", "way-out-again") == 0, "and changed once more");
    free_result(&r);
    more_text = "change 380-490 Eldreda body turn 20\n";
    write_text();
    more_text = "";
    put_line("", "section 3-4 ", "section 3-4 way-out-open Two\n");
    check(run_on("dance.txt", "", "Two", "way-out") == 1 && strstr(said, "frame 381") && strstr(said, "--also-accepted"), "but not a frame before it");
    reading_frames = "260-600";
}

/* Changed first, and accepted then. */
static void accepted_since(void)
{
    struct result r = changed("change 290-480 Eldreda body turn 20\n", "before-accepted");
    put_line("out\\before-accepted", "section 3-4 ", "section 3-4 accepted Two\n");
    put_line("out\\before-accepted", "change 290-480", NULL);
    check(run_on("out\\before-accepted\\dance.txt", "", "Two", "since") == 1 && strstr(said, "--also-accepted") && strstr(said, "accepted by now"), "a change that was accepted is not taken out, whatever is asked for by then");
    check(run_on("out\\before-accepted\\dance.txt", "", "--also-accepted Two", "since") == 0, "unless that is asked for in plain words");
    struct result back = carried("since");
    check(same_dances(&back, &as_it_was), "and then it is out");
    free_result(&r); free_result(&back);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    what_cannot_be();
    as_far_as_she_can();
    too_fast();
    more_than_all();
    legs_alone();
    what_is_accepted();
    the_way_out();
    accepted_since();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
