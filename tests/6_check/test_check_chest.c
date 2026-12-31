/* test_check_chest.c: lays the arms of a made-up dancer into her chest, as deep as it can give way and deeper, and sees whether the check names what is left, in which frames and by which arm.
 * In:     build/tools/check.exe, and a made-up dancer with a body and a chest of round shapes
 * Out:    what was wrong; ends with 1 if anything was. How a chest gives way is looked at in tests/shared/test_soft_chest.c */
#define OWN_FOLDER "check_chest"
#define PROGRAM "check"
#define MOST_POINTS 1200
#define MORE_WORN { "Body", SPINE2, 0 }, { "Left chest", CHEST1, 0 }, { "Right chest", CHEST1 + RIGHT, 0 },
#include "../3_clear/lay_arm.h"
#include "../3_clear/made_up_egg.h"
#include "dance_before.h"

enum { HER_BODY = SLEEVES + 4, HER_CHEST };                  /* of PARTS */
enum { BEFORE_THE_TIMELINE = 30 };                           /* frames; the dance's first is the 30th of the timeline */
#define FURTHER "6_characters_and_dance/Eldreda.Further.outfit"
static const char GIVES[] = "chest-gives 0.06\nfurther-outfit " FURTHER "\n";
static const char THE_CHECK[] = "Arms deeper in a chest than it can give way";
static const char *const HER_OUTFITS[] = { ", default outfit", ", Moonlit", ", further outfit" };
/* The first lies where her chest makes room for it, but for some 2 mm; the second further in than it can. */
#define INTO_HER { { -0.54, -0.65, 0.21 }, { 0.93, 0.36, 0.02 } }
#define TOO_DEEP { { -0.54, -0.65, 0.15 }, { 0.93, 0.36, 0.02 } }

/* ---- How she dances: an arm lies somewhere from one frame to the next, and is away before and after ---- */

/* Frames of the dance, and which arm. The first section goes to frame 239, the second to 479, and the third to the end. */
enum { ONE_COMES = 100, ONE_LEAVES = 129, TWO_FRAMES = 180, THREE_FRAMES = 200, GOOD_COMES = 300, GOOD_LEAVES = 329, RIGHT_COMES = 500, RIGHT_LEAVES = 519, BOTH_COME = 560, CHANGE = 570, BOTH_LEAVE = 584 };
static const struct { int right; struct lies lies; int first, last; } LIES[] = {
    { 0, TOO_DEEP, ONE_COMES, ONE_LEAVES }, { 0, TOO_DEEP, TWO_FRAMES, TWO_FRAMES + 1 }, { 0, TOO_DEEP, THREE_FRAMES, THREE_FRAMES + 2 }, { 0, INTO_HER, GOOD_COMES, GOOD_LEAVES },
    { 1, TOO_DEEP, RIGHT_COMES, RIGHT_LEAVES }, { 1, TOO_DEEP, BOTH_COME, CHANGE - 1 }, { 0, TOO_DEEP, CHANGE, BOTH_LEAVE },
};
static int leaves_out = -1;                                  /* which of them she does not do */
static int put_arms(int who, int moonlit, int b, int f, struct turn *own)
{
    if (who != ELDREDA) return 0;
    laid.who = who, laid.right = b >= OF_LEFT, laid.until = 0, laid.lies = AWAY;
    for (int i = 0; i < _countof(LIES); i++) if (i != leaves_out && LIES[i].right == laid.right && f >= LIES[i].first && f <= LIES[i].last) laid.lies = LIES[i].lies;
    return lay_arm(who, moonlit, b, f, own) ? MOVES : 0;
}

