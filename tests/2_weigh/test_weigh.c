/* test_weigh.c: weigh.exe leaves a movement that is sound as it is to the last bit, and puts right what a body cannot do: one fault at a time, in a made-up dance of three.
 * In:     build/weigh.exe; dancers who step, swing their arms and jump, and one thing that is wrong with it
 * Out:    ends with 0 if all is as it has to be */
#define OWN_FOLDER "weigh"
#define PROGRAM "weigh"
#include "../2_change/made_up_moves.h"
#include "../../src/shared/said_words.h"

/* ---- What is wrong ---- */

enum { SOUND, JUMPS, JUMPS_PULLED_BACK, JUMPS_LOW, LEAPS, LEANS, ARMS_CROSS, ARMS_GO_THROUGH } now_does;
enum { WRONG = LINDVERNE, UP_FROM = 380, UP_UNTIL = 404, LEAPS_AT = 392, LEANS_FROM = 370, LEANS_UNTIL = 416, CROSS_FROM = 350, CROSS_AT = 390 };    /* frames; both her feet stand from 370 to 420 */
static const double A_FRAME = 1 / 60.0, PULLED = 0.2, LEAPT = 0.16, LEANT = 24;    /* s; m; m; degrees */

/* She goes down, pushes herself off, and flies up and down as a stone does; and in the wrong one she is pulled back at the top within a few frames, as one camera misreads it. */
static const double LOW = 0.2;                                        /* of how high she would have to jump to be in the air for so long */
static const double DOWN_BEFORE = 0.12, PUSHES_OFF = 0.04;            /* m; m, over which her feet leave the floor while her legs still stretch */
static double jump_high(int f)                                       /* m; of her hips */
{
    const double t = (f - UP_FROM) * A_FRAME, all = (UP_UNTIL - UP_FROM) * A_FRAME, falls = now_does == JUMPS_LOW ? 9.81 * LOW : 9.81, fast = falls / 2 * all, down = DOWN_BEFORE;
    const double push = 2 * down / fast;                             /* s; from the lowest place she gets as fast as she flies off, evenly */
    if (t >= 0 && t <= all) return fast * t - falls / 2 * t * t;
    const double s = t < 0 ? -t : t - all;                           /* and lands as she left */
    return s < push ? -fast * s + fast / push / 2 * s * s : -down * (1 - soft((s - push) / 0.4));
}
static struct turn leans_by(int f) { return round_about((struct place){ 1, 0, 0 }, -LEANT * (from_to(f, LEANS_FROM, LEANS_FROM + 20) - from_to(f, LEANS_UNTIL - 20, LEANS_UNTIL))); }

static struct place hips_of_her(int at)
{
    struct place hips = hips_are(WRONG, at);
    const int f = at + BEGINS;
    if (now_does >= JUMPS && now_does <= JUMPS_LOW) hips.y += jump_high(f);
    if (now_does == JUMPS_PULLED_BACK) hips.z -= PULLED * (from_to(f, 387, 392) - from_to(f, 392, 397));
    if (now_does == LEANS) { struct place feet = { hips.x, 0.1, 0 }; hips = sum(feet, turned_by(leans_by(f), off(hips, feet))); }
    return hips;
}
static struct place ankle_of_her(int right, int f)
{
    struct place at = foot_is(right, f);
    if (now_does >= JUMPS && now_does <= JUMPS_LOW && jump_high(f) > -DOWN_BEFORE && f > UP_FROM - 12 && f < UP_UNTIL + 12) {
        const double high = jump_high(f);
        at.y += (high + DOWN_BEFORE + sqrt(high * high + PUSHES_OFF * PUSHES_OFF) - sqrt(DOWN_BEFORE * DOWN_BEFORE + PUSHES_OFF * PUSHES_OFF)) / 2;
    }
    if (now_does == LEAPS && !right && f >= LEAPS_AT) at.z += LEAPT * (1 - from_to(f, 420, 450));    /* back while that foot is on its way */
    return at;
}
static struct place hips_go_wrong(int who, int at) { return who == WRONG ? hips_of_her(at) : hips_are(who, at); }

