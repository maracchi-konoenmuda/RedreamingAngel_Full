/* test_numbers.c: wish.exe finds the numbers of a line by the dancer in the video: those by which that dancer, who is ours with a line of the test's own, really went.
 * In:     build/tools/wish.exe; three made-up dancers, of whom one has a body and a ball in either hand; a reading of the video in which that one goes by lines that wish.exe is not told
 * Out:    ends with 0 if all is as it has to be */
#define OWN_FOLDER "numbers"
#define PROGRAM "change"
#define MOST_POINTS 16
static int BALL_CORNERS[8][3] = { { 0, 2, 4 }, { 2, 1, 4 }, { 1, 3, 4 }, { 3, 0, 4 }, { 2, 0, 5 }, { 1, 2, 5 }, { 3, 1, 5 }, { 0, 3, 5 } };
static int BOX_CORNERS[12][3] = { { 0, 2, 1 }, { 1, 2, 3 }, { 4, 5, 6 }, { 5, 7, 6 }, { 0, 1, 4 }, { 1, 5, 4 }, { 2, 6, 3 }, { 3, 6, 7 }, { 0, 4, 2 }, { 2, 4, 6 }, { 1, 3, 5 }, { 3, 7, 5 } };
#define MORE_PARTS { "Ball", HAND, 6, { { 0 } }, 8, BALL_CORNERS }, { "Trunk", SPINE1, 8, { { 0 } }, 12, BOX_CORNERS },
#include "../2_change/made_up_moves.h"
#include "open_wish.h"
#include "made_up_video.h"

/* ---- What is found ---- */

static double number_after(const char *words, int nth)       /* behind the nth line that has these words; not a number if there is none */
{
    const char *at = said;
    for (int i = 0; at && i <= nth; i++) { at = strstr(at, words); if (at) at += strlen(words); }
    return at ? atof(at) : NAN;
}

#define ARM "change 330-400 Eldreda left-arm "
#define HIPS "change 340-386 Eldreda hips "

static void the_very_numbers(void)
{
    dance_in_video(ARM "turn 25 up comes 16 goes 14\n" ARM "place left 0.08 up 0.06 comes 16 goes 14\nchange 430-480 Eldreda right-arm place up 0.1 comes 20 goes 12\n");
    check(open_it(""), "it opens");
    check(wish("--solve \"" ARM "turn ? up comes 16 goes 14\" --solve \"" ARM "place left ? up ? comes 16 goes 14\"") == 0, "two lines with three numbers");
    const double turn = number_after("turn ", 0), aside = number_after("left ", 0), up = number_after(" up ", 1);
    printf("  turn %.1f, left %.3f, up %.3f\n%s", turn, aside, up, said);
    check(fabs(aside - 0.08) < 0.01 && fabs(up - 0.06) < 0.01, "her hand goes where the dancer's goes");
    check(strstr(said, "left wrist 0.") != NULL, "less than a centimetre beside it");
    check(strstr(said, "frames that go otherwise") != NULL, "and she goes so for this one time");
    check(wish("") == 0 && wish("") == 0 && strstr(said, "nothing goes otherwise"), "and then as before: nothing was written");

    check(wish("--solve \"change 430-480 Eldreda right-arm place up ? comes ? goes ?\"") == 0, "how fast it comes and goes can be asked for too");
    const double high = number_after("up ", 0), comes = number_after("comes ", 0), goes = number_after("goes ", 0);
    printf("  up %.3f comes %.0f goes %.0f\n", high, comes, goes);
    check(fabs(high - 0.1) < 0.015 && fabs(comes - 20) <= 4 && fabs(goes - 12) <= 4, "and is as the dancer has it");
    close_it();
}

