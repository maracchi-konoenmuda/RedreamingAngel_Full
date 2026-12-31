/* test_change_steady.c: has a dancer be steadied whose ways are full of small ripples that the test knows, and looks from outside whether these are gone, and nothing else is.
 * In:     build/tools/change.exe, and made-up dancers who go to one side with a hop on the way back, and whose arms go up and down again, all of it with ripples; in between they hold their pose. Others whose arms alone ripple, who bounce, who stand on legs that are all but straight, and whose knees and feet ripple while they step, swing a knee, lift a heel, kick, hang their feet down and rock on their shoes
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_steady"
#define SOLES_ASIDE_IN_MOONLIT 0.03                                  /* m; so a shoe that rocks stands on another edge there, and soles that were taken from the wrong outfit are seen */
#include "made_up_moves.h"

/* ---- How they dance here ---- */

enum { COMES = 275, WHOLE = 295, GOES = 485, GONE = 505 };           /* the change */
enum { SETS_OFF = 300, ARRIVES = 370, HOLDS_FROM = 380, HOLDS_UNTIL = 410, TURNS_BACK = 420, IS_BACK = 490 };    /* she goes over, holds it, and goes back */
enum { HOPS_AT = 440, HOPS_FOR = 14 };                               /* frames to either side */
static const double GOES_OVER = 0.2, HOP = 0.04, HIPS_AT = 0.85, RIPPLES = 0.006, DRIFTS = 0.003;    /* m; a ripple goes so far to either side, and slowly she drifts so far besides */
static double wave(int f, int frames) { return sin(2 * PI * f / frames); }
static double over(int f) { return from_to(f, SETS_OFF, ARRIVES) - from_to(f, TURNS_BACK, IS_BACK); }
static double hop(int f) { const double k = abs(f - HOPS_AT) < HOPS_FOR ? cos(PI / 2 * (f - HOPS_AT) / HOPS_FOR) : 0; return HOP * k * k; }
static struct place hips_ripple(int who, int at)
{
    const int f = at + BEGINS;
    (void)who;
    return (struct place){ GOES_OVER * over(f) + RIPPLES * wave(f, 14) + DRIFTS * wave(f, 90), HIPS_AT + hop(f), 0.5 * RIPPLES * wave(f, 17) };
}
static double elbow_here(int f) { return 50 + 20 * over(f) + wave(f, 12); }    /* degrees */
static double elbow_bone_here(int who, int moonlit, int at, int right) { (void)who; (void)moonlit; (void)right; return ELBOW_GOES * elbow_here(at + BEGINS) * PI / 180; }

static struct turn back_is(int f) { return round_about((struct place){ 0.3, 1, 0 }, 8 * over(f) + 0.7 * wave(f, 14)); }

/* In Moonlit her left upper arm has a movement of its own, turned further out in the room as if it kept clear of a skirt, and her forearm goes on borrowing its own. All ripples up to a bone, on top of each other, are less than what that bone may be turned elsewhere. */
static int they_ripple(int who, int moonlit, int b, int at, struct turn *own)
{
    const int right = b >= OF_LEFT && b < SKIRT, of = right ? b - RIGHT : b, f = at + BEGINS;
    const struct place y = { 0, 1, 0 }, z = { 0, 0, 1 };
    if (b >= SKIRT) return 0;
    if (of == SPINE1) *own = back_is(f);
    else if (of == HEAD) *own = round_about((struct place){ 0.2, 1, 0 }, 10 * over(f) + 0.8 * wave(f, 13));
    else if (of == UPPER_ARM) *own = then(built[b].turn, then(round_about(y, (right ? -1 : 1) * (25 * over(f) + 0.8 * wave(f, 13))), round_about(z, right ? 15 : 5)));
    else if (of == FOREARM) *own = then(built[b].turn, round_about(z, elbow_here(f)));
    else if (of == HAND) *own = then(built[b].turn, round_about((struct place){ 1, 0, 0 }, 10 * over(f) + wave(f, 11)));
    else if (of == FINGER) *own = then(built[b].turn, round_about(z, 10 + 15 * over(f) + wave(f, 10)));
    else return they_move(who, moonlit, b, at, own);
    const struct turn hangs_on = then(back_is(f), built[CLAVICLE].round);
    if (moonlit && b == UPPER_ARM) *own = then(undone(hangs_on), then(round_about(z, 10 + 15 * over(f)), then(hangs_on, *own)));
    return MOVES;
}

/* ---- What is looked at ---- */

static const double METRES = 0.01, DEGREES = 2, A_BIT = 1e-4;        /* what is asked for; and of a metre and of a degree what numbers in a file leave open */
static const struct { int bone; double may; } STEADIED[] = {
    { ALL, 1 }, { SPINE, 1 }, { SPINE1, 1 }, { SPINE2, 1 }, { NECK, 1 }, { HEAD, 1.25 }, { CLAVICLE, 1 }, { UPPER_ARM, 1.25 }, { FOREARM, 1.5 }, { HAND, 2 },
    { CLAVICLE + RIGHT, 1 }, { UPPER_ARM + RIGHT, 1.25 }, { FOREARM + RIGHT, 1.5 }, { HAND + RIGHT, 2 },
};
static double apart(struct turn a, struct turn b) { const struct turn t = then(a, undone(b)); return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / PI; }    /* degrees */
static struct place is_at(const struct result *r, int outfit, int f, int bone) { const struct posed p = at_frame(r, ELDREDA, outfit, f); return p.at[bone]; }
static struct turn round_of(const struct result *r, int outfit, int f, int bone) { const struct posed p = at_frame(r, ELDREDA, outfit, f); return p.round[bone]; }
static struct turn own_of(const struct result *r, int outfit, int f, int bone) { const struct posed p = at_frame(r, ELDREDA, outfit, f); return p.own[bone]; }
static double hips_x(const struct result *r, int outfit, int f) { return is_at(r, outfit, f, ALL).x; }

/* How long the way of a bone is there and back: of its turn in the room, or, for a finger, on its hand; degrees. */
static double turned_there_and_back(const struct result *r, int outfit, int bone, int from, int until)
{
    double all = 0;
    for (int f = from + 1; f <= until; f++) {
        const struct posed a = at_frame(r, ELDREDA, outfit, f - 1), b = at_frame(r, ELDREDA, outfit, f);
        all += is_finger(bone) ? apart(b.own[bone], a.own[bone]) : apart(b.round[bone], a.round[bone]);
    }
    return all;
}
static double hips_there_and_back(const struct result *r, int outfit, int from, int until)    /* m */
{
    double all = 0;
    for (int f = from + 1; f <= until; f++) all += fabs(hips_x(r, outfit, f) - hips_x(r, outfit, f - 1));
    return all;
}

