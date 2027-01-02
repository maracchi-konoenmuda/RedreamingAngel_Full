/* test_change_held.c: has a dancer sink and bow, and one of her hands held meanwhile, and looks from outside whether that hand stays where it was and nothing but its arm goes for it; then her hips turn, and her chest is held.
 * In:     build/tools/change.exe, and made-up dancers
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_held"
#include "made_up_moves.h"

static const double STAYS = 0.001, STAYS_TURNED = 0.2;                /* m, and degrees: less nobody sees */
#define BOWS "change 290-480 Eldreda hips place down 0.03\nchange 290-480 Eldreda chest turn 12 left\n"

static double hand_goes(const struct result *r, int outfit, int right)    /* how far it is at most from where it was while the change is wholly there, m */
{
    double most = 0;
    for (int f = 320; f <= 450; f += 5) most = fmax(most, length_of(moved_by(r, ELDREDA, outfit, f, HAND + right * RIGHT)));
    return most;
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    struct result r = changed(BOWS, "bows");
    check(hand_goes(&r, 0, 1) > 0.03 && hand_goes(&r, 0, 0) > 0.03, "the test itself: a bow takes both hands along");
    struct result held = changed(BOWS "change 290-480 Eldreda right-arm held\n", "held");
    double goes = fmax(hand_goes(&held, 0, 1), hand_goes(&held, 1, 1)), turned = 0;
    for (int f = 320; f <= 450; f += 5) turned = fmax(turned, fabs(turned_further(&held, ELDREDA, 0, f, HAND + RIGHT)));
    if (goes > STAYS || turned > STAYS_TURNED) printf("  the hand goes %.4f m and turns by %.2f degrees\n", goes, turned);
    check(goes <= STAYS && turned <= STAYS_TURNED, "a hand that is held stays where it was and turned as it was, in both outfits");
    double other = 0;
    for (int f = 320; f <= 450; f += 5) {
        struct posed a = at_frame(&r, ELDREDA, 0, f), b = at_frame(&held, ELDREDA, 0, f);
        other = fmax(other, fmax(length_of(off(a.at[HAND], b.at[HAND])), fmax(length_of(off(a.at[HEAD], b.at[HEAD])), length_of(off(a.at[FOOT + RIGHT], b.at[FOOT + RIGHT])))));
    }
    check(other == 0, "the other hand, her head and her feet go as they would without it");
    nothing_else_of(&held, ELDREDA, 290, 480, "nothing else is touched, slides or jumps");
    free_result(&held);
    free_result(&r);
#define TURNS "change 290-480 Eldreda hips turn 14\nchange 290-480 Eldreda hips place down 0.03\n"
    struct result rides = changed(TURNS, "rides"), chest = changed(TURNS "change 290-480 Eldreda chest held\n", "chest");
    double rode = 0, stays = 0, hips = 0;
    for (int f = 320; f <= 450; f += 5) {
        rode = fmax(rode, fabs(turned_further(&rides, ELDREDA, 0, f, SPINE2)));
        for (int outfit = 0; outfit < 2; outfit++) stays = fmax(stays, fmax(fabs(turned_further(&chest, ELDREDA, outfit, f, SPINE2)), fabs(turned_further(&chest, ELDREDA, outfit, f, HEAD))));
        struct posed a = at_frame(&rides, ELDREDA, 0, f), b = at_frame(&chest, ELDREDA, 0, f);
        hips = fmax(hips, fmax(length_of(off(a.at[PELVIS], b.at[PELVIS])), length_of(off(a.at[FOOT], b.at[FOOT]))));
    }
    if (stays > STAYS_TURNED) printf("  the chest turns by %.2f degrees\n", stays);
    check(rode > 10, "the test itself: hips that turn take the chest along");
    check(stays <= STAYS_TURNED, "a chest that is held stays turned as it was, and the head with it, in both outfits");
    check(hips == 0, "her hips and feet go as they would without it");
    nothing_else_of(&chest, ELDREDA, 290, 480, "nothing else is touched, slides or jumps");
    free_result(&chest);
    free_result(&rides);
    check(refused("change 290-480 Eldreda hips held\n", "held needs"), "hips cannot be held");
    check(refused("change 290-480 Eldreda right-arm held 3\n", "held needs"), "nothing may stand behind it");
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
