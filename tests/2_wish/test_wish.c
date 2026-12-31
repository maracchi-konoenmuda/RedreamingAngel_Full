/* test_wish.c: wish.exe stays open, and whatever is written into the lines "change", all go as change.exe and weigh.exe have them go.
 * In:     build/tools/wish.exe, build/tools/change.exe, build/tools/weigh.exe; three made-up dancers; one text after another
 * Out:    ends with 0 if all is as it has to be */
#define OWN_FOLDER "wish"
#define PROGRAM "change"
#include "../2_change/made_up_moves.h"
#include "open_wish.h"

static const double MAY_BE_OFF = 0.003;                      /* m; what the owner asked for */
/* ---- Held against the others ---- */

static double most_off_of(int first_who, int last_who, const struct result *a, const struct result *b)
{
    static const int JOINTS[] = { ALL, SPINE1, HEAD, THIGH, CALF, FOOT, TOE, UPPER_ARM, FOREARM, HAND, KNUCKLE, KNUCKLE + RIGHT, THIGH + RIGHT, CALF + RIGHT, FOOT + RIGHT, TOE + RIGHT, UPPER_ARM + RIGHT, FOREARM + RIGHT, HAND + RIGHT };
    double most = 0;
    for (int who = first_who; who <= last_who; who++) for (int outfit = 0; outfit < 2; outfit++) for (int f = 0; f < FRAMES; f++) {
        const struct posed p = pose(a, who, outfit, f), q = pose(b, who, outfit, f);
        for (int i = 0; i < _countof(JOINTS); i++) most = max(most, length_of(off(p.at[JOINTS[i]], q.at[JOINTS[i]])));
    }
    return most;
}

static double most_off(const struct result *a, const struct result *b) { return most_off_of(0, THREE - 1, a, b); }

/* By how far she is anywhere from where the two programs have her, m, if the text has these lines. */
static double off_with(const char *lines)
{
    put_text(lines, "work.txt");
    forget("one"); forget("two"); forget("wished");
    check(run("build\\tools\\change.exe --data " HERE_NARROW " --dance " HERE_NARROW "\\work.txt --into " HERE_NARROW "\\out\\one Two") == 0, "change.exe takes these lines");
    check(run("build\\tools\\weigh.exe --data " HERE_NARROW " --dance " HERE_NARROW "\\out\\one\\work.txt --into " HERE_NARROW "\\out\\two Two") == 0, "weigh.exe does too");
    check(wish("--into " HERE_NARROW "\\out\\wished") == 0, "and the open one");
    const struct result a = carried("two"), b = carried("wished");
    const double most = most_off(&a, &b);
    printf("  %.2f mm at most\n", most * 1000);
    return most;
}

#define HIPS  "change 300-420 Eldreda hips place right 0.04 comes 20 goes 20\n"
#define TURNS "change 340-440 all chest turn 12 up\n"
#define LONG  "change 280-500 all chest,head,arms steady 0.01 2\n"

static void follows_the_text(void)
{
    static const struct { const char *lines, *what; } TEXTS[] = {
        { HIPS "change 330-400 Lindverne left-arm turn 20 left comes 16 goes 14\n" TURNS LONG, "a number becomes another one" },
        { HIPS TURNS LONG, "a line goes" },
        { HIPS "change 330-400 Lindverne left-arm turn 20 left comes 16 goes 14\n" TURNS LONG, "it comes back in between" },
        { TURNS "change 330-400 Lindverne left-arm turn 20 left comes 16 goes 14\n" LONG, "one goes and another is elsewhere" },
        { TURNS HIPS "change 330-400 Dracaene left-arm take 330-400 from Lindverne\n", "she takes it from another, who goes by lines of her own" },
        { "shape fist fingers 80 95 thumb 15 40 40 65\nchange 330-400 all hands fingers fist\n" HIPS, "with a shape" },
        { "shape fist fingers 40 50 thumb 15 40 40 65\nchange 330-400 all hands fingers fist\n" HIPS, "the shape becomes another one, and no line \"change\" does" },
        { HIPS "change 330-400 Lindverne left-arm turn 10 left comes 16 goes 14\n" TURNS LONG, "back to where it began" },
    };
    for (int i = 0; i < _countof(TEXTS); i++) check(off_with(TEXTS[i].lines) < MAY_BE_OFF, TEXTS[i].what);
}