static void a_hold_is_still(const struct result *r, int outfit)
{
    static const int LOOKED_AT[] = { SPINE1, SPINE2, HEAD, UPPER_ARM, FOREARM, HAND, FINGER, UPPER_ARM + RIGHT, FOREARM + RIGHT, HAND + RIGHT, FINGER + RIGHT };
    static const double MAY_DRIFT = 0.0025;                          /* m in half a second; by smoothness alone it would be 0.0044 */
    double was = hips_there_and_back(&as_it_was, outfit, HOLDS_FROM, HOLDS_UNTIL), is = hips_there_and_back(r, outfit, HOLDS_FROM, HOLDS_UNTIL);
    if (is >= was / 10) printf("  hips: %.4f m there and back, and before %.4f\n", is, was);
    check(is < was / 10, "her hips stand still in a hold in which they went to and fro");
    const double drifts = fabs(hips_x(r, outfit, HOLDS_UNTIL) - hips_x(r, outfit, HOLDS_FROM));
    if (drifts > MAY_DRIFT) printf("  the hips drift by %.5f m\n", drifts);
    check(drifts <= MAY_DRIFT, "and drift on by less than the ripples and the drift before had them");
    int still = 1;
    for (int i = 0; i < _countof(LOOKED_AT); i++) {
        was = turned_there_and_back(&as_it_was, outfit, LOOKED_AT[i], HOLDS_FROM, HOLDS_UNTIL);
        is = turned_there_and_back(r, outfit, LOOKED_AT[i], HOLDS_FROM, HOLDS_UNTIL);
        if (is >= was / 10) { printf("  %s: %.3f degrees there and back, and before %.3f\n", built[LOOKED_AT[i]].name, is, was); still = 0; }
    }
    check(still, "and so do back, head, arms, hands and fingers");
}

static int half_way(const struct result *r, int outfit) { int f = SETS_OFF; while (f < ARRIVES && hips_x(r, outfit, f) < GOES_OVER / 2) f++; return f; }
static void a_way_goes_straight_there(const struct result *r, int outfit)
{
    static const double TURNS_BACK_BY = 0.0002;                      /* m; less than anybody sees */
    const double long_was = hips_there_and_back(&as_it_was, outfit, SETS_OFF, HOLDS_FROM), far_was = hips_x(&as_it_was, outfit, HOLDS_FROM) - hips_x(&as_it_was, outfit, SETS_OFF);
    const double is_long = hips_there_and_back(r, outfit, SETS_OFF, HOLDS_FROM), is_far = hips_x(r, outfit, HOLDS_FROM) - hips_x(r, outfit, SETS_OFF), ends = hips_x(r, outfit, ARRIVES + 2);
    if (is_long - is_far > TURNS_BACK_BY || fabs(ends - GOES_OVER) > METRES || abs(half_way(r, outfit) - (SETS_OFF + ARRIVES) / 2) > 1) printf("  %.4f m back on the way, and before %.4f; at its end at %.4f m, half way in frame %d\n", (is_long - is_far) / 2, (long_was - far_was) / 2, ends, half_way(r, outfit));
    check(long_was - far_was > 20 * TURNS_BACK_BY, "before, she went back again and again on the way over");
    check(is_long - is_far <= TURNS_BACK_BY, "now she goes there without once turning back");
    check(fabs(ends - GOES_OVER) <= METRES && abs(half_way(r, outfit) - (SETS_OFF + ARRIVES) / 2) <= 1, "and gets there when she did");
}

/* No further than so many metres and degrees, but close to that somewhere, as there are ripples enough. */
static void it_stays_near(const struct result *r, int outfit)
{
    double hips = 0, least_used = 1, fingers = 0;
    int right = 1;
    for (int f = COMES; f <= GONE; f++) hips = fmax(hips, length_of(moved_by(r, ELDREDA, outfit, f, ALL)));
    for (int i = 0; i < _countof(STEADIED); i++) {
        double most = 0;
        for (int f = COMES; f <= GONE; f++) most = fmax(most, apart(round_of(r, outfit, f, STEADIED[i].bone), round_of(&as_it_was, outfit, f, STEADIED[i].bone)));
        if (most > STEADIED[i].may * DEGREES + 0.01) { printf("  %s is turned %.3f degrees elsewhere\n", built[STEADIED[i].bone].name, most); right = 0; }
        if (STEADIED[i].bone != ALL && STEADIED[i].bone != SPINE) least_used = fmin(least_used, most / (STEADIED[i].may * DEGREES));    /* these two have no ripples */
    }
    for (int side = 0; side < 2; side++) for (int k = FINGER; k <= KNUCKLE; k++) for (int f = COMES; f <= GONE; f++)
        fingers = fmax(fingers, apart(own_of(r, outfit, f, k + side * RIGHT), own_of(&as_it_was, outfit, f, k + side * RIGHT)));
    if (hips > METRES + A_BIT || hips < METRES / 2 || least_used < 0.2 || fingers > DEGREES + 0.01) printf("  hips %.5f m elsewhere, fingers %.3f degrees, and the bone that uses its room least %.2f of it\n", hips, fingers, least_used);
    check(hips <= METRES + A_BIT && right, "she is nowhere further from where she was than was said, neither by metres nor by degrees");
    check(fingers <= DEGREES + 0.01, "nor are her fingers on her hands");
    check(hips > METRES / 2 && least_used >= 0.2, "and all that rippled is somewhere else than before");
}

/* m; a fifth of what is asked for, by which a swing may end elsewhere, and a bit */
static const double STAYS_AS_HIGH = 0.0022;
/* Where she is highest or, up: -1, lowest between these frames, and in the middle of which ones. */
static double ends_at(const struct result *r, int outfit, int from, int until, double up, double *middle)
{
    static const double AS_HIGH = 0.0003;                            /* m; the highest frames lie so close to each other */
    double top = -1;
    int first = 0, last = 0;
    for (int f = from; f <= until; f++) top = fmax(top, up * is_at(r, outfit, f, ALL).y);
    for (int f = from; f <= until; f++) if (up * is_at(r, outfit, f, ALL).y > top - AS_HIGH) { if (!first) first = f; last = f; }
    *middle = (first + last) / 2.0;
    return up * top;
}
static void a_hop_stays(const struct result *r, int outfit)
{
    double at, top = ends_at(r, outfit, HOPS_AT - HOPS_FOR, HOPS_AT + HOPS_FOR, 1, &at);
    if (fabs(top - HIPS_AT - HOP) > STAYS_AS_HIGH || fabs(at - HOPS_AT) > 1) printf("  the hop goes up to %.4f m, in frame %.1f\n", top, at);
    check(fabs(top - HIPS_AT - HOP) <= STAYS_AS_HIGH, "a hop that is higher than the ripples stays as high");
    check(fabs(at - HOPS_AT) <= 1, "and at its moment");
}

static void feet_stay(const struct result *r, int outfit)
{
    double most = 0, turned = 0;
    for (int right = 0; right < 2; right++) for (int f = COMES; f <= GONE; f++) for (int b = FOOT; b <= TOE; b++) {
        most = fmax(most, length_of(moved_by(r, ELDREDA, outfit, f, b + right * RIGHT)));
        turned = fmax(turned, apart(round_of(r, outfit, f, b + right * RIGHT), round_of(&as_it_was, outfit, f, b + right * RIGHT)));
    }
    if (most > A_BIT || turned > 0.05) printf("  a foot is %.5f m elsewhere, and turned by %.3f degrees\n", most, turned);
    check(most <= A_BIT && turned <= 0.05, "her feet are where they were, in each frame, and her legs bend for that");
}

static void small_bones_go_along(const struct result *r)
{
    double most = 0;
    for (int right = 0; right < 2; right++) for (int f = WHOLE; f <= GOES; f++) {
        const struct posed is = at_frame(r, ELDREDA, 0, f);
        most = fmax(most, fabs(track_at(&r->dances[ELDREDA][0], 0, ELBOW + right * RIGHT, f - BEGINS)[1] - built[ELBOW + right * RIGHT].place.y - ELBOW_GOES * elbow_bends(&is, right) * PI / 180));
    }
    if (most > 0.0002) printf("  the small bone of an elbow is %.5f m off\n", most);
    check(most <= 0.0002, "the small bones at her elbows go with them as they always do");
}

