/* test_change_counter.c: has a chest work against hips that sway, and hands drag behind their arms, and looks from outside whether they do, and nothing else.
 * In:     build/change.exe, and made-up dancers whose hips are made to sway first
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_counter"
#include "made_up_moves.h"

enum { COMES = 275, WHOLE = 295, GOES = 485, GONE = 505 };
#define SWAY "change 276-336 Eldreda hips turn 5 own-front comes 28 goes 28\nchange 320-380 Eldreda hips turn -5 own-front comes 28 goes 28\n" \
             "change 364-424 Eldreda hips turn 5 own-front comes 28 goes 28\nchange 408-468 Eldreda hips turn -5 own-front comes 28 goes 28\n"
static struct result swayed;                                         /* with these alone; her chest hangs on the hips and tilts along with them */

static struct turn since_built(const struct posed *p, int bone) { return then(p->round[bone], undone(built[bone].round)); }
static double side_up(const struct posed *p, int bone) { return asin(turned_by(since_built(p, bone), (struct place){ -1, 0, 0 }).y) * 180 / PI; }    /* degrees: her own left */
static double facing(const struct posed *p, int bone) { const struct place to = turned_by(since_built(p, bone), (struct place){ 0, 0, 1 }); return atan2(to.x, to.z) * 180 / PI; }

struct seen { double hips, chest, head, turn; };
static struct seen seen_at(const struct result *r, int outfit, int f)
{
    const struct posed p = at_frame(r, ELDREDA, outfit, f);
    return (struct seen){ side_up(&p, ALL), side_up(&p, SPINE2), side_up(&p, HEAD), facing(&p, SPINE2) - facing(&p, ALL) };
}
/* By how much one goes along with the other, counted from their middles. */
static double along(const double *with, const double *goes, int count)
{
    double a = 0, b = 0, both = 0, all = 0;
    for (int k = 0; k < count; k++) { a += with[k] / count; b += goes[k] / count; }
    for (int k = 0; k < count; k++) { both += (with[k] - a) * (goes[k] - b); all += (with[k] - a) * (with[k] - a); }
    return both / all;
}
struct on_the_whole { double hips, chest, head, turn; };             /* hips against how they swayed; chest and head for each degree of the hips; turn against how it turned */
static struct on_the_whole on_the_whole(const struct result *r, int outfit)
{
    double was_hips[GOES - WHOLE], was_turn[GOES - WHOLE], hips[GOES - WHOLE], chest[GOES - WHOLE], head[GOES - WHOLE], turn[GOES - WHOLE];
    for (int k = 0; k < GOES - WHOLE; k++) {
        const struct seen was = seen_at(&swayed, outfit, WHOLE + k), is = seen_at(r, outfit, WHOLE + k);
        was_hips[k] = was.hips, was_turn[k] = was.turn, hips[k] = is.hips, chest[k] = is.chest, head[k] = is.head, turn[k] = is.turn;
    }
    const int all = GOES - WHOLE;
    return (struct on_the_whole){ along(was_hips, hips, all), along(hips, chest, all), along(hips, head, all), along(was_turn, turn, all) };
}
static struct place went(const struct result *r, int outfit, int f, int bone)
{
    const struct posed is = at_frame(r, ELDREDA, outfit, f), was = at_frame(&swayed, ELDREDA, outfit, f);
    return off(is.at[bone], was.at[bone]);
}

/* ---- Chest and hips ---- */

static void the_chest_works_against_the_hips(void)
{
    struct result r = changed(SWAY "change 275-505 Eldreda chest,head,arms counter tilt 0.5 comes 20 goes 20\n", "against");
    double hands = 0, feet = 0, hips = 0, head = 0;
    for (int outfit = 0; outfit < 2; outfit++) {
        const struct on_the_whole was = on_the_whole(&swayed, outfit), is = on_the_whole(&r, outfit);
        if (was.chest < 0.9 || fabs(is.chest + 0.5) > 0.1) printf("  her chest tilted by %.2f for each degree of the hips, and now by %.2f\n", was.chest, is.chest);
        check(was.chest > 0.9 && fabs(is.chest + 0.5) <= 0.1, "her chest went along with the hips, and now tilts against them by as much as was said");
        if (fabs(is.head - was.head) > 0.5) printf("  her head by %.2f, and now by %.2f\n", was.head, is.head);
        check(fabs(is.head - was.head) <= 0.5, "her head goes along by a small part only");
        check(fabs(is.turn - 1) < 0.02, "and she turns as she did, as nothing was said of it");
    }
    for (int outfit = 0; outfit < 2; outfit++) for (int f = COMES; f <= GONE; f += 5) for (int right = 0; right < 2; right++) {
        hands = fmax(hands, length_of(went(&r, outfit, f, HAND + right * RIGHT)));
        feet = fmax(feet, length_of(went(&r, outfit, f, FOOT + right * RIGHT)));
        hips = fmax(hips, length_of(went(&r, outfit, f, ALL)));
        head = fmax(head, length_of(went(&r, outfit, f, HEAD)));
    }
    if (hands > 0.03 || feet > 0 || hips > 0 || head > 0.01) printf("  hands go %.4f m, feet %.4f, hips %.4f, head %.4f\n", hands, feet, hips, head);
    check(hands <= 0.03, "her hands stay where they were on the stage, but for the little by which arms that are all but straight have to stay so");
    check(feet == 0 && hips == 0, "so do feet and hips, which it is not for");
    check(head <= 0.01, "and the back bends as an S, so that the head stays over its spot");
    nothing_else_of(&r, ELDREDA, COMES, GONE, "she sways, and nothing slides or jumps");
    free_result(&r);

    r = changed(SWAY "change 275-505 Eldreda chest,head,arms counter tilt -0.4 comes 20 goes 20\n", "less-along");
    const double goes = on_the_whole(&r, 0).chest;
    if (fabs(goes - 0.4) > 0.1) printf("  %.2f\n", goes);
    check(fabs(goes - 0.4) <= 0.1, "less than 0 it still goes along with them, by so much");
    free_result(&r);
}

