/* test_change_hands.c: has hands bend at the wrist, and look and point where somebody wants while their arms go on, and looks from outside whether they do, how far they go, and whether the arm stays.
 * In:     build/tools/change.exe, and made-up dancers whose hands also twist, with a small bone near the wrist that goes half of that twist, and one on the left hand that turns by half of what the elbow bends
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_hands"
#define MORE_BONES ON_HAND,
#define MORE_BUILT { "Skn_L_Finesse", HAND, { -0.56, 1.08, 0 }, AS_AN_ARM }
#include "made_up_moves.h"

static const double HALF = 0.5;                                       /* of the hand's twist, and of how far the elbow is bent: the small bones' */
static double elbow_of(int who, int f) { return elbow_is(who, f) + (who == ELDREDA ? 8 * sin(0.11 * f) : 0); }    /* degrees; hers does not only swing in time with her upper arm, or nobody could learn which of the two a small bone goes with */
static int hands_twist(int who, int moonlit, int b, int at, struct turn *own)
{
    const int right = b >= OF_LEFT && b < SKIRT, of = right ? b - RIGHT : b, f = at + BEGINS;
    const double twist = 30 * sin(0.04 * f);
    if (b == ON_HAND) { *own = then(built[b].turn, round_about((struct place){ 0, 0, 1 }, HALF * elbow_of(who, f))); return MOVES; }
    if (of == FOREARM) { *own = then(built[b].turn, round_about((struct place){ 0, 0, 1 }, elbow_of(who, f))); return MOVES; }
    if (of != HAND && of != TWIST3) return they_move(who, moonlit, b, at, own);
    *own = then(built[b].turn, round_about((struct place){ 1, 0, 0 }, of == HAND ? twist : HALF * twist));
    if (of == HAND) *own = then(*own, round_about((struct place){ 0, 0, 1 }, 5 * sin(0.05 * f)));
    return MOVES;
}

/* Fingers lie along the x of a hand, away from it, and its palm looks along y. */
static struct place fingers_to(const struct posed *p, int right) { return turned_by(p->round[HAND + right * RIGHT], (struct place){ -1, 0, 0 }); }
static struct place palm_to(const struct posed *p, int right) { return turned_by(p->round[HAND + right * RIGHT], (struct place){ 0, 1, 0 }); }
static struct place arm_to(const struct posed *p, int right) { return turned_by(p->round[FOREARM + right * RIGHT], (struct place){ -1, 0, 0 }); }
static double apart(struct turn a, struct turn b) { return turned_apart(&(float[4]){ (float)a.x, (float)a.y, (float)a.z, (float)a.w }[0], &(float[4]){ (float)b.x, (float)b.y, (float)b.z, (float)b.w }[0]); }

static int arm_stays(const struct result *r, int who)
{
    static const int ARM[] = { CLAVICLE, UPPER_ARM, FOREARM, FINGER, KNUCKLE, ELBOW };
    for (int outfit = 0; outfit < 2; outfit++) for (int f = FROM; f <= TO; f += 5) {
        struct posed is = at_frame(r, who, outfit, f), was = at_frame(&as_it_was, who, outfit, f);
        for (int right = 0; right < 2; right++) {
            for (int k = 0; k < _countof(ARM); k++) if (apart(is.own[ARM[k] + right * RIGHT], was.own[ARM[k] + right * RIGHT]) > 0.01) { printf("  frame %d: %s has turned\n", f, built[ARM[k] + right * RIGHT].name); return 0; }
            if (length_of(off(is.at[HAND + right * RIGHT], was.at[HAND + right * RIGHT])) > 0.0001) { printf("  frame %d: a hand is elsewhere\n", f); return 0; }
        }
    }
    return 1;
}

static void hands_bend_back(void)
{
    struct result r = changed("change 290-480 Eldreda hands bend back 60\n", "back");
    double most = 0, to_palm = -1;
    for (int outfit = 0; outfit < 2; outfit++) for (int right = 0; right < 2; right++) for (int f = 310; f <= 460; f += 10) {
        struct posed p = at_frame(&r, ELDREDA, outfit, f);
        most = fmax(most, fabs(degrees_between(fingers_to(&p, right), arm_to(&p, right)) - 60));
        to_palm = fmax(to_palm, times_each(palm_to(&p, right), arm_to(&p, right)) > 0 ? -1 : 1);
    }
    if (most > 0.1) printf("  %.2f degrees from it\n", most);
    check(most <= 0.1, "both hands are bent by 60 degrees against their forearms, whatever they did before");
    check(to_palm < 0, "and back, so that the palm is pushed out ahead");
    check(arm_stays(&r, ELDREDA), "while arms and fingers go on as they did");
    nothing_else_of(&r, ELDREDA, 290, 480, "hands bend, and nothing else is touched or jumps");
    free_result(&r);
}