/* The same asked for as calls in code. */
static void the_very_numbers_in_code(void)
{
    static const char *const NAMES[] = { HERE_NARROW "\\names.h", HERE_NARROW "\\stretch.c" };
    static const char *const WORDS[] = { "#pragma once\n#include \"dance_words.h\"\nstatic const struct dancer ELDREDA = { \"Eldreda\" };\n", "#include \"names.h\"\nTHE_DANCE { }\n" };
    for (int i = 0; i < 2; i++) { FILE *file = fopen(NAMES[i], "wb"); if (file) { fputs(WORDS[i], file); fclose(file); } }
    dance_in_video(ARM "turn 25 up comes 16 goes 14\n" ARM "place left 0.08 up 0.06 comes 16 goes 14\nchange 430-480 Eldreda right-arm place up 0.1 comes 20 goes 12\n");
    put_text("code build/tests/" OWN_FOLDER "/stretch.c\n", "work.txt");
    check(open_it(""), "it opens");
#define IN_CODE(kind) #kind "(ELDREDA, LEFT_ARM, frames(330, 400), "
    check(wish("--solve \"" IN_CODE(turn) "about(UP, ?), ease(16, 14))\" --solve \"" IN_CODE(place) "to(LEFT, ?, UP, ?), ease(16, 14));\"") == 0, "two calls with three numbers");
    const double aside = number_after("to(LEFT, ", 0), up = number_after(", UP, ", 0);
    printf("  left %.3f, up %.3f\n%s", aside, up, said);
    check(fabs(aside - 0.08) < 0.01 && fabs(up - 0.06) < 0.01 && strstr(said, IN_CODE(turn) "about(UP, ") && strstr(said, "), ease(16, 14));"), "come back finished, as calls");
    check(strstr(said, "frames that go otherwise") != NULL, "and she goes so for this one time");
    check(wish("--solve \"place(ELDREDA, RIGHT_ARM, frames(430, 480), to(UP, ?), goes(?), comes(?));\"") == 0, "how fast it goes and comes can be asked for too, in any order");
    const double high = number_after("to(UP, ", 0), goes = number_after("goes(", 0), comes = number_after("comes(", 0);
    printf("  up %.3f goes %.0f comes %.0f\n", high, goes, comes);
    check(fabs(high - 0.1) < 0.015 && fabs(comes - 20) <= 4 && fabs(goes - 12) <= 4, "and each number stands where it was asked for");
    check(wish("--solve \"" IN_CODE(turn) "about(UP, 2.0 * ?), ease(16, 14))\"") == 1 && strstr(said, "by itself"), "a ? that is calculated with is none");
    check(wish("--solve \"for (int i = 0; i < 2; i++) " IN_CODE(turn) "about(UP, ?), ease(16, 14))\"") == 1 && strstr(said, "more than once"), "nor one that is counted through");
    check(wish("--solve \"drag(ELDREDA, LEFT_HAND, frames(330, 400), ?)\"") == 1 && strstr(said, "can be found for"), "a kind without numbers that the video shows");
    close_it();
}

/* The dancer walks slowly aside all the time, and swings the hips; ours is to swing them and not to walk. */
static void a_swing_of_one_who_wanders(void)
{
    wanders = 0.05;
    dance_in_video(HIPS "place right 0.05 comes 20 goes 20\n");
    wanders = 0;
    check(open_it(""), "it opens");
    check(wish("--solve \"" HIPS "place right ? comes 20 goes 20\"") == 0, "her hips");
    const double right = number_after("right ", 0);
    printf("  right %.3f\n", right);
    check(right > 0.02 && right < 0.08, "swing the way that the dancer's do");
    const double whole = number_after("whole body ", 0);
    printf("  whole body %.1f cm\n", whole);
    check(whole < 1, "and all of her is where the dancer is, from the first frame on");
    close_it();
}

/* A foot in a high heel stands steep, and with the heel up it goes past upright: here by a first line that both have. */
static void a_heel_past_upright(void)
{
#define STEEP "change 380-416 Eldreda right-foot roll heel 60 comes 12 goes 12"
    dance_in_video(STEEP "\nchange 380-416 Eldreda right-foot roll heel 25 comes 12 goes 12\n");
    check(open_it(""), "it opens");
    check(wish("--line \"" STEEP "\" --solve \"change 380-416 Eldreda right-foot roll heel ? comes 12 goes 12\"") == 0, "her heel");
    const double heel = number_after("heel ", 0);
    printf("  heel %.1f\n", heel);
    check(fabs(heel - 25) < 5, "goes as high as the dancer's");
    close_it();
}