static void shape_her(void)
{
    const struct place chest = { -0.07, 1.3, 0.07 }, wide = { 0.05, 0.05, 0.05 };    /* m, as she is built; of the left side */
    make_egg(&PARTS[HER_BODY], (struct place){ 0, 1.25, 0 }, (struct place){ 0.12, 0.2, 0.08 });
    make_egg(&PARTS[HER_CHEST], chest, wide);
    make_egg(&PARTS[HER_CHEST + 1], (struct place){ -chest.x, chest.y, chest.z }, wide);
}
static void write_her(const char *text)                      /* the further outfit looks as Moonlit does, but has no dance of its own */
{
    static wchar_t from[MAX_PATH], to[MAX_PATH];
    danced = put_arms;
    write_all(ELDREDA, text);
    swprintf_s(from, MAX_PATH, L"%s\\%s", HERE, MADE_UP[ELDREDA].moonlit);
    swprintf_s(to, MAX_PATH, L"%s\\%hs", HERE, FURTHER);
    if (!CopyFileW(from, to, FALSE)) { printf("cannot write %ls\n", to); exit(1); }
}

/* ---- What the check says of it ---- */

static void look_by(const char *options)                     /* all over */
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"build\\tools\\check.exe all --data " HERE_NARROW " --dance " HERE_NARROW "\\dance.txt%s >" HERE_NARROW "\\said.txt 2>&1\"", options);
    system(command);
    FILE *file = fopen(HERE_NARROW "\\said.txt", "r");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
}
static void look(const char *text)                           /* text: more lines on her */
{
    write_her(text);
    look_by("");
}

/* The nth line of what stands below this check in a section, 0 being its own; NULL if there are not so many. */
static const char *line_of(const char *section, int nth)
{
    static char line[1024];
    char begins[64];
    sprintf_s(begins, sizeof begins, "\n%s, bars ", section);
    const char *at = strstr(said, begins), *ends = at ? strstr(at, "\n\n") : NULL;
    at = at ? strstr(at, THE_CHECK) : NULL;
    if (!at || (ends && at > ends)) return NULL;
    while (at[-1] != '\n') at--;
    for (int i = 0; at && i < nth; i++) { at = strchr(at, '\n'); if (at && *++at != ' ') at = NULL; }
    if (at) strncpy_s(line, sizeof line, at, min(strcspn(at, "\n"), sizeof line - 1));
    return at ? line : NULL;
}
static int counts(const char *section, const char *state) { const char *line = line_of(section, 0); return line && !strncmp(line, state, strlen(state)); }
static int says(const char *section, const char *a, const char *b)
{
    for (int i = 1; line_of(section, i); i++) if (strstr(line_of(section, i), a) && strstr(line_of(section, i), b)) return 1;
    return 0;
}
/* How deep it names an arm of hers in just these frames of the dance, mm; 0 if it does not. */
static double named(const char *section, const char *arm, const char *outfit, int first, int last)
{
    char who[64], frames[64];
    sprintf_s(who, sizeof who, "mm  Eldreda, %s arm, deepest in frame ", arm);
    sprintf_s(frames, sizeof frames, ", frames %d to %d", first + BEFORE_THE_TIMELINE, last + BEFORE_THE_TIMELINE);
    for (int i = 1; line_of(section, i); i++) {
        const char *line = line_of(section, i), *at = strstr(line, who), *ends = strstr(line, frames);
        int deepest = 0;
        if (!at || !strstr(line, outfit) || !ends || ends[strlen(frames)] || sscanf_s(at + strlen(who), "%d", &deepest) != 1) continue;
        if (deepest >= first + BEFORE_THE_TIMELINE && deepest <= last + BEFORE_THE_TIMELINE) return atof(line + strspn(line, " "));
    }
    return 0;
}

/* ---- The tests ---- */