static void ripples_go(void)
{
    struct result r = changed("change 275-505 Eldreda hips,chest,head,arms steady 0.01 2 comes 20 goes 20\n", "steady");
    for (int outfit = 0; outfit < 2; outfit++) {
        a_hold_is_still(&r, outfit);
        a_way_goes_straight_there(&r, outfit);
        it_stays_near(&r, outfit);
        a_hop_stays(&r, outfit);
        feet_stay(&r, outfit);
    }
    small_bones_go_along(&r);
    nothing_else_of(&r, ELDREDA, COMES, GONE, "outside of the change all is as it was, bit by bit, and in it nothing slides or jumps");
    free_result(&r);
}

/* A line that sets in while she is on her way knows where she came from: with a free end there she would be steadied otherwise than by a line that begins before. */
static void ends_are_not_free(void)
{
    enum { SETS_IN = 335, IS_THERE = 345, ENDS = 455, BEGINS_TO_GO = 445 };
    static const double SAME_WAY = 0.002;                            /* m; a fifth of what is asked for */
    struct result all = changed("change 275-505 Eldreda hips,chest,head,arms steady 0.01 2 comes 20 goes 20\n", "whole"), part = changed("change 335-455 Eldreda hips,chest,head,arms steady 0.01 2 comes 10 goes 10\n", "part");
    double most = 0;
    int at = 0;
    for (int f = IS_THERE; f <= BEGINS_TO_GO; f++) { const double by = length_of(off(is_at(&part, 0, f, ALL), is_at(&all, 0, f, ALL))); if (by > most) { most = by; at = f; } }
    if (most > SAME_WAY) printf("  her hips are %.4f m elsewhere in frame %d\n", most, at);
    check(most <= SAME_WAY, "a line that begins and ends on the way steadies her as one does that goes on");
    check(only_there(&part, ELDREDA, SETS_IN, ENDS), "and changes nothing beyond its ends");
    free_result(&all);
    free_result(&part);
}

/* A hand that goes elsewhere has her elbow bend otherwise in Moonlit than in the default outfit, from which the forearm is borrowed: also then what is seen may go no further. */
static void lines_before_count(void)
{
    static const char GOES[] = "change 275-505 Eldreda left-arm place up 0.1 left 0.05 comes 20 goes 20\n";
    char both_lines[256];
    sprintf_s(both_lines, sizeof both_lines, "%schange 275-505 Eldreda arms steady 0 2 comes 20 goes 20\n", GOES);
    struct result before = changed(GOES, "moved"), r = changed(both_lines, "moved-and-steady");
    int right = 1;
    for (int i = 0; i < _countof(STEADIED); i++) {
        double most = 0;
        for (int f = COMES; f <= GONE; f++) most = fmax(most, apart(round_of(&r, 1, f, STEADIED[i].bone), round_of(&before, 1, f, STEADIED[i].bone)));
        if (most > STEADIED[i].may * DEGREES + 0.05) { printf("  %s is turned %.3f degrees elsewhere in Moonlit\n", built[STEADIED[i].bone].name, most); right = 0; }
    }
    check(right, "in Moonlit too an arm that another line has moved is steadied by no more than was said");
    free_result(&before);
    free_result(&r);
}

/* ---- A bounce ---- */

enum { BOUNCE = 24, BOUNCES_FROM = 312, BOUNCES_UNTIL = 408 };       /* frames; four times, as to the beats of a song */
static const double BOUNCE_UP = 0.03;                                /* m from low to top: not much more than ripples can have */
static double bounce(int f) { return f > BOUNCES_FROM && f < BOUNCES_UNTIL ? BOUNCE_UP * (1 - cos(2 * PI * (f - BOUNCES_FROM) / BOUNCE)) / 2 : 0; }
static struct place hips_bounce(int who, int at) { (void)who; return (struct place){ 0, HIPS_AT + bounce(at + BEGINS), 0 }; }
static void dance_anew(struct place (*hips)(int who, int at), int (*moves)(int who, int moonlit, int b, int at, struct turn *own), double (*elbow)(int who, int moonlit, int at, int right))
{
    hips_go = hips;
    danced = moves;
    elbow_goes = elbow;
    make_all();
    free_result(&as_it_was);
    as_it_was = read_result("movement", "6_characters_and_dance");
}
static void a_bounce_stays(void)
{
    int right = 1;
    dance_anew(hips_bounce, they_move, elbow_bone_goes);
    struct result r = changed("change 275-505 Eldreda hips steady 0.01 2 comes 20 goes 20\n", "bounce");
    for (int k = 1; k < 2 * (BOUNCES_UNTIL - BOUNCES_FROM) / BOUNCE; k++) {    /* each top and each low between the first top and the last */
        const int f = BOUNCES_FROM + k * BOUNCE / 2;
        double at;
        const double is = ends_at(&r, 0, f - BOUNCE / 4, f + BOUNCE / 4, k % 2 ? 1 : -1, &at);
        if (fabs(is - HIPS_AT - bounce(f)) <= STAYS_AS_HIGH && fabs(at - f) <= 1) continue;
        printf("  the bounce ends at %.4f m in frame %.1f, and before at %.4f in frame %d\n", is, at, HIPS_AT + bounce(f), f);
        right = 0;
    }
    check(right, "a bounce that is but half as large again as ripples can be goes on as high and as low, when it did");
    free_result(&r);
}

/* With `level` her hips go calmly along the floor, however far they rise and sink by less than a ripple. */
static struct place hips_ripple_all_ways(int who, int at)
{
    struct place p = hips_ripple(who, at);
    p.y += RIPPLES * wave(at + BEGINS, 16);
    return p;
}
static void level_leaves_her_height(void)
{
    static const double AS_HIGH = 0.0005;                            /* m */
    dance_anew(hips_ripple_all_ways, they_move, elbow_bone_goes);
    struct result r = changed("change 275-505 Eldreda hips steady 0.01 0 level comes 20 goes 20\n", "level");
    double most = 0;
    for (int outfit = 0; outfit < 2; outfit++) {
        for (int f = COMES; f <= GONE; f++) most = fmax(most, fabs(moved_by(&r, ELDREDA, outfit, f, ALL).y));
        const double was = hips_there_and_back(&as_it_was, outfit, HOLDS_FROM, HOLDS_UNTIL), is = hips_there_and_back(&r, outfit, HOLDS_FROM, HOLDS_UNTIL);
        if (is >= was / 10) printf("  hips: %.4f m there and back, and before %.4f\n", is, was);
        check(is < was / 10, "steadied level, her hips stand still along the floor in a hold");
        feet_stay(&r, outfit);
    }
    if (most > AS_HIGH) printf("  her hips are up to %.5f m higher or lower\n", most);
    check(most <= AS_HIGH, "and rise and sink as they did");
    free_result(&r);
}

/* ---- Arms and head alone, which ripple as far as they may ---- */

