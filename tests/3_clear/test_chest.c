/* test_chest.c: has a made-up dancer's chest go along with a section, and looks from outside whether it lags behind, gives way to an arm and comes to rest again.
 * In:     build/tools/clear.exe, and a made-up dancer with a body and a chest of round shapes, whose own clips say by a simple rule how far it goes
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "chest"
#define PROGRAM "clear"
#define MOST_POINTS 1200
#define MORE_BONES WRISTBAND,
#define MORE_BUILT { "Skn_L_Wristband", FOREARM, { -0.544, 1.092, 0 }, AS_AN_ARM }
#define MORE_WORN { "Left upper sleeve", UPPER_ARM, 0 }, { "Body", SPINE2, 0 }, { "Left chest", CHEST1, 0 }, { "Right chest", CHEST1 + RIGHT, 0 }, { "Left cuff", WRISTBAND, 0 },
#include "lay_arm.h"
#include "made_up_egg.h"

/* ---- Her shape ---- */

enum { UPPER_SLEEVE = SLEEVES + 4, HER_BODY, HER_CHEST, CUFF = HER_CHEST + 2 };    /* of PARTS */
static const struct place BODY_MIDDLE = { 0, 1.25, 0 }, BODY_WIDE = { 0.12, 0.2, 0.08 }, CHEST_MIDDLE = { -0.07, 1.3, 0.07 };    /* m, as she is built; of the left side */
static const double CHEST_WIDE = 0.05;

/* A ring round the left forearm, near the wrist, that hangs on a bone of its own. */
static void shape_cuff(double wide)
{
    struct place along = { -0.8, -0.6, 0 }, across = { along.y, -along.x, 0 };
    PARTS[CUFF].count = 0;
    for (int k = 0; k < 5; k++) for (int way = 0; way < 12; way++) {
        double round = way * 3.14159265358979 / 6;
        PARTS[CUFF].at[PARTS[CUFF].count++] = sum(sum(BODY[FOREARM].at, by(along, 0.14 + k * 0.01)), sum(by(across, wide * cos(round)), (struct place){ 0, 0, wide * sin(round) }));
    }
}
static const double CUFF_IN_SLEEVE = 0.02, CUFF_STANDS_OUT = 0.05;    /* m; a sleeve is 3 cm wide */

static void shape_her(void)
{
    struct place along = { -0.8, -0.6, 0 }, across = { along.y, -along.x, 0 };
    struct hung *sleeve = &PARTS[UPPER_SLEEVE];
    for (int k = 0; k < 15; k++) for (int way = 0; way < 12; way++) {
        double round = way * 3.14159265358979 / 6;
        sleeve->at[sleeve->count++] = sum(sum(BODY[UPPER_ARM].at, by(along, 0.05 + k * 0.2 / 14)), sum(by(across, 0.035 * cos(round)), (struct place){ 0, 0, 0.035 * sin(round) }));
    }
    shape_cuff(CUFF_IN_SLEEVE);
    make_egg(&PARTS[HER_BODY], BODY_MIDDLE, BODY_WIDE);
    make_egg(&PARTS[HER_CHEST], CHEST_MIDDLE, (struct place){ CHEST_WIDE, CHEST_WIDE, CHEST_WIDE });
    make_egg(&PARTS[HER_CHEST + 1], (struct place){ -CHEST_MIDDLE.x, CHEST_MIDDLE.y, CHEST_MIDDLE.z }, (struct place){ CHEST_WIDE, CHEST_WIDE, CHEST_WIDE });
}

/* ---- Her own clips: for each radian that the first bone turns about its y and z, each of the four goes by so much ---- */

static const double TURNS_ALONG[4] = { 1, 0.5, 0.7, 0.75 }, GOES_ASIDE[4] = { 0.05, 0.06, 0.07, 0.08 }, GOES_AHEAD[4] = { 0.14, 0.15, 0.16, 0.17 }, GOES_UP = 0.09;
static const double CALM = 0.1, FIGHTING = 0.18, WORKED_OUT = 0.5;    /* rad; how far it goes in a clip of each kind */
enum { CLIP_FRAMES = 120 };

