/* test_change_look.c: has dancers look at the audience, at a hand, at each other and at the floor, and looks from outside where their faces and eyes point, which goes first, and that nothing else is touched.
 * In:     build/tools/change.exe, and made-up dancers
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_look"
#include "made_up_moves.h"

static const struct place AUDIENCE = { 0, 1.719, 7.968 }, MARKS_AT[THREE] = { { 1, 0, -0.85 }, { -1, 0, -0.85 }, { 0, 0, 0 } };    /* m; where the review room's camera stands as it starts */
enum { THERE = 330, UNTIL = 440 };                                    /* frames in which a line 290-480 is wholly there */
#define TURNED "change 280-490 Eldreda head turn 40\n"                 /* they face the audience almost by themselves: so first she has to look away */
static const char LOOKS[] = "change 290-480 Eldreda head look audience\n";

static struct turn room_turn(const struct posed *p, int bone) { return then(p->round[bone], undone(built[bone].round)); }
static struct place looks_along(const struct posed *p, int bone) { return turned_by(room_turn(p, bone), (struct place){ 0, 0, 1 }); }
static struct place between_eyes(const struct posed *p) { return by(sum(p->at[EYE], p->at[EYE + RIGHT]), 0.5); }
static struct place to_audience(const struct posed *p, int who) { return off(off(AUDIENCE, MARKS_AT[who]), between_eyes(p)); }
static double yaw_of(struct place way) { return atan2(way.x, way.z) * 180 / PI; }
static double leans(const struct posed *p)                            /* degrees, to her side */
{
    struct turn head = room_turn(p, HEAD);
    struct place ahead = turned_by(head, (struct place){ 0, 0, 1 }), up = turned_by(head, (struct place){ 0, 1, 0 }), side = one_long((struct place){ ahead.z, 0, -ahead.x });
    return asin(times_each(up, side)) * 180 / PI;
}
static double in_head(const struct result *r, const struct result *before, int outfit, int f, int bone)    /* degrees by which it is turned otherwise against what it hangs on than before */
{
    struct posed is = at_frame(r, ELDREDA, outfit, f), was = at_frame(before, ELDREDA, outfit, f);
    struct turn t = then(undone(was.own[bone]), is.own[bone]);
    return 2 * atan2(length_of((struct place){ t.x, t.y, t.z }), fabs(t.w)) * 180 / PI;
}

static void at_the_audience(void)
{
    struct result away = changed(TURNED, "away"), r = changed(TURNED "change 290-480 Eldreda head look audience\n", "audience");
    double face = 0, eye = 0, was_off = 0, lean = 0, hand = 0, apart = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = THERE; f <= UNTIL; f++) {
        struct posed p = at_frame(&r, ELDREDA, outfit, f), was = at_frame(&away, ELDREDA, outfit, f);
        struct place way = to_audience(&p, ELDREDA);
        face = fmax(face, degrees_between(looks_along(&p, HEAD), way));
        for (int right = 0; right < 2; right++) eye = fmax(eye, degrees_between(looks_along(&p, EYE + right * RIGHT), way));
        was_off = fmax(was_off, degrees_between(looks_along(&was, HEAD), way));
        lean = fmax(lean, fabs(leans(&p) - leans(&was)));
        hand = fmax(hand, length_of(off(p.at[HAND], was.at[HAND])));
        apart = fmax(apart, fabs(in_head(&r, &away, 0, f, EYE) - in_head(&r, &away, 1, f, EYE)));
    }
    printf("  her face is off by up to %.1f degrees, before by %.1f; her eyes by %.1f; her head leans otherwise by %.2f\n", face, was_off, eye, lean);
    check(was_off > 15, "she looks elsewhere before: this is what is to be changed");
    check(face <= 7, "her face points at the audience, but for the little that is left to the eyes and her own nods");
    check(eye <= 3.5, "her eyes are on the audience, but for their small jumps");
    check(lean <= 0.05, "her head leans to her side as before");
    check(hand == 0, "her arms stay where they were");
    check(apart <= 0.5, "her eyes go the same way in both outfits");
    nothing_else_of(&r, ELDREDA, 280, 490, "she looks at the audience, and nothing else is touched");
    check(in_head(&r, &away, 0, 294, EYE) > 1 && in_head(&r, &away, 0, 294, HEAD) < 0.1, "her eyes set out first");
    check(in_head(&r, &away, 0, 303, HEAD) > 0.5, "and her head follows");
    check(in_head(&r, &away, 0, 400, NECK) > 0.2 && in_head(&r, &away, 0, 400, SPINE2) < 0.01, "her neck does a share of it, and her chest none");
    free_result(&away);
    free_result(&r);
}

