/* test_change_hops.c: has a dancer step on the spot from foot to foot, and looks from outside whether hops makes her fall, land and spring as a body does, with the free leg as far up as was said.
 * In:     build/tools/change.exe, and made-up dancers who are made to step first
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_hops"
#include "made_up_moves.h"

/* A step every 16 frames, while both made-up feet are down: her hips at their highest at 378, 394 and 410, in between on the right foot and then on the left one. */
enum { BEAT = 16, FIRST_TOP = 378, SECOND_TOP = FIRST_TOP + BEAT, LAST_TOP = SECOND_TOP + BEAT, ON_RIGHT = FIRST_TOP + BEAT / 2, ON_LEFT = SECOND_TOP + BEAT / 2, COMES = 360, GONE = 428 };
#define HOPS "change 360-428 Eldreda hips,legs hops 0.045 50 110 comes 10 goes 10\n"
#define HIPS_SWING "change 360-428 Eldreda hips,chest,legs hops 0.045 50 110 comes 10 goes 10\n"
static const char STEPS_ON_THE_SPOT[] =
    "change 362-378 Eldreda hips place down 0.03 comes 8 goes 8\n"
    "change 378-394 Eldreda hips place down 0.03 comes 8 goes 8\n"
    "change 394-410 Eldreda hips place down 0.03 comes 8 goes 8\n"
    "change 410-426 Eldreda hips place down 0.03 comes 8 goes 8\n"
    "change 372-400 Eldreda left-leg step 380-392 up 0.1\n"
    "change 356-384 Eldreda right-leg step 364-376 up 0.1\n"
    "change 388-416 Eldreda right-leg step 396-408 up 0.1\n"
    "change 404-420 Eldreda left-leg step 411-418 up 0.1\n";
static struct result stepping;                                      /* with these lines alone */
static struct result hopping(const char *line, const char *into)
{
    char lines[1400];
    sprintf_s(lines, sizeof lines, "%s%s", STEPS_ON_THE_SPOT, line);
    return changed(lines, into);
}

static double hips_high(const struct result *r, int outfit, int f) { const struct posed p = at_frame(r, ELDREDA, outfit, f); return p.at[ALL].y; }
static double between_lines(struct place a, struct place b) { return acos(fmax(-1, fmin(1, times_each(one_long(a), one_long(b))))) * 180 / PI; }    /* degrees */
static double thigh_up(const struct posed *p, int right) { return between_lines(off(p->at[CALF + right], p->at[THIGH + right]), (struct place){ 0, -1, 0 }); }
static double knee_folds(const struct posed *p, int right) { return between_lines(off(p->at[CALF + right], p->at[THIGH + right]), off(p->at[FOOT + right], p->at[CALF + right])); }

