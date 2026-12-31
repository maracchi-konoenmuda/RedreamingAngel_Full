/* test_change_meet.c: has both hands meet, and looks from outside whether they do in every frame while her chest and her arms go on, and whether they stay turned as they were.
 * In:     build/tools/change.exe, and made-up dancers
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_meet"
#include "made_up_moves.h"

static struct place fingertip(const struct posed *p, int right)          /* the last bone is taken for 0.8 times as long as the one before it */
{
    const int bone = KNUCKLE + right * RIGHT;
    return sum(p->at[bone], turned_by(p->round[bone], (struct place){ -0.8 * p->larger * length_of(built[bone].place), 0, 0 }));
}
static double round_apart(struct turn a, struct turn b) { return turned_apart((float[4]){ (float)a.x, (float)a.y, (float)a.z, (float)a.w }, (float[4]){ (float)b.x, (float)b.y, (float)b.z, (float)b.w }); }

static void fingertips_meet(void)
{
    struct result r = changed("change 290-480 Eldreda arms meet middle middle left 0.02 up 0.01\n", "tips");
    double most = 0, apart_before = 1, turned = 0, middle = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = 310; f <= 460; f += 5) {
        struct posed p = at_frame(&r, ELDREDA, outfit, f), was = at_frame(&as_it_was, ELDREDA, outfit, f);
        const struct place left = fingertip(&p, 0), right = fingertip(&p, 1), left_was = fingertip(&was, 0), right_was = fingertip(&was, 1);
        most = fmax(most, length_of(off(off(right, left), (struct place){ 0.02, 0.01, 0 })));
        middle = fmax(middle, length_of(by(off(sum(left, right), sum(left_was, right_was)), 0.5)));
        apart_before = fmin(apart_before, length_of(off(right_was, left_was)));
        for (int side = 0; side < 2; side++) turned = fmax(turned, round_apart(p.round[HAND + side * RIGHT], was.round[HAND + side * RIGHT]));
    }
    if (most > 0.0005 || turned > 0.05 || middle > 0.0005) printf("  %.4f m from it, their middle %.4f m from where it was, turned by %.2f degrees; %.2f m apart before\n", most, middle, turned, apart_before);
    check(most <= 0.0005 && apart_before > 0.2, "both fingertips meet in every frame, the right one so far from the left one as is asked for");
    check(middle <= 0.0005, "each hand goes half of the way");
    check(turned <= 0.05, "and stays turned as it was");
    may_jerk = 0.02;                                                     /* arms that go half a meter in 20 frames */
    nothing_else_of(&r, ELDREDA, 290, 480, "her arms bend for it, and nothing else is touched");
    free_result(&r);
}

static void palms_meet(void)
{
    struct result r = changed("change 290-480 Dracaene arms meet palm wrist\n", "palm");
    double most = 0;
    for (int f = 310; f <= 460; f += 10) { struct posed p = at_frame(&r, DRACAENE, 0, f); most = fmax(most, length_of(off(palm(&p, 0), p.at[HAND + RIGHT]))); }
    if (most > 0.003) printf("  %.4f m apart\n", most);
    check(most <= 0.003, "a palm meets a wrist, as each hand has a place of its own");
    free_result(&r);
}

static void go_round_with_her(void)
{
    struct result r = changed("change 290-480 Eldreda body turn 90\nchange 290-480 Eldreda arms meet wrist wrist own-right 0.06 up 0.01\n", "round");
    double most = 0, turned = 0;
    for (int f = 310; f <= 460; f += 10) {
        struct posed p = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f);
        struct place own = off(p.at[THIGH + RIGHT], p.at[THIGH]), before = off(was.at[THIGH + RIGHT], was.at[THIGH]);
        own.y = before.y = 0;
        own = by(own, 1 / length_of(own));
        turned = fmax(turned, length_of(off(own, by(before, 1 / length_of(before)))));
        most = fmax(most, length_of(off(off(p.at[HAND + RIGHT], p.at[HAND]), sum(by(own, 0.06), (struct place){ 0, 0.01, 0 }))));
    }
    if (most > 0.003) printf("  %.4f m from it\n", most);
    check(most <= 0.003 && turned > 1, "as she turns round, what is her own right goes round with her");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 290-480 Eldreda left-arm meet palm palm\n", "meet needs") && refused("change 290-480 Eldreda hands meet palm palm\n", "meet needs") && refused("change 290-480 Eldreda body meet palm palm\n", "meet needs"), "it takes both arms, and nothing else");
    check(refused("change 290-480 Eldreda arms meet palm\n", "meet needs") && refused("change 290-480 Eldreda arms meet palm nose\n", "meet needs"), "a place on each hand");
    check(refused("change 290-480 Eldreda arms meet thumb thumb\n", "no such finger"), "that she has");
    check(refused("change 290-480 Eldreda arms meet palm palm near 2\n", "meet needs"), "and ways, if they are not to touch");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    fingertips_meet();
    palms_meet();
    go_round_with_her();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
