/* test_same.c: holds a made-up dance against itself and against one in which a single bone is elsewhere for a single frame, and sees whether it says so; holds what is accepted against it by its last bit; and holds its t-test against printed tables.
 * In:     build/tools/same.exe; src/6_same/p_test.c
 * Out:    what was wrong; ends with 1 if anything was */
#define OWN_FOLDER "same"
#define MADE_UP_FRAMES 2700                          /* 90 pieces for each of six: the test without any distribution takes 528 */
#include "../7_flow/made_up_moves.h"
#include "../../src/6_same/p_test.c"

static int passed, failed;
static char said[1 << 16];
static void check(int right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s; it said:\n%s\n", what, said); } }
static int says(const char *words) { return strstr(said, words) != NULL; }
static int near_to(double a, double b, double within) { return fabs(a - b) <= within; }

static int same_with(const char *before, const char *stretch, const char *other)    /* what it ended with */
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"%sbuild\\tools\\same.exe %s --against " HERE_NARROW "\\one.txt --dance " HERE_NARROW "\\%s.txt --data " HERE_NARROW " >" HERE_NARROW "\\said.txt 2>&1\"", before, stretch, other);
    const int code = system(command);
    FILE *file = fopen(HERE_NARROW "\\said.txt", "r");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}
static double number_behind(const char *words) { const char *at = strstr(said, words); return at ? strtod(at + strlen(words), NULL) : NAN; }

static void write_as(const char *name)                       /* the dances into a folder of that name, and the text that names them */
{
    char text[64];
    wchar_t there[MAX_PATH];
    folder = name;
    swprintf_s(there, MAX_PATH, L"%s\\%hs", HERE, name);
    CreateDirectoryW(there, NULL);
    write_dances();
    sprintf_s(text, sizeof text, "%s.txt", name);
    write_moves(text, "120", "");
}
static void move_it(void) { stand_still(); for (int who = 0; who < THREE; who++) { go(who, R_HAND, 300, 0.3, 0.2, 0.1); tilt(who, CHEST_TILTS, 500, 30); tilt(who, CAPE_TILTS, 520, 30); } }

enum { AT = 700 };                                           /* a frame of the timeline */
static void against_itself(void)
{
    move_it();
    write_as("one");
    write_as("again");
    check(same_with("", "all", "again") == 0, "the same dance is the same");
    check(says("BIT BY BIT") && says("The largest distance between a bone's two places is 0 mm") && says("all four pass"), "bit by bit, with all bones at the same places");
    check(says("540 samples, mean 0,") && says("with 99.5 % confidence at most 0.98 % of all such pieces"), "from 540 pieces it follows that at most 1 in 102 is above the bound");
    check(same_with("", "One", "again") == 2 && says("CANNOT BE SAID") && says("it takes 528"), "a short stretch is too little for that, and it says how much it takes");
    check(same_with("set WITHOUT_CARD=1&&", "all", "again") == 0 && says("BIT BY BIT"), "without the graphics card it says the same");
}

static void one_bone_elsewhere(void)
{
    move_it();
    way[LINDVERNE][L_HAND][AT - BEGINS_IN][1] += 0.001 / LARGE[LINDVERNE];
    write_as("elsewhere");
    for (int without = 0; without < 2; without++) {
        check(same_with(without ? "set WITHOUT_CARD=1&&" : "", "all", "elsewhere") == 1 && says("NOT THE SAME"), "a hand that is 1 mm elsewhere in one frame of 2,700 is found");
        check(near_to(number_behind("two places is "), 1, 1e-3) && says("L Hand of Lindverne, default outfit, in frame 700"), "and it says how far, which bone, whose and when");
        check(says("2 of ") && says("2 at the bound or above") && says("PASSES  the t-test"), "it is told in both outfits; the mean alone would have let it pass");
        check(says("Turns, against 0.01 degrees: 540 samples, mean 0,"), "and nothing is turned otherwise");
    }
    check(same_with("", "One", "elsewhere") == 2, "a stretch in which it does not lie knows nothing of it");
    check(same_with("", "700-700", "elsewhere") == 1, "one of that frame alone does");
    check(same_with("", "701-2000", "elsewhere") == 2 && says("BIT BY BIT"), "and one that begins right behind it does not");
}

static void turned_otherwise(void)
{
    move_it();
    tilts[ELDREDA][CAPE_TILTS][AT - BEGINS_IN] += 0.5;
    write_as("turned");
    check(same_with("", "all", "turned") == 1 && near_to(number_behind("two turns is "), 0.5, 1e-3) && says("Cape_2 of Eldreda") + says("Cape_1 of Eldreda"), "half a degree in one frame is found too, and told in degrees");
    check(near_to(number_behind("two places is "), 2 * 0.3 * sin(0.25 * PI / 180) * 1000, 0.005), "what hangs 30 cm further along is elsewhere by as much as that makes");
}

/* Everywhere a little: below the bound it is the same to the eye, though not bit by bit; above it the t-test says so. */
static void everywhere_a_little(double metres, const char *name)
{
    move_it();
    for (int who = 0; who < THREE; who++) for (int f = 0; f < FRAMES; f++) way[who][HEAD][f][0] += metres * (1 + 0.1 * sin(f * 0.7)) / LARGE[who];
    write_as(name);
}
static void by_the_bound(void)
{
    everywhere_a_little(0.00005, "less");
    check(same_with("", "all", "less") == 0 && says("NOT the same bit by bit") && says("all four pass"), "5 hundredths of a millimetre everywhere are told, and nobody could see them");
    everywhere_a_little(0.0002, "more");
    check(same_with("", "all", "more") == 1 && says("FAILS   the t-test") && says("540 pieces are above the bound"), "2 tenths of a millimetre everywhere are too much for both tests");
}

