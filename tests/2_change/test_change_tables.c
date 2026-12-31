/* test_change_tables.c: has arms, feet and a head go frame by frame as a table says, and a fingertip stay on one spot of her face, and looks from outside whether they do; and has tables refused that are none.
 * In:     build/tools/change.exe, and made-up dancers with a thumb, an index and a little finger on each hand
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_tables"
#define MORE_BONES THUMB_L, THUMB_L1, INDEX_L, INDEX_L1, LITTLE_L, LITTLE_L1, THUMB_R, THUMB_R1, INDEX_R, INDEX_R1, LITTLE_R, LITTLE_R1,
#define FINGER_BONES(s, x, hand, thumb) \
    { "Bip001 " s " Finger0", hand, { x 0.576, 1.070, 0.030 }, AS_AN_ARM }, { "Bip001 " s " Finger01", thumb, { x 0.596, 1.056, 0.050 }, AS_AN_ARM }, \
    { "Bip001 " s " Finger1", hand, { x 0.632, 1.026, 0.020 }, AS_AN_ARM }, { "Bip001 " s " Finger11", thumb + 2, { x 0.664, 1.002, 0.020 }, AS_AN_ARM }, \
    { "Bip001 " s " Finger4", hand, { x 0.632, 1.026, -0.030 }, AS_AN_ARM }, { "Bip001 " s " Finger41", thumb + 4, { x 0.656, 1.008, -0.030 }, AS_AN_ARM }
#define MORE_BUILT FINGER_BONES("L", -, HAND, THUMB_L), FINGER_BONES("R", +, HAND + RIGHT, THUMB_R)
#include "made_up_moves.h"

static const double CLOSE_BY = 0.0005, TURNS = 0.1;                       /* m and degrees, by which it may be off */
enum { COMES = 300, WHOLE = 330, GOES = 440, ENDS = 470 };            /* the frames of the changes here */

static void write_table(const char *name, int from, int until, int every, int numbers, void (*row)(int f, double *is))
{
    static char text[1 << 17];
    double is[16] = { 0 };
    size_t at = 0;
    for (int f = from; f <= until; f += every) {
        row(f, is);
        at += sprintf_s(text + at, sizeof text - at, "%d", f);
        for (int i = 0; i < numbers; i++) at += sprintf_s(text + at, sizeof text - at, " %.6f", is[i]);
        at += sprintf_s(text + at, sizeof text - at, "\n");
    }
    char path[MAX_PATH];
    sprintf_s(path, sizeof path, HERE_NARROW "\\%s", name);
    FILE *file = fopen(path, "wb");
    fwrite(text, 1, at, file);
    fclose(file);
}
static double swell(int f) { return f <= COMES || f >= ENDS ? 0 : pow(sin(PI * (f - COMES) / (ENDS - COMES)), 2); }    /* from 0 up to 1 and back */

/* ---- Feet and hips ---- */

static const double GOES_BY[9] = { 0.02, -0.01, 0.015, 0.03, 0.02, -0.02, -0.025, 0.01, 0.03 };    /* m; hips, left foot, right foot */
static void feet_row(int f, double *is) { for (int i = 0; i < 9; i++) is[i] = GOES_BY[i] * swell(f); }
static void feet_go_by_a_table(void)
{
    write_table("feet.txt", COMES + 1, ENDS - 1, 1, 9, feet_row);
    struct result r = changed("change 300-470 Eldreda body footwork feet.txt\n", "feet");
    static const int BONES_OF[3] = { ALL, FOOT, FOOT + RIGHT };
    double most = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = COMES; f <= ENDS; f += 5) for (int k = 0; k < 3; k++) {
        const struct place asked = by((struct place){ GOES_BY[3 * k], GOES_BY[3 * k + 1], GOES_BY[3 * k + 2] }, swell(f));
        most = fmax(most, length_of(off(moved_by(&r, ELDREDA, outfit, f, BONES_OF[k]), asked)));
    }
    if (most > 0.002) printf("  up to %.4f m from where the table has them\n", most);
    check(most <= 0.002, "hips and both feet are elsewhere by just what the table says, in every frame");
    check(only_there(&r, ELDREDA, COMES, ENDS) && body_is_sound(&r, ELDREDA) && same_file(&r, &as_it_was, LINDVERNE), "and nothing else is touched or jumps");
    free_result(&r);
}

/* ---- A head that tilts ---- */