static void put_chest_clip(const char *name, double as_far, int fights, uint32_t frames, double bent)    /* bent: the rule is another one */
{
    put_earlier_clip(name, "", 5, 0, UINT32_MAX, frames, 16, 0, fights);
    for (int side = 0; side <= RIGHT; side += RIGHT) for (int k = 0; k < 4; k++) for (uint32_t moves = 0; moves < 2; moves++) {
        const struct built *b = &built[CHEST1 + k + side];
        put_track(moves, CHEST1 + k + side, frames);
        for (uint32_t f = 0; f < frames; f++) {
            double y = as_far * sin(f * 2 * 3.14159265358979 / 60), z = as_far * sin(f * 2 * 3.14159265358979 / 24), length = sqrt(y * y + z * z) * TURNS_ALONG[k];
            struct turn t = length > 0 ? then(b->turn, round_about((struct place){ 0, y, z }, length * 180 / 3.14159265358979)) : b->turn;
            struct place p = sum(b->place, (struct place){ GOES_ASIDE[k] * y * bent, GOES_UP * z * bent, GOES_AHEAD[k] * z * bent });
            if (moves) put_floats(4, &t.x); else put_floats(3, &p.x);
        }
    }
}
static void write_clips(void)
{
    build_body(MADE_UP[ELDREDA].hips);
    file_size = 20;
    put_names(ELDREDA, "Default");
    put_number(0);
    put_counts_of(0, 4);
    put_whole_body(LARGER[ELDREDA], 0);
    put_earlier_clip("Stand", "", 1, 1, UINT32_MAX, 2, 0, 0, 0);
    put_chest_clip("Walk", CALM, 0, CLIP_FRAMES, 1);
    put_chest_clip("Attack", FIGHTING, 1, CLIP_FRAMES, 1);
    put_chest_clip("Dance", WORKED_OUT, 0, FRAMES, 3);       /* as long as the dance: it was worked out and says nothing */
    uint32_t goes_with = close_file("CHARACTR", 26);
    write_file(HERE, L"Eldreda.clips", file_bytes, file_size);
    file_size = 20;
    put_names(ELDREDA, "Moonlit");
    put_number(goes_with);
    put_counts_of(1, 2);
    for (uint32_t b = 0; b < BONES; b++) put_number(b);
    put_number(UINT32_MAX);
    put_number(0); put_number(0); put_number(2); put_number(0);    /* her texture, her shape and her clips */
    put_whole_body(LARGER[ELDREDA], 1);
    put_earlier_clip("Attack", "", 5, 0, UINT32_MAX, CLIP_FRAMES, 0, 0, 1);    /* all that moves in it is in the other file */
    put_earlier_clip("Stand", "", 1, 1, UINT32_MAX, 2, 0, 0, 0);
    close_file("CHARACTR", 26);
    write_file(HERE, L"Eldreda.Moonlit.clips", file_bytes, file_size);
}
#define HER_CLIPS_ARE "clips Eldreda.clips\noutfit-clips Eldreda.Moonlit.clips\n"

/* ---- What comes out ---- */

static struct place line_of(const struct result *r, int outfit, int f, int bone)    /* rad; how a bone is turned from how it was built */
{
    struct posed p = pose(r, ELDREDA, outfit, f);
    struct turn t = then(undone(built[bone].turn), p.own[bone]);
    if (t.w < 0) t = (struct turn){ -t.x, -t.y, -t.z, -t.w };
    double sine = sqrt(t.x * t.x + t.y * t.y + t.z * t.z), by_much = sine < 1e-9 ? 2 : 2 * atan2(sine, t.w) / sine;
    return (struct place){ t.x * by_much, t.y * by_much, t.z * by_much };
}
static struct place gone(const struct result *r, int outfit, int f, int bone)       /* m; from where it was built, as its parent sees it */
{
    const float *k = track_at(&r->dances[ELDREDA][outfit], 0, bone, f);
    if (!k) { printf("she has no movement of her own there\n"); exit(1); }
    return off(by((struct place){ k[0], k[1], k[2] }, 1 / LARGER[ELDREDA]), built[bone].place);
}

static double in_chest(const struct posed *p, int part)     /* m; how deep one part of her left arm is in the left side */
{
    double most = -1;
    for (int k = 0; k < PARTS[part].count; k++)
        most = max(most, CHEST_WIDE * p->larger - length_of(off(hangs(p, PARTS[part].bone, PARTS[part].at[k]), hangs(p, CHEST1, CHEST_MIDDLE))));
    return most;
}
static double most_in(const struct result *r, int outfit, double (*deep)(const struct posed *p, int part), int part)
{
    double most = -1;
    for (int f = 340; f < 380; f++) { struct posed p = pose(r, ELDREDA, outfit, f); most = max(most, deep(&p, part)); }
    return most;
}

static int is_chest(int b) { return (b >= CHEST && b <= CHEST4) || (b >= CHEST + RIGHT && b <= CHEST4 + RIGHT); }
static int same_but_for(const struct result *r, int (*may)(int bone), int first, int last)    /* bit by bit; may: which bones go otherwise in these frames */
{
    static const int NUMBERS[] = { 3, 4 };
    for (int outfit = 0; outfit < 2; outfit++) for (int b = ALL; b < MOONLIT_BONES; b++) for (uint32_t moves = 0; moves < 2; moves++) for (int f = 0; f < FRAMES; f++) {
        const float *was = track_at(&as_it_was.dances[ELDREDA][outfit], moves, b, f), *is = track_at(&r->dances[ELDREDA][outfit], moves, b, f);
        if (may(b) && f >= first && f <= last) continue;
        if (!was != !is || (is && memcmp(was, is, NUMBERS[moves] * sizeof *is))) return 0;
    }
    return 1;
}