/* Her legs from her hips to her ankles, as they_move has them. */
static struct turn leg_is(int b, int right, int of, int at)
{
    const int f = at + BEGINS;
    struct turn hips = then(leans_by(f), faces(yaw(f)));
    if (now_does != LEANS) hips = faces(yaw(f));
    struct place ankle = ankle_of_her(right, f), hip = sum(hips_of_her(at), turned_by(hips, (struct place){ right ? 0.1 : -0.1, -0.05, 0 })), way = off(ankle, hip), ahead = turned_by(hips, (struct place){ 0, 0, 1 });
    const double length = min(length_of(way), 0.7999), aside = sqrt(0.16 - length * length / 4);
    way = one_long(way);
    ahead = one_long(off(ahead, by(way, times_each(ahead, way))));
    struct place hinge = square_to(ahead, way), knee = sum(hip, sum(by(way, length / 2), by(ahead, aside))), x = one_long(off(hip, knee)), below = one_long(off(knee, ankle));
    struct turn thigh = to_axes(x, square_to(hinge, x), hinge), calf = to_axes(below, square_to(hinge, below), hinge);
    return of == THIGH ? then(undone(hips), thigh) : of == CALF ? then(undone(thigh), calf) : then(undone(calf), built[b].round);
}

static struct turn shortest(struct place from, struct place to)      /* both 1 long */
{
    struct place about = square_to(from, to);
    if (length_of(about) < 1e-9) return round_about((struct place){ 0, 1, 0 }, 0);
    return round_about(one_long(about), atan2(length_of(about), times_each(from, to)) * 180 / PI);
}
/* Both forearms before her, one over the other. The upper one stays there, or goes down right through the other one. */
static struct turn arm_is(int b, int right, int of, int f)
{
    const double high = right ? 0 : now_does == ARMS_CROSS ? 0.5 : 0.5 - from_to(f, CROSS_AT - 12, CROSS_AT + 12), side = right ? 1 : -1;
    struct place out[2], built_out[2];
    for (int k = 0; k < 2; k++) {
        const int bone = (k ? FOREARM : UPPER_ARM) + right * RIGHT;
        built_out[k] = one_long(off(built[bone + 1].at, built[bone].at));
        out[k] = one_long(k ? (struct place){ -side * 0.9, 0.2 + high, 0.35 } : (struct place){ side * 0.25, -0.75, 0.75 });
    }
    struct turn upper = then(shortest(built_out[0], out[0]), built[UPPER_ARM + right * RIGHT].round), fore = then(shortest(built_out[1], out[1]), built[FOREARM + right * RIGHT].round);
    return of == UPPER_ARM ? then(undone(built[built[b].parent].round), upper) : then(undone(upper), fore);
}

static int they_go_wrong(int who, int moonlit, int b, int at, struct turn *own)
{
    const int right = b >= OF_LEFT && b < SKIRT, of = right ? b - RIGHT : b, f = at + BEGINS;
    const int moves = they_move(who, moonlit, b, at, own);
    if (who != WRONG || !moves) return moves;
    if (now_does == LEANS && of == ALL) *own = then(leans_by(f), *own);
    if (of >= THIGH && of <= FOOT) *own = leg_is(b, right, of, at);
    if ((now_does == ARMS_CROSS || now_does == ARMS_GO_THROUGH) && (of == UPPER_ARM || of == FOREARM)) *own = arm_is(b, right, of, f);
    return moves;
}

static struct result dance_so(int does)
{
    now_does = does;
    danced = they_go_wrong;
    hips_go = hips_go_wrong;
    elbow_goes = elbow_bone_goes;
    make_all();
    write_text();
    return read_result("movement", "6_characters_and_dance");
}

/* ---- How she goes ---- */

