/* test_change_round_ways.c: has elbows and knees that go by the shortest turn bow by more, and looks from outside how far they do, to which side, and whether hands and feet stay.
 * In:     build/tools/change.exe, and made-up dancers who swing their arms to and fro, and go down into their knees and up again
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_round_ways"
#include "made_up_moves.h"

/* As in made_up_moves.h, but her arms swing in the plane in which her elbows bend, before her and beside her: so a swing of the elbow goes square to its way, and neither side is nearer to her. And she goes down into her knees and up again. */
static int they_swing(int who, int moonlit, int b, int at, struct turn *own)
{
    const int right = b >= OF_LEFT && b < SKIRT, of = right ? b - RIGHT : b;
    if (b < SKIRT && of == UPPER_ARM) { *own = then(built[b].turn, then(round_about((struct place){ 1, 0, 0 }, 90), round_about((struct place){ 0, 0, 1 }, 10 + 25 * sin(0.06 * (at + BEGINS))))); return MOVES; }
    return they_move(who, moonlit, b, at, own);
}
enum { LOWEST = 330, HIGHEST = 380, LOWEST_AGAIN = 430 };                     /* between these her knees go one way */
static struct place hips_sink(int who, int f)
{
    struct place at = hips_are(who, f);
    at.y -= 0.05 + 0.1 * (1 + cos(PI * (f + BEGINS - LOWEST) / (HIGHEST - LOWEST)));
    return at;
}
static void make_them_swing(void)
{
    hips_turn = 0;
    hips_go = hips_sink;
    danced = they_swing;
    elbow_goes = elbow_bone_goes;
    make_all();
    as_it_was = read_result("movement", "6_characters_and_dance");
}

/* An elbow as her chest sees it, a knee as her pelvis does. */
static struct place joint_at(const struct result *r, int who, int outfit, int f, int joint)
{
    const struct posed p = at_frame(r, who, outfit, f);
    const int by_it = joint % RIGHT == FOREARM % RIGHT ? SPINE2 : PELVIS;
    return turned_by(undone(p.round[by_it]), off(p.at[joint], p.at[by_it]));
}
/* By how much more than the shortest turn its way bows, as a share of the straight line. The shoulder stays where it is on a made-up chest, and the hip under the pelvis. */
static double bows_over(const struct result *r, int who, int outfit, int joint, int from, int until)
{
    const struct place begins = joint_at(r, who, outfit, from, joint), way = off(joint_at(r, who, outfit, until, joint), begins), ahead = one_long(way);
    const struct posed p = at_frame(r, who, outfit, from);
    const double straight = length_of(way), reach = length_of(off(p.at[joint], p.at[joint - 1]));
    double most = 0;
    for (int f = from + 1; f < until; f++) {
        const struct place there = off(joint_at(r, who, outfit, f, joint), begins);
        most = fmax(most, length_of(off(there, by(ahead, times_each(there, ahead)))));
    }
    return (most - reach + sqrt(reach * reach - straight * straight / 4)) / straight;
}

enum { TURNS_BACK = 340, AND_BACK = 393, ONCE_MORE = 445 };          /* where the elbows do; both ways between these are of 0.2 m */
static const double SHARE = 0.1, NEARLY = 0.85, NO_MORE = 1.15;      /* so much of what is asked for is seen from outside: ends that are a frame off, and frames that are not evened out */
static int by_so_much(double over) { return over > NEARLY * SHARE && over < NO_MORE * SHARE; }

static double end_moves(const struct result *r, const struct result *before, int bone)    /* m, or how far one of a turn's numbers is another; the most in all frames of both outfits */
{
    double most = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = FROM; f <= TO; f++) {
        const struct posed is = at_frame(r, ELDREDA, outfit, f), was = at_frame(before, ELDREDA, outfit, f);
        const struct turn t = then(is.round[bone], undone(was.round[bone]));
        most = fmax(most, fmax(length_of(off(is.at[bone], was.at[bone])), hypot(hypot(t.x, t.y), t.z)));
    }
    return most;
}
static const double STAYS = 0.0002;

