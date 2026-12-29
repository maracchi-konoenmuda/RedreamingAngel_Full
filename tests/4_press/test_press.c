/* test_press.c: lays the forearm of a made-up dancer into her chest for a while, has press.exe work out how that gives way, and looks from outside at what it says and which files it makes.
 * In:     build/press.exe, and a made-up dancer with a body and a chest of round shapes
 * Out:    ends with 1 if anything is wrong. How the flesh gives way is looked at in test_flesh.c, test_drawn.c and test_pressed_file.c */
#define OWN_FOLDER "press"
#define PROGRAM "press"
#define MOST_POINTS 1200
#define MORE_WORN { "Body", SPINE2, 0 }, { "Left chest", CHEST1, 0 }, { "Right chest", CHEST1 + RIGHT, 0 },
#include "../3_clear/lay_arm.h"
#include "../3_clear/made_up_egg.h"

enum { HER_BODY = SLEEVES + 4, HER_CHEST };                  /* of PARTS */
enum { COMES = 100, GOES_AGAIN = 220, BEFORE_THE_TIMELINE = 30 };    /* frames of the dance; its first is the 30th of the timeline */
static const struct lies INTO_HER = { { -0.54, -0.65, 0.35 }, { 0.93, 0.36, 0.02 } };
static const char GIVES[] = "chest-gives 0.06\n";

static void shape_her(void)
{
    const struct place chest = { -0.07, 1.3, 0.07 }, wide = { 0.05, 0.05, 0.05 };    /* m, as she is built; of the left side */
    make_egg(&PARTS[HER_BODY], (struct place){ 0, 1.25, 0 }, (struct place){ 0.12, 0.2, 0.08 });
    make_egg(&PARTS[HER_CHEST], chest, wide);
    make_egg(&PARTS[HER_CHEST + 1], (struct place){ -chest.x, chest.y, chest.z }, wide);
}
static struct bytes made(const char *into, const char *name) { char folder[64]; sprintf_s(folder, sizeof folder, "out\\%s", into); return read_bytes(folder, name); }
static int is_made(const char *into, const char *name) { struct bytes b = made(into, name); const int is = b.at != NULL; free(b.at); return is; }

/* How far the node that goes furthest goes in a frame of the dance, mm. The file: src/shared/pressed_file.h. */
static float goes_by(struct bytes b, uint32_t frame)
{
    enum { HEAD = 20, WIDE = 4, HIGH, DEEP, POINTS, MOVERS, PRESSED, NUMBERS };    /* bytes before its numbers, and which is which */
    enum { NODE = 12, POINT = 28, MOVER = 4, STEP = 6 };     /* bytes */
    const float step = 0.005f;                               /* mm */
    if (!b.at) return -1;
    const uint32_t *is = (const uint32_t *)(b.at + HEAD);
    const uint32_t (*frames)[2] = (const uint32_t (*)[2])(b.at + HEAD + NUMBERS * sizeof *is + (size_t)is[WIDE] * is[HIGH] * is[DEEP] * NODE + (size_t)is[POINTS] * POINT + (size_t)is[MOVERS] * MOVER);
    const int16_t (*goes)[3] = (const int16_t (*)[3])(frames + is[PRESSED]);
    float most = 0;
    for (uint32_t f = 0; f < is[PRESSED]; goes += frames[f++][1]) if (frames[f][0] == frame)
        for (uint32_t n = 0; n < frames[f][1]; n++) most = fmaxf(most, step * sqrtf((float)goes[n][0] * goes[n][0] + (float)goes[n][1] * goes[n][1] + (float)goes[n][2] * goes[n][2]));
    return most;
}
/* The arm lies in her before the first of these frames and after the last. */
static void a_part_alone(void)
{
    enum { FIRST = 150, LAST = 180, BEYOND = 24 };           /* frames of the dance; the last: over which a dent comes and goes */
    char options[64];
    sprintf_s(options, sizeof options, "--frames %d-%d all", FIRST + BEFORE_THE_TIMELINE, LAST + BEFORE_THE_TIMELINE);
    check(run_on("dance.txt", "", options, "part") == 0 && strstr(said, "31 frames in 1 stretch "), "of a part in which an arm lies in her all the time it tells of just these frames");
    struct bytes part = made("part", "Eldreda.dance.pressed");
    float step = 0, whole = 0;                               /* the dent where it is largest */
    for (int f = FIRST - BEYOND - 1; f <= LAST + BEYOND; f++) whole = fmaxf(whole, goes_by(part, f)), step = fmaxf(step, fabsf(goes_by(part, f + 1) - goes_by(part, f)));
    check(goes_by(part, FIRST) > 5 && goes_by(part, LAST) > 0.8f * whole, "and in the first and the last of them she gives way as much as the arm asks for");
    check(goes_by(part, FIRST - BEYOND - 1) == 0 && goes_by(part, LAST + BEYOND + 1) == 0, "24 frames beyond them there is none");
    check(step < 0.12f * whole, "and on the way there it comes and goes softly");
    if (step >= 0.12f * whole) printf("   %.2f mm from one frame to the next, of %.2f\n", step, whole);
    free(part.at);
}