static double face_turns(const struct result *r, int outfit)     /* by how much further than before, for each degree by which the chest does */
{
    double face = 0, chest = 0;
    for (int f = WHOLE; f < GOES; f++) {
        const struct posed is = at_frame(r, ELDREDA, outfit, f), was = at_frame(&swayed, ELDREDA, outfit, f);
        const double further = facing(&is, SPINE2) - facing(&was, SPINE2);
        face += (facing(&is, HEAD) - facing(&was, HEAD)) * further;
        chest += further * further;
    }
    return face / chest;
}
static void the_chest_turns_further(void)
{
    struct result r = changed(SWAY "change 275-505 Eldreda chest,head,arms counter turn 1.5 comes 20 goes 20\n", "further");
    for (int outfit = 0; outfit < 2; outfit++) {
        const struct on_the_whole was = on_the_whole(&swayed, outfit), is = on_the_whole(&r, outfit);
        const double face = face_turns(&r, outfit);
        if (fabs(is.turn - 1.5) > 0.1 || fabs(is.chest - was.chest) > 0.05 || fabs(face - 0.25) > 0.1) printf("  it turns %.2f times as far, and tilts by %.2f, before by %.2f; the face goes along by %.2f\n", is.turn, is.chest, was.chest, face);
        check(fabs(is.turn - 1.5) <= 0.1, "her chest turns as many times as far on the hips as was said");
        check(fabs(is.chest - was.chest) <= 0.05, "and tilts as it did");
        check(fabs(face - 0.25) <= 0.1, "her face goes along by a quarter");
    }
    nothing_else_of(&r, ELDREDA, COMES, GONE, "she turns, and nothing slides or jumps");
    free_result(&r);
}

/* A chest that is turned all the while has another pose, not a wider sway. */
static void a_turn_that_stays_is_left_alone(void)
{
#define TURNED "change 270-509 Eldreda chest,head,arms turn 12 own-up comes 30 goes 30\n"
    struct result was = changed(TURNED, "turned"), r = changed(TURNED "change 275-505 Eldreda chest,head,arms counter turn 2 comes 20 goes 20\n", "turned-further"), plain = changed("change 275-505 Eldreda chest,head,arms counter turn 2 comes 20 goes 20\n", "plain-further");
    double off_it = 0;
    for (int f = 370; f <= 410; f++) off_it = fmax(off_it, fabs(seen_at(&r, 0, f).turn - seen_at(&was, 0, f).turn - (seen_at(&plain, 0, f).turn - seen_at(&as_it_was, 0, f).turn)));
    if (off_it > 4) printf("  %.2f degrees\n", off_it);
    check(off_it <= 4, "of a turn of 12 degrees that stays for four seconds little is doubled, as it is a pose and no sway");
    free_result(&plain);
    free_result(&r);
    free_result(&was);
}

/* So many times as far is held back more and more, as a back would break. */
static void a_back_bends_no_further(void)
{
#define WIDE "change 276-336 Eldreda hips turn 14 own-front comes 28 goes 28\nchange 320-380 Eldreda hips turn -14 own-front comes 28 goes 28\n"
    struct result was = changed(WIDE, "wide"), r = changed(WIDE "change 275-505 Eldreda chest,head counter tilt 3 comes 10 goes 20\n", "wide-against");
    double most = 0;
    for (int f = COMES; f <= GONE; f++) most = fmax(most, fabs(seen_at(&r, 0, f).chest - seen_at(&was, 0, f).chest));
    if (most > 20 || most < 15) printf("  %.1f degrees\n", most);
    check(most <= 20 && most >= 15, "her chest is tilted by 20 degrees more or less at most, whatever is asked for");
    free_result(&r);
    free_result(&was);
}