static void tilt_row(int f, double *is) { is[0] = 14 * sin(0.05 * f); }
static void a_head_tilts_by_a_table(void)
{
    write_table("tilts.txt", COMES, ENDS, 1, 1, tilt_row);
    struct result r = changed("change 300-470 Eldreda head turn tilts tilts.txt comes 20 goes 20\n", "tilts");
    double most = 0, aside = 0;
    for (int f = WHOLE; f <= GOES; f += 5) {
        double asked;
        tilt_row(f, &asked);
        const struct posed is = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f);
        const struct turn t = then(is.round[HEAD], undone(was.round[HEAD]));
        most = fmax(most, fabs(2 * atan2(t.w < 0 ? -t.z : t.z, fabs(t.w)) * 180 / PI - asked));
        aside = fmax(aside, 2 * atan2(hypot(t.x, t.y), fabs(t.w)) * 180 / PI);
    }
    if (most > TURNS || aside > TURNS) printf("  %.2f degrees from the table, and %.2f to another side\n", most, aside);
    check(most <= TURNS && aside <= TURNS, "her head is tilted about the way to the audience, by as many degrees as the table has in each frame");
    nothing_else_of(&r, ELDREDA, COMES, ENDS, "a head tilts, and nothing else is touched or jumps");
    free_result(&r);
}

/* ---- An arm that goes through what a table says ---- */

static struct place one_way(double yaw_of, double up) { return (struct place){ cos(up) * sin(yaw_of), sin(up), cos(up) * cos(yaw_of) }; }
static void arm_ways(double f, struct place *w)                       /* upper arm, forearm, fingers, back of the hand */
{
    const double a = 0.25 * sin(0.03 * f);
    w[0] = one_way(-0.7 + a, -0.6);
    w[1] = one_way(-0.2 + a, 0.5);
    w[2] = one_way(-0.1 + a, 0.7);
    w[3] = one_long(square_to(w[2], (struct place){ 1, 0, 0.3 }));
}
static void arm_row(int f, double *is)
{
    struct place w[4];
    arm_ways(f, w);
    for (int k = 0; k < 4; k++) { is[3 * k] = w[k].x; is[3 * k + 1] = w[k].y; is[3 * k + 2] = w[k].z; }
}
static struct place middle_of(const struct posed *p, int a, int b) { return by(sum(p->at[a], p->at[b]), 0.5); }
static void an_arm_goes_through_a_table(void)
{
    write_table("arm.txt", COMES, ENDS, 2, 12, arm_row);
    struct result r = changed("change 300-470 Eldreda left-arm through arm.txt comes 24 goes 24\n", "through");
    static const char *const WHAT[4] = { "upper arm", "forearm", "fingers", "back of the hand" };
    double most[4] = { 0 };
    for (int outfit = 0; outfit < 2; outfit++) for (int f = WHOLE; f <= GOES; f++) {      /* the frames between two rows too */
        const struct posed p = at_frame(&r, ELDREDA, outfit, f);
        struct place asked[4], is[4] = { off(p.at[FOREARM], p.at[UPPER_ARM]), off(p.at[HAND], p.at[FOREARM]), off(middle_of(&p, INDEX_L, LITTLE_L), p.at[HAND]) };
        is[3] = square_to(off(p.at[LITTLE_L], p.at[HAND]), off(p.at[INDEX_L], p.at[HAND]));
        arm_ways(f, asked);
        for (int k = 0; k < 4; k++) most[k] = fmax(most[k], degrees_between(is[k], asked[k]));
    }
    for (int k = 0; k < 4; k++) {
        const double may = k < 2 ? 2.5 : 0.5;                         /* the shoulder goes along with an arm, and so the arm starts from a little elsewhere */
        if (most[k] > may) printf("  %s: %.2f degrees off\n", WHAT[k], most[k]);
        check(most[k] <= may, WHAT[k]);
    }
    nothing_else_of(&r, ELDREDA, COMES, ENDS, "one arm goes as the table says, and nothing else is touched or jumps");
    free_result(&r);
}

/* ---- A fingertip on her face ---- */