static int ripples_add_up;                                           /* whether each bone ripples so far on the one that it hangs on, and all at once; else each so far in the room */
static double ripples_by(int bone)                                   /* degrees to either side: all but as far as it may be turned elsewhere */
{
    for (int i = 0; i < _countof(STEADIED); i++) if (STEADIED[i].bone == bone) return 0.95 * STEADIED[i].may * DEGREES;
    return 0;
}
static double ripples_in_room(int of) { const int on = of == HAND ? FOREARM : of == FOREARM ? UPPER_ARM : CLAVICLE; return ripples_by(of) + (ripples_add_up && of != CLAVICLE && of != HEAD ? ripples_in_room(on) : 0); }
static struct turn arm_in_room(int b, int at)                        /* as built, but with bent elbows, and rippling about one axis of the room */
{
    const struct place z = { 0, 0, 1 };
    const int of = b >= OF_LEFT ? b - RIGHT : b;
    if (of != HEAD && (of < CLAVICLE || of > HAND)) return built[b].round;
    const struct turn bent = of == FOREARM ? then(built[b].round, round_about(z, 30)) : of == HAND ? then(then(built[built[b].parent].round, round_about(z, 30)), built[b].turn) : built[b].round;
    return then(round_about(z, ripples_in_room(of) * wave(at, 14)), bent);
}
static int arms_ripple(int who, int moonlit, int b, int at, struct turn *own)
{
    const int of = b >= OF_LEFT && b < SKIRT ? b - RIGHT : b;
    if (of < SPINE || b >= SKIRT || (of >= THIGH && of <= TOE)) return they_move(who, moonlit, b, at, own);
    if (of != HEAD && (of < CLAVICLE || of > HAND)) return 0;
    *own = then(undone(arm_in_room(built[b].parent, at)), arm_in_room(b, at));
    return MOVES;
}
static double elbow_ripples(int who, int moonlit, int at, int right) { (void)who; (void)moonlit; (void)at; (void)right; return 0; }

static struct result arms_steadied(int add_up, const char *into)
{
    ripples_add_up = add_up;
    dance_anew(hips_are, arms_ripple, elbow_ripples);
    return changed("change 275-505 Eldreda head,arms steady 0 2 comes 20 goes 20\n", into);
}

/* What a line works out is kept for her other outfits, but not for the line behind it: neither head nor arms hang on the other, so one line after the other does the same as one for both. */
static void each_line_counts(void)
{
    struct result both = arms_steadied(0, "in-one-line"), one_by_one = changed("change 275-505 Eldreda head steady 0 2 comes 20 goes 20\nchange 275-505 Eldreda arms steady 0 2 comes 20 goes 20\n", "in-two-lines");
    double most = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int i = 0; i < _countof(STEADIED); i++) for (int f = COMES; f <= GONE; f++) most = fmax(most, apart(round_of(&both, outfit, f, STEADIED[i].bone), round_of(&one_by_one, outfit, f, STEADIED[i].bone)));
    if (most > 0.01) printf("  a bone is turned %.3f degrees otherwise by two lines than by one\n", most);
    check(most <= 0.01, "a second line that steadies does as much as if it stood alone");
    free_result(&both);
    free_result(&one_by_one);
}

static void light_bones_may_go_further(void)
{
    static const double USED = 0.85;                                 /* of what it may; less than a share smaller would leave it */
    static const int LIGHT[] = { HEAD, UPPER_ARM, FOREARM, HAND, UPPER_ARM + RIGHT, FOREARM + RIGHT, HAND + RIGHT };
    struct result r = arms_steadied(0, "shares");
    int right = 1;
    for (int i = 0; i < _countof(LIGHT); i++) {
        double most = 0;
        const double may = ripples_by(LIGHT[i]) / 0.95;
        for (int f = WHOLE; f <= GOES; f++) most = fmax(most, apart(round_of(&r, 0, f, LIGHT[i]), round_of(&as_it_was, 0, f, LIGHT[i])));
        if (most < USED * may || most > may + 0.01) { printf("  %s is turned %.2f degrees elsewhere, and may be by %.2f\n", built[LIGHT[i]].name, most, may); right = 0; }
    }
    check(right, "head, upper arm, forearm and hand lose larger ripples than a chest may have, each by its share");
    free_result(&r);
}

/* A hand is where the arm takes it, each bone of which is turned elsewhere by no more than it may be: were an arm steadied as it hangs on the chest, what is off there would be added once more at each joint. */
static void nothing_adds_up(void)
{
    static const int CHAIN[] = { UPPER_ARM, FOREARM, HAND };
    struct result r = arms_steadied(1, "arms");
    double worst = 0, may = 0;
    const struct posed any = at_frame(&as_it_was, ELDREDA, 0, WHOLE);
    for (int k = 0; k < _countof(CHAIN); k++) {                      /* what a bone is off carries the next one along */
        const int carries = k ? CHAIN[k - 1] : CLAVICLE;
        may += length_of(off(any.at[CHAIN[k]], any.at[carries])) * 2 * sin(ripples_by(carries) / 0.95 * PI / 360);
    }
    for (int outfit = 0; outfit < 2; outfit++) for (int right = 0; right < 2; right++) for (int f = COMES; f <= GONE; f++) worst = fmax(worst, length_of(moved_by(&r, ELDREDA, outfit, f, HAND + right * RIGHT)));
    if (worst > may) printf("  a hand is %.4f m elsewhere, and may be by %.4f\n", worst, may);
    check(worst <= may && worst > may / 3, "a hand is no further from where it was than its bones, each by itself, allow");
    free_result(&r);
}

/* ---- Legs that are all but straight ---- */

enum { STRAIGHT_FROM = 378, STRAIGHT_UNTIL = 412 };                  /* between her steps she sways to both sides over legs that stay as long: so her hips go down a little to each side, by less than a ripple */
static double sinks(int f) { return from_to(f, 280, 300) - from_to(f, 365, STRAIGHT_FROM) + from_to(f, STRAIGHT_UNTIL, 425) - from_to(f, 485, 503); }    /* while she steps, as her legs are too short for that */
static struct place hips_high(int who, int at)
{
    static const double SWAYS = 0.12, LEGS = 0.797, HIP_DOWN = 0.05, SINKS = 0.07;    /* m; a leg is 0.8 long, and so bent by 10 degrees */
    const int f = at + BEGINS;
    const double aside = f > STRAIGHT_FROM && f < STRAIGHT_UNTIL ? SWAYS * wave(f - STRAIGHT_FROM, STRAIGHT_UNTIL - STRAIGHT_FROM) : 0;
    return (struct place){ hips_are(who, at).x + aside, 0.1 + HIP_DOWN + sqrt(LEGS * LEGS - aside * aside) - SINKS * sinks(f), 0 };
}
static double knee_jolts(const struct result *r, int f, int right)    /* degrees: by how much the knee's way from one frame to the next differs from the way before that */
{
    const struct posed a = at_frame(r, ELDREDA, 0, f - 1), b = at_frame(r, ELDREDA, 0, f), c = at_frame(r, ELDREDA, 0, f + 1);
    return fabs(knee_bends(&c, right) - 2 * knee_bends(&b, right) + knee_bends(&a, right));
}
static void no_knee_snaps(void)
{
    static const double IS_BENT = 19, SOME = 0.3, NO_SNAP = 1;       /* degrees: from where on a knee may get straighter than it was; what may be left open; and what nobody sees */
    dance_anew(hips_high, they_move, elbow_bone_goes);
    struct result r = changed("change 275-505 Eldreda hips steady 0.01 2 comes 20 goes 20\n", "knees");
    double jolts = 0, jolted = 0, straighter = 0;
    for (int right = 0; right < 2; right++) for (int f = STRAIGHT_FROM; f <= STRAIGHT_UNTIL; f++) {
        const struct posed is = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f);
        jolts = fmax(jolts, knee_jolts(&r, f, right));
        jolted = fmax(jolted, knee_jolts(&as_it_was, f, right));
        straighter = fmax(straighter, fmin(knee_bends(&was, right), IS_BENT) - knee_bends(&is, right));
    }
    if (jolts > jolted + NO_SNAP || straighter > SOME) printf("  a knee jolts by %.2f degrees, and before by %.2f; it is straighter by %.2f\n", jolts, jolted, straighter);
    check(straighter <= SOME, "a leg that is all but straight gets no straighter");
    check(jolts <= jolted + NO_SNAP, "and its knee does not snap");
    free_result(&r);
    r = changed("change 275-505 Eldreda hips,legs steady 0.01 2 comes 20 goes 20\n", "steadied-knees");
    jolts = straighter = 0;
    double hips = 0;
    for (int f = STRAIGHT_FROM; f <= STRAIGHT_UNTIL; f++) hips = fmax(hips, length_of(moved_by(&r, ELDREDA, 0, f, ALL)));
    for (int right = 0; right < 2; right++) for (int f = STRAIGHT_FROM; f <= STRAIGHT_UNTIL; f++) {
        const struct posed is = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f);
        jolts = fmax(jolts, knee_jolts(&r, f, right));
        straighter = fmax(straighter, fmin(knee_bends(&was, right), IS_BENT) - knee_bends(&is, right));
    }
    if (jolts > jolted + NO_SNAP || straighter > SOME) printf("  with its legs steadied a knee jolts by %.2f degrees; it is straighter by %.2f\n", jolts, straighter);
    if (hips < 0.002) printf("  with its legs steadied its hips go only %.4f m elsewhere\n", hips);
    check(hips >= 0.002 && straighter <= SOME && jolts <= jolted + NO_SNAP, "and so it is when the legs are steadied with the hips");
    free_result(&r);
}

