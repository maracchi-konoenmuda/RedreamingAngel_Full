/* test_reach.c: hands that reach something, tested at the files of the tool that carries a section over: lines "reach" go in, and where the palms are is read from what comes out.
 * In:     build/tools/carry.exe; made-up figures and what is read of made-up dancers
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#define OWN_FOLDER "reach"
#include "run_carry.h"

static double goes_round(struct turn t)                      /* degrees about the bone itself, from -180 to 180 */
{
    double by = 2 * atan2(t.x, t.w) * 180 / 3.14159265358979;
    return by > 180 ? by - 360 : by < -180 ? by + 360 : by;
}

static struct result plain;                                 /* without any such line */

static void at_cheek_and_hip(void)
{
    struct result r;
    of_her[ELDREDA] = "reach 380-410 left cheek\nreach 380-410 right hip\n";
    of_her[LINDVERNE] = "reach 380-410 right hip\nreach 380-410 left cheek\n";
    of_her[DRACAENE] = "reach 380-410 left hip\nreach 380-410 right cheek\n";
    check(carry("reach") == 0 && strstr(said, "the left hand of Eldreda is at their cheek from 380 to 410"), "the dance's text can say what a hand reaches, and it is told");
    r = carried("reach");
    double most = 0, before = 1, girdle = 0, fastest = 0, untouched = 0, least_elbow = 1000, most_elbow = 0, aside = 0;
    for (int who = 0; who < THREE; who++) for (int outfit = 0; outfit < 2; outfit++) {
        struct place palms[2] = { 0 };
        for (int f = FIRST; f <= LAST; f++) {
            struct posed p = pose(&r, who, outfit, f), was = pose(&plain, who, outfit, f);
            for (int right = 0; right < 2; right++) {
                int cheek = right == (who == DRACAENE), bone = right * RIGHT;
                struct place spot = cheek ? HER_CHEEK : HER_HIP;
                if (right) spot.x = -spot.x;
                struct place goal = hangs(&p, cheek ? HEAD : PELVIS, spot), is = palm(&p, right);
                if (f >= 350 && f <= 380) most = max(most, length_of(off(is, goal)));
                if (f == 320) before = min(before, length_of(off(is, goal)));
                if (f < 325 || f > 405) untouched = max(untouched, length_of(off(is, palm(&was, right))));
                if (f == 365) girdle = max(girdle, degrees_between(off(p.at[UPPER_ARM + bone], p.at[CLAVICLE + bone]), off(was.at[UPPER_ARM + bone], was.at[CLAVICLE + bone])));
                if (f > 325 && f < 405) fastest = max(fastest, length_of(off(is, palms[right])));
                palms[right] = is;
                least_elbow = min(least_elbow, elbow_bends(&p, right));
                most_elbow = max(most_elbow, elbow_bends(&p, right));
                aside = max(aside, hypot(p.own[FOREARM + bone].x, p.own[FOREARM + bone].y));
            }
        }
    }
    printf("  palms %.2f mm off cheek and hip, %.1f cm before; the shoulder girdle turns %.1f degrees; %.1f cm a frame at most; elbows %.1f to %.1f degrees\n", most * 1000, before * 100, girdle, fastest * 100, least_elbow, most_elbow);
    check(most < 0.001 && before > 0.05, "a palm is at her cheek or hip as long as the text says, on either side of all three");
    check(girdle > 0.5 && girdle < 6.5, "the shoulder girdle helps, but only a little");
    check(fastest < 0.12, "the hand comes and goes softly");
    check(untouched < 0.00002, "and goes as it was read otherwise");
    check(least_elbow > -0.01 && most_elbow < 151 && aside < 0.0001, "the elbow bends one way only");
    free_result(&r);
}