static void without_the_line(void)
{
    they_dance_so(ELDREDA, 0, INTO_HER, COMES, GOES_AGAIN, "");
    check(run_on("dance.txt", "", "", "without") == 0 && strstr(said, "nothing is to be done"), "if no dancer's text says that her chest gives way nothing is done, and it says so");
    check(!is_made("without", "Eldreda.dance.pressed"), "and nothing is made");
}
static void gives_way(void)
{
    they_dance_so(ELDREDA, 0, INTO_HER, COMES, GOES_AGAIN, GIVES);
    check(run_on("dance.txt", "", "all", "all") == 0 && strstr(said, "The flesh gives way."), "a forearm in her chest is pressed in");
    check(is_made("all", "Eldreda.dance.pressed") && is_made("all", "Eldreda.Moonlit.dance.pressed"), "in either outfit, each in a file that is called after its dance");
    check(!is_made("all", "Lindverne.dance.pressed") && !is_made("all", "Dracaene.dance.pressed") && !strstr(said, "Lindverne"), "but not for those whose text does not say so");
    int frames = 0, stretches = 0, from = 0;
    const char *at = strstr(said, " frames in ");
    if (at) { while (at > said && at[-1] != ' ') at--; if (sscanf_s(at, "%d frames in %d", &frames, &stretches) != 2) frames = 0; at = strstr(at, "from "); if (at) from = atoi(at + 5); }
    check(from >= COMES + BEFORE_THE_TIMELINE && from < COMES + TAKES + BEFORE_THE_TIMELINE && stretches == 1, "from when the arm comes, in frames of the timeline");
    check(frames > GOES_AGAIN - COMES - 2 * TAKES && frames < GOES_AGAIN - COMES + 30, "and until it is gone and the flesh is back, half a second at the most");
    struct bytes first = made("all", "Eldreda.dance.pressed");
    check(run_on("dance.txt", "", "", "again") == 0 && same_bytes(first, made("again", "Eldreda.dance.pressed")), "without a section it is the whole dance too; and the same dance gives the same file, byte by byte");
    char command[256];
    check(run_on("dance.txt", "", "--frames 30-100 all", "early") == 0 && strstr(said, "no arm presses into her") && !same_bytes(first, made("early", "Eldreda.dance.pressed")), "of frames in which no arm is near nothing gives way");
    sprintf_s(command, sizeof command, "build\\press.exe --data " HERE_NARROW " --dance " HERE_NARROW "\\dance.txt --into " HERE_NARROW "\\out\\early >nul 2>&1");
    check(system(command) == 0 && same_bytes(first, made("early", "Eldreda.dance.pressed")), "a file that is there is replaced");
    free(first.at);
}
static void wrong_words(void)
{
    check(run_on("dance.txt", "", "--sideways", "wrong") != 0 && strstr(said, "press [--frames"), "an option that there is not is refused, and it says which there are");
    check(run_on("dance.txt", "", "Nine", "wrong") != 0, "so is a section that there is not");
    check(run_on("gone.txt", "", "all", "wrong") != 0 && strstr(said, "gone.txt"), "and a dance's text that is not there");
}

int main(void)
{
    hang_clothes();
    shape_her();
    make_all();
    without_the_line();
    gives_way();
    a_part_alone();
    wrong_words();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