/* In the video the hand goes into where the body of ours is. */
static void no_arm_into_her(void)
{
    static const char INTO[] = "place back 0.1 down 0.12 left 0.5";
    char words[256];
    dance_in_video(ARM "place back 0.1 down 0.12 left 0.5 comes 16 goes 14\n");
    check(open_it(""), "it opens");
    sprintf_s(words, sizeof words, "--solve \"" ARM "%s comes 16 goes 14\"", INTO);
    check(wish(words) == 0, "a line without a ? is only judged");
    const double as_she = number_after("as she is drawn ", 0);
    check(wish("--solve \"" ARM "place back ? down ? left ? comes 16 goes 14\"") == 0, "her arm");
    const double found = number_after("as she is drawn ", 0);
    printf("  %.0f mm too deep where she was put, %.0f where the numbers have her\n", as_she, found);
    check(as_she > 20 && found < 5, "stays out of her");
    close_it();
}

#define LONG_NOTHING "                                                                                              "
static void what_cannot_be_found(void)
{
    static const struct { const char *line, *because, *what; } NOT[] = {
        { "change 330-400 Eldreda left-arm turn ? left comes 16 goes 14" LONG_NOTHING LONG_NOTHING, "too long", "a line that has no room for its numbers" },
        { "change 330-400 Eldreda left-arm turn?left comes 16 goes 14", "by itself", "a ? within a word" },
        { "change 330-400 Eldreda hands fingers ?", "can be found for", "a kind without numbers that the video shows" },
        { "change 330-400 all left-arm turn ? left comes 16 goes 14", "one dancer", "more than one dancer" },
        { "change 100-140 Eldreda left-arm turn ? left comes 16 goes 14", "open", "frames that are not open" },
        { "change 330-400 Eldreda left-arm turn ? sideways comes 16 goes 14", "which axis", "a way that there is not" },
    };
    dance_in_video("change 460-480 Eldreda head turn 1 up comes 5 goes 5\n");
    check(open_it(""), "it opens");
    for (int i = 0; i < _countof(NOT); i++) {
        char words[512];
        sprintf_s(words, sizeof words, "--solve \"%s\"", NOT[i].line);
        const int code = wish(words);
        if (!strstr(said, NOT[i].because)) printf("  %s", said);
        check(code == 1 && strstr(said, NOT[i].because) != NULL, NOT[i].what);
    }
    check(wish("--solve \"" ARM "turn ? up comes 16 goes 14\"") == 0 && fabs(number_after("turn ", 0)) < 2, "and she who goes as the dancer does stays so");
    close_it();
}

int main(void)
{
    struct hung *ball = &PARTS[_countof(PARTS) - 2], *trunk = &PARTS[_countof(PARTS) - 1];
    for (int i = 0; i < 6; i++) ball->at[i] = sum(BODY[HAND].at, (struct place){ i == 0 ? 0.04 : i == 1 ? -0.04 : 0, i == 2 ? 0.04 : i == 3 ? -0.04 : 0, i == 4 ? 0.04 : i == 5 ? -0.04 : 0 });
    for (int i = 0; i < 8; i++) trunk->at[i] = (struct place){ i & 1 ? 0.14 : -0.14, i & 2 ? 1.4 : 0.9, i & 4 ? 0.1 : -0.1 };
    make_them_move();
    put_text("", "dance.txt");
    the_very_numbers();
    the_very_numbers_in_code();
    a_swing_of_one_who_wanders();
    a_heel_past_upright();
    no_arm_into_her();
    what_cannot_be_found();
    printf("%d right, %d wrong\n", passed, failed);
    return failed > 0;
}