static void deeper_than_it_can(void)
{
    look(GIVES);
    int right = 0, bones = 0;
    for (int i = 0; i < _countof(HER_OUTFITS); i++) {
        const double deep = named("One", "left", HER_OUTFITS[i], ONE_COMES, ONE_LEAVES);
        right += deep > 3 && deep < 100;
        bones += says("One", "by Bip001 L ", HER_OUTFITS[i]);
    }
    check(right == _countof(HER_OUTFITS), "an arm that is deeper in her than her chest can give way is named in each of her outfits, the further one too: how deep in mm, which arm, its deepest frame, and just the frames in which it is so");
    check(bones == _countof(HER_OUTFITS) && !says("One", "by Bip001 R ", "") && !says("One", "the other too", ""), "and by which bone; the other arm, which is away, is not named");
    check(says("One", "too short to count", "frames 210 to 211") && !says("One", "too short to count", "frames 230 to 232") && says("One", "frames 230 to 232", HER_OUTFITS[2]), "two frames are too short to count, but are told; three count");
    check(counts("One", "6 FAULTS"), "so many are counted");
    check(!strstr(said, "mm  Lindverne") && !strstr(said, "mm  Dracaene"), "nobody is named whose text has no such line");
    check(counts("Two", "ok") && says("Two", "the most is ", "mm  Eldreda, left arm"), "where her chest makes room for the arm nothing is wrong, though a little is left; nor is what lies in another section told");
    check(named("Three", "right", HER_OUTFITS[2], RIGHT_COMES, RIGHT_LEAVES) > 3, "a right arm is called so");
    const double left = named("Three", "left", HER_OUTFITS[2], BOTH_COME, BOTH_LEAVE), other = named("Three", "right", HER_OUTFITS[2], BOTH_COME, BOTH_LEAVE);
    check(fmax(left, other) > 3 && says("Three", "the other too", HER_OUTFITS[2]) && !says("Three", "the other too", "frames 530 to 549"), "if one arm is in her right after the other it is one fault, and says that it is both");
}
/* Only her dance, for her files as they are: they come out as another version each time that they are written. */
static void write_her_dance(void)
{
    uint32_t made_for[2];
    for (int moonlit = 0; moonlit < 2; moonlit++) {
        wchar_t path[MAX_PATH];
        swprintf_s(path, MAX_PATH, L"%ls\\%ls", HERE, moonlit ? MADE_UP[ELDREDA].moonlit_dance : MADE_UP[ELDREDA].dance);
        FILE *file = _wfopen(path, L"rb");
        if (!file || fseek(file, 20, SEEK_SET) || fread(&made_for[moonlit], 4, 1, file) != 1) { printf("cannot read %ls\n", path); exit(1); }
        fclose(file);
    }
    build_body(MADE_UP[ELDREDA].hips);
    write_dance_of(ELDREDA, made_for);
}

/* In a stretch in which first one arm is in her and then the other, one of them may be new. */
static void against_the_one_before(void)
{
    static char text[1 << 14];
    leaves_out = 5;                                          /* the right arm, just before the left one */
    write_her(GIVES);
    FILE *file = fopen(HERE_NARROW "\\dance.txt", "rb");
    text[file ? fread(text, 1, sizeof text - 1, file) : 0] = 0;
    if (file) fclose(file);
    keep_as_before(text);
    leaves_out = -1;
    write_her_dance();
    look_by(" --against " HERE_NARROW "\\before.txt");
    check(counts("One", "nothing new") && strstr(line_of("One", 0), "6 known, 0 gone") && !line_of("One", 1), "against the dance before, an arm that was as deep in her there is known, and what was too short to count is not told again");
    check(counts("Three", "3 NEW FAULTS") && says("Three", "right", "frames 590 to 614") && !says("Three", "", "frames 530 to 549"), "but the other arm is new, though it is told as one with the arm that was in her before");
}
static void not_looked_at(void)
{
    look("");
    check(!line_of("One", 0) && strstr(said, "Soles in the floor"), "if nobody's chest gives way nothing is said of it");
    look("chest-gives 0.06\nfurther-outfit 6_characters_and_dance/gone.outfit\n");
    check(counts("Two", "NOT ALL SEEN") && says("Two", "gone.outfit", "Eldreda, further outfit"), "of an outfit whose file is not there it says that it was not looked at");
    for (int i = 0; i < 2; i++) PARTS[HER_CHEST + i].bone = SPINE2;         /* so nothing is left that a bone of her chest carries */
    look(GIVES);
    check(counts("Two", "NOT MEASURED") && says("Two", "no chest that can give way", "Eldreda, both outfits") && says("Two", "no chest that can give way", "Eldreda, further outfit"), "and of one who has no chest that could give way too");
}

int main(void)
{
    hang_clothes();
    shape_her();
    make_all();
    deeper_than_it_can();
    against_the_one_before();
    not_looked_at();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