static struct place her_bone(const struct result *r, int outfit, int f, int bone) { struct posed p = at_frame(r, WRONG, outfit, f); return p.at[bone]; }
static double most_changed(const struct result *r, int outfit, int bone, int from, int until)    /* m a frame, over the floor: by which its way from one frame to the next differs from the way before that */
{
    double most = 0;
    for (int f = from; f <= until; f++) {
        struct place a = her_bone(r, outfit, f - 1, bone), b = her_bone(r, outfit, f, bone), c = her_bone(r, outfit, f + 1, bone);
        most = max(most, hypot(a.x + c.x - 2 * b.x, a.z + c.z - 2 * b.z));
    }
    return most / LARGER[WRONG];
}
static double nearest(struct place a, struct place b, struct place c, struct place d)    /* m between two straight pieces, by trying */
{
    double least = 9;
    for (int i = 0; i <= 40; i++) for (int k = 0; k <= 40; k++) least = min(least, length_of(off(sum(a, by(off(b, a), i / 40.0)), sum(c, by(off(d, c), k / 40.0)))));
    return least;
}
static double arms_apart(const struct result *r, int outfit)
{
    double least = 9;
    for (int f = CROSS_FROM; f < 500; f++) { struct posed p = at_frame(r, WRONG, outfit, f); least = min(least, nearest(p.at[FOREARM], p.at[HAND], p.at[FOREARM + RIGHT], p.at[HAND + RIGHT])); }
    return least;
}
static int others_stay(const struct result *was, const struct result *is) { return same_file(was, is, ELDREDA) && same_file(was, is, DRACAENE); }
static int stays_outside(const struct result *was, const struct result *is, int from, int until) { as_it_was = *was; return only_there(is, WRONG, from, until); }

/* ---- One thing at a time ---- */

static struct result weighed(const char *into) { check(run_on("dance.txt", "", "Two", into) == 0, into); return carried(into); }

/* What it says at last of one kind of fault: that there was some, and that none is left. */
static int none_left(const char *fault)
{
    const char *at = strstr(said, fault), *now = NULL;
    for (; at && !now; at = strstr(at + 1, fault)) if (!strncmp(at + strlen(fault), ": in ", 5)) now = strstr(at, "now in ");
    return now && !strncmp(now, "now in 0,", 9);
}

static void sound_ones_stay(void)
{
    static const struct { int does; const char *what; } SOUND_ONES[] = { { SOUND, "a sound movement stays to the last bit" }, { JUMPS, "a jump that goes as jumps do stays to the last bit" }, { ARMS_CROSS, "arms that cross without touching stay to the last bit" } };
    for (int i = 0; i < _countof(SOUND_ONES); i++) {
        struct result was = dance_so(SOUND_ONES[i].does), is = weighed("sound");
        check(same_dances(&was, &is) && strstr(said, "nothing is wrong"), SOUND_ONES[i].what);
        free_result(&was);
        free_result(&is);
    }
}

static void a_jump_flies(void)
{
    struct result was = dance_so(JUMPS_PULLED_BACK), is = weighed("jump");
    for (int outfit = 0; outfit < 2; outfit++) {
        const double before = most_changed(&was, outfit, ALL, UP_FROM + 3, UP_UNTIL - 3), after = most_changed(&is, outfit, ALL, UP_FROM + 3, UP_UNTIL - 3);
        printf("in the air her hips change their way by %.4f m a frame, and by %.4f before\n", after, before);
        check(before > 0.02 && after < 0.0055, "nothing pulls her back in the air");
    }
    check(none_left("her weight goes as nothing pushes it"), "all of her weight flies, and not her hips alone");
    const double high = her_bone(&is, 0, 392, ALL).y - her_bone(&was, 0, 392, ALL).y;
    check(fabs(high) < 0.02, "she jumps as high as before");
    check(others_stay(&was, &is) && stays_outside(&was, &is, UP_FROM - 50, UP_UNTIL + 50), "nobody else changes, nor does she long before and after");
    free_result(&was);
    free_result(&is);
}

/* Whoever is in the air for so long has to go up so high, however small. But one that was read far too low goes no more than a quarter higher. */
static void a_low_jump_stays_one(void)
{
    struct result was = dance_so(JUMPS_LOW), is = weighed("low");
    const double air = (UP_UNTIL - UP_FROM) * A_FRAME, may = 9.81 * air * air / 8 * LOW * 0.25, came = her_bone(&is, 0, 392, ALL).y - her_bone(&was, 0, 392, ALL).y;
    printf("she jumps %.3f m higher, and may by %.3f\n", came, may);
    check(came > 0 && came < may * 1.3, "she is not thrown up to where a stone would go: it stays the jump that was danced");
    check(strstr(said, "goes as nothing pushes it") && !none_left("her weight goes as nothing pushes it"), "and it is told that it is too low for its time");
    free_result(&was);
    free_result(&is);
}