/* What an arm does on the way there. */
static void on_the_way(void)
{
    struct result r;
    /* On the way her arm goes round once, so that there is no shortest way to the cheek all the time. */
    of_her[ELDREDA] = "reach 380-410 right cheek\n";
    of_her[LINDVERNE] = of_her[DRACAENE] = "";
    they.circles = 1;
    write_readings();
    carry("circles");
    r = carried("circles");
    double turns_most = 0;
    for (int f = FIRST + 1; f <= LAST; f++) {
        struct posed one = pose(&r, ELDREDA, 0, f - 1), next = pose(&r, ELDREDA, 0, f);
        for (int b = UPPER_ARM + RIGHT; b <= TWIST3 + RIGHT; b++) {
            if (is_finger(b)) continue;
            struct turn by_now = then(undone(one.round[b]), next.round[b]);
            turns_most = max(turns_most, 2 * atan2(sqrt(by_now.x * by_now.x + by_now.y * by_now.y + by_now.z * by_now.z), fabs(by_now.w)) * 180 / 3.14159265358979);
        }
    }
    printf("  an arm that goes round turns %.1f degrees a frame at most\n", turns_most);
    check(turns_most > 10 && turns_most < 45, "a hand gets there softly from an arm that goes round, too");
    free_result(&r);
    they.circles = 0;

    /* A hand that is turned far the one way, and has to be turned the other way at the hip: it goes there as a wrist can. */
    double farthest = 0, twists_most = 0, was_at = 0, is_at = 0;
    of_her[ELDREDA] = "reach 380-410 right hip\n";
    they.twisted = 110;
    write_readings();
    carry("twisted");
    r = carried("twisted");
    for (int f = FIRST + 1; f <= LAST; f++) {
        struct posed one = pose(&r, ELDREDA, 0, f - 1), next = pose(&r, ELDREDA, 0, f);
        double now = goes_round(next.own[HAND + RIGHT]);
        farthest = max(farthest, fabs(now));
        twists_most = max(twists_most, fabs(goes_round(next.own[TWIST3 + RIGHT]) - goes_round(one.own[TWIST3 + RIGHT])));
        if (f == 320) was_at = now;
        if (f == 365) is_at = now;
    }
    printf("  a hand goes from %.0f to %.0f degrees round, %.0f at most, and the forearm goes along by %.1f a frame\n", was_at, is_at, farthest, twists_most);
    check(farthest < 126 && fabs(is_at - was_at) > 180, "a hand never goes further round than a wrist can");
    check(twists_most < 15, "and the bones in the forearm go along softly");
    free_result(&r);
    they.twisted = 0;
    write_readings();
    of_her[ELDREDA] = "";
}

/* ---- Hands of two and three ---- */

struct hand { int who, right; };
static struct place in_the_room(const struct result *r, struct hand h, int f)
{
    struct posed p = pose(r, h.who, 0, f);
    return sum(palm(&p, h.right), (struct place){ MADE_UP[h.who].mark[0], 0, MADE_UP[h.who].mark[1] });
}
static double palms_apart(const struct result *r, struct hand one, struct hand other, int first, int last)    /* m at most */
{
    double most = 0;
    for (int f = first; f <= last; f++) most = max(most, length_of(off(in_the_room(r, one, f), in_the_room(r, other, f))));
    return most;
}
static double fastest(const struct result *r, struct hand h, int first, int last)    /* m a frame */
{
    double most = 0;
    for (int f = first; f < last; f++) most = max(most, length_of(off(in_the_room(r, h, f + 1), in_the_room(r, h, f))));
    return most;
}
/* Degrees between where the hand is and where the other one is, as seen from its shoulder: an arm that is too short points there. */
static double points_past(const struct result *r, struct hand h, struct hand other, int f)
{
    struct posed p = pose(r, h.who, 0, f);
    struct place shoulder = sum(p.at[UPPER_ARM + h.right * RIGHT], (struct place){ MADE_UP[h.who].mark[0], 0, MADE_UP[h.who].mark[1] });
    return degrees_between(off(in_the_room(r, h, f), shoulder), off(in_the_room(r, other, f), shoulder));
}
/* What it says of the line of that hand, m: 0 if it is there, -1 if it says nothing of it. */
static double told_off(const char *line)
{
    const char *at = strstr(said, line), *ends = at ? strchr(at, '\n') : NULL, *up = at ? strstr(at, "but for up to ") : NULL;
    return !at ? -1 : up && ends && up < ends ? atof(up + strlen("but for up to ")) / 100 : 0;
}