/* ---- The tests ---- */

/* Nothing tells an elbow that went out for the chest from one that she has there, so a second time it would go out further. The result's text says where it was done. */
static void once_only(void)
{
    check(run_on("out\\lags\\dance.txt", "", "--chest Two", "lags-twice") != 0 && strstr(said, "goes along already") && strstr(said, "270 to 509"), "where a chest goes along already it is refused, and it says where");
    check(run_on("out\\lags\\dance.txt", "", "--chest --frames 500-620 Two", "lags-twice") != 0, "and so it is for frames that only reach into it");
    check(run_on("out\\lags\\dance.txt", "", "Two", "lags-arms") == 0 && run_on("out\\lags-arms\\dance.txt", "", "--chest Two", "lags-twice") != 0, "the arms alone can be cleared again, and that is not forgotten");
    check(run_on("out\\lags\\dance.txt", "", "--chest --frames 510-640 Two", "lags-beside") == 0, "beside it a chest can go along");
    struct bytes text = read_bytes("out\\lags-beside", "dance.txt");
    int lines = 0;
    for (const char *at = (char *)text.at; at && (at = strstr(at, "\nchest-done")) != NULL; at++) lines++;
    check(lines == 1 && strstr((char *)text.at, "270-640"), "one line then says so of all these frames, or a whole dance would have more of them than a text can hold");
    free(text.at);
}

enum { SHAKES_FROM = 300, TURNS_FOR = 30, SHAKES_UNTIL = SHAKES_FROM + TURNS_FOR };
static const double SHAKES = 90;                             /* degrees; so far her body turns, and stays there */
static int shakes_from = SHAKES_FROM;
static int shake(int who, int moonlit, int b, int f, struct turn *own)
{
    (void)moonlit;
    if (who != ELDREDA || b != SPINE1) return 0;
    *own = then(built[b].turn, round_about((struct place){ 0, 1, 0 }, SHAKES * from_to(f, shakes_from, shakes_from + TURNS_FOR)));
    return MOVES;
}

static void it_lags_behind(void)
{
    danced = shake;
    elbow_goes = NULL;
    write_all(ELDREDA, HER_CLIPS_ARE);
    check(run_on("dance.txt", "", "Two", "arms-only") == 0, "a section is cleared without a word on her chest");
    struct result r = carried("arms-only");
    check(same_dances(&r, &as_it_was), "and her chest stays as it is");
    free_result(&r);

    check(run_on("dance.txt", "", "--chest Two", "lags") == 0 && strstr(said, "Eldreda's chest, Moonlit"), "with --chest her chest goes along, in either outfit");
    r = carried("lags");
    check(same_but_for(&r, is_chest, FIRST, LAST) && same_dance(&r, &as_it_was, LINDVERNE), "nothing changes but the bones of her chest, and only in the section; who has no line \"clips\" is left as she is");
    for (int outfit = 0; outfit < 2; outfit++) {
        double before = 0, first = 0, furthest = 0, after = 0, off_rule = 0, jump = 0;
        for (int f = FIRST; f <= LAST; f++) for (int side = 0; side <= RIGHT; side += RIGHT) {
            struct place line = line_of(&r, outfit, f, CHEST1 + side), was = line_of(&r, outfit, f - 1, CHEST1 + side);
            double as_far = length_of(line);
            if (f < SHAKES_FROM) before = max(before, as_far);
            if (f == SHAKES_FROM + 10) first = line.y;
            if (f > SHAKES_UNTIL + 60) after = max(after, as_far);
            furthest = max(furthest, fabs(line.y));
            jump = max(jump, length_of(off(line, was)));
            for (int k = 0; k < 4; k++) {
                struct place goes = gone(&r, outfit, f, CHEST1 + k + side), turned = line_of(&r, outfit, f, CHEST1 + k + side);
                off_rule = max(off_rule, max(length_of(off(goes, (struct place){ GOES_ASIDE[k] * line.y, GOES_UP * line.z, GOES_AHEAD[k] * line.z })), length_of(off(turned, by(line, TURNS_ALONG[k])))));
            }
        }
        if (failed) printf("  before %.5f, first %.4f, furthest %.4f, after %.5f, off the rule %.6f, jump %.4f\n", before, first, furthest, after, off_rule, jump);
        check(before < 1e-3, "while she stands still it is as she stands");
        check(first < -0.005, "when her body turns to one side it stays behind on the other");
        check(furthest > CALM * 1.2 && furthest <= FIGHTING + 1e-4, "it goes as far as in her clips of combat, and no further than in any clip of hers");
        check(after < 0.01, "and a second later it has come to rest");
        check(off_rule < 5e-4, "all four go together as in her own clips, whatever the clip of the dance itself says");
        check(jump < 0.1, "it does not jump");
    }
    check(run_on("dance.txt", "set OMP_NUM_THREADS=1&& ", "--chest Two", "lags-one-core") == 0, "one core does it too");
    struct result alone = carried("lags-one-core");
    check(same_dances(&alone, &r), "and gives the same bytes as all of them");
    free_result(&r); free_result(&alone);
}