static void never_a_stare(void)
{
    struct result r = changed(LOOKS, "jumps");
    double least = INFINITY, most = -INFINITY, quickest = 0, before = 0;
    int calm = 0, frames = 0;
    for (int f = THERE; f <= UNTIL; f++) {
        struct posed p = at_frame(&r, ELDREDA, 0, f);
        double off_it = yaw_of(looks_along(&p, EYE)) - yaw_of(to_audience(&p, ELDREDA));
        if (f > THERE) { quickest = fmax(quickest, fabs(off_it - before)); calm += fabs(off_it - before) < 0.12; frames++; }
        least = fmin(least, off_it);
        most = fmax(most, off_it);
        before = off_it;
    }
    printf("  her eyes go %.1f degrees to and fro, by up to %.2f in a frame, and rest in %d frames of %d\n", most - least, quickest, calm, frames);
    check(most - least > 0.5 && quickest > 0.15, "in a long look her eyes jump a little");
    check(calm > frames * 0.6, "and rest in between");
    free_result(&r);
}

static void beside_it(void)
{
    struct result straight = changed(LOOKS, "straight"), aside = changed("change 290-480 Eldreda head look audience left 20 up 5\n", "aside");
    struct posed a = at_frame(&straight, ELDREDA, 0, 400), b = at_frame(&aside, ELDREDA, 0, 400);
    double turned = yaw_of(looks_along(&b, HEAD)) - yaw_of(looks_along(&a, HEAD)), eye = yaw_of(looks_along(&b, EYE)) - yaw_of(looks_along(&b, HEAD));
    printf("  her face is turned %.1f degrees further, her eyes %.1f back\n", turned, eye);
    check(turned > 13 && turned < 24, "her face points so much to the left, as the audience sees it");
    check(looks_along(&b, HEAD).y > looks_along(&a, HEAD).y + 0.03, "and a little up");
    check(eye < -4 && eye > -8, "and her eyes go back towards the audience, as far as eyes go");
    free_result(&straight);
    free_result(&aside);
}

/* How far off a way her face is on the whole; which: 0 her left hand, 1 her right hand, 2 Dracaene's face, 3 the floor before her. */
static double off_goal(const struct result *r, int which)
{
    double all = 0;
    for (int f = THERE; f <= UNTIL; f++) {
        struct posed p = at_frame(r, ELDREDA, 0, f), other = at_frame(r, DRACAENE, 0, f);
        struct place chest = looks_along(&p, SPINE2), ground = sum(by(one_long((struct place){ chest.x, 0, chest.z }), 2.5), (struct place){ 0, -between_eyes(&p).y, 0 });
        struct place way = which < 2 ? off(p.at[KNUCKLE + which * RIGHT], between_eyes(&p)) : which == 2 ? off(sum(between_eyes(&other), MARKS_AT[DRACAENE]), sum(between_eyes(&p), MARKS_AT[ELDREDA])) : ground;
        all += degrees_between(looks_along(&p, HEAD), way) / (UNTIL - THERE + 1);
    }
    return all;
}
static void elsewhere(void)
{
    static const char *const AT[] = { "left-hand", "right-hand", "Dracaene", "down" };
    for (int i = 0; i < _countof(AT); i++) {
        char line[80];
        sprintf_s(line, sizeof line, "change 290-480 Eldreda head look %s\n", AT[i]);
        struct result r = changed(line, AT[i]);
        double was = off_goal(&as_it_was, i), is = off_goal(&r, i);
        printf("  %s: off by %.0f degrees, before by %.0f\n", AT[i], is, was);
        check(is < was * 0.6, AT[i]);
        check(body_is_sound(&r, ELDREDA), "she is sound with it");
        free_result(&r);
    }
}

static void as_before_and_half(void)
{
    struct result r = changed("change 280-490 Eldreda head turn 30\nchange 290-480 Eldreda head look read\n", "read"), none = changed("change 290-480 Eldreda head look audience by 0\n", "none"), chest = changed("change 290-480 Eldreda chest,head look audience comes 12 goes 12\n", "chest");
    struct posed is = at_frame(&r, ELDREDA, 0, 400), was = at_frame(&as_it_was, ELDREDA, 0, 400);
    double back = degrees_between(looks_along(&is, HEAD), looks_along(&was, HEAD)), helps = fabs(turned_further(&chest, ELDREDA, 0, 400, SPINE2));
    printf("  %.1f degrees from where she looked before any change; her chest helps by %.1f\n", back, helps);
    check(back < 6, "read: she looks where she did before any change, though a line above turns her head");
    check(same_dances(&none, &as_it_was), "by 0 is no change at all");
    check(helps > 0.3 && helps < 5, "her chest helps a little if it is asked for; and a look takes comes and goes");
    free_result(&r);
    free_result(&none);
    free_result(&chest);
}

static void what_cannot_be(void)
{
    check(refused("change 290-480 Eldreda head look nowhere\n", "look needs"), "an unknown goal is refused");
    check(refused("change 290-480 Eldreda head look audience left\n", "look needs"), "a way without degrees is refused");
    check(refused("change 290-480 Eldreda head look Eldreda\n", "cannot look at herself"), "herself is refused");
    check(refused("change 290-480 Eldreda arms look audience\n", "look is for head"), "arms do not look");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    at_the_audience();
    never_a_stare();
    beside_it();
    elsewhere();
    as_before_and_half();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