static struct place in_head(const struct posed *p, struct place at) { return turned_by(undone(p->round[HEAD]), off(at, p->at[HEAD])); }
static struct place tip_of(const struct posed *p, int right)          /* the last joint is 0.8 as long as the one before it */
{
    const int last = right ? INDEX_R1 : INDEX_L1, first = right ? INDEX_R : INDEX_L;
    return sum(p->at[last], turned_by(p->round[last], (struct place){ -0.8 * length_of(off(p->at[last], p->at[first])), 0, 0 }));
}
/* So far before her face that no elbow has to bend further than joints.c lets it. */
static void a_fingertip_stays_on_her_cheek(void)
{
    static const char LINES[] = "change 300-470 Eldreda left-arm poke -0.05 0.06 0.2 index 0.5 0.3 -0.8 thumb -0.3 0.9 0.1 elbow -0.8 -0.6 0.2 comes 50 goes 50\n"
                                "change 300-470 Eldreda right-arm poke 0.05 0.06 0.2 index -0.5 0.3 -0.8 thumb 0.3 0.9 0.1 elbow 0.8 -0.6 0.2 comes 50 goes 50\n";
    struct result r = changed(LINES, "poke");
    double off_spot = 0, shakes = 0, moves = 0, unlike = 0;
    struct posed before = { 0 };
    for (int f = COMES + 50; f <= ENDS - 50; f++) {
        const struct posed p = at_frame(&r, ELDREDA, 0, f);
        const struct place left = in_head(&p, tip_of(&p, 0)), right = in_head(&p, tip_of(&p, 1));
        off_spot = fmax(off_spot, fmax(length_of(off(left, (struct place){ -0.05, 0.06, 0.2 })), length_of(off(right, (struct place){ 0.05, 0.06, 0.2 }))));
        unlike = fmax(unlike, length_of(off(left, (struct place){ -right.x, right.y, right.z })));
        if (f > COMES + 50) { shakes = fmax(shakes, length_of(off(in_head(&p, p.at[HAND]), in_head(&before, before.at[HAND])))); moves = fmax(moves, length_of(off(p.at[HEAD], before.at[HEAD]))); }
        before = p;
    }
    if (off_spot > CLOSE_BY || shakes > CLOSE_BY || unlike > CLOSE_BY) printf("  %.5f m off its spot, the wrist goes by %.5f m a frame against her head, and left and right differ by %.5f m\n", off_spot, shakes, unlike);
    check(off_spot <= CLOSE_BY, "each fingertip is on its spot of her face in every frame of the hold");
    check(shakes <= CLOSE_BY && moves > 0.0005, "and the whole hand goes with her head as one piece, while she moves");
    check(unlike <= CLOSE_BY, "left and right are each other's mirror");
    nothing_else_of(&r, ELDREDA, COMES, ENDS, "both arms go to her face, and nothing else is touched or jumps");
    free_result(&r);
}

/* ---- What is refused ---- */

static void write_text_file(const char *name, const char *text)
{
    char path[MAX_PATH];
    sprintf_s(path, sizeof path, HERE_NARROW "\\%s", name);
    FILE *file = fopen(path, "wb");
    fwrite(text, 1, strlen(text), file);
    fclose(file);
}
static void what_is_no_table_is_refused(void)
{
    static const char LINE[] = "change 300-470 Eldreda head turn tilts bad.txt comes 20 goes 20\n";
    check(refused("change 300-470 Eldreda head turn tilts nowhere.txt\n", "there is no table nowhere.txt"), "a table that is not there is refused, by its name");
    static const struct { const char *rows, *because; } BAD[] = {
        { "300 1\n", "two rows at least" }, { "300 1\n301 2 3\n", "wrong in its line 2" }, { "300 1\n301\n", "wrong in its line 2" }, { "300 1\n302 1\n301 1\n", "wrong in its line 3" }, { "300 1\n301 much\n", "wrong in its line 2" },
    };
    for (int i = 0; i < _countof(BAD); i++) { write_text_file("bad.txt", BAD[i].rows); check(refused(LINE, BAD[i].because), BAD[i].because); }
    check(refused("change 300-470 Eldreda arms through arm.txt\n", "through needs one arm"), "through is for one arm");
    check(refused("change 300-470 Eldreda left-arm poke 0 0 0 index 0 0 1\n", "poke needs one arm"), "poke asks for all of its numbers");
    check(refused("change 300-470 Eldreda left-leg footwork feet.txt\n", "footwork needs body"), "footwork is for hips and both legs");
}

/* Fingers that hold still: any that swung in time with the arm would be taken for small bones that follow it. */
static int fingers_hold(int who, int moonlit, int b, int at, struct turn *own)
{
    if (b < THUMB_L || b > LITTLE_R1) return they_move(who, moonlit, b, at, own);
    *own = built[b].turn;
    return MOVES;
}

int main(void)
{
    hips_go = hips_are;
    danced = fingers_hold;
    elbow_goes = elbow_bone_goes;
    make_all();
    as_it_was = read_result("movement", "6_characters_and_dance");
    feet_go_by_a_table();
    a_head_tilts_by_a_table();
    an_arm_goes_through_a_table();
    a_fingertip_stays_on_her_cheek();
    what_is_no_table_is_refused();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