/* Her body is turning as the section begins. */
static void where_a_section_begins(void)
{
    shakes_from = FIRST - 15;
    danced = shake;
    elbow_goes = NULL;
    write_all(ELDREDA, HER_CLIPS_ARE);
    shakes_from = SHAKES_FROM;
    check(run_on("dance.txt", "", "--chest Two", "begins") == 0 && run_on("dance.txt", "", "--chest --frames 30-749 Two", "begins-all") == 0, "a section begins while her body turns");
    struct result r = carried("begins"), all = carried("begins-all");
    double jump = 0, apart = 0, moves = 0;
    for (int f = FIRST; f <= LAST; f++) {
        struct place line = line_of(&r, 0, f, CHEST1);
        if (f < FIRST + 2) jump = max(jump, length_of(off(line, line_of(&r, 0, f - 1, CHEST1))));
        if (f >= FIRST + 15 && f < LAST - 15) { moves = max(moves, length_of(line)); apart = max(apart, length_of(off(line, line_of(&all, 0, f, CHEST1)))); }
    }
    printf("  goes over by %.4f in the first two frames; %.6f apart of %.4f\n", jump, apart, moves);
    check(jump < 0.02, "her chest goes over from how it is before the section, and does not jump");
    check(moves > 0.02 && apart < 1e-3, "and a few frames further in it goes as if the section had begun long before");
    free_result(&r); free_result(&all);
}

static const struct lies ACROSS_HER = { { -0.54, -0.65, 0.63 }, { 0.93, 0.36, 0.02 } }, AT_HER_SIDE = { { 0.35, -0.75, 0.56 }, { 0, -0.2, 0.98 } }, INTO_HER = { { -0.54, -0.65, 0.42 }, { 0.93, 0.36, 0.02 } }, DEEP_IN_HER = { { -0.54, -0.65, 0.35 }, { 0.93, 0.36, 0.02 } },
                         CUFF_AT_HER = { { -0.25, -0.65, 0.4 }, { 0.8, 0.6, 0 } }, BEFORE_HER_MIDDLE = { { -0.28, -0.6, 0.38 }, { 0.93, 0.36, 0.02 } };    /* where both wrists are less than 10 cm from one another */

static void it_gives_way(void)
{
    they_dance_so(ELDREDA, 0, ACROSS_HER, 300, 420, HER_CLIPS_ARE);
    double was = most_in(&as_it_was, 0, in_chest, SLEEVES);
    check(run_on("dance.txt", "", "--chest Two", "forearm") == 0, "a forearm lies across her chest");
    struct result r = carried("forearm");
    for (int outfit = 0; outfit < 2; outfit++) {
        double is = most_in(&r, outfit, in_chest, SLEEVES), alike = 0, turned = 0, other = 0, jump = 0, early = 0;
        struct place back_by = gone(&r, outfit, 360, CHEST1);
        for (int f = FIRST; f <= LAST; f++) {
            struct place first = gone(&r, outfit, f, CHEST1);
            for (int k = 1; k < 4; k++) alike = max(alike, length_of(off(gone(&r, outfit, f, CHEST1 + k), first)));
            jump = max(jump, length_of(off(first, gone(&r, outfit, f - 1, CHEST1))));
            turned = max(turned, length_of(line_of(&r, outfit, f, CHEST)));
            struct posed unmoved = pose(&as_it_was, ELDREDA, outfit, f);
            if (f < 360 && in_chest(&unmoved, SLEEVES) < 0 && in_chest(&unmoved, SLEEVES + 1) < 0) early = max(early, -first.z);
            other = max(other, max(length_of(gone(&r, outfit, f, CHEST1 + RIGHT)), length_of(line_of(&r, outfit, f, CHEST + RIGHT))));
        }
        if (failed) printf("  %.4f m deep before, %.4f now; set back %.4f %.4f %.4f, not alike by %.6f, turned %.4f, the other side %.5f, jump %.4f\n", was, is, back_by.x, back_by.y, back_by.z, alike, turned, other, jump);
        check(was > 0.012 && is < 0.0075, "her chest gives way until the forearm only touches it");
        check(back_by.z < -0.004 && length_of(back_by) <= 0.0201 && fabs(back_by.x) < 0.3 * -back_by.z, "it is set back, hardly sideways, and by 2 cm at most");
        check(alike < 1e-5 && turned < 1e-3, "as one piece, and without turning");
        check(other < 2e-3, "the other side stays where it is");
        check(jump < 0.004 && early > 1e-4, "it comes and goes smoothly, and begins a little before the arm is there");
    }
    check(same_but_for(&r, is_chest, FIRST, LAST), "the arm stays where it is, as the chest was enough");
    free_result(&r);

    they_dance_so(ELDREDA, 0, AT_HER_SIDE, 300, 420, HER_CLIPS_ARE);
    was = most_in(&as_it_was, 0, in_chest, UPPER_SLEEVE);
    check(run_on("dance.txt", "", "--chest Two", "upper-arm") == 0, "an upper arm is pressed against her chest");
    r = carried("upper-arm");
    double is = most_in(&r, 0, in_chest, UPPER_SLEEVE), most = 0, sideways = 0;
    for (int f = FIRST; f <= LAST; f++) { struct place line = line_of(&r, 0, f, CHEST); most = max(most, line.y); sideways = max(sideways, max(fabs(line.x), fabs(line.z))); }
    if (failed) printf("  %.4f m deep before, %.4f now; turned by %.4f, and %.5f about other lines\n", was, is, most, sideways);
    check(most > 0.03 && most <= 0.2619 && sideways < 1e-3, "the side turns inwards, by 15 degrees at most");
    check(is < was - 0.002, "and the arm is less deep in it");
    free_result(&r);
}