/* ---- Legs ---- */

enum { STEPS_FROM = 330, STEPS_UNTIL = 366, SWINGS_FROM = 386, SWINGS_UNTIL = 434, LOOKED_FROM = 440, LOOKED_UNTIL = 480 };    /* her right foot steps over, then her left knee swings out and back; from then on all only ripples */
static const double LEG_DEGREES = 3, KNEE_SWINGS = 30, KNEE_RIPPLES = 2, FOOT_RIPPLES = 1.5, STEP_ASIDE = 0.2, STEP_UP = 0.06;    /* degrees to either side, but the swing all the way out; and m */
static double hips_at = 0.86;                                       /* m; so low that her legs are well bent; a test may set it higher */
static struct place hips_bent(int who, int at) { (void)who; (void)at; return (struct place){ 0, hips_at, 0 }; }
static double steps(int f) { return from_to(f, STEPS_FROM, STEPS_UNTIL); }
static double knee_swings(int f) { return f > SWINGS_FROM && f < SWINGS_UNTIL ? KNEE_SWINGS * (1 - cos(2 * PI * (f - SWINGS_FROM) / (SWINGS_UNTIL - SWINGS_FROM))) / 2 : 0; }

/* Or she lifts the heel of her left foot twice, as in small steps, with its toes pointed aside and the shoe a little on its edge, and has it still on the floor in between. */
enum { LIFTS_AT = 342, LIFTS_AGAIN_AT = 372, LIFTS_FOR = 9 };        /* frames; and to either side */
static const double HEEL_LIFTS = 8, TOES_ASIDE = 45, ON_ITS_EDGE = 10;    /* degrees */

/* What else her feet do instead of rippling flat on the floor, where her right one takes a step; from KICKS on the toes are turned with the foot. */
static enum { FEET_RIPPLE, NO_STEP, HEEL_LIFTS_TWICE, KICKS, HANG_DOWN, ROCK } feet_do;
enum { KICKS_FROM = 300, KICKS_UNTIL = 360, LIES_FROM = 372, EDGE_EVERY = 24 };    /* her left foot kicks up behind her until its toes point back, and then lies flat but for short ripples to its edge */
static const double KICKS_BY = 110, PASSES_ASIDE = 8, EDGE_BY = 3, KICKS_UP = 0.25;    /* degrees; to one side it goes up and to the other it comes down, so that its lean goes round once; and m */
enum { HANGS_FROM = 330, HANGS_WHOLLY = 350, RISES_FROM = 400, IS_DOWN = 420 };    /* both feet are in the air */
static const double HANGS_BY = 88, HANG_RIPPLES = 4, HANGS_UP = 0.2;    /* degrees, so that toes go to and fro past straight down; and m */
static double hangs_down(int f) { return from_to(f, HANGS_FROM, HANGS_WHOLLY) - from_to(f, RISES_FROM, IS_DOWN); }
static double kick(int f) { return f > KICKS_FROM && f < KICKS_UNTIL ? (double)(f - KICKS_FROM) / (KICKS_UNTIL - KICKS_FROM) : 0; }
static double on_edge(int f)                                         /* of every so many frames it lies flat for half of them */
{
    const int at = f < LIES_FROM ? EDGE_EVERY : (f - LIES_FROM) % EDGE_EVERY;
    const double k = at < EDGE_EVERY / 2 ? sin(2 * PI * at / EDGE_EVERY) : 0;
    return EDGE_BY * k * k;
}
static double lifts(int f)
{
    const int off = min(abs(f - LIFTS_AT), abs(f - LIFTS_AGAIN_AT));
    const double k = off < LIFTS_FOR ? cos(PI / 2 * off / LIFTS_FOR) : 0;
    return HEEL_LIFTS * k * k;
}

/* Her feet turn to and fro over their balls, and their heels go up and down over toes that lie flat; her knees swing in and out about the line from hip to ankle. */
static int legs_ripple(int who, int moonlit, int b, int at, struct turn *own)
{
    const int right = b >= OF_LEFT && b < SKIRT, of = right ? b - RIGHT : b, f = at + BEGINS;
    if (b >= SKIRT || of < THIGH || of > TOE) return they_move(who, moonlit, b, at, own);    /* all else as ever */
    const struct place y = { 0, 1, 0 }, x = { 1, 0, 0 }, side = { right ? 0.1 : -0.1, 0, 0 };
    const bool small_steps = feet_do == HEEL_LIFTS_TWICE && !right, kicks = feet_do == KICKS && !right;
    const double gone = right && feet_do != HANG_DOWN && feet_do != NO_STEP ? steps(f) : 0, high = sin(PI * gone), kicked = sin(PI * kick(f));
    const struct place z = { 0, 0, 1 };
    const struct turn edge = round_about(z, small_steps ? ON_ITS_EDGE : 0), yaw = round_about(y, small_steps ? TOES_ASIDE : FOOT_RIPPLES * wave(f, 14));
    struct turn foot = then(yaw, then(round_about(x, small_steps ? lifts(f) : FOOT_RIPPLES * (1 + wave(f, 13))), then(edge, built[FOOT].round))), toes = then(yaw, built[TOE].round);
    if (kicks || feet_do >= HANG_DOWN) {
        const struct turn by = kicks ? then(round_about(z, PASSES_ASIDE * sin(2 * PI * kick(f)) + on_edge(f)), round_about(x, KICKS_BY * kicked * kicked))
                             : feet_do == ROCK ? then(yaw, round_about(z, FOOT_RIPPLES * wave(f, 13))) : then(yaw, round_about(x, (HANGS_BY + HANG_RIPPLES * wave(f, 13)) * hangs_down(f)));
        foot = then(by, built[FOOT].round);
        toes = then(by, built[TOE].round);
    }
    const double up_by = STEP_UP * high * high + (kicks ? KICKS_UP * kicked * kicked : 0) + (feet_do == HANG_DOWN ? HANGS_UP * hangs_down(f) : 0);
    const struct place ball = sum(side, (struct place){ STEP_ASIDE * gone, built[TOE].at.y + up_by, built[TOE].at.z });
    const struct place ankle = off(ball, turned_by(foot, built[TOE].place)), hip = sum(hips_go(who, at), sum(side, (struct place){ 0, -0.05, 0 })), line = one_long(off(ankle, hip));
    const double length = length_of(off(ankle, hip)), aside = sqrt(0.16 - length * length / 4);    /* both halves of a leg are 0.4 m long */
    struct place ahead = { 0, 0, 1 };
    ahead = one_long(off(ahead, by(line, times_each(ahead, line))));
    ahead = turned_by(round_about(line, (right ? 0 : knee_swings(f)) + KNEE_RIPPLES * (1 - from_to(f, SWINGS_FROM - 8, SWINGS_FROM) + from_to(f, SWINGS_UNTIL, LOOKED_FROM)) * wave(f, 12)), ahead);
    const struct place hinge = square_to(ahead, line), knee = sum(hip, sum(by(line, length / 2), by(ahead, aside))), up = one_long(off(hip, knee)), below = one_long(off(knee, ankle));
    const struct turn thigh = to_axes(up, square_to(hinge, up), hinge), calf = to_axes(below, square_to(hinge, below), hinge);
    *own = of == THIGH ? thigh : of == CALF ? then(undone(thigh), calf) : of == FOOT ? then(undone(calf), foot) : then(undone(foot), toes);
    return MOVES;
}