static int lowest(const struct result *r, int outfit, int from, int to)    /* the frame in which her hips are */
{
    int at = from;
    for (int f = from; f <= to; f++) if (hips_high(r, outfit, f) < hips_high(r, outfit, at)) at = f;
    return at;
}
static void she_falls_and_is_caught(const struct result *r)
{
    static const double FALLS = 9.81 / 3600, DEEP = 0.045;            /* m a frame, each frame; m */
    for (int outfit = 0; outfit < 2; outfit++) {
        const double deep = (hips_high(r, outfit, FIRST_TOP) + hips_high(r, outfit, SECOND_TOP)) / 2 - hips_high(r, outfit, lowest(r, outfit, FIRST_TOP, SECOND_TOP));
        const double gets_faster = hips_high(r, outfit, SECOND_TOP - 1) - 2 * hips_high(r, outfit, SECOND_TOP) + hips_high(r, outfit, SECOND_TOP + 1);
        if (fabs(deep - DEEP) > 0.004 || fabs(gets_faster + FALLS) > 0.0006) printf("  she goes down %.4f m, and falls by %.5f m more each frame\n", deep, -gets_faster);
        check(fabs(deep - DEEP) <= 0.004, "her hips go down and up by as much as was said");
        check(fabs(gets_faster + FALLS) <= 0.0006, "and at the top they fall as anything falls");
    }
}
static void she_gathers_and_springs(const struct result *r)
{
    static const double LATER = 0.05;                                /* frames after the middle of the beat, at the least */
    for (int top = FIRST_TOP; top < LAST_TOP; top += BEAT) {
        double down = 0, up = 0;                                     /* m a frame, the fastest */
        const int at = lowest(r, 0, top, top + BEAT);
        const double before = hips_high(r, 0, at - 1) - hips_high(r, 0, at), after = hips_high(r, 0, at + 1) - hips_high(r, 0, at), low = at - top + (before - after) / (2 * (before + after));    /* frames after the top, between two of them */
        for (int f = top; f < top + BEAT; f++) {
            const double by = hips_high(r, 0, f + 1) - hips_high(r, 0, f);
            down = fmax(down, -by), up = fmax(up, by);
        }
        if (low <= BEAT / 2 + LATER || up < down * 1.05) printf("  after frame %d she is at her lowest %.2f frames later, goes down by up to %.4f m a frame and up by %.4f\n", top, low, down, up);
        check(low > BEAT / 2 + LATER && up >= down * 1.05, "she sinks for longer than she takes to come up, and comes up faster");
    }
}
static void her_feet_stand_and_fly(const struct result *r)
{
    enum { MOST_IN_THE_AIR = 8 };                                    /* frames: a bounce of 0.045 m on this beat is 6 of them off the floor, and she may leave it half a frame sooner */
    static const double LIFTED = 0.002;                              /* m */
    double creeps = 0;
    int flies = 0, hangs = 0;
    for (int f = FIRST_TOP; f <= LAST_TOP; f++) {
        const struct posed p = at_frame(r, ELDREDA, 0, f), flat = at_frame(&stepping, ELDREDA, 0, f < SECOND_TOP ? ON_RIGHT : ON_LEFT);
        const int stands = f < SECOND_TOP ? RIGHT : 0, other = RIGHT - stands;
        const double floor = flat.at[TOE + stands].y;
        const bool is_near = abs(f - FIRST_TOP) <= MOST_IN_THE_AIR / 2 || abs(f - SECOND_TOP) <= MOST_IN_THE_AIR / 2 || abs(f - LAST_TOP) <= MOST_IN_THE_AIR / 2;
        const bool in_the_air = p.at[TOE + stands].y > floor + LIFTED && p.at[TOE + other].y > floor + LIFTED;
        flies += in_the_air;
        hangs += in_the_air && !is_near;
        if (!is_near) creeps = fmax(creeps, length_of(off(p.at[TOE + stands], flat.at[TOE + stands])));
    }
    if (!flies || hangs || creeps > 0.001) printf("  in the air for %d frames, %d of them while she should stand; a foot creeps by %.4f m\n", flies, hangs, creeps);
    check(flies > 0 && !hangs, "she is off the floor around each top, and at no other time");
    check(creeps <= 0.001, "a foot that stands stays on the spot where it stood before");
}
static double jumps(const struct result *r, int bone, int f)         /* degrees a frame, by which it turns faster or slower from this frame on */
{
    const struct posed before = at_frame(r, ELDREDA, 0, f - 1), p = at_frame(r, ELDREDA, 0, f), next = at_frame(r, ELDREDA, 0, f + 1);
    const struct turn came = then(p.round[bone], undone(before.round[bone])), went = then(next.round[bone], undone(p.round[bone])), t = then(went, undone(came));
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / PI;
}
static void the_leg_throws_her(const struct result *r)               /* and then goes on into the air without a jerk */
{
    static const double STRAIGHT = 34, KNEE_JUMPS = 3.5, FOOT_JUMPS = 0.5;    /* degrees; degrees a frame */
    for (int step = 0; step < 2; step++) {
        const int stands = step ? 0 : RIGHT, middle = FIRST_TOP + step * BEAT + BEAT / 2;
        const struct posed flat = at_frame(&stepping, ELDREDA, 0, middle);
        int last = middle;                                           /* frame in which it is down */
        for (int f = middle; f < middle + BEAT / 2; f++) { const struct posed p = at_frame(r, ELDREDA, 0, f); if (length_of(off(p.at[TOE + stands], flat.at[TOE + stands])) < 0.001) last = f; }
        const struct posed then_is = at_frame(r, ELDREDA, 0, last), before = at_frame(r, ELDREDA, 0, last - 1), next = at_frame(r, ELDREDA, 0, last + 1);
        const double bent = knee_folds(&then_is, stands), knee = fabs(knee_folds(&next, stands) - 2 * bent + knee_folds(&before, stands)), foot = jumps(r, FOOT + stands, last);
        printf("  in frame %d, the last one on the floor, the knee is bent by %.1f degrees, and goes by %.2f degrees a frame faster or slower from there on, the foot by %.2f\n", last, bent, knee, foot);
        check(bent <= STRAIGHT, "the leg that throws her up is all but straight as it leaves the floor");
        check(knee <= KNEE_JUMPS && foot <= FOOT_JUMPS, "and knee and foot go on into the air without a jerk");
    }
}
static void the_free_leg_folds(const struct result *r)
{
    const struct posed left_is_free = at_frame(r, ELDREDA, 0, ON_RIGHT), right_is_free = at_frame(r, ELDREDA, 0, ON_LEFT);
    const double thigh[] = { thigh_up(&left_is_free, 0), thigh_up(&right_is_free, RIGHT) }, knee[] = { knee_folds(&left_is_free, 0), knee_folds(&right_is_free, RIGHT) };
    for (int i = 0; i < 2; i++) {
        if (fabs(thigh[i] - 50) > 5 || fabs(knee[i] - 110) > 4) printf("  the %s thigh goes up by %.1f degrees, and the knee folds by %.1f\n", i ? "right" : "left", thigh[i], knee[i]);
        check(fabs(thigh[i] - 50) <= 5 && fabs(knee[i] - 110) <= 4, "in the middle of a step the free leg is as far up and folded as was said");
    }
}
static void it_snaps_up_and_holds(const struct result *r)            /* the left knee, in the step on the right foot */
{
    enum { HOLDS = 4 };                                              /* frames at the least, on this short beat */
    static const double ALL_BUT = 8;                                    /* degrees */
    double most = 0, in = 0, out = 0;                                /* degrees; degrees a frame, the fastest */
    int holds = 0;
    bool stops = false;
    for (int f = FIRST_TOP - 2; f <= SECOND_TOP; f++) { const struct posed p = at_frame(r, ELDREDA, 0, f); most = fmax(most, knee_folds(&p, 0)); }
    for (int f = FIRST_TOP - 2; f < SECOND_TOP; f++) {
        const struct posed p = at_frame(r, ELDREDA, 0, f), next = at_frame(r, ELDREDA, 0, f + 1);
        const double now = knee_folds(&p, 0), by = knee_folds(&next, 0) - now;
        in = fmax(in, by), out = fmax(out, -by);
        holds += now > most - ALL_BUT;
        stops |= now > most - ALL_BUT && fabs(by) < 0.01;
    }
    if (holds < HOLDS || in <= out || stops) printf("  the knee is held for %d frames, folds by up to %.1f degrees a frame and opens by %.1f\n", holds, in, out);
    check(in > out && holds >= HOLDS, "the free knee snaps up faster than it opens, and is held in between");
    check(!stops, "and even then it never stands still");
}
static void the_rest_goes_along(const struct result *r)
{
    static const int ABOVE[] = { SPINE2, HEAD, UPPER_ARM, HAND, UPPER_ARM + RIGHT, HAND + RIGHT };
    double shifts = 0;
    for (int f = COMES; f <= GONE; f++) {
        const struct posed is = at_frame(r, ELDREDA, 0, f), was = at_frame(&stepping, ELDREDA, 0, f);
        for (int i = 0; i < _countof(ABOVE); i++) shifts = fmax(shifts, length_of(off(off(is.at[ABOVE[i]], is.at[ALL]), off(was.at[ABOVE[i]], was.at[ALL]))));
    }
    if (shifts > 0.00001) printf("  above the hips something shifts by %.6f m\n", shifts);
    check(shifts <= 0.00001, "all above the hips goes along with them, and not a bit otherwise");
    check(only_there(r, ELDREDA, COMES, GONE) && same_file(r, &as_it_was, DRACAENE) && same_file(r, &as_it_was, LINDVERNE), "and nobody else, and nothing outside, is changed");
}