static int goes_out(int b) { return is_chest(b) || b == UPPER_ARM || b == HAND || b == TWIST || b == TWIST3; }
static void an_elbow_goes_out(void)
{
    more_text = "hold-hands 200-640\n";                     /* so the hand cannot come out, and the elbow has to do what it can */
    they_dance_so(ELDREDA, 0, INTO_HER, 300, 420, HER_CLIPS_ARE);
    more_text = "";
    double off_by = 0, turned = 0, jump = 0, furthest = 0, aside = 0;
    check(run_on("dance.txt", "", "--chest Two", "elbow") == 0, "a forearm is deeper in her chest than that can give way, and the hand is held");
    struct result r = carried("elbow"), arms;
    check(run_on("dance.txt", "", "Two", "elbow-arms") == 0, "the arms alone are cleared too");
    arms = carried("elbow-arms");
    double was = most_in(&arms, 0, in_chest, SLEEVES), is = most_in(&r, 0, in_chest, SLEEVES);
    for (int f = FIRST; f <= LAST; f++) {
        struct posed a = pose(&arms, ELDREDA, 0, f), b = pose(&r, ELDREDA, 0, f), before = pose(&r, ELDREDA, 0, f - 1), arm_before = pose(&arms, ELDREDA, 0, f - 1);
        off_by = max(off_by, length_of(off(a.at[HAND], b.at[HAND])));
        turned = max(turned, length_of((struct place){ 2 * (a.round[HAND].x - b.round[HAND].x), 2 * (a.round[HAND].y - b.round[HAND].y), 2 * (a.round[HAND].z - b.round[HAND].z) }));
        double out = length_of(off(a.at[FOREARM], b.at[FOREARM]));
        furthest = max(furthest, out);
        aside = max(aside, b.at[FOREARM].x - a.at[FOREARM].x);
        jump = max(jump, fabs(out - length_of(off(arm_before.at[FOREARM], before.at[FOREARM]))));
    }
    printf("  %.4f m deep before, %.4f now; the elbow goes by %.4f m, %.4f in one frame; the hand is %.6f m off and turned by %.6f\n", was, is, furthest, jump, off_by, turned);
    check(was > 0.025 && is < was - 0.005 && furthest > 0.01, "the elbow goes out, and the forearm with it");
    check(furthest > 0.018, "it goes on until that is all it can do, as how deep the arm is is found out anew each time it went further");
    check(aside < 1e-4, "away from her, and never towards her");
    check(off_by < 1e-4 && turned < 1e-3, "while the hand stays where and as it is");
    check(jump < furthest / 7, "and that without a jump: in no fewer than some 7 frames");
    check(same_but_for(&r, goes_out, FIRST, LAST), "nothing else changes");
    free_result(&r); free_result(&arms);
}