static void a_hand_goes_no_further_than_it_can(void)
{
    struct result r = changed("change 290-480 Eldreda left-hand bend back 110\n", "too-far");
    double most = 0;
    for (int f = 310; f <= 460; f += 10) { struct posed p = at_frame(&r, ELDREDA, 0, f); most = fmax(most, degrees_between(fingers_to(&p, 0), arm_to(&p, 0))); }
    if (most > 88 || most < 80) printf("  bent by %.1f degrees\n", most);
    check(most <= 88 && most >= 80, "a wrist bends back by about a right angle, and no further");
    check(strstr(said, "her left wrist is held") != NULL, "and that is said");
    free_result(&r);
    check(refused("change 290-480 Eldreda left-hand bend thumb 100\n", "than it can"), "what no wrist comes near to is refused");
}

/* How far a hand is turned from one whose palm looks there and whose fingers point there, degrees. Both ways: square to each other, in the room. */
static double turned_from(const struct posed *p, int right, struct place palm, struct place fingers)
{
    const struct place x = by(one_long(fingers), -1), y = one_long(palm);
    return apart(p->round[HAND + right * RIGHT], to_axes(x, y, square_to(x, y)));
}

/* Where the wrist can go is known from they_move, by which her arm goes: over these frames the forearm lies between (-0.46, -0.13, 0.88) and (-0.12, -0.02, 0.99), and in the room and against it the hand then has to be
 *     palm to the right and down, fingers ahead        2 to 45 degrees back, 19 to the thumb to 16 to the little finger, twisted by -33 to 16
 *     palm to the floor, fingers right and ahead       2 to the palm to 42 back, 14 to 40 to the little finger, twisted by -78 to -46
 * and a wrist can go 85 back, 80 to the palm, 30 to the thumb, 45 to the little finger, and twist by 95. */
static void a_palm_looks_where_it_is_told(void)
{
    static const struct { const char *line, *into; struct place palm, fingers; } CAN[] = {
        { "change 290-480 Dracaene left-hand palm right+down fingers front\n", "palm", { -1, -1, 0 }, { 0, 0, 1 } },
        { "change 290-480 Dracaene left-hand palm down fingers right+front\n", "palm-to-floor", { 0, -1, 0 }, { -1, 0, 1 } },
    };
    for (int k = 0; k < _countof(CAN); k++) {
        struct result r = changed(CAN[k].line, CAN[k].into);
        double most = 0, arm = 0;
        struct posed first = at_frame(&r, DRACAENE, 0, 310);
        for (int outfit = 0; outfit < 2; outfit++) for (int f = 310; f <= 460; f += 5) {
            struct posed p = at_frame(&r, DRACAENE, outfit, f);
            most = fmax(most, turned_from(&p, 0, CAN[k].palm, CAN[k].fingers));
            arm = fmax(arm, degrees_between(arm_to(&p, 0), arm_to(&first, 0)));
        }
        if (most > 0.1 || arm < 15) printf("  %.2f degrees from it, while the forearm goes by %.0f\n", most, arm);
        check(most <= 0.1 && arm >= 15, "palm and fingers look where they are told in the room, while the arm goes on moving");
        check(!strstr(said, "is held"), "and nothing is said of a wrist that is held");
        check(arm_stays(&r, DRACAENE), "and the arm goes as before");
        nothing_else_of(&r, DRACAENE, 290, 480, "a palm is held, and nothing else is touched or jumps");
        free_result(&r);
    }
}

/* For a palm that looks straight back, with fingers to the right and a little down, this wrist would have to bend by 86.4 degrees to the palm at frame 449: 6.4 more than the 80 that it can. */
static void a_palm_that_cannot_get_there_stays_at_the_limit(void)
{
    static const double CAN = 80, NEEDS = 86.4;
    struct result r = changed("change 290-480 Dracaene left-hand palm back fingers right+right+down\n", "palm-out-of-reach");
    double lacks = 0, bent = 0, says = 0;
    for (int f = 310; f <= 460; f++) {
        struct posed p = at_frame(&r, DRACAENE, 0, f);
        lacks = fmax(lacks, turned_from(&p, 0, (struct place){ 0, 0, -1 }, (struct place){ -2, -1, 0 }));
        bent = fmax(bent, degrees_between(fingers_to(&p, 0), arm_to(&p, 0)));
    }
    const char *at = strstr(said, "her left wrist is held, as it would bend by ");
    if (at) sscanf(at, "her left wrist is held, as it would bend by %lf", &says);
    if (fabs(lacks - (NEEDS - CAN)) > 0.2 || fabs(says - lacks) > 0.5 || fabs(bent - CAN) > 1) printf("  %.2f degrees from it, bent by %.1f, and it says %.0f\n", lacks, bent, says);
    check(fabs(lacks - (NEEDS - CAN)) <= 0.2, "a palm that no wrist gets there falls short by as much as the arm's own way asks for");
    check(fabs(bent - CAN) <= 1, "as the wrist stays at its limit");
    check(fabs(says - lacks) <= 0.5, "and by how many degrees is said, to the nearest one");
    nothing_else_of(&r, DRACAENE, 290, 480, "a wrist is held, and nothing else is touched or jumps");
    free_result(&r);
}