static double leans(const struct result *r, int f)                  /* degrees, by how much more her pelvis does to the front than it did */
{
    const struct posed is = at_frame(r, ELDREDA, 0, f), was = at_frame(&stepping, ELDREDA, 0, f);
    const struct place up = turned_by(then(is.round[ALL], undone(was.round[ALL])), (struct place){ 0, 1, 0 });
    return asin(times_each(up, turned_by(faces(yaw(f)), (struct place){ 0, 0, 1 }))) * 180 / PI;
}
static void her_pelvis_swings_too(void)
{
    static const int ABOVE[] = { SPINE2, HEAD, UPPER_ARM, HAND, UPPER_ARM + RIGHT, HAND + RIGHT };
    struct result r = hopping(HIPS_SWING, "pelvis_swings");
    for (int top = FIRST_TOP; top < LAST_TOP; top += BEAT) {
        const double high = leans(&r, top), low = leans(&r, lowest(&r, 0, top, top + BEAT));
        printf("  her pelvis leans to the front by %.2f degrees at the top after frame %d, and by %.2f at the lowest\n", high, top, low);
        check(high - low >= 1 && high - low <= 2 && high > 0 && low < 0, "her pelvis comes forward as she goes up and tucks under as she sinks, if the line asks the chest too");
    }
    double shifts = 0, turned = 0, aside = 0;
    for (int f = COMES; f <= GONE; f++) {
        const struct posed is = at_frame(&r, ELDREDA, 0, f), was = at_frame(&stepping, ELDREDA, 0, f);
        const struct place goes = off(is.at[SPINE], was.at[SPINE]);
        aside = fmax(aside, hypot(goes.x, goes.z));
        for (int i = 0; i < _countof(ABOVE); i++) {
            const struct turn t = then(is.round[ABOVE[i]], undone(was.round[ABOVE[i]]));
            shifts = fmax(shifts, length_of(off(off(is.at[ABOVE[i]], is.at[SPINE]), off(was.at[ABOVE[i]], was.at[SPINE]))));
            turned = fmax(turned, 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / PI);
        }
    }
    if (shifts > 0.00001 || turned > 0.01 || aside > 0.00001) printf("  above the pelvis something shifts by %.6f m and turns by %.4f degrees, and the back goes %.6f m aside\n", shifts, turned, aside);
    check(shifts <= 0.00001 && turned <= 0.01 && aside <= 0.00001, "and all above it stays as it was, and only goes up and down");
    her_feet_stand_and_fly(&r);
    free_result(&r);
}