/* Deeper than chest and elbow can cure: the whole hand comes ahead until the arm rests on her. */
static int both_there(int who, int moonlit, int b, int f, struct turn *own)    /* the right arm does what the left one does, so that both fists are together before her */
{
    int way = lay_arm(who, moonlit, b, f, own);
    if (way || who != laid.who || (b != UPPER_ARM + RIGHT && b != FOREARM + RIGHT)) return way;
    laid.right = 1;
    way = lay_arm(who, 0, b, f, own);
    laid.right = 0;
    return way;
}
static int comes_ahead(int b) { return goes_out(b) || b == FOREARM || b == ELBOW; }
static void a_hand_comes_ahead(void)
{
    they_dance_so(ELDREDA, 0, DEEP_IN_HER, 300, 420, HER_CLIPS_ARE);
    double was = most_in(&as_it_was, 0, in_chest, SLEEVES);
    check(run_on("dance.txt", "", "--chest Two", "ahead") == 0 && strstr(said, "hands come out of her clothes"), "a forearm is deep in her chest, and it says that the hand comes out");
    struct result r = carried("ahead");
    for (int outfit = 0; outfit < 2; outfit++) {
        double is = most_in(&r, outfit, in_chest, SLEEVES), hand = most_in(&r, outfit, in_chest, SLEEVES + 1), turned = 0, jump = 0, least = 1, aside = 0, back_by = 0;
        for (int f = FIRST; f <= LAST; f++) {
            struct posed a = pose(&as_it_was, ELDREDA, outfit, f), b = pose(&r, ELDREDA, outfit, f), before = pose(&r, ELDREDA, outfit, f - 1), was_before = pose(&as_it_was, ELDREDA, outfit, f - 1);
            struct place goes = off(b.at[HAND], a.at[HAND]);
            turned = max(turned, length_of((struct place){ 2 * (a.round[HAND].x - b.round[HAND].x), 2 * (a.round[HAND].y - b.round[HAND].y), 2 * (a.round[HAND].z - b.round[HAND].z) }));
            jump = max(jump, length_of(off(goes, off(before.at[HAND], was_before.at[HAND]))));
            aside = max(aside, max(fabs(goes.x), -goes.y));
            back_by = max(back_by, length_of(gone(&r, outfit, f, CHEST1)));
            if (f >= 340 && f < 380) least = min(least, length_of(goes));
        }
        printf("  %.4f m deep before, %.4f now, the glove %.4f; the hand comes out by %.4f m or more, %.4f in one frame, %.4f aside or down; turned by %.5f; her chest is set back by %.4f\n", was, is, hand, least, jump, aside, turned, back_by);
        check(was > 0.02 && is < 0.0045 && hand < 0.0045, "it rests on her, and is no more than about 3 mm in her");
        check(least > 0.01 && aside < 0.004, "the hand comes ahead and up, never aside or down");
        check(turned < 2e-3, "and stays turned as it was");
        check(jump < 0.008, "it comes and goes without a jump");
        check(back_by <= 0.0201, "and her chest gives way by no more than 2 cm for it");
    }
    check(same_but_for(&r, comes_ahead, FIRST, LAST), "the other arm, which is away, and all else stays as it is");
    free_result(&r);

    laid.who = ELDREDA;
    laid.lies = BEFORE_HER_MIDDLE;
    danced = both_there;
    further_in_moonlit = 4;                                  /* so that one of them has to come further than the other by itself */
    write_all(ELDREDA, HER_CLIPS_ARE);
    further_in_moonlit = 1;
    check(run_on("dance.txt", "", "--chest Two", "together") == 0, "both hands are together before her chest");
    r = carried("together");
    check(run_on("dance.txt", "", "Two", "together-arms") == 0, "the arms alone are cleared too");
    struct result arms = carried("together-arms");
    double apart = 0, ahead = 0;
    for (int f = 340; f < 380; f++) {
        struct posed a = pose(&arms, ELDREDA, 0, f), b = pose(&r, ELDREDA, 0, f);
        apart = max(apart, length_of(off(off(b.at[HAND], b.at[HAND + RIGHT]), off(a.at[HAND], a.at[HAND + RIGHT]))));
        ahead = max(ahead, length_of(off(b.at[HAND], a.at[HAND])));
    }
    printf("  they come ahead by %.4f m, and %.5f from one another\n", ahead, apart);
    check(ahead > 0.005 && apart < 0.002, "they come ahead together, and stay as they were to one another");
    free_result(&r); free_result(&arms);
}

