/* test_change_hands.c: has hands bend at the wrist, and look and point where somebody wants while their arms go on, and looks from outside whether they do, how far they go, and whether the arm stays.
 * In:     build/change.exe, and made-up dancers whose hands also twist, with a small bone near the wrist that goes half of that twist
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_hands"
#include "made_up_moves.h"

static const double HALF = 0.5;                                       /* of the hand's twist, the small bone's */
static int hands_twist(int who, int moonlit, int b, int at, struct turn *own)
{
    const int right = b >= OF_LEFT && b < SKIRT, of = right ? b - RIGHT : b, f = at + BEGINS;
    const double twist = 30 * sin(0.04 * f);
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

static void a_palm_looks_where_it_is_told(void)
{
    struct result r = changed("change 290-480 Dracaene left-hand palm back fingers right+right+down\n", "palm");
    double most = 0, arm = 0;
    struct posed first = at_frame(&r, DRACAENE, 0, 310);
    for (int outfit = 0; outfit < 2; outfit++) for (int f = 310; f <= 460; f += 5) {
        struct posed p = at_frame(&r, DRACAENE, outfit, f);
        most = fmax(most, fmax(degrees_between(palm_to(&p, 0), (struct place){ 0, 0, -1 }), degrees_between(fingers_to(&p, 0), (struct place){ -2, -1, 0 })));
        arm = fmax(arm, degrees_between(arm_to(&p, 0), arm_to(&first, 0)));
    }
    if (most > 0.1 || arm < 15) printf("  %.2f degrees from it, while the forearm goes by %.0f\n", most, arm);
    check(most <= 0.1 && arm >= 15, "palm and fingers look where they are told in the room, while the arm goes on moving");
    check(arm_stays(&r, DRACAENE), "and the arm goes as before");
    nothing_else_of(&r, DRACAENE, 290, 480, "a palm is held, and nothing else is touched or jumps");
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
    a_twist_is_shared_along_the_forearm();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
