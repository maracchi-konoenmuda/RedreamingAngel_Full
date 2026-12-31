/* test_change_roll.c: has a foot that stands roll on to an edge of its shoe, turn its toes out and lift its heel, and looks from outside whether its ball stays on the spot and its sole on the floor.
 * In:     build/tools/change.exe, and made-up dancers in shoes
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_roll"
#include "made_up_moves.h"

enum { COMES = 340, WHOLE = 360, GOES = 430, GONE = 450 };            /* her right foot stands from 331 to 459 */
static struct turn turned_since(const struct result *r, int who, int outfit, int f, int bone)
{
    const struct posed is = at_frame(r, who, outfit, f), was = at_frame(&as_it_was, who, outfit, f);
    return then(is.round[bone], undone(was.round[bone]));
}

/* The most by which her ball is off its spot, and by which her sole is higher or lower than it was, m. */
static void on_floor(const struct result *r, int who, double *off_spot, double *off_floor)
{
    *off_spot = *off_floor = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = COMES; f <= GONE; f++) {
        const struct posed is = at_frame(r, who, outfit, f), was = at_frame(&as_it_was, who, outfit, f);
        const struct place moved = off(is.at[TOE + RIGHT], was.at[TOE + RIGHT]);
        *off_spot = fmax(*off_spot, hypot(moved.x, moved.z));
        *off_floor = fmax(*off_floor, fabs(lowest_of_sole(&is, 1) - lowest_of_sole(&was, 1)));
    }
    if (*off_spot > 0.0002 || *off_floor > 0.0005) printf("  the ball is %.4f m off its spot, the sole %.4f m off the floor\n", *off_spot, *off_floor);
}

static void on_to_an_edge(void)
{
    struct result r = changed("change 340-450 Eldreda right-foot roll inner 30 out 40\n", "edge");
    double tilt = 0, out = 0, inwards = 1, spot, floor;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = WHOLE; f <= GOES; f += 5) {
        const struct turn t = turned_since(&r, ELDREDA, outfit, f, FOOT + RIGHT);
        const struct place up = turned_by(t, (struct place){ 0, 1, 0 }), ahead = turned_by(t, (struct place){ 0, 0, 1 });    /* her feet look to the audience, and her right one is on the side of +x */
        tilt = fmax(tilt, fabs(degrees_between(up, (struct place){ 0, 1, 0 }) - 30));
        out = fmax(out, fabs(atan2(ahead.x, ahead.z) * 180 / PI - 40));
        inwards = fmin(inwards, times_each(up, (struct place){ -ahead.z, 0, ahead.x }));
    }
    if (tilt > 0.1 || out > 0.1) printf("  %.2f degrees from its edge, %.2f from how far it is out\n", tilt, out);
    check(tilt <= 0.1 && inwards > 0.4, "the shoe lies over by 30 degrees on to its inner edge");
    check(out <= 0.1, "its toes are out by 40");
    on_floor(&r, ELDREDA, &spot, &floor);
    check(spot <= 0.0002 && floor <= 0.0005, "in every frame its ball is over the same spot, and its lowest point as high as the sole was");
    int others = only_there(&r, ELDREDA, COMES, GONE) && same_file(&r, &as_it_was, DRACAENE);
    double other_foot = 0;
    for (int f = COMES; f <= GONE; f += 5) other_foot = fmax(other_foot, fmax(length_of(moved_by(&r, ELDREDA, 0, f, FOOT)), length_of(moved_by(&r, ELDREDA, 0, f, ALL))));
    check(others && body_is_sound(&r, ELDREDA) && other_foot < 0.0002, "her other foot and her hips stay, and nothing jumps");
    free_result(&r);
}

static void heel_up(void)
{
    struct result r = changed("change 340-450 Dracaene right-foot roll heel 20\n", "heel");
    double tilt = 0, toes = 0, higher = 1, spot, floor;
    for (int f = WHOLE; f <= GOES; f += 5) {
        const struct place up = turned_by(turned_since(&r, DRACAENE, 0, f, FOOT + RIGHT), (struct place){ 0, 1, 0 });
        tilt = fmax(tilt, fmax(fabs(degrees_between(up, (struct place){ 0, 1, 0 }) - 20), up.z > 0 ? 0 : 90));
        toes = fmax(toes, degrees_between(turned_by(turned_since(&r, DRACAENE, 0, f, TOE + RIGHT), (struct place){ 0, 1, 0 }), (struct place){ 0, 1, 0 }));
        higher = fmin(higher, moved_by(&r, DRACAENE, 0, f, FOOT + RIGHT).y);
    }
    on_floor(&r, DRACAENE, &spot, &floor);
    if (tilt > 0.1 || toes > 0.1 || higher < 0.03) printf("  %.2f degrees from it, toes turned by %.2f, the ankle %.3f m higher\n", tilt, toes, higher);
    check(tilt <= 0.1 && higher >= 0.03, "her heel goes up");
    check(toes <= 0.1 && spot <= 0.0002 && floor <= 0.0005, "over toes that stay flat where they are");
    free_result(&r);
}