/* Her hips are too far aside until 345, so that she is put right until 385; what is worked out again for a line at 440 begins in between. */
static void a_fault_beside_it(void)
{
#define FALLS "change 290-345 Lindverne hips place left 0.3 comes 20 goes 12\n"
    check(off_with(FALLS) < MAY_BE_OFF, "somebody who would fall is put right");
    const struct result with = carried("two"), without = carried("one");
    check(most_off(&with, &without) > MAY_BE_OFF, "and there was something to be put right");
    check(off_with(FALLS "change 440-480 Lindverne head turn 12 up\n") < MAY_BE_OFF, "and stays so while something beside it is worked out again");
}

/* Lindverne is put right in the very frames in which Eldreda gets another line: worked out again too, she would end a little elsewhere each time. */
static void who_is_not_asked_stays(void)
{
    static const char *const LINES[] = { FALLS, FALLS "change 300-340 Eldreda head turn 12 up comes 10 goes 10\n", FALLS "change 300-340 Eldreda head turn 5 up comes 10 goes 10\n" };
    struct result with[3];
    static const char *const INTO[] = { "stays0", "stays1", "stays2" };
    for (int i = 0; i < 3; i++) {
        char words[256];
        forget(INTO[i]);
        put_text(LINES[i], "work.txt");
        sprintf_s(words, sizeof words, "--into " HERE_NARROW "\\out\\%s", INTO[i]);
        check(wish(words) == 0, "a line for Eldreda alone");
        with[i] = carried(INTO[i]);
    }
    check(most_off_of(LINDVERNE, LINDVERNE, &with[0], &with[1]) == 0 && most_off_of(LINDVERNE, LINDVERNE, &with[0], &with[2]) == 0, "whoever has no new line, and touches nobody who has, stays to the last bit");
    check(most_off_of(ELDREDA, ELDREDA, &with[0], &with[1]) > 0, "and she who has one goes otherwise");
    for (int i = 0; i < 3; i++) forget(INTO[i]);
}

/* A line that hangs all of its frames together: only around what is new it is looked for again, and it comes out as if all had been. */
static void a_steady_line_over_it(void)
{
#define STEADY "change 275-505 Lindverne hips,chest,head,arms steady 0.015 3 comes 20 goes 20\nchange 275-505 Lindverne legs steady 0 3 comes 20 goes 20\n"
    check(off_with(STEADY) < MAY_BE_OFF, "a steady line over nearly all of it");
    check(off_with("change 300-326 Lindverne chest turn 9 front comes 10 goes 10\n" STEADY) < MAY_BE_OFF, "is found again where something before it is new");
    check(off_with("change 300-326 Lindverne chest turn 9 front comes 10 goes 10\nchange 450-480 Lindverne hips place left 0.03 comes 10 goes 10\n" STEADY) < MAY_BE_OFF, "and at a second place");
    check(off_with("change 450-480 Lindverne hips place left 0.03 comes 10 goes 10\n" STEADY) < MAY_BE_OFF, "and where something is gone again");
}

static int says_frames(int *first, int *last)                /* which go otherwise, by what it says; false if none */
{
    const char *at = strstr(said, "by the lines: ");
    return at && sscanf_s(at, "by the lines: %d to %d", first, last) == 2;
}