/* Degrees by which her knee is swung round the line from hip to ankle, from straight ahead. */
static double swung(const struct result *r, int outfit, int f, int right)
{
    const struct posed p = at_frame(r, ELDREDA, outfit, f);
    const int of = right * RIGHT;
    const struct place line = one_long(off(p.at[FOOT + of], p.at[THIGH + of])), ahead = { 0, 0, 1 }, from = one_long(off(ahead, by(line, times_each(ahead, line)))), knee = off(p.at[CALF + of], p.at[THIGH + of]);
    const struct place to = one_long(off(knee, by(line, times_each(knee, line))));
    return atan2(times_each(square_to(from, to), line), times_each(from, to)) * 180 / PI;
}

static void a_knee_stands_still(const struct result *r, int outfit)
{
    int right = 1;
    for (int leg = 0; leg < 2; leg++) {
        double was = 0, is = 0;
        for (int f = LOOKED_FROM + 1; f <= LOOKED_UNTIL; f++) {
            was += fabs(swung(&as_it_was, outfit, f, leg) - swung(&as_it_was, outfit, f - 1, leg));
            is += fabs(swung(r, outfit, f, leg) - swung(r, outfit, f - 1, leg));
        }
        if (is >= was / 10) { printf("  a knee swings %.2f degrees there and back, and before %.2f\n", is, was); right = 0; }
    }
    check(right, "a knee that swung in and out about the line from hip to ankle stands still");
}

static void a_foot_stands_still(const struct result *r, int outfit)
{
    int still = 1;
    double spot = 0, floor = 0;
    for (int leg = 0; leg < 2; leg++) for (int b = FOOT; b <= TOE; b++) {
        const double was = turned_there_and_back(&as_it_was, outfit, b + leg * RIGHT, LOOKED_FROM, LOOKED_UNTIL), is = turned_there_and_back(r, outfit, b + leg * RIGHT, LOOKED_FROM, LOOKED_UNTIL);
        if (is >= was / 10) { printf("  %s: %.3f degrees there and back, and before %.3f\n", built[b + leg * RIGHT].name, is, was); still = 0; }
    }
    for (int leg = 0; leg < 2; leg++) for (int f = COMES; f <= GONE; f++) {
        if (leg && f > STEPS_FROM && f < STEPS_UNTIL) continue;
        const struct posed is = at_frame(r, ELDREDA, outfit, f), was = at_frame(&as_it_was, ELDREDA, outfit, f);
        const struct place moved = off(is.at[TOE + leg * RIGHT], was.at[TOE + leg * RIGHT]);
        spot = fmax(spot, hypot(moved.x, moved.z));
        floor = fmax(floor, fabs(lowest_of_sole(&is, leg) - lowest_of_sole(&was, leg)));
    }
    if (spot > 0.0002 || floor > 0.0005) printf("  a ball is %.4f m off its spot, a sole %.4f m higher or lower\n", spot, floor);
    check(still, "a foot that turned to and fro and tilted up and down stands still, toes and all");
    check(spot <= 0.0002 && floor <= 0.0005, "with its ball on its spot and its sole on the floor, neither in it nor over it");
}

/* How high her right ankle comes in the step, and in which frame; and how far her ball goes aside in it. */
static double step_is(const struct result *r, int outfit, double *at, double *aside)
{
    double top = -1;
    for (int f = STEPS_FROM; f <= STEPS_UNTIL; f++) if (is_at(r, outfit, f, FOOT + RIGHT).y > top) { top = is_at(r, outfit, f, FOOT + RIGHT).y; *at = f; }
    *aside = is_at(r, outfit, STEPS_UNTIL, TOE + RIGHT).x - is_at(r, outfit, STEPS_FROM, TOE + RIGHT).x;
    return top;
}
static void meant_moves_stay(const struct result *r, int outfit)
{
    static const double AS_HIGH = 0.002;                             /* m */
    double at, was_at, aside, was_aside, top = step_is(r, outfit, &at, &aside), was_top = step_is(&as_it_was, outfit, &was_at, &was_aside);
    if (fabs(top - was_top) > AS_HIGH || fabs(at - was_at) > 1 || fabs(aside - was_aside) > 0.001) printf("  the step goes %.4f m up in frame %.0f and %.4f aside, and before %.4f in %.0f and %.4f\n", top, at, aside, was_top, was_at, was_aside);
    check(was_top - is_at(&as_it_was, outfit, COMES, FOOT + RIGHT).y > STEP_UP / 2 && fabs(top - was_top) <= AS_HIGH && fabs(at - was_at) <= 1 && fabs(aside - was_aside) <= 0.001, "a step stays as high and as far, and at its moment");
    static const double AS_FAR = 1.5;                                /* degrees: 5 % of the swing, as no meant move may be smaller by more */
    double most = -180, was_most = -180;
    int is_at_frame = 0, was_at_frame = 0;
    for (int f = SWINGS_FROM; f <= SWINGS_UNTIL; f++) {
        if (swung(r, outfit, f, 0) > most) { most = swung(r, outfit, f, 0); is_at_frame = f; }
        if (swung(&as_it_was, outfit, f, 0) > was_most) { was_most = swung(&as_it_was, outfit, f, 0); was_at_frame = f; }
    }
    if (fabs(most - was_most) > AS_FAR || abs(is_at_frame - was_at_frame) > 1) printf("  the knee swings out to %.1f degrees in frame %d, and before to %.1f in %d\n", most, is_at_frame, was_most, was_at_frame);
    check(was_most > KNEE_SWINGS / 2 && fabs(most - was_most) <= AS_FAR && abs(is_at_frame - was_at_frame) <= 1, "and a swing of a knee that is meant goes as far out, and at its moment");
}