/* Where her right shoe ends behind on the floor: of its lowest points as she is built the one furthest behind. */
static struct place heel_of(const struct posed *p)
{
    enum { SHOE = 3 };                                       /* of PARTS: her right heel */
    double least = 1, behind = 1;
    struct place heel = { 0 };
    for (int i = 0; i < PARTS[SHOE].count; i++) least = fmin(least, point_of(&PARTS[SHOE], i, p->moonlit).y);
    for (int i = 0; i < PARTS[SHOE].count; i++) {
        const struct place at = point_of(&PARTS[SHOE], i, p->moonlit);
        if (at.y > least + 0.01 || at.z >= behind) continue;
        behind = at.z;
        heel = at;
    }
    return hangs(p, PARTS[SHOE].bone, heel);
}
static void toes_up(void)
{
    struct result r = changed("change 340-450 Lindverne right-foot roll toes 20\n", "toes");
    double tilt = 0, together = 0, slides = 0, sinks = 0, higher = 1;
    for (int f = COMES; f <= GONE; f++) {
        const struct posed is = at_frame(&r, LINDVERNE, 0, f), was = at_frame(&as_it_was, LINDVERNE, 0, f);
        const struct place heel = heel_of(&is), before = heel_of(&was);
        slides = fmax(slides, hypot(heel.x - before.x, heel.z - before.z));
        sinks = fmax(sinks, fabs(lowest_of_sole(&is, 1) - lowest_of_sole(&was, 1)));
        if (f < WHOLE || f > GOES) continue;
        const struct place up = turned_by(turned_since(&r, LINDVERNE, 0, f, FOOT + RIGHT), (struct place){ 0, 1, 0 }), of_toes = turned_by(turned_since(&r, LINDVERNE, 0, f, TOE + RIGHT), (struct place){ 0, 1, 0 });
        tilt = fmax(tilt, fmax(fabs(degrees_between(up, (struct place){ 0, 1, 0 }) - 20), up.z < 0 ? 0 : 90));
        together = fmax(together, degrees_between(up, of_toes));
        higher = fmin(higher, moved_by(&r, LINDVERNE, 0, f, TOE + RIGHT).y);
    }
    printf("  %.2f degrees from it, the toes %.2f from the foot and %.3f m higher; the heel slides %.4f m, the sole is %.4f m off the floor\n", tilt, together, higher, slides, sinks);
    check(tilt <= 0.1 && together <= 0.1 && higher >= 0.03, "her toes go up with the whole shoe");
    check(slides <= 0.006 && sinks <= 0.0005, "over a heel that stays where it is on the floor");
    check(only_there(&r, LINDVERNE, COMES, GONE) && body_is_sound(&r, LINDVERNE), "and nothing else moves or jumps");
    free_result(&r);
}

/* It is said while the line is written, and not only by the check at the end of a make. */
static void further_than_feet_go(void)
{
    struct result r = changed("change 340-450 Eldreda right-foot roll inner 50 out 60\n", "bent");
    int degrees = 0, frame = 0;
    const char *at = strstr(said, "HER RIGHT FOOT IS BENT by ");
    check(at && sscanf(at, "HER RIGHT FOOT IS BENT by %d degrees on her shin at frame %d", &degrees, &frame) == 2 && !strstr(said, "LEFT FOOT IS BENT"), "a foot that is bent on its shin further than feet go is told, and which");
    double most = 0;
    for (int f = COMES; f <= GONE; f++) {
        const struct posed is = at_frame(&r, ELDREDA, 0, f);
        const struct turn now = is.own[FOOT + RIGHT], then_built = built[FOOT + RIGHT].turn;    /* both as her shin sees them */
        most = fmax(most, 2 * acos(fmin(fabs(now.x * then_built.x + now.y * then_built.y + now.z * then_built.z + now.w * then_built.w), 1)) * 180 / PI);
    }
    printf("  told %d degrees at frame %d; it is %.1f\n", degrees, frame, most);
    check(fabs(degrees - most) <= 0.6 && frame >= WHOLE && frame <= GOES, "by how much, and when it is most");
    free_result(&r);
    r = changed("change 340-450 Eldreda right-foot roll inner 20 out 30\n", "bent-less");
    check(!strstr(said, "IS BENT"), "of one within that nothing is said");
    free_result(&r);
    r = changed("change 340-450 Eldreda right-foot roll inner 50 out 60\nchange 340-450 Eldreda right-foot roll outer 40 in 50\n", "bent-back");
    check(!strstr(said, "IS BENT"), "nor of one that a later line bends back");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 340-450 Eldreda right-leg roll inner 30\n", "roll needs") && refused("change 340-450 Eldreda right-foot roll inner 90\n", "roll needs") && refused("change 340-450 Eldreda right-foot roll heel 20 toes 10\n", "roll needs") && refused("change 340-450 Eldreda right-foot roll inner 20 outer 10\n", "roll needs"), "a foot rolls one way, as far as an ankle goes");
    check(refused("change 340-450 Eldreda right-foot place up 0.05\n", "say right-leg"), "where a foot goes, its leg takes it");
    check(refused("change 340-450 Eldreda right-foot roll inner 50 out 80 comes 1\n", "too fast"), "and it does not jump there");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    on_to_an_edge();
    heel_up();
    toes_up();
    further_than_feet_go();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
