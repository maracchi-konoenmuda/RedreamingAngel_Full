/* test_change_limits.c: asks for changes that a body cannot do, or that nobody may make, and looks whether they are held or refused, and what is said of it.
 * In:     build/change.exe, and made-up dancers who step, turn and swing their arms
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
    what_is_accepted();
    the_way_out();
    accepted_since();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