static void elbows(void)
{
    struct result r = changed("change 275-505 Eldreda arms round-elbows 0.1\n", "elbows");
    for (int right = 0; right < 2; right++) for (int outfit = 0; outfit < 2; outfit++) {
        const int elbow = FOREARM + right * RIGHT;
        const double was = bows_over(&as_it_was, ELDREDA, outfit, elbow, TURNS_BACK, AND_BACK), there = bows_over(&r, ELDREDA, outfit, elbow, TURNS_BACK, AND_BACK), back = bows_over(&r, ELDREDA, outfit, elbow, AND_BACK, ONCE_MORE);
        printf("  %s elbow: %.3f above the shortest turn, and %.3f back; it was %.3f\n", right ? "right" : "left", there, back, was);
        check(was < 0.03, "an elbow went by the shortest turn before");
        check(by_so_much(there) && by_so_much(back), "now each way of it bows by as much more as the line says");
        const struct place half_there = joint_at(&r, ELDREDA, outfit, (TURNS_BACK + AND_BACK) / 2, elbow), half_back = joint_at(&r, ELDREDA, outfit, (AND_BACK + ONCE_MORE) / 2, elbow);
        const double was_apart = length_of(off(joint_at(&as_it_was, ELDREDA, outfit, (TURNS_BACK + AND_BACK) / 2, elbow), joint_at(&as_it_was, ELDREDA, outfit, (AND_BACK + ONCE_MORE) / 2, elbow))), apart = length_of(off(half_there, half_back));
        if (apart < was_apart + 0.04) printf("  half way there and half way back it is %.3f m apart, and was %.3f\n", apart, was_apart);
        check(apart > was_apart + 0.04, "to and fro make a loop, and not one line gone twice");
        check(end_moves(&r, &as_it_was, HAND + right * RIGHT) < STAYS, "her hand stays where it was, and turned as it was");
        double ends = 0;
        for (int k = 0; k < 3; k++) { const int f = TURNS_BACK + k * (AND_BACK - TURNS_BACK); ends = fmax(ends, length_of(off(joint_at(&r, ELDREDA, outfit, f, elbow), joint_at(&as_it_was, ELDREDA, outfit, f, elbow)))); }
        check(ends < 0.002, "where a way ends the elbow is where it was");
    }
    check(strstr(said, " are bowed now") && strstr(said, " fall short"), "it says how many ways it bowed, and how many it could not");
    check(only_there(&r, ELDREDA, 275, 505) && same_file(&r, &as_it_was, DRACAENE) && body_is_sound(&r, ELDREDA) && end_moves(&r, &as_it_was, FOOT) < STAYS, "nothing else moves, and nothing jumps");
    struct result again = changed("change 275-505 Eldreda arms round-elbows 0.1\nchange 275-505 Eldreda arms round-elbows 0.05\n", "again");
    check(strstr(said, "0 are bowed now") && same_dances(&again, &r), "a way that is round enough stays as it is, bit by bit");
    struct result half = changed("change 275-505 Eldreda left-arm round-elbows 0.1 by 0.5\n", "half");
    const double over = bows_over(&half, ELDREDA, 0, FOREARM, TURNS_BACK, AND_BACK);
    check(over > 0.01 && over < 0.7 * SHARE && end_moves(&half, &as_it_was, FOREARM + RIGHT) < STAYS, "by 0.5 it swings half as far, and one arm may be asked for alone");
    free_result(&half);
    free_result(&again);
    free_result(&r);
}

static void knees(void)
{
    struct result r = changed("change 275-505 Eldreda legs round-knees 0.1\n", "knees");
    for (int right = 0; right < 2; right++) for (int outfit = 0; outfit < 2; outfit++) {
        const int knee = CALF + right * RIGHT;
        const double was = bows_over(&as_it_was, ELDREDA, outfit, knee, LOWEST, HIGHEST), up = bows_over(&r, ELDREDA, outfit, knee, LOWEST, HIGHEST);
        printf("  %s knee: %.3f above the shortest turn; it was %.3f\n", right ? "right" : "left", up, was);
        check(was < NEARLY * SHARE && up > NEARLY * SHARE && up > was + 0.03, "a way of a knee bows by at least as much more as the line says, and did not before");
    }
    double most = 0, bent = 0;
    for (int right = 0; right < 2; right++) for (int f = 275; f <= 505; f++) {
        const struct posed is = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f);
        most = fmax(most, length_of(moved_by(&r, ELDREDA, 0, f, CALF + right * RIGHT)));
        bent = fmax(bent, fabs(knee_bends(&is, right) - knee_bends(&was, right)));
    }
    check(bent < 0.05, "a knee is bent as far as it was");
    printf("  a knee goes %.3f m elsewhere\n", most);
    check(most > 0.005 && !strstr(said, " 0 are bowed now"), "knees swing out");
    for (int right = 0; right < 2; right++) check(end_moves(&r, &as_it_was, FOOT + right * RIGHT) < STAYS && end_moves(&r, &as_it_was, TOE + right * RIGHT) < STAYS, "over feet that go as they did, and stand where they stood");
    nothing_else_of(&r, ELDREDA, 275, 505, "nobody else moves, no foot slides, and no knee snaps");
    free_result(&r);
}

static struct place beside(struct place a, struct place line) { return one_long(off(a, by(line, times_each(a, line)))); }
static void as_far_as_it_goes(void)
{
    struct result r = changed("change 275-505 Eldreda arms round-elbows 0.5\n", "far");
    double most = 0;
    for (int f = 275; f <= 505; f++) {                       /* the angle round the line from shoulder to hand */
        const struct posed is = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f);
        const struct place line = one_long(off(was.at[HAND], was.at[UPPER_ARM])), a = beside(off(was.at[FOREARM], was.at[UPPER_ARM]), line), b = beside(off(is.at[FOREARM], is.at[UPPER_ARM]), line);
        most = fmax(most, acos(fmin(times_each(a, b), 1)) * 180 / PI);
    }
    if (most < 30 || most > 40.5) printf("  it swings by %.1f degrees\n", most);
    check(most >= 30 && most <= 40.5 && strstr(said, "fall short: "), "an elbow swings by no more than 40 degrees, and the ways for which that is too little are named");
    check(body_is_sound(&r, ELDREDA), "and even then nothing jumps");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 275-505 Eldreda arms round-elbows\n", "round-elbows needs") && refused("change 275-505 Eldreda arms round-elbows 0\n", "round-elbows needs") && refused("change 275-505 Eldreda arms round-elbows 0.6\n", "round-elbows needs") && refused("change 275-505 Eldreda arms round-elbows 0.1 up\n", "round-elbows needs"), "how much more has to be said, and half a circle is the most");
    check(refused("change 275-505 Eldreda legs round-elbows 0.1\n", "an arm or both and nothing else") && refused("change 275-505 Eldreda chest,arms round-elbows 0.1\n", "an arm or both and nothing else"), "elbows are of arms alone");
    check(refused("change 275-505 Eldreda arms round-knees 0.1\n", "a leg or both and nothing else") && refused("change 275-505 Eldreda hips,legs round-knees 0.1\n", "a leg or both and nothing else"), "and knees of legs");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_swing();
    elbows();
    knees();
    as_far_as_it_goes();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