static void legs_are_steadied(void)
{
    dance_anew(hips_bent, legs_ripple, elbow_bone_goes);
    char line[128];
    sprintf_s(line, sizeof line, "change 275-505 Eldreda legs steady 0 %.0f comes 20 goes 20\n", LEG_DEGREES);
    struct result r = changed(line, "legs");
    for (int outfit = 0; outfit < 2; outfit++) {
        a_knee_stands_still(&r, outfit);
        a_foot_stands_still(&r, outfit);
        meant_moves_stay(&r, outfit);
        double hips = 0, arms = 0;
        for (int f = COMES; f <= GONE; f++) {
            hips = fmax(hips, length_of(moved_by(&r, ELDREDA, outfit, f, ALL)));
            arms = fmax(arms, length_of(moved_by(&r, ELDREDA, outfit, f, HAND)));
        }
        check(hips < A_BIT && arms < A_BIT, "legs that are steadied alone leave hips and arms");
    }
    check(only_there(&r, ELDREDA, COMES, GONE) && body_is_sound(&r, ELDREDA), "outside of the change all is as it was, bit by bit, and no knee bends backwards or jumps");
    free_result(&r);
    r = changed("change 275-505 Eldreda hips,left-leg steady 0.01 3 comes 20 goes 20\n", "one-leg");
    double other = 0;
    for (int f = COMES; f <= GONE; f++) other = fmax(other, length_of(moved_by(&r, ELDREDA, 0, f, FOOT + RIGHT)));
    check(other < 0.0002 && body_is_sound(&r, ELDREDA), "with one leg and the hips, the other foot stays where it was");
    free_result(&r);
}

/* The four numbers by which a turn is written down share such a lift among them, more so with toes that point aside: so none of them shows it whole. */
static double tilted(const struct result *r, int outfit, int f, struct turn flat) { const struct posed p = at_frame(r, ELDREDA, outfit, f); return apart(p.round[FOOT], flat); }
static void a_lifted_heel_stays(void)
{
    static const double LOSES = 0.05, HOVERS = 0.3;                  /* a share of the lift, and degrees: less than half a millimeter under a heel */
    feet_do = HEEL_LIFTS_TWICE;
    dance_anew(hips_bent, legs_ripple, elbow_bone_goes);
    struct result r = changed("change 275-505 Eldreda legs steady 0 3 comes 20 goes 20\n", "heel");
    for (int outfit = 0; outfit < 2; outfit++) {
        const struct posed between = at_frame(&as_it_was, ELDREDA, outfit, (LIFTS_AT + LIFTS_AGAIN_AT) / 2);
        const struct turn flat = between.round[FOOT];
        const int AT[] = { LIFTS_AT, LIFTS_AGAIN_AT };
        double lowest = HEEL_LIFTS, hovers = 0;
        int late = 0;
        for (int k = 0; k < 2; k++) {
            double top = 0;
            int at = 0;
            for (int f = AT[k] - LIFTS_FOR; f <= AT[k] + LIFTS_FOR; f++) { const double up = tilted(&r, outfit, f, flat); if (up > top) { top = up; at = f; } }
            lowest = fmin(lowest, top);
            late = max(late, abs(at - AT[k]));
        }
        for (int f = WHOLE; f <= GOES; f++) if (lifts(f) == 0) hovers = fmax(hovers, tilted(&r, outfit, f, flat));
        if (lowest < HEEL_LIFTS * (1 - LOSES) || late > 1 || hovers > HOVERS) printf("  a heel is lifted by %.2f degrees instead of %.2f, %d frames early or late, and hovers by %.2f\n", lowest, HEEL_LIFTS, late, hovers);
        check(lowest >= HEEL_LIFTS * (1 - LOSES) && late <= 1, "a heel that is lifted in a small step comes as high, and at its moment");
        check(hovers <= HOVERS, "and before and after it the shoe is on the floor as it was");
    }
    free_result(&r);
    feet_do = FEET_RIPPLE;
}

static void flat_after_a_kick(void)
{
    static const double HOVERS = 0.4;                                /* degrees: each of a foot's three ways may always go elsewhere by 0.21, and so all together by 0.36 */
    feet_do = KICKS;
    dance_anew(hips_bent, legs_ripple, elbow_bone_goes);
    struct result r = changed("change 275-505 Eldreda legs steady 0 3 comes 20 goes 20\n", "kick");
    double hovers = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int b = FOOT; b <= TOE; b++) for (int f = LIES_FROM; f <= GOES; f++) if (on_edge(f) == 0) hovers = fmax(hovers, apart(round_of(&r, outfit, f, b), round_of(&as_it_was, outfit, f, b)));
    if (hovers > HOVERS) printf("  after a kick a shoe that lay flat is turned by %.2f degrees\n", hovers);
    check(hovers <= HOVERS, "a shoe that lies flat stays so, also after a kick that took it past straight down");
    free_result(&r);
    feet_do = FEET_RIPPLE;
}

/* Which way toes point and on which side a foot lies are the same thing where it hangs straight down, and both jump there by half a round. */
static void feet_that_hang_stay(void)
{
    feet_do = HANG_DOWN;
    dance_anew(hips_bent, legs_ripple, elbow_bone_goes);
    struct result r = changed("change 275-505 Eldreda legs steady 0 3 comes 20 goes 20\n", "hang");
    double turned = 0, moved = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int b = FOOT; b <= TOE; b++) for (int right = 0; right < 2; right++) for (int f = HANGS_WHOLLY; f <= RISES_FROM; f++) {
        turned = fmax(turned, apart(round_of(&r, outfit, f, b + right * RIGHT), round_of(&as_it_was, outfit, f, b + right * RIGHT)));
        moved = fmax(moved, length_of(moved_by(&r, ELDREDA, outfit, f, FOOT + right * RIGHT)));
    }
    if (turned > 0.05 || moved > 0.0002) printf("  a foot that hangs is turned by %.3f degrees and %.5f m elsewhere\n", turned, moved);
    check(turned <= 0.05 && moved <= 0.0002, "with both feet in the air, toes that hang straight down are left as they were");
    check(body_is_sound(&r, ELDREDA), "and nothing jumps on the way there and back");
    free_result(&r);
    feet_do = FEET_RIPPLE;
}

static void each_outfit_has_its_shoes(void)
{
    static const double ON_THE_FLOOR = 0.0005;                       /* m */
    feet_do = ROCK;
    legs_go_in_moonlit = 1;
    dance_anew(hips_bent, legs_ripple, elbow_bone_goes);
    struct result r = changed("change 275-505 Eldreda legs steady 0 3 comes 20 goes 20\n", "rock");
    double floor = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = LOOKED_FROM; f <= LOOKED_UNTIL; f++) for (int right = 0; right < 2; right++) {
        const struct posed is = at_frame(&r, ELDREDA, outfit, f), was = at_frame(&as_it_was, ELDREDA, outfit, f);
        floor = fmax(floor, fabs(lowest_of_sole(&is, right) - lowest_of_sole(&was, right)));
    }
    if (floor > ON_THE_FLOOR) printf("  a shoe that rocked is %.4f m in the floor or over it\n", floor);
    check(floor <= ON_THE_FLOOR, "a shoe that rocked from edge to edge stays on the floor, in each outfit by its own sole");
    free_result(&r);
    legs_go_in_moonlit = 0;
    feet_do = FEET_RIPPLE;
}

/* By 0 degrees only her hips are steadied: but legs were asked for, and so nothing else keeps her feet from going along. */
static void hips_alone_leave_the_feet(void)
{
    dance_anew(hips_ripple, legs_ripple, elbow_bone_goes);
    struct result r = changed("change 275-505 Eldreda hips,legs steady 0.01 0 comes 20 goes 20\n", "no-degrees");
    double hips = 0, feet = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = COMES; f <= GONE; f++) {
        hips = fmax(hips, length_of(moved_by(&r, ELDREDA, outfit, f, ALL)));
        for (int right = 0; right < 2; right++) feet = fmax(feet, length_of(moved_by(&r, ELDREDA, outfit, f, FOOT + right * RIGHT)));
    }
    if (feet > 0.0002 || hips < 0.002) printf("  her hips go %.4f m elsewhere, and her feet %.4f\n", hips, feet);
    check(hips >= 0.002 && feet <= 0.0002, "legs that are steadied by 0 degrees leave her feet where they were, though her hips are steadied");
    free_result(&r);
}