/* A chest that gives way when she is drawn: the arm comes out only as far as it is deeper than that and a side was set back for it before; and the bones of her chest stay. */
static double slides_by(const struct result *r)              /* m; the most that a side slides, in either outfit */
{
    double most = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = FIRST; f <= LAST; f++) for (int side = 0; side <= RIGHT; side += RIGHT) most = max(most, length_of(gone(r, outfit, f, CHEST1 + side)));
    return most;
}
static double turns_by(const struct result *r)               /* rad; the same of how it turns */
{
    double most = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = FIRST; f <= LAST; f++) for (int side = 0; side <= RIGHT; side += RIGHT) most = max(most, length_of(line_of(r, outfit, f, CHEST + side)));
    return most;
}
static double comes_out_by(const struct result *r, double *is)    /* m; the hand, where it does so least */
{
    double least = 1;
    for (int f = 340; f < 380; f++) { struct posed a = pose(&as_it_was, ELDREDA, 0, f), b = pose(r, ELDREDA, 0, f); least = min(least, length_of(off(b.at[HAND], a.at[HAND]))); }
    *is = most_in(r, 0, in_chest, SLEEVES);
    return least;
}
static void a_chest_gives(void)
{
    double is, is_by_20;
    they_dance_so(ELDREDA, 0, DEEP_IN_HER, 300, 420, HER_CLIPS_ARE);
    check(run_on("dance.txt", "", "--chest Two", "gives-0") == 0 && !strstr(said, "that her chest gives"), "a forearm is deep in a chest that does not give way");
    struct result r = carried("gives-0");
    const double by = comes_out_by(&r, &is);
    free_result(&r);
    they_dance_so(ELDREDA, 0, DEEP_IN_HER, 300, 420, "chest-gives 0.02\n" HER_CLIPS_ARE);
    check(run_on("dance.txt", "", "--chest Two", "gives-20") == 0 && strstr(said, "besides the 20 mm that her chest gives"), "in one that gives way by 2 cm, and it says so");
    r = carried("gives-20");
    const double by_20 = comes_out_by(&r, &is_by_20);
    free_result(&r);
    printf("  the hand comes out by %.4f m, and by %.4f if her chest gives; the forearm stays %.4f m deep, and %.4f\n", by, by_20, is, is_by_20);
    check(by_20 < by - 0.005 && is_by_20 > is + 0.005 && is_by_20 < 0.02 + 0.0201 + 0.0045, "the hand comes out by so much less, and the arm stays no deeper than her chest gives, was set back and may be pressed besides");
    double slides[2], turned[2];                             /* if her chest does not give way, and if it does, but by less than the arm asks */
    static const char *const GIVES[] = { HER_CLIPS_ARE, "chest-gives 0.004\n" HER_CLIPS_ARE };
    for (int gives = 0; gives < 2; gives++) {
        they_dance_so(ELDREDA, 0, ACROSS_HER, 300, 420, GIVES[gives]);
        check(run_on("dance.txt", "", "--chest Two", "bones") == 0, "a forearm lies across her chest again");
        r = carried("bones");
        slides[gives] = slides_by(&r);
        free_result(&r);
        they_dance_so(ELDREDA, 0, AT_HER_SIDE, 300, 420, GIVES[gives]);
        check(run_on("dance.txt", "", "--chest Two", "bones") == 0, "and an upper arm against it");
        r = carried("bones");
        turned[gives] = turns_by(&r);
        free_result(&r);
    }
    printf("  a side slides by %.4f m and turns by %.4f rad, and by %.4f and %.4f if her chest gives\n", slides[0], turned[0], slides[1], turned[1]);
    check(slides[0] > 0.004 && slides[1] < 0.002, "her chest gives way as she is drawn, so its bones do not slide as well");
    check(turned[0] > 0.02 && turned[1] < 0.005, "nor do they turn");
    write_all(ELDREDA, "chest-gives 0.07\n" HER_CLIPS_ARE);
    check(run_on("dance.txt", "", "--chest Two", "refused") && strstr(said, "up to 0.06"), "no chest gives way by 7 cm");
    write_all(ELDREDA, "chest-gives 0.02\nchest-gives 0.03\n" HER_CLIPS_ARE);
    check(run_on("dance.txt", "", "--chest Two", "refused") && strstr(said, "already"), "and it is said only once");
}

/* The dance beyond the section has the arm in her, so the section's last frames have to go over into that. */
static void it_says_where_one_is_still_in_her(void)
{
    they_dance_so(ELDREDA, 0, DEEP_IN_HER, 300, 640, HER_CLIPS_ARE);
    check(run_on("dance.txt", "", "--chest Two", "ends") == 0 && strstr(said, "STILL IN HER: Eldreda, default outfit") && strstr(said, "to 509: there it goes over into the dance beyond the section") && !strstr(said, "is held there"), "an arm is still in her as the section ends, and it says so");
    struct result r = carried("ends");
    double jump = 0;
    for (int f = LAST - 30; f <= LAST + 1; f++) {
        struct posed b = pose(&r, ELDREDA, 0, f), before = pose(&r, ELDREDA, 0, f - 1);
        jump = max(jump, length_of(off(b.at[HAND], before.at[HAND])));
    }
    printf("  the hand goes by up to %.4f m in one frame as the section ends\n", jump);
    check(jump < 0.01, "and the hand does not jump there");
    free_result(&r);
    check(run_on("dance.txt", "", "--chest --frames 270-700 Two", "goes-on") == 0 && !strstr(said, "STILL IN HER"), "with the frames beyond it is out of her all the time, and nothing is said");
}

/* A hand that lies on her hip or cheek stays there, however deep the arm is, and no more frames would cure that. */
static void a_hand_that_is_held_stays(void)
{
    they_dance_so(ELDREDA, 0, DEEP_IN_HER, 300, 640, HER_CLIPS_ARE "reach 250-620 left cheek\n");
    check(run_on("dance.txt", "", "Two", "held-arms") == 0 && run_on("dance.txt", "", "--chest Two", "held") == 0, "a hand is held where the forearm is deep in her chest");
    struct result arms = carried("held-arms"), r = carried("held");
    double off_by = 0;
    for (int f = FIRST; f <= LAST; f++) { struct posed a = pose(&arms, ELDREDA, 0, f), b = pose(&r, ELDREDA, 0, f); off_by = max(off_by, length_of(off(a.at[HAND], b.at[HAND]))); }
    printf("  the held hand is %.6f m off\n", off_by);
    check(off_by < 1e-4, "the hand is not pulled off what it touches");
    check(strstr(said, "STILL IN HER: Eldreda, default outfit") && strstr(said, "to 509: the hand is held there") && !strstr(said, "could go further"), "it says that this is why the arm is still in her, and promises nothing");
    const char *deep = strstr(said, "Eldreda, default outfit: a forearm");
    check(deep && (deep = strstr(deep, "and is ")) != NULL && atof(deep + 7) > 20 && !strstr(said, "but for where the section"), "and that arm counts in how deep one is now");
    free_result(&r); free_result(&arms);
}