static void a_twist_is_shared_along_the_forearm(void)
{
    struct result r = changed("change 290-480 Lindverne hands turn 40 in\n", "twist");
    double most = 0, wrist_bone = 0, against = -1;
    for (int right = 0; right < 2; right++) for (int f = 310; f <= 460; f += 10) {
        struct posed is = at_frame(&r, LINDVERNE, 0, f), was = at_frame(&as_it_was, LINDVERNE, 0, f);
        const int hand = HAND + right * RIGHT, near_wrist = TWIST3 + right * RIGHT;
        most = fmax(most, fabs(apart(is.own[hand], was.own[hand]) - 40));
        wrist_bone = fmax(wrist_bone, fabs(apart(is.own[near_wrist], was.own[near_wrist]) - 40 * HALF));
        against = fmax(against, (right ? 1 : -1) * times_each(turned_by(then(is.own[hand], undone(was.own[hand])), (struct place){ 0, 1, 0 }), (struct place){ 0, 0, 1 }));
    }
    if (most > 0.1 || wrist_bone > 2.5) printf("  the hand is %.2f degrees from it, the small bone %.2f\n", most, wrist_bone);
    check(most <= 0.1 && against < 0, "both hands turn 40 degrees further in, each the other's mirror picture");
    check(wrist_bone <= 2.5, "the small bone near the wrist takes half of it, as it does in her dance");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 290-480 Eldreda left-hand place up 0.05\n", "say left-arm"), "a hand is where its arm has it");
    check(refused("change 290-480 Eldreda arms bend back 50\n", "bend needs") && refused("change 290-480 Eldreda hands bend up 50\n", "bend needs") && refused("change 290-480 Eldreda hands bend back 50 palm 20\n", "bend needs"), "what a hand is bent by has words of its own");
    check(refused("change 290-480 Eldreda hands palm up\n", "palm needs") && refused("change 290-480 Eldreda hands palm up fingers there\n", "palm needs"), "a palm needs where it looks and where the fingers point");
    check(refused("change 290-480 Eldreda hands palm up fingers down\n", "fingers cannot point"), "fingers lie square to where the palm looks");
}

static void small_bones_of_a_hand_go_with_its_arm(void)
{
    static const double NEAR_IT = 3;                                  /* degrees; how it goes is learned from the dance, in which the arm does not go every way. One that stayed behind would be 13 off */
    struct result r = changed("change 290-480 Eldreda left-arm place up 0.03\n", "arm");
    double most = 0, bent = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = 310; f <= 460; f += 10) {
        struct posed is = at_frame(&r, ELDREDA, outfit, f), was = at_frame(&as_it_was, ELDREDA, outfit, f);
        const struct turn to = then(built[ON_HAND].turn, round_about((struct place){ 0, 0, 1 }, HALF * elbow_bends(&is, 0)));
        most = fmax(most, apart(is.own[ON_HAND], to));
        bent = fmax(bent, fabs(elbow_bends(&is, 0) - elbow_bends(&was, 0)));
    }
    if (most > NEAR_IT || bent < 20) printf("  %.2f degrees from half of the elbow, which is bent by up to %.0f more or less\n", most, bent);
    check(most <= NEAR_IT && bent >= 20, "a small bone that hangs on the hand goes with the elbow as in the rest of the dance, when a line moves the arm");
    free_result(&r);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    danced = hands_twist;
    make_all();
    free_result(&as_it_was);
    as_it_was = read_result("movement", "6_characters_and_dance");
    hands_bend_back();
    a_hand_goes_no_further_than_it_can();
    a_palm_looks_where_it_is_told();
    a_palm_that_cannot_get_there_stays_at_the_limit();
    a_twist_is_shared_along_the_forearm();
    small_bones_of_a_hand_go_with_its_arm();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