static void only_what_is_touched(void)
{
    int first = 0, last = 0;
    put_text(HIPS "change 330-400 Lindverne left-arm turn 10 left comes 16 goes 14\n", "work.txt");
    check(wish("") == 0 && wish("") == 0 && strstr(said, "nothing goes otherwise"), "the same text once more changes nothing");
    put_text(HIPS "change 330-400 Lindverne left-arm turn 15 left comes 16 goes 14\n", "work.txt");
    check(wish("") == 0 && says_frames(&first, &last) && first > 330 && last < 400, "only the frames of that line go otherwise");
    check(wish("--line \"change 430-460 Dracaene head turn 10 up\"") == 0 && says_frames(&first, &last) && first > 430 && last < 460, "a line is tried behind all others");
    check(wish("") == 0 && says_frames(&first, &last) && first > 430 && last < 460 && !strstr(said, "turn 10 up"), "and is gone the next time");
}

/* The text that is written in, with other words in one place. */
static void put_otherwise(const char *lines, const char *was, const char *is)
{
    static char text[72 << 10], other[72 << 10];
    put_text(lines, "work.txt");
    FILE *file = fopen(HERE_NARROW "\\work.txt", "rb");
    text[fread(text, 1, sizeof text - 1, file)] = 0;
    fclose(file);
    char *at = strstr(text, was);
    check(at != NULL, "what is put otherwise is there");
    if (!at) return;
    *at = 0;
    const int size = sprintf_s(other, sizeof other, "%s%s%s", text, is, at + strlen(was));
    file = fopen(HERE_NARROW "\\work.txt", "wb");
    fwrite(other, 1, size, file);
    fclose(file);
}
#define OKAYISH "okayish Two"
#define ACCEPTED_NOW "accepted Two"

static void other_lines_of_the_text(void)
{
    of_her[LINDVERNE] = "foot 300-320 left stands\n";
    put_text(HIPS TURNS, "work.txt");
    of_her[LINDVERNE] = "";
    check(wish("") == 1 && strstr(said, "carry it over again"), "a line that carrying over goes by is not taken in silence");
    put_otherwise(HIPS TURNS, OKAYISH, ACCEPTED_NOW);
    check(wish("") == 1 && strstr(said, "open it again"), "nor that a section is accepted by now");
    put_text(HIPS TURNS, "work.txt");
    check(wish("") == 0, "and with the text as it was it goes on");
}

/* The text that is written in says what is accepted, and not the one that was carried over. */
static void accepted_stays(void)
{
    put_otherwise("", OKAYISH, ACCEPTED_NOW);
    check(open_it(""), "a section that is accepted meanwhile opens");
    check(wish("--line \"change 330-400 Lindverne left-arm turn 10 left comes 16 goes 14\"") == 1 && strstr(said, "is accepted"), "but nothing in it is changed");
    close_it();
}

static void says_what_cannot_be(void)
{
    put_text(HIPS "change 330-400 Lindverne left-arm turn 170 left comes 1 goes 1\n" TURNS, "work.txt");
    check(wish("") == 1 && strstr(said, "too fast"), "a line that has her jump is said");
    put_text(HIPS TURNS, "work.txt");
    check(wish("") == 0, "and the open one goes on");
    put_text("change 330-400 Lindverne left-arm fly 3\n", "work.txt");
    check(wish("") == 1 && strstr(said, "no change that is called"), "a kind that there is not");
    put_text(HIPS TURNS, "work.txt");
    check(wish("--line") == 1 && strstr(said, "not understood"), "a word without what belongs to it");
    check(off_with(HIPS TURNS) < MAY_BE_OFF, "after all that they still go as they should");
}

int main(void)
{
    make_them_move();
    put_text(HIPS "change 330-400 Lindverne left-arm turn 10 left comes 16 goes 14\n" TURNS LONG, "work.txt");
    put_text("", "dance.txt");
    check(run("build\\tools\\wish.exe --text " HERE_NARROW "\\work.txt") == 1 && strstr(said, "None is open"), "without one that is open it says so");
    check(open_it(""), "it opens");
    follows_the_text();
    a_fault_beside_it();
    who_is_not_asked_stays();
    a_steady_line_over_it();
    only_what_is_touched();
    says_what_cannot_be();
    other_lines_of_the_text();
    close_it();
    accepted_stays();
    printf("%d right, %d wrong\n", passed, failed);
    return failed > 0;
}