/* Before the dance's first frame there is nothing: what a clip has there, without the lines above, would be a jump that nobody sees. */
static void no_jump_before_the_dance(void)
{
    static const char TURNS[] = "change 30-500 Eldreda body turn 20 goes 40\n";
    static const double HARDLY = 0.3;                                /* degrees; a way that is steady may always go elsewhere by 0.2 */
    char both[256];
    dance_anew(hips_are, they_move, elbow_bone_goes);
    sprintf_s(both, sizeof both, "%schange 30-500 Eldreda body steady 0.01 3 goes 20\n", TURNS);
    check(change_with(TURNS, "--frames 30-509 One", "turned-first") == 0 && change_with(both, "--frames 30-509 One", "steady-first") == 0, "legs can be steadied from the dance's first frame on");
    struct result turned = carried("turned-first"), r = carried("steady-first");
    double most = 0;
    for (int f = BEGINS; f < BEGINS + 10; f++) for (int b = FOOT; b <= TOE; b++) for (int right = 0; right < 2; right++) most = fmax(most, apart(round_of(&r, 0, f, b + right * RIGHT), round_of(&turned, 0, f, b + right * RIGHT)));
    if (most > HARDLY) printf("  at the beginning a foot that stood still is turned by %.2f degrees\n", most);
    check(most <= HARDLY, "a line that begins with the dance takes nothing for a jump that lies before it");
    free_result(&turned);
    free_result(&r);
}

/* Where a leg is all but straight, a heel that is set a little lower would stretch it, and a knee gets straighter by degrees for a millimeter. */
static void a_straight_leg_holds_its_foot_back(void)
{
    static const double IS_BENT = 19, SOME = 0.3, NO_SNAP = 1;       /* degrees, as above */
    static const double OFF_THE_FLOOR = 0.004;                       /* m; nobody sees that under a shoe */
    static const double STILL_THERE = 0.6;                           /* of a foot's ripples, as part of them would stretch the leg */
    hips_at = 0.946;                                                 /* m; her legs are bent by some 10 degrees, and would not reach the floor after a step aside */
    feet_do = NO_STEP;
    dance_anew(hips_bent, legs_ripple, elbow_bone_goes);
    struct result r = changed("change 275-505 Eldreda legs steady 0 3 comes 20 goes 20\n", "straight");
    double straighter = 0, jolts = 0, jolted = 0, off_floor = 0, off_spot = 0, was_to_and_fro = 0, to_and_fro = 0;
    for (int right = 0; right < 2; right++) { was_to_and_fro += turned_there_and_back(&as_it_was, 0, FOOT + right * RIGHT, LOOKED_FROM, LOOKED_UNTIL); to_and_fro += turned_there_and_back(&r, 0, FOOT + right * RIGHT, LOOKED_FROM, LOOKED_UNTIL); }
    for (int right = 0; right < 2; right++) for (int f = LOOKED_FROM; f <= LOOKED_UNTIL; f++) {
        const struct posed is = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f);
        const struct place moved = off(is.at[TOE + right * RIGHT], was.at[TOE + right * RIGHT]);
        off_spot = fmax(off_spot, hypot(moved.x, moved.z));
        off_floor = fmax(off_floor, fabs(lowest_of_sole(&is, right) - lowest_of_sole(&was, right)));
        straighter = fmax(straighter, fmin(knee_bends(&was, right), IS_BENT) - knee_bends(&is, right));
        jolts = fmax(jolts, knee_jolts(&r, f, right));
        jolted = fmax(jolted, knee_jolts(&as_it_was, f, right));
    }
    if (straighter > SOME || jolts > jolted + NO_SNAP) printf("  a knee is straighter by %.2f degrees, and jolts by %.2f, and before by %.2f\n", straighter, jolts, jolted);
    check(straighter <= SOME && jolts <= jolted + NO_SNAP, "where the feet are steadied too, a leg that is all but straight gets no straighter and its knee does not snap");
    if (!(off_floor <= OFF_THE_FLOOR && off_spot <= OFF_THE_FLOOR)) printf("  its shoe is %.4f m higher or lower, and its ball %.4f m off its spot\n", off_floor, off_spot);
    check(off_floor <= OFF_THE_FLOOR && off_spot <= OFF_THE_FLOOR, "and its shoe stays on the floor and on its spot for all anybody sees");
    if (!(to_and_fro < was_to_and_fro * STILL_THERE)) printf("  its foot goes %.1f degrees to and fro, and before %.1f\n", to_and_fro, was_to_and_fro);
    check(to_and_fro < was_to_and_fro * STILL_THERE, "and what can be taken of its foot's ripples without that is gone");
    free_result(&r);
    hips_at = 0.86;
    feet_do = FEET_RIPPLE;
}

/* ---- Only some parts, and what cannot be ---- */

static void only_what_is_asked_for(void)
{
    struct result r = changed("change 275-505 Eldreda chest steady 0.01 2 comes 20 goes 20\n", "chest");
    double hips = 0, arms = 0, hands = 0;
    for (int f = COMES; f <= GONE; f++) {
        const struct posed is = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f);
        hips = fmax(hips, length_of(off(is.at[ALL], was.at[ALL])));
        for (int b = CLAVICLE; b <= HAND; b++) arms = fmax(arms, apart(is.own[b], was.own[b]));
        hands = fmax(hands, length_of(off(is.at[HAND], was.at[HAND])));
    }
    check(hips == 0 && arms == 0 && hands > 0.002, "a chest that is steadied alone takes the arms along, and leaves the hips");
    free_result(&r);
    r = changed("change 275-505 Eldreda hips,chest,head,arms steady 0 0\n", "nothing");
    check(same_dances(&r, &as_it_was), "by 0 metres and 0 degrees nothing changes, not a bit");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 290-480 Eldreda hips steady\n", "steady needs") && refused("change 290-480 Eldreda hips steady 0.01\n", "steady needs") && refused("change 290-480 Eldreda hips steady 0.01 2 3\n", "steady needs") && refused("change 290-480 Eldreda hips steady much 2\n", "steady needs"), "steady wants two numbers, and no more");
    check(refused("change 290-480 Eldreda hips steady 0.06 2\n", "steady needs") && refused("change 290-480 Eldreda hips steady -0.01 2\n", "steady needs"), "her hips go no further than 5 cm for it");
    check(refused("change 290-480 Eldreda hips steady 0.01 11\n", "steady needs") && refused("change 290-480 Eldreda hips steady 0.01 -1\n", "steady needs"), "and no bone is turned by more than 10 degrees");
    check(refused("change 290-480 Eldreda feet steady 0.01 2\n", "takes a foot with its leg"), "a foot is steadied with its leg");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    hips_turn = 0;
    hips_go = hips_ripple;
    danced = they_ripple;
    elbow_goes = elbow_bone_here;
    make_all();
    as_it_was = read_result("movement", "6_characters_and_dance");
    ripples_go();
    only_what_is_asked_for();
    what_cannot_be();
    ends_are_not_free();
    lines_before_count();
    a_bounce_stays();
    level_leaves_her_height();
    light_bones_may_go_further();
    each_line_counts();
    nothing_adds_up();
    no_knee_snaps();
    legs_are_steadied();
    a_lifted_heel_stays();
    flat_after_a_kick();
    feet_that_hang_stay();
    each_outfit_has_its_shoes();
    hips_alone_leave_the_feet();
    no_jump_before_the_dance();
    a_straight_leg_holds_its_foot_back();
    free_result(&as_it_was);
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