static double between_stands(const struct result *r)                /* m over the floor, from where the right foot stands to where the left one does next */
{
    const struct posed on_right = at_frame(r, ELDREDA, 0, ON_RIGHT), on_left = at_frame(r, ELDREDA, 0, ON_LEFT);
    const struct place way = off(on_left.at[TOE], on_right.at[TOE + RIGHT]);
    return hypot(way.x, way.z);
}
static void no_foot_in_the_other(const struct result *apart)
{
    static const char TOO_NEAR[] = "change 370-414 Eldreda right-leg place right 0.17 comes 4 goes 4\n";    /* the made-up feet stand 0.2 m from each other */
    char both[300];
    sprintf_s(both, sizeof both, "%s%s", TOO_NEAR, HOPS);
    struct result near_each_other = hopping(TOO_NEAR, "too_near"), r = hopping(both, "gives_way");
    const double plain = between_stands(&near_each_other), now = between_stands(&r);
    printf("  feet %.4f m from each other, then %.4f; with room %.4f, then %.4f\n", plain, now, between_stands(&stepping), between_stands(apart));
    check(now > plain + 0.01, "a foot that would come down in the other one comes down beside it");
    check(fabs(between_stands(apart) - between_stands(&stepping)) < 0.001, "and where there is room no foot gives way");
    free_result(&near_each_other);
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 360-428 Eldreda hips,legs hops 0.05 50\n", "hops needs") && refused("change 360-428 Eldreda hips,legs hops 0.5 50 110\n", "hops needs") && refused("change 360-428 Eldreda hips,legs hops 0.05 50 170\n", "hops needs"), "hops wants to be told a bounce up to 0.2 m, and how far the thigh goes up and the knee folds");
    check(refused("change 360-428 Eldreda legs hops 0.05 50 110\n", "hops needs") && refused("change 360-428 Eldreda hips hops 0.05 50 110\n", "hops needs"), "and it is for hips and legs together");
    check(refused("change 360-428 Eldreda hips,legs hops 0.05 50 110 comes 10 goes 10\n", "a run of steps"), "and there has to be a run of steps");
    char too_deep[4000];
    sprintf_s(too_deep, sizeof too_deep, "%schange 360-428 Eldreda hips,legs hops 0.2 50 110 comes 10 goes 10\n", STEPS_ON_THE_SPOT);
    check(refused(too_deep, "cannot be hopped"), "a bounce that is too deep for the beat is refused, and not squeezed into it");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    stepping = changed(STEPS_ON_THE_SPOT, "stepping");
    struct result r = hopping(HOPS, "hops");
    she_falls_and_is_caught(&r);
    she_gathers_and_springs(&r);
    her_feet_stand_and_fly(&r);
    the_leg_throws_her(&r);
    the_free_leg_folds(&r);
    it_snaps_up_and_holds(&r);
    the_rest_goes_along(&r);
    her_pelvis_swings_too();
    no_foot_in_the_other(&r);
    what_cannot_be();
    free_result(&r);
    free_result(&stepping);
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