static void feet_do_not_leap(void)
{
    struct result was = dance_so(LEAPS), is = weighed("leap");
    const double before = most_changed(&was, 0, TOE, 372, 415), after = most_changed(&is, 0, TOE, 372, 415);
    printf("a foot changes its way by %.4f m a frame, and by %.4f before\n", after, before);
    check(before > 0.1 && after < 0.02, "no foot leaps");
    check(others_stay(&was, &is), "nobody else changes");
    free_result(&was);
    free_result(&is);
}

static void nobody_hangs_over_no_feet(void)
{
    struct result was = dance_so(LEANS), is = weighed("lean");
    as_it_was = was;
    const int f = (LEANS_FROM + LEANS_UNTIL) / 2;
    struct posed before = at_frame(&was, WRONG, 0, f), after = at_frame(&is, WRONG, 0, f);
    const double came = (after.at[SPINE2].z - before.at[SPINE2].z) / LARGER[WRONG];
    printf("her chest is %.3f m further over her feet\n", came);
    check(came > 0.05, "her weight comes over her feet");
    check(none_left("she would fall"), "and she would not fall");
    double slid = 0;
    for (int right = 0; right < 2; right++) for (int k = 372; k < 418; k++) slid = max(slid, length_of(off(moved_by(&is, WRONG, 0, k + 1, TOE + right * RIGHT), moved_by(&is, WRONG, 0, k, TOE + right * RIGHT))));
    printf("a standing foot slides by %.5f m a frame at the most\n", slid);
    check(slid < 0.001, "her feet stand still meanwhile");
    free_result(&was);
    free_result(&is);
}

static void arms_go_round(void)
{
    struct result was = dance_so(ARMS_GO_THROUGH), is = weighed("arms");
    for (int outfit = 0; outfit < 2; outfit++) {
        const double before = arms_apart(&was, outfit), after = arms_apart(&is, outfit);
        printf("the bones of her forearms are %.3f m apart at the least, and %.3f before\n", after, before);
        check(before < 0.01 && after > 0.04, "no forearm goes through the other");
    }
    free_result(&was);
    free_result(&is);
}

static void the_same_without_the_card(void)
{
    static const struct { const char *before, *what; } WAYS[] = { { "set WITHOUT_CARD=1&& ", "without the graphics card it comes to the same bits" }, { "set WITHOUT_CARD=1&& set OMP_NUM_THREADS=1&& ", "and on one core" }, { "set CARD_STOPS_AFTER=700&& ", "and if the card stops on the way" } };
    struct result was = dance_so(JUMPS_PULLED_BACK), is = weighed("card");
    const int by_card = strstr(said, "on the graphics card") != NULL;
    check(by_card != (strstr(said, SAYS_WITHOUT_CARD) != NULL), "by the graphics card, if there is one");
    for (int i = 0; i < _countof(WAYS); i++) {
        check(run_on("dance.txt", WAYS[i].before, "Two", "no-card") == 0 && strstr(said, SAYS_WITHOUT_CARD), WAYS[i].what);
        struct result other = carried("no-card");
        check(same_dances(&is, &other), WAYS[i].what);
        free_result(&other);
    }
    free_result(&was);
    free_result(&is);
}

static void it_keeps_to_its_frames(void)
{
    struct result was = dance_so(JUMPS_PULLED_BACK);
    check(run_on("dance.txt", "", "--measure Two", "measured") == 0 && strstr(said, "as nothing pushes it: 3") && GetFileAttributesA(HERE_NARROW "\\out\\measured") == INVALID_FILE_ATTRIBUTES, "--measure says what is wrong, and writes nothing");
    check(run_on("dance.txt", "", "--frames 280-340 Two", "beside") == 0, "some frames");
    struct result is = carried("beside");
    check(same_dances(&was, &is), "what is wrong outside of the frames that are asked for stays");
    free_result(&is);
    put_line(".", "section 3-4", "section 3-4 accepted Two\n");
    is = weighed("accepted");
    check(same_dances(&was, &is), "nobody touches what is accepted");
    free_result(&is);
    free_result(&was);
    check(run_on("dance.txt", "", "", "nothing") == 1, "without a section it says how it is asked");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    sound_ones_stay();
    a_jump_flies();
    a_low_jump_stays_one();
    feet_do_not_leap();
    nobody_hangs_over_no_feet();
    arms_go_round();
    the_same_without_the_card();
    it_keeps_to_its_frames();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