static void she_leans_besides(void)
{
    struct result r = changed(SWAY "change 275-505 Eldreda chest,head,arms counter lean -6 comes 20 goes 20\n", "leans");
    const struct on_the_whole was = on_the_whole(&swayed, 0), is = on_the_whole(&r, 0);
    double least = 90, most = -90, head = 0, hands = 0;
    for (int f = WHOLE; f <= GOES; f++) {
        const struct seen before = seen_at(&swayed, 0, f), now = seen_at(&r, 0, f);
        least = fmin(least, now.chest - before.chest), most = fmax(most, now.chest - before.chest), head = fmax(head, fabs(now.head - before.head));
        for (int right = 0; right < 2; right++) hands = fmax(hands, length_of(went(&r, 0, f, HAND + right * RIGHT)));
    }
    if (least < -6.5 || most > -5.5 || head > 2 || hands > 0.03) printf("  her chest leans by %.2f to %.2f, her head by up to %.2f, hands go %.4f m\n", least, most, head, hands);
    check(least >= -6.5 && most <= -5.5, "her chest leans by as many degrees as was said in every frame, less than 0 with her right shoulder up");
    if (fabs(is.chest - was.chest) > 0.05 || fabs(is.turn - 1) > 0.05) printf("  it tilts by %.3f for each degree of the hips, before by %.3f, and turns %.3f times as far\n", is.chest, was.chest, is.turn);
    check(fabs(is.chest - was.chest) <= 0.05 && fabs(is.turn - 1) <= 0.05, "and sways with the hips as it did");
    check(head <= 2 && hands <= 0.03, "her head goes along by a quarter, and her hands stay");
    nothing_else_of(&r, ELDREDA, COMES, GONE, "she leans over, and nothing slides or jumps");
    free_result(&r);
}

static void the_hips_too(void)
{
    struct result r = changed(SWAY "change 275-505 Eldreda hips,chest,head,arms counter hips 1.5 tilt 0.5 comes 20 goes 20\n", "hips");
    const struct on_the_whole is = on_the_whole(&r, 0);
    if (fabs(is.hips - 1.5) > 0.12 || fabs(is.chest + 0.5) > 0.12) printf("  hips %.2f times as far, chest %.2f\n", is.hips, is.chest);
    check(fabs(is.hips - 1.5) <= 0.12, "her hips tilt as many times as far as was said");
    check(fabs(is.chest + 0.5) <= 0.12, "and her chest against them as they go now");
    double feet = 0;
    for (int f = COMES; f <= GONE; f++) for (int right = 0; right < 2; right++) feet = fmax(feet, length_of(went(&r, 0, f, FOOT + right * RIGHT)));
    if (feet > 0.0002) printf("  feet go %.5f m\n", feet);
    check(feet <= 0.0002, "and her feet stay, on the floor and in the air");
    nothing_else_of(&r, ELDREDA, COMES, GONE, "hips that tilt further let nothing slide or jump");
    free_result(&r);
}

/* ---- Hands ---- */

/* A hand that lies on her belly would slide over it if it stayed on the stage. */
static void a_hand_on_her_body_goes_with_it(void)
{
    enum { MIDDLE = 390 };
    const struct posed was = at_frame(&as_it_was, ELDREDA, 0, MIDDLE);
    const struct place chest = was.at[SPINE2], hips = was.at[ALL], there = { (chest.x + hips.x) / 2, (chest.y + hips.y) / 2, (chest.z + hips.z) / 2 + 0.16 }, way = off(there, was.at[HAND]);    /* before the middle of her back, as she nearly faces the audience there */
    char lies[200], leans[400];
    snprintf(lies, sizeof lies, "change 330-450 Eldreda left-arm place left %.3f up %.3f front %.3f comes 40 goes 40\n", way.x, way.y, way.z);
    snprintf(leans, sizeof leans, "%schange 275-505 Eldreda chest,head,arms counter lean 10 comes 20 goes 20\n", lies);
    struct result on_it = changed(lies, "on-her-body"), r = changed(leans, "on-her-body-leans");
    const struct posed is = at_frame(&r, ELDREDA, 0, MIDDLE), before = at_frame(&on_it, ELDREDA, 0, MIDDLE);
    const struct place hand = before.at[HAND], carried = off(sum(is.at[SPINE2], turned_by(then(is.round[SPINE2], undone(before.round[SPINE2])), off(hand, before.at[SPINE2]))), hand);    /* as if it hung on the chest */
    const double goes = times_each(off(is.at[HAND], hand), one_long(carried)) / length_of(carried);
    if (goes < 0.25 || goes > 0.75) printf("  %.2f of the way of the chest, %.4f m\n", goes, length_of(carried));
    check(goes >= 0.25 && goes <= 0.75, "a hand that lies half way up her body goes along with it, by about half as much as her chest");
    free_result(&r);
    free_result(&on_it);
}