static const struct hand ELDREDAS = { ELDREDA, 0 }, DRACAENES = { DRACAENE, 1 };
#define TO_HER "left hand right Dracaene\n"
#define BACK "right hand left Eldreda\n"

static void two_hold_hands(void)
{
    struct result r;
    of_her[ELDREDA] = "reach 380-410 " TO_HER;               /* Eldreda stands to the audience's left; so the other's right hand is nearer */
    check(carry("too-far") == 0 && strstr(said, "the hand of Dracaene from 380 to 410, but for up to ") && strstr(said, "the arm does not stretch or bend so far"), "it says by how much an arm is too short");
    r = carried("too-far");
    double lacks = palms_apart(&r, ELDREDAS, DRACAENES, 350, 380), told = told_off("the left hand of Eldreda");
    printf("  an arm is %.2f cm too short, and it says %.1f\n", lacks * 100, told * 100);
    check(fabs(lacks - told) < 0.0006, "and that is so");
    free_result(&r);

    of_her[DRACAENE] = "reach 380-410 " BACK;
    check(carry("hands") == 0, "two can hold hands");
    r = carried("hands");
    double met = palms_apart(&r, ELDREDAS, DRACAENES, 350, 380), apart = palms_apart(&plain, ELDREDAS, DRACAENES, 350, 350), moved = 1;
    for (int f = 350; f <= 380; f += 5) {
        moved = min(moved, length_of(off(in_the_room(&r, ELDREDAS, f), in_the_room(&plain, ELDREDAS, f))));
        moved = min(moved, length_of(off(in_the_room(&r, DRACAENES, f), in_the_room(&plain, DRACAENES, f))));
    }
    printf("  held hands are %.2f mm apart, %.1f cm before, and each goes at least %.1f cm\n", met * 1000, apart * 100, moved * 100);
    check(met < 0.002 && apart > 0.1, "their palms meet");
    check(moved > 0.05, "and both go towards each other");
    free_result(&r);

    /* Hands that were read far round about their forearms: the way in which their palms look on average is one that no wrist can turn to. */
    they.twisted = 110;
    write_readings();
    carry("easy");
    r = carried("easy");
    double round_most = 0;
    met = palms_apart(&r, ELDREDAS, DRACAENES, 350, 380);
    for (int f = 350; f <= 380; f++) {
        struct posed one = pose(&r, ELDREDA, 0, f), other = pose(&r, DRACAENE, 0, f);
        round_most = max(round_most, max(fabs(goes_round(one.own[HAND])), fabs(goes_round(other.own[HAND + RIGHT]))));
    }
    printf("  held hands that were read far round turn %.0f degrees about the forearm at most, and are %.2f mm apart\n", round_most, met * 1000);
    check(round_most < 100 && met < 0.002, "and the palms look at one another in a way that is easy for both wrists");
    free_result(&r);
    they.twisted = 0;
    write_readings();

    of_her[ELDREDA] = "reach 370-440 " TO_HER;
    of_her[DRACAENE] = "reach 430-460 " BACK;
    carry("in-part");
    r = carried("in-part");
    double both = palms_apart(&r, ELDREDAS, DRACAENES, 400, 410), past = 0, jumps = max(fastest(&r, ELDREDAS, 320, 460), fastest(&r, DRACAENES, 320, 460));
    for (int f = 340; f < 400; f++) past = max(past, points_past(&r, ELDREDAS, DRACAENES, f));
    for (int f = 411; f <= 430; f++) past = max(past, points_past(&r, DRACAENES, ELDREDAS, f));
    printf("  lines that overlap in part: at most %.1f degrees past the other hand, %.2f mm apart while both hold; %.1f cm a frame at most\n", past, both * 1000, jumps * 100);
    check(past < 3, "where only one of them holds the other's hand it goes to where that is");
    check(both < 0.002, "and they meet as long as both do");
    check(jumps < 0.08, "and it goes softly from the one into the other");
    check(fabs(palms_apart(&r, ELDREDAS, DRACAENES, 340, 410) - told_off("the left hand of Eldreda")) < 0.0006
          && fabs(palms_apart(&r, ELDREDAS, DRACAENES, 400, 430) - told_off("the right hand of Dracaene")) < 0.0006, "and what is lacking is told of each");
    free_result(&r);

    of_her[ELDREDA] = "reach 380-400 " TO_HER;
    of_her[DRACAENE] = "reach 401-430 " BACK;
    carry("in-turn");
    r = carried("in-turn");
    double let_go = palms_apart(&r, ELDREDAS, DRACAENES, 370, 371);
    printf("  one holds the other's hand, and then the other: %.2f cm apart between\n", let_go * 100);
    check(let_go < 0.01, "and if the other goes on as the one lets go they are together, too");
    free_result(&r);
    of_her[ELDREDA] = "reach 262-272 left hip\n";
    of_her[DRACAENE] = "";
    check(carry("at-the-edge") == 0 && strstr(said, "is never wholly at their hip"), "a hand that is there only where the section begins is not said to be there");
}

