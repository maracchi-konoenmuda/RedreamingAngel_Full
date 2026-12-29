/* test_press.c: lays the forearm of a made-up dancer into her chest for a while, has press.exe work out how that gives way, and looks from outside at what it says and which files it makes.
 * In:     build/press.exe, and a made-up dancer with a body and a chest of round shapes
 * Out:    ends with 1 if anything is wrong. How the flesh gives way is looked at in test_flesh.c, test_drawn.c and test_pressed_file.c */
#define OWN_FOLDER "press"
#include "into_her.h"

static const struct lies A_LITTLE_TOO_DEEP = { { -0.54, -0.65, 0.253 }, { 0.93, 0.36, 0.02 } };    /* some millimetres of her hand are left in her there */
enum { IN_FILE_HEAD = 16, OF_DANCE = 24, OF_DEFAULT = 28 };  /* where a file says its checksum, and a .pressed those of the dances that it was worked out for */

static uint32_t number_of(struct bytes b, size_t at) { uint32_t n = 0; if (b.at && b.size >= at + sizeof n) memcpy(&n, b.at + at, sizeof n); return n; }
static uint32_t sum_of(const wchar_t *dance) { char name[MAX_PATH]; sprintf_s(name, sizeof name, "%ls", dance); struct bytes b = read_bytes(".", name); const uint32_t sum = number_of(b, IN_FILE_HEAD); free(b.at); return sum; }
static int is_for(const char *into, int outfit, uint32_t dance, uint32_t in_default)
{
    struct bytes b = made(into, HER_FILES[outfit]);
    const int is = number_of(b, OF_DANCE) == dance && number_of(b, OF_DEFAULT) == in_default;
    free(b.at);
    return is;
}
/* What it says of the nth file in how many frames flesh gives way, and from which on. */
static int frames_told(int nth, int *from)
{
    int frames = 0, stretches = 0;
    const char *at = said;
    for (int i = 0; at && i <= nth; i++) at = strstr(at + 1, " frames in ");
    while (at && at > said && at[-1] != ' ') at--;
    return at && sscanf_s(at, "%d frames in %d stretch give way, from %d on", &frames, &stretches, from) == 3 && stretches == 1 ? frames : 0;
}

/* How far the node that goes furthest goes in a frame of the dance, mm. The file: src/shared/pressed_file.h. */
static float goes_by(struct bytes b, uint32_t frame)
{
    enum { HEAD = 20, WIDE = 6, HIGH, DEEP, POINTS, MOVERS, PRESSED, NUMBERS };    /* bytes before its numbers, and which is which */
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
    lay_into_her(INTO_HER, "");
    check(run_on("dance.txt", "", "", "without") == 0 && strstr(said, "nothing is to be done"), "if no dancer's text says that her chest gives way nothing is done, and it says so");
    check(!is_made("without", "Eldreda.dance.pressed"), "and nothing is made");
}
static void gives_way(void)
{
    lay_into_her(INTO_HER, GIVES);
    check(run_on("dance.txt", "", "all", "all") == 0 && strstr(said, "The flesh gives way."), "a forearm in her chest is pressed in");
    check(all_made("all") == HER_OUTFITS, "in every outfit, each in a file that is called after its dance; or after the outfit, if that has none of its own");
    const uint32_t default_dance = sum_of(MADE_UP[ELDREDA].dance), moonlit_dance = sum_of(MADE_UP[ELDREDA].moonlit_dance);
    check(default_dance && moonlit_dance && is_for("all", IN_DEFAULT_OUTFIT, default_dance, 0) && is_for("all", IN_THE_OTHER, moonlit_dance, default_dance) && is_for("all", IN_THE_FURTHER, 0, default_dance), "and each says for which dance it is: her own, that of her default outfit, or both");
    check(!is_made("all", "Lindverne.dance.pressed") && !is_made("all", "Dracaene.dance.pressed") && !strstr(said, "Lindverne"), "but not for those whose text does not say so");
    int from = 0;
    const int frames = frames_told(0, &from);
    check(from >= COMES + BEFORE_THE_TIMELINE && from < COMES + TAKES + BEFORE_THE_TIMELINE, "from when the arm comes, in frames of the timeline");
    check(frames > GOES_AGAIN - COMES - 2 * TAKES && frames < GOES_AGAIN - COMES + 30, "and until it is gone and the flesh is back, half a second at the most");
    check(run_on("dance.txt", "", "", "again") == 0 && same_made("all", "again", IN_DEFAULT_OUTFIT) && same_made("all", "again", IN_THE_OTHER) && same_made("all", "again", IN_THE_FURTHER), "without a section it is the whole dance too; and the same dance gives the same file, byte by byte");
    char command[256];
    check(run_on("dance.txt", "", "--frames 30-150 all", "early") == 0 && strstr(said, "no arm presses into her") && !strstr(said, "give way, from") && !same_made("all", "early", IN_DEFAULT_OUTFIT), "of frames in which no arm is near yet nothing gives way, as the timeline counts them");
    sprintf_s(command, sizeof command, "build\\press.exe --data " HERE_NARROW " --dance " HERE_NARROW "\\dance.txt --into " HERE_NARROW "\\out\\again --frames 30-150 all >nul 2>&1");
    check(system(command) == 0 && same_made("early", "again", IN_DEFAULT_OUTFIT), "a file that is there is replaced");
}
/* Frames in the middle, in all of which the arm lies in her. */
static void only_some_frames(void)
{
    enum { FIRST = 200, LAST = 229, AT_AN_END = 6 };         /* frames of the timeline; the last few may be made softer or not */
    int from = 0;
    char options[64];
    sprintf_s(options, sizeof options, "--frames %d-%d all", FIRST, LAST);
    check(run_on("dance.txt", "", options, "some") == 0, "it can be asked for some frames alone");
    const int frames = frames_told(0, &from);
    check(from >= FIRST && from < FIRST + AT_AN_END && frames <= LAST - FIRST + 1 && frames > LAST - FIRST - 2 * AT_AN_END + 1, "from the first of them to the last flesh gives way then");
}
/* An arm for which no flesh can make room. */
static void too_deep(void)
{
    enum { DEEP_IN_THE_CAGE = 8 };                           /* mm; as the flesh was worked out more than 11 of her arm are left in the cage: what counts is what is drawn */
    double by = 0;
    int at = 0, frames = 0;
    lay_into_her(A_LITTLE_TOO_DEEP, GIVES);
    check(run_on("dance.txt", "", "--frames 165-168 all", "a-little") == 0, "an arm that is too deep is no fault of the program");
    const char *left = strstr(said, "STILL IN HER");
    check(left && sscanf_s(left, "STILL IN HER: an arm by up to %lf mm, at %d", &by, &at) == 2 && by > 1 && by < DEEP_IN_THE_CAGE && at >= 165 && at <= 168 && strstr(left, "there by Bip001 L Hand"), "of a hand that is left in what is drawn it says how deep, when and where");
    lay_into_her(THROUGH_HER, GIVES);
    check(run_on("dance.txt", "", "--frames 165-168 all", "deep") == 0 && (left = strstr(said, "STILL IN HER")) != NULL && sscanf_s(left, "STILL IN HER: an arm by up to %lf mm, at %d", &by, &at) == 2 && by > 15, "and so it does of one behind her ribs");
    check(left && (left = strstr(left, "mm in ")) != NULL && sscanf_s(left, "mm in %d frames", &frames) == 1 && frames == 4, "and in how many frames");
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
    only_some_frames();
    too_deep();
    wrong_words();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