static struct place fingers_point(const struct posed *p, int right) { return one_long(off(p->at[FINGER + right * RIGHT], p->at[HAND + right * RIGHT])); }
static struct place from_chest(int outfit, int f, int hand) { const struct posed p = at_frame(&as_it_was, ELDREDA, outfit, f); return off(p.at[hand], p.at[SPINE2]); }
/* How much of the bending is against the pull that the arm had so many frames before, 1 if all of it. */
static double against_the_pull(const struct result *r, int outfit, int before)
{
    double against = 0, all = 0;
    for (int right = 0; right < 2; right++) for (int f = WHOLE; f <= GOES; f++) {
        const struct posed is = at_frame(r, ELDREDA, outfit, f), was = at_frame(&as_it_was, ELDREDA, outfit, f);
        const int hand = HAND + right * RIGHT;
        const struct place at = from_chest(outfit, f - before, hand), pull = off(off(from_chest(outfit, f - before + 1, hand), at), off(at, from_chest(outfit, f - before - 1, hand)));
        const struct place way = fingers_point(&was, right), across = off(pull, by(way, times_each(pull, way))), bent = off(fingers_point(&is, right), way);
        against -= times_each(across, bent);
        all += length_of(across) * length_of(bent);
    }
    return against / all;
}
static void a_hand_drags_behind(void)
{
    struct result r = changed("change 275-505 Eldreda hands drag 10 comes 20 goes 20\n", "drag");
    for (int outfit = 0; outfit < 2; outfit++) {
        double most = 0, arms = 0;
        for (int right = 0; right < 2; right++) for (int f = WHOLE; f <= GOES; f++) {
            const struct posed is = at_frame(&r, ELDREDA, outfit, f), was = at_frame(&as_it_was, ELDREDA, outfit, f);
            const int hand = HAND + right * RIGHT, elbow = FOREARM + right * RIGHT;
            most = fmax(most, degrees_between(fingers_point(&is, right), fingers_point(&was, right)));
            arms = fmax(arms, fmax(length_of(off(is.at[hand], was.at[hand])), length_of(off(is.at[elbow], was.at[elbow]))));
        }
        const double follows = against_the_pull(&r, outfit, 1), late = against_the_pull(&r, outfit, 4), early = against_the_pull(&r, outfit, -4);
        if (most > 6 || most < 3 || follows < 0.9 || late <= early) printf("  bent by up to %.1f degrees, %.3f of it against the pull of the frame before, %.3f of 4 frames before, %.3f of 4 frames after\n", most, follows, late, early);
        check(most <= 6 && most >= 3, "her hands bend, and by half of what was said only, as these arms swing slowly");
        check(follows >= 0.9, "each hangs over to where it is not pulled: back as the arm sets off, and on as it brakes");
        check(late > early, "and after its arm, as nothing drags ahead");
        check(arms == 0, "and the arms go as they went");
    }
    nothing_else_of(&r, ELDREDA, COMES, GONE, "hands that drag behind let nothing slide or jump");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 290-480 Eldreda chest counter\n", "counter needs") && refused("change 290-480 Eldreda chest counter tilt 0.5 tilt 0.6\n", "counter needs"), "counter wants to be told how much, once");
    check(refused("change 290-480 Eldreda chest counter tilt 3.5\n", "counter needs") && refused("change 290-480 Eldreda chest counter turn -1\n", "counter needs") && refused("change 290-480 Eldreda chest counter lean 16\n", "counter needs"), "and not too much");
    check(refused("change 290-480 Eldreda head,arms counter tilt 0.5\n", "counter needs"), "there is none without a chest");
    check(refused("change 290-480 Eldreda chest counter hips 1.4 tilt 0.5\n", "counter needs") && refused("change 290-480 Eldreda hips,chest counter tilt 0.5\n", "counter needs"), "the hips are among the parts if something is said of them, and only then");
    check(refused("change 290-480 Eldreda hands drag 41\n", "drag needs") && refused("change 290-480 Eldreda hands drag\n", "drag needs") && refused("change 290-480 Eldreda arms drag 10\n", "drag needs"), "drag is for hands, and by a number that a wrist can bear");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    swayed = changed(SWAY, "swayed");
    the_chest_works_against_the_hips();
    the_chest_turns_further();
    a_turn_that_stays_is_left_alone();
    a_back_bends_no_further();
    she_leans_besides();
    the_hips_too();
    a_hand_on_her_body_goes_with_it();
    a_hand_drags_behind();
    what_cannot_be();
    free_result(&swayed);
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