static void other_faces(void)                                /* and what cannot be compared */
{
    check(same_with("", "nowhere", "again") == 3 && says("no section"), "a section that is not there is told");
    check(same_with("", "all", "nobody") == 3, "and so is a dance that is not there");
}

/* What is accepted is asked of the accepted dance, bit by bit. Of the song at 120 beats One goes from frame 30 to 269, Two to 509, and Three until the end; 100 to 120 are open again. */
static void put_other(const char *name, const char *was, const char *is)    /* the text of that name with other words in it, the first time that they stand there */
{
    static char text[8192];
    char path[64];
    sprintf_s(path, sizeof path, HERE_NARROW "\\%s.txt", name);
    FILE *file = fopen(path, "rb");
    text[file ? fread(text, 1, sizeof text - 1, file) : 0] = 0;
    if (file) fclose(file);
    const char *at = strstr(text, was);
    check(at != NULL, was);
    if (!at || !(file = fopen(path, "wb"))) return;
    fprintf(file, "%.*s%s%s", (int)(at - text), text, is, at + strlen(was));
    fclose(file);
}
static void accept_some(const char *name) { put_other(name, "open One", "accepted One"); put_other(name, "open Three", "accepted Three\nopen-again 100-120"); }
static int kept_in(const char *before, const char *other)
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"%sbuild\\tools\\same.exe accepted --against " HERE_NARROW "\\one.txt --dance " HERE_NARROW "\\%s.txt --data " HERE_NARROW " >" HERE_NARROW "\\said.txt 2>&1\"", before, other);
    const int code = system(command);
    FILE *file = fopen(HERE_NARROW "\\said.txt", "r");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}
static void last_bits(const char *name, const int *frames, int count)    /* of one hand in some frames, as it is stored */
{
    move_it();
    for (int i = 0; i < count; i++) {
        double *x = &way[LINDVERNE][L_HAND][frames[i] - BEGINS_IN][0];
        *x = nextafterf((float)(*x * LARGE[LINDVERNE]), 9) / LARGE[LINDVERNE];
    }
    write_as(name);
}
static void what_was_accepted(void)
{
    static const int FREE[] = { 100, 120, 270, 509 }, NOT_FREE[] = { 99, 121, 269, 510, BEGINS_IN + FRAMES - 1 };    /* the frames on both sides of each border */
    check(kept_in("", "again") == 3 && says("nothing that is accepted"), "where nothing is accepted that is said, and is no yes");
    accept_some("one");
    check(kept_in("", "again") == 0 && says("  30-99, One\n") && says("  121-269, One\n") && says("  510-2729, Three\n") && says("bit by bit: 2439 frames in 3 stretches"), "the accepted dance says what is accepted, and the other one need not know of it");
    last_bits("a_bit", FREE, _countof(FREE));
    check(kept_in("", "a_bit") == 0 && says("is as it was"), "what is not accepted, or open again, may be another");
    last_bits("a_bit", NOT_FREE, _countof(NOT_FREE));
    check(kept_in("", "a_bit") == 1 && says("in 1 frames from 99 on") && says("in 2 frames from 121 on") && says("in 2 frames from 510 on"), "the last bit of one hand in one frame is found if that is accepted, right up to each border");
    check(kept_in("set WITHOUT_CARD=1&&", "a_bit") == 1 && says("Lindverne, default outfit: 2 numbers of her bones are others") && says("Lindverne, Moonlit") && !says("Eldreda, "), "without the graphics card too, and it says whose it is");
    move_it();
    write_as("moved");
    put_other("moved", "mark 0 0", "mark 0 0.001");
    check(kept_in("", "moved") == 1 && says("Dracaene stands elsewhere"), "her files know nothing of her mark: it is looked at too");
}

/* Student's table: t above which so much lies. */
static void by_the_table(void)
{
    static const struct { int freedom; double t, p; } TABLE[] = { { 1, 63.657, 0.005 }, { 5, 4.032, 0.005 }, { 10, 3.169, 0.005 }, { 30, 2.750, 0.005 }, { 120, 2.617, 0.005 }, { 10, 1.812, 0.05 }, { 30, 1.310, 0.10 } };
    for (int i = 0; i < _countof(TABLE); i++) check(near_to(p_of_t(TABLE[i].t, TABLE[i].freedom), TABLE[i].p, TABLE[i].p * 0.003), "p goes by the printed table");
    check(near_to(p_of_t(0, 7), 0.5, 1e-12) && near_to(p_of_t(-3.169, 10), 0.995, 1e-5), "half lies above 0, and a t below it is likely");
    const double some[] = { 1, 2, 3, 4, 5 };
    struct p_test r = p_test_of(some, 5, 6);
    check(near_to(r.t, 3 / (sqrt(2.5) / sqrt(5)), 1e-12) && !r.mean_passes && r.above == 0 && !r.share_passes, "five samples whose mean is 4.2 of its own spreads below the bound: p is 0.0067, not enough");
    check(p_test_of(some, 5, 7).mean_passes && p_test_of(some, 5, 5).above == 1, "one further off passes, and a sample right at the bound counts as above");
    check(p_test_needs() == 528, "528 samples, none above, make it 1 in 100");
}

int main(void)
{
    CreateDirectoryW(HERE, NULL);
    CreateDirectoryW(L"build\\tests\\" OWN_FOLDER L"\\6_characters_and_dance", NULL);
    write_dancers();
    against_itself();
    one_bone_elsewhere();
    turned_otherwise();
    by_the_bound();
    other_faces();
    what_was_accepted();
    by_the_table();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