/* A cuff that stands out from the arm is not to be in her either, though it hangs on a bone of its own. */
static void a_cuff_too(void)
{
    double was = 0, is = 0;
    shape_cuff(CUFF_STANDS_OUT);
    they_dance_so(ELDREDA, 0, CUFF_AT_HER, 300, 420, HER_CLIPS_ARE);
    shape_cuff(CUFF_IN_SLEEVE);
    check(run_on("dance.txt", "", "--chest Two", "cuff") == 0, "a cuff stands out from her arm");
    struct result r = carried("cuff");
    shape_cuff(CUFF_STANDS_OUT);
    was = most_in(&as_it_was, 0, in_chest, CUFF);
    is = most_in(&r, 0, in_chest, CUFF);
    shape_cuff(CUFF_IN_SLEEVE);
    printf("  %.4f m deep before, %.4f now\n", was, is);
    check(was > 0.02 && is < 0.0045, "it comes out of her with the arm");
    free_result(&r);
}

/* Who has no line "clips" has no chest that gives way: only the arm keeps clear. */
static void only_her_arm(void)
{
    of_her[ELDREDA] = HER_CLIPS_ARE;                         /* the command needs one who has that line */
    they_dance_so(LINDVERNE, 0, DEEP_IN_HER, 300, 420, "");
    of_her[ELDREDA] = "";
    double was = 0, is = 0;
    check(run_on("dance.txt", "", "--chest Two", "only-arm") == 0 && !strstr(said, "Lindverne's chest"), "who has no line \"clips\" has a forearm deep in her clothes");
    struct result r = carried("only-arm");
    int chest_stays = 1;
    for (int f = FIRST; f <= LAST; f++) {
        struct posed a = pose(&as_it_was, LINDVERNE, 0, f), b = pose(&r, LINDVERNE, 0, f);
        if (f >= 340 && f < 380) { was = max(was, in_chest(&a, SLEEVES)); is = max(is, in_chest(&b, SLEEVES)); }
    }
    for (int outfit = 0; outfit < 2; outfit++) for (int k = CHEST; k <= CHEST4; k++) for (int side = 0; side <= RIGHT; side += RIGHT) for (uint32_t moves = 0; moves < 2; moves++) for (int f = 0; f < FRAMES; f++) {
        const float *a = track_at(&as_it_was.dances[LINDVERNE][outfit], moves, k + side, f), *b = track_at(&r.dances[LINDVERNE][outfit], moves, k + side, f);
        if (!a != !b || (a && memcmp(a, b, (moves ? 4 : 3) * sizeof *a))) chest_stays = 0;
    }
    printf("  %.4f m deep before, %.4f now\n", was, is);
    check(chest_stays, "no bone of her chest moves otherwise, bit by bit");
    check(was > 0.02 && is < 0.0045, "and it is the arm that comes out");
    free_result(&r);
}

static void what_is_refused(void)
{
    write_all(ELDREDA, "");
    check(run_on("dance.txt", "", "--chest Two", "refused") && strstr(said, "no line \"clips\"") && !read_bytes("out\\refused", "dance.txt").at, "without a line \"clips\" it is refused, and nothing is written");
    write_all(ELDREDA, "clips Eldreda.Moonlit.clips\noutfit-clips Eldreda.clips\n");
    check(run_on("dance.txt", "", "--chest Two", "refused") && strstr(said, "it is an outfit's file"), "so is an outfit's file for her default outfit");
    write_all(ELDREDA, "clips Eldreda.clips\noutfit-clips Eldreda.clips\n");
    check(run_on("dance.txt", "", "--chest Two", "refused") && strstr(said, "was not made together"), "and one that does not go with the other");
    write_all(ELDREDA, "clips Eldreda.clips\n");
    check(run_on("dance.txt", "", "--chest Two", "refused") && strstr(said, "Eldreda has no line \"outfit-clips\""), "and clips for one outfit only");
}

int main(void)
{
    hang_clothes();
    shape_her();
    make_all();
    write_clips();
    it_lags_behind();
    once_only();
    where_a_section_begins();
    it_gives_way();
    an_elbow_goes_out();
    a_hand_comes_ahead();
    a_chest_gives();
    it_says_where_one_is_still_in_her();
    a_hand_that_is_held_stays();
    a_cuff_too();
    only_her_arm();
    what_is_refused();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