static void one_hand_after_another(void)
{
    struct result r;
    of_her[ELDREDA] = "reach 380-410 " TO_HER;
    of_her[DRACAENE] = "reach 380-410 right cheek\n";
    carry("after-another");
    r = carried("after-another");
    double lacks = palms_apart(&r, ELDREDAS, DRACAENES, 350, 380), told = told_off("the left hand of Eldreda"), past = points_past(&r, ELDREDAS, DRACAENES, 365);
    printf("  a hand that goes to one at a cheek is %.1f cm off, it says %.1f, and points %.1f degrees past it\n", lacks * 100, told * 100, past);
    check(past < 5, "a hand goes to where another's hand is in the end, and not to where it was");
    check(fabs(lacks - told) < 0.0006, "and what is lacking is told as it is");
    free_result(&r);

    of_her[DRACAENE] = "reach 380-410 right hand right Lindverne\n";
    of_her[LINDVERNE] = "reach 380-410 right hand left Eldreda\n";
    write_text();
    check(carry_with("", "Two", "ring") != 0 && strstr(said, "Eldreda") && strstr(said, "Dracaene") && strstr(said, "Lindverne") && strstr(said, "380 to 410"), "three hands that each go to the next in a ring are refused, by name");
    of_her[LINDVERNE] = "reach 411-440 right hand left Eldreda\n";
    check(carry("no-ring") == 0, "but not if they do it one after another");

    of_her[DRACAENE] = of_her[LINDVERNE] = "";
    of_her[ELDREDA] = "reach 380-410 left cheek\nreach 400-430 left hip\n";
    carry("two-places");
    check(told_off("the left hand of Eldreda is at their cheek") > 0.1 && !strstr(said, "does not stretch") && strstr(said, "another line"), "nor is it said to be in two places at once");
    of_her[ELDREDA] = "";
}

static void takes_off(void)
{
    of_her[ELDREDA] = "takes-off Cloak\n";
    check(carry("no-such") != 0 && strstr(said, "she wears nothing called \"Cloak\""), "what she does not wear she cannot take off here either");
    of_her[ELDREDA] = "";
}

int main(void)
{
    make_all();
    carry("plain");
    plain = carried("plain");
    at_cheek_and_hip();
    on_the_way();
    two_hold_hands();
    one_hand_after_another();
    takes_off();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
