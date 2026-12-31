/* test_change_round_ways.c: has elbows and knees that go by the shortest turn bow by more, and looks from outside how far they do, to which side, and whether hands and feet stay.
 * In:     build/tools/change.exe, and made-up dancers who swing their arms to and fro, and go down into their knees and up again
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_round_ways"
#include "made_up_moves.h"

/* As in made_up_moves.h, but her arms swing to and fro by SWEEPS degrees to either side, all at once and as evenly as a pendulum. Which way they point and to which side the elbow bends is said by HELD: a swing of the elbow
 * goes square to the plane of upper arm and forearm, so that says where it takes the elbow. And she goes down into her knees and up again. She was built facing the audience, along z, with her left at -x. */
enum held { BEFORE_HER, BESIDE_HER, HANGING, OUT_OF_ITS_WAY };       /* a swing goes up or down; to her front or her back; away from her side or into it; and along the way itself */
static enum held held;
static double sweeps_about = 10, elbows_bent = 75;                                 /* degrees: where the middle of the sweep is, and how far the elbows are bent */
static const double SWEEPS = 20;
static double elbow_now(int f) { return elbows_bent + 5 * sin(0.06 * f); }   /* degrees */
static int they_swing(int who, int moonlit, int b, int at, struct turn *own)
{
    const int right = b >= OF_LEFT && b < SKIRT, of = right ? b - RIGHT : b;
    if (b < SKIRT && of == UPPER_ARM) {
        const double at_now = (sweeps_about + SWEEPS * sin(0.06 * (at + BEGINS))) * PI / 180, s = sin(at_now), c = cos(at_now), out = right ? 1 : -1;
        const struct place goes = held == BEFORE_HER || held == OUT_OF_ITS_WAY ? (struct place){ out * s, 0, c } : held == BESIDE_HER ? (struct place){ out * c, s, 0 } : (struct place){ 0, -c, s };
        const struct place bends = held == BEFORE_HER ? (struct place){ -out * c, 0, s } : held == OUT_OF_ITS_WAY ? (struct place){ 0, 1, 0 } : held == BESIDE_HER ? (struct place){ -out * s, c, 0 } : (struct place){ 0, s, c };
        const struct place x = by(goes, -1), y = by(bends, -1);
        *own = to_axes(x, y, square_to(x, y));                        /* her collar bones hang on her chest as she was built, square to the room */
        return MOVES;
    }
    if (b < SKIRT && of == FOREARM) { *own = then(built[b].turn, round_about((struct place){ 0, 0, 1 }, elbow_now(at + BEGINS))); return MOVES; }
    return they_move(who, moonlit, b, at, own);
}
static double small_elbow_goes(int who, int moonlit, int f, int right) { (void)who; (void)moonlit; (void)right; return ELBOW_GOES * elbow_now(f + BEGINS) * PI / 180; }
enum { LOWEST = 330, HIGHEST = 380, LOWEST_AGAIN = 430 };                     /* between these her knees go one way */
static struct place hips_sink(int who, int f)
{
    struct place at = hips_are(who, f);
    at.y -= 0.05 + 0.1 * (1 + cos(PI * (f + BEGINS - LOWEST) / (HIGHEST - LOWEST)));
    return at;
}
static void make_them_swing(enum held arms, double around, double elbows_are)
{
    held = arms;
    sweeps_about = around;
    elbows_bent = elbows_are;
    hips_turn = 0;
    hips_go = hips_sink;
    danced = they_swing;
    elbow_goes = small_elbow_goes;
    make_all();
    free_result(&as_it_was);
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

enum { TURNS_BACK = 340, AND_BACK = 393, ONCE_MORE = 445 };          /* where the elbows do; both ways between these are of 0.18 m */
static const double SHARE = 0.2, OF_KNEES = 0.1, NEARLY = 0.85, NO_MORE = 1.15;      /* so much of what is asked for is seen from outside: ends that are a frame off, and frames that are not evened out */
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
/* By how many m an elbow or a knee is moved at most in these frames, in one outfit, as chest or pelvis sees it. */
static double joint_moves(const struct result *r, int who, int outfit, int joint, int from, int until)
{
    double most = 0;
    for (int f = from; f <= until; f++) most = fmax(most, length_of(off(joint_at(r, who, outfit, f, joint), joint_at(&as_it_was, who, outfit, f, joint))));
    return most;
}

static void elbows(void)
{
    struct result r = changed("change 275-505 Eldreda arms round-elbows 0.2\n", "elbows");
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
    struct result again = changed("change 275-505 Eldreda arms round-elbows 0.2\nchange 275-505 Eldreda arms round-elbows 0.05\n", "again");
    check(strstr(said, "0 are bowed now") && same_dances(&again, &r), "a way that is round enough stays as it is, bit by bit");
    struct result half = changed("change 275-505 Eldreda left-arm round-elbows 0.2 by 0.5\n", "half");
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
        check(was < NEARLY * OF_KNEES && up > NEARLY * OF_KNEES && up > was + 0.03, "a way of a knee bows by at least as much more as the line says, and did not before");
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
static double swings_by(const struct result *r)              /* degrees round the line from shoulder to hand, of her left elbow, where that is most */
{
    double most = 0;
    for (int f = 275; f <= 505; f++) {
        const struct posed is = at_frame(r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f);
        const struct place line = one_long(off(was.at[HAND], was.at[UPPER_ARM])), a = beside(off(was.at[FOREARM], was.at[UPPER_ARM]), line), b = beside(off(is.at[FOREARM], is.at[UPPER_ARM]), line);
        most = fmax(most, acos(fmin(times_each(a, b), 1)) * 180 / PI);
    }
    return most;
}
static void as_far_as_it_goes(void)
{
    make_them_swing(BEFORE_HER, 10, 75);
    struct result r = changed("change 275-505 Eldreda arms round-elbows 0.5\n", "far");
    double most = joint_moves(&r, ELDREDA, 0, FOREARM, 275, 505);
    printf("  it moves an elbow by %.4f m\n", most);
    check(most > 0.057 && most < 0.0602 && strstr(said, "fall short, 0 of which stay") && strstr(said, "would not pay: "), "an elbow is moved by no more than 6 cm, and the ways for which that is too little are named");
    check(body_is_sound(&r, ELDREDA), "and even then nothing jumps");
    free_result(&r);
    r = changed("change 275-505 Eldreda arms round-elbows 0.1\n", "need");
    const struct place way = off(joint_at(&as_it_was, ELDREDA, 0, AND_BACK, FOREARM), joint_at(&as_it_was, ELDREDA, 0, TURNS_BACK, FOREARM));
    const double needs = (0.1 - bows_over(&as_it_was, ELDREDA, 0, FOREARM, TURNS_BACK, AND_BACK)) * length_of(way);
    most = joint_moves(&r, ELDREDA, 0, FOREARM, TURNS_BACK, AND_BACK);
    printf("  it moves an elbow by %.4f m, where one straight across would need %.4f\n", most, needs);
    check(most > 1.4 * needs && most < 1.58 * needs && strstr(said, " 0 are bowed now"), "nor by more than 1.5 times what a swing straight across would need, even if the way falls short for that");
    free_result(&r);
    make_them_swing(BEFORE_HER, 10, 30);
    r = changed("change 275-505 Eldreda arms round-elbows 0.5\n", "around");
    const double degrees = swings_by(&r);
    printf("  it swings a straighter arm by %.1f degrees\n", degrees);
    check(degrees > 38 && degrees < 40.5, "and it swings by no more than 40 degrees");
    free_result(&r);
}

static void does_not_pay(void)
{
    make_them_swing(OUT_OF_ITS_WAY, 10, 75);
    struct result r = changed("change 275-505 Eldreda arms round-elbows 0.2\n", "along");
    check(same_dances(&r, &as_it_was), "where a swing takes the elbow along its way and not across it, the way stays as it is, bit by bit");
    check(strstr(said, " 0 are bowed now") && strstr(said, " of which stay, as a swing would not pay") && !strstr(said, " 0 of which stay"), "and it says of how many ways that is so");
    free_result(&r);
}

/* How far an elbow is from the line of spine and neck, and how far before her chest, m. She faces along z as she was built, so that is before her in her chest's eyes. */
static double from_spine(struct place elbow) { return hypot(elbow.x, elbow.z); }
static double comes_nearer(const struct result *r, int elbow, int back)    /* by how much more than at the end of its way that is worst: to her spine, or to her back; in all ways that lie in the line */
{
    double worst = -1;
    for (int from = AND_BACK - 2 * (AND_BACK - TURNS_BACK); from + (AND_BACK - TURNS_BACK) <= 505; from += AND_BACK - TURNS_BACK) {
        const int until = from + AND_BACK - TURNS_BACK;
        double ends = 1, least = 1;
        for (int f = from; f <= until; f++) {
            const struct place at = joint_at(r, ELDREDA, 0, f, elbow);
            const double is = back ? at.z : from_spine(at);
            if (f == from || f == until) ends = fmin(ends, is); else least = fmin(least, is);
        }
        worst = fmax(worst, ends - least);
    }
    return worst;
}
static void not_into_her(void)
{
    make_them_swing(HANGING, 28, 75);                    /* so a swing into her side would bring the elbow less than 1 cm nearer to her spine than an end of its way, and that is too much already */
    struct result r = changed("change 275-505 Eldreda arms round-elbows 0.2\n", "hanging");
    for (int right = 0; right < 2; right++) {
        const double nearer = comes_nearer(&r, FOREARM + right * RIGHT, 0), moves = joint_moves(&r, ELDREDA, 0, FOREARM + right * RIGHT, 275, 505);
        printf("  hanging, an elbow is moved by %.3f m, and comes %.4f m nearer to her spine than where its way ends\n", moves, nearer);
        check(moves > 0.02 && nearer < 0.0003, "an elbow swings away from her side, and comes no nearer to her spine than where its way ends");
    }
    free_result(&r);
}
static void not_behind_her(void)
{
    make_them_swing(BESIDE_HER, 0, 75);
    struct result r = changed("change 275-505 Eldreda arms round-elbows 0.2\n", "beside");
    for (int right = 0; right < 2; right++) {
        const int elbow = FOREARM + right * RIGHT;
        double before = 0;
        for (int f = 275; f <= 505; f++) before = fmax(before, joint_at(&r, ELDREDA, 0, f, elbow).z - joint_at(&as_it_was, ELDREDA, 0, f, elbow).z);
        const double behind = comes_nearer(&r, elbow, 1);
        printf("  beside her, an elbow swings %.3f m to her front, and %.4f m further behind her than where its way ends\n", before, behind);
        check(before > 0.02 && behind < 0.0003, "an elbow beside her swings to her front, and never behind her, though its way there and its way back would make a loop so");
    }
    check(body_is_sound(&r, ELDREDA), "and nothing jumps");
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
    make_them_swing(BEFORE_HER, 10, 75);
    elbows();
    knees();
    as_far_as_it_goes();
    does_not_pay();
    not_into_her();
    not_behind_her();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
