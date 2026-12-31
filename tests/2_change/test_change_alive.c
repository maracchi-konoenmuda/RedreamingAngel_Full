/* test_change_alive.c: has hands take the shape of a clip, and a pose that is held live and be as upright as where she stands, and looks from outside whether they do, and nothing else.
 * In:     build/tools/change.exe, and made-up dancers who have two such clips
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_alive"
#include "made_up_moves.h"

/* ---- Their clips ---- */

enum { GRIP_FRAMES = 3, ROUND = 120 };                               /* frames; the breath has one more key, which is its first again */
static const double SWAYS = 0.012, BREATHES = 3, LEANS = 20;        /* m, and degrees: how far, and about which middle she leans there */
static double fist(int bone, int f) { return (bone == FINGER ? 25 : 35) * f; }    /* degrees; only her left hand closes in that clip */
static void put_turn(struct turn t) { put_floats(4, &t.x); }
static double wave(double f) { return sin(2 * PI * f / ROUND); }
static uint32_t clips_of_life(int put)
{
    if (!put) return 3;
    put_clip("Her_Grip", 5, 0, UINT32_MAX, GRIP_FRAMES, 2, 0);
    for (int b = FINGER; b <= KNUCKLE; b++) {
        put_track(1, b, GRIP_FRAMES);
        for (int f = 0; f < GRIP_FRAMES; f++) put_turn(then(built[b].turn, round_about((struct place){ 0.1, 0.2, 1 }, fist(b, f))));
    }
    for (int round = 1; round >= 0; round--) {                       /* the same once more, but not going round */
        put_clip(round ? "Her_Breath_Loop" : "Her_Breath_End", 5, round, UINT32_MAX, ROUND + 1, 3, 0);
        put_track(0, ALL, ROUND + 1);
        for (int f = 0; f <= ROUND; f++) put_floats(3, (double[]){ 0.3 + SWAYS * wave(f), HIPS_UP, 0 });    /* she stands elsewhere in it */
        put_track(1, SPINE1, ROUND + 1);
        for (int f = 0; f <= ROUND; f++) put_turn(round_about((struct place){ 1, 0, 0 }, LEANS + BREATHES * wave(f)));
        put_track(1, FOREARM, ROUND + 1);
        for (int f = 0; f <= ROUND; f++) put_turn(then(built[FOREARM].turn, round_about((struct place){ 0, 0, 1 }, 50 + 10 * wave(f))));
    }
    return 3;
}

static double off_by(struct turn a, struct turn b)                   /* degrees */
{
    struct turn t = then(undone(a), b);
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / PI;
}
static struct turn in_grip(int bone, int f) { return then(built[bone].turn, round_about((struct place){ 0.1, 0.2, 1 }, fist(bone, f))); }

/* ---- Hands ---- */

static void a_hand_closes(void)
{
    struct result r = changed("change 290-480 Eldreda left-arm hand Grip 2\n", "fist");
    double most = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = 310; f <= 460; f += 10) {
        struct posed p = at_frame(&r, ELDREDA, outfit, f);
        for (int b = FINGER; b <= KNUCKLE; b++) most = fmax(most, off_by(p.own[b], in_grip(b, 2)));
        most = fmax(most, 1000 * length_of(moved_by(&r, ELDREDA, outfit, f, HAND)));
    }
    if (most > 0.05) printf("  %.3f degrees or mm\n", most);
    check(most <= 0.05, "her fingers are as in that frame of the clip, in both outfits, and her hand stays where it was");
    int others = 1;
    for (int f = 300; f <= 470; f += 10) { struct posed is = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f); others &= off_by(is.own[FINGER + RIGHT], was.own[FINGER + RIGHT]) == 0; }
    check(others, "her other hand stays as it was");
    struct posed half = at_frame(&r, ELDREDA, 0, 300), was = at_frame(&as_it_was, ELDREDA, 0, 300);
    double goes = off_by(half.own[KNUCKLE], was.own[KNUCKLE]) / off_by(was.own[KNUCKLE], in_grip(KNUCKLE, 2));
    if (goes <= 0.2 || goes >= 0.45) printf("  %.2f of the way\n", goes);
    check(goes > 0.2 && goes < 0.45, "halfway in time the middle finger has less than half of its way behind it, as others go before it");
    nothing_else_of(&r, ELDREDA, 290, 480, "a hand closes, and nothing else");
    free_result(&r);
}

/* Where the tip of the hand is in its own hand, if that lay as she is built. */
static struct place tip(const struct posed *p, int right)
{
    int hand = HAND + right * RIGHT;
    struct turn round = built[hand].round;
    struct place at = turned_by(round, built[FINGER + right * RIGHT].place);
    round = then(round, p->own[FINGER + right * RIGHT]);
    at = sum(at, turned_by(round, built[KNUCKLE + right * RIGHT].place));
    round = then(round, p->own[KNUCKLE + right * RIGHT]);
    return sum(at, turned_by(round, (struct place){ 0.03, 0.01, 0 }));
}
static void the_other_hand_as_that_one(void)
{
    struct result r = changed("change 290-480 Dracaene arms hand Grip 2 left\n", "both");
    struct posed p = at_frame(&r, DRACAENE, 0, 390);
    struct place left = tip(&p, 0), right = tip(&p, 1);
    check(off_by(p.own[KNUCKLE], in_grip(KNUCKLE, 2)) < 0.05, "the hand that is meant is as in the clip");
    right.x = -right.x;
    if (length_of(off(left, right)) > 0.0002) printf("  %.4f m apart\n", length_of(off(left, right)));
    check(length_of(off(left, right)) <= 0.0002, "and the other one is its mirror picture");
    free_result(&r);
}

/* ---- Life ---- */

static void she_breathes(void)
{
    struct result r = changed("change 275-505 Lindverne body life Breath_Loop comes 20 goes 20\n", "breath");
    double turned = 0, swayed = 0, arms = 0, feet = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = 295; f <= 485; f += 5) {
        struct posed is = at_frame(&r, LINDVERNE, outfit, f), was = at_frame(&as_it_was, LINDVERNE, outfit, f);
        double w = wave(f - BEGINS);
        turned = fmax(turned, off_by(is.own[SPINE1], then(was.own[SPINE1], round_about((struct place){ 1, 0, 0 }, BREATHES * w))));
        struct place goes = off(is.at[ALL], was.at[ALL]), ought = turned_by(faces(yaw(f)), (struct place){ SWAYS * w, 0, 0 });
        swayed = fmax(swayed, length_of(off(goes, ought)));
        arms = fmax(arms, off_by(is.own[FOREARM], was.own[FOREARM]));
        for (int right = 0; right < 2; right++) if (!in_air(right, f)) feet = fmax(feet, length_of(off(is.at[FOOT + right * RIGHT], was.at[FOOT + right * RIGHT])));
    }
    if (turned > 0.05 || swayed > 0.0005 || feet > 0.0001) printf("  back %.3f degrees, hips %.4f m, feet %.4f m\n", turned, swayed, feet);
    check(turned <= 0.05, "her back goes to and fro about her own pose as it does in the clip about that one's middle");
    check(swayed <= 0.0005, "her hips sway as she faces, as far as in the clip");
    check(arms == 0, "her arms are bent as they were");
    check(feet <= 0.0001, "and a foot that stands stays on its spot");
    nothing_else_of(&r, LINDVERNE, 275, 505, "she lives in her pose, and nothing slides or jumps");
    free_result(&r);

    r = changed("change 275-390 Lindverne chest life Breath_Loop comes 10 goes 1\nchange 389-505 Lindverne chest life Breath_Loop comes 1 goes 10\n", "goes-on");
    turned = 0;
    for (int f = 300; f <= 480; f += 5) if (f != 390) { struct posed is = at_frame(&r, LINDVERNE, 0, f), was = at_frame(&as_it_was, LINDVERNE, 0, f); turned = fmax(turned, off_by(is.own[SPINE1], then(was.own[SPINE1], round_about((struct place){ 1, 0, 0 }, BREATHES * wave(f - BEGINS))))); }
    check(turned <= 0.05, "a second line goes on breathing where the first one stopped");
    free_result(&r);
}

static void not_all_at_once(void)
{
    struct result r = changed("change 275-505 Lindverne chest life Breath_Loop 50\n", "later-breath");
    double turned = 0;
    for (int f = 300; f <= 480; f += 5) { struct posed is = at_frame(&r, LINDVERNE, 0, f), was = at_frame(&as_it_was, LINDVERNE, 0, f); turned = fmax(turned, off_by(is.own[SPINE1], then(was.own[SPINE1], round_about((struct place){ 1, 0, 0 }, BREATHES * wave(f - BEGINS + 50))))); }
    check(turned <= 0.05, "she may be elsewhere in the clip as the dance begins, so that not all breathe as one");
    free_result(&r);
}

/* Where her elbow is about the line from shoulder to hand, degrees; the line itself has to stay. */
static double elbow_about(const struct result *r, int f, int right)
{
    const struct posed is = at_frame(r, DRACAENE, 0, f), was = at_frame(&as_it_was, DRACAENE, 0, f);
    const int upper = UPPER_ARM + right * RIGHT, elbow = FOREARM + right * RIGHT, hand = HAND + right * RIGHT;
    const struct place way = one_long(off(was.at[hand], was.at[upper])), from = square_to(off(was.at[elbow], was.at[upper]), way), to = square_to(off(is.at[elbow], is.at[upper]), way);
    const struct place side = { way.y * from.z - way.z * from.y, way.z * from.x - way.x * from.z, way.x * from.y - way.y * from.x };
    return atan2(times_each(side, to), times_each(from, to)) * 180 / PI;
}
static void elbows_breathe(void)
{
    struct result r = changed("change 275-505 Dracaene arms life Breath_Loop elbows 4 comes 20 goes 20\n", "elbows");
    enum { FROM = 300, COUNT = 181 };
    double most[2] = { -90, -90 }, least[2] = { 90, 90 }, hands = 0, turned = 0, inwards = 0, went[2][COUNT], middle[2] = { 0 };
    for (int f = FROM; f < FROM + COUNT; f++) {
        const struct posed is = at_frame(&r, DRACAENE, 0, f), was = at_frame(&as_it_was, DRACAENE, 0, f);
        for (int right = 0; right < 2; right++) {
            const int elbow = FOREARM + right * RIGHT;
            const double at = went[right][f - FROM] = elbow_about(&r, f, right);
            middle[right] += at / COUNT;
            most[right] = fmax(most[right], at);
            least[right] = fmin(least[right], at);
            inwards = fmax(inwards, length_of(off(was.at[elbow], was.at[SPINE2])) - length_of(off(is.at[elbow], was.at[SPINE2])));
            hands = fmax(hands, length_of(off(is.at[HAND + right * RIGHT], was.at[HAND + right * RIGHT])));
            turned = fmax(turned, degrees_between(turned_by(is.round[HAND + right * RIGHT], (struct place){ 1, 0, 0 }), turned_by(was.round[HAND + right * RIGHT], (struct place){ 1, 0, 0 })));
        }
    }
    double together = 0, all[2] = { 0 };
    for (int k = 0; k < COUNT; k++) {
        const double is_left = went[0][k] - middle[0], is_right = middle[1] - went[1][k];
        together += is_left * is_right;
        all[0] += is_left * is_left;
        all[1] += is_right * is_right;
    }
    const double left = most[0] - least[0], right = most[1] - least[1], alike = together / sqrt(all[0] * all[1]);
    if (left < 3 || left > 4.1 || right < 3 || right > 4.1 || hands > 0.0002 || turned > 0.05) printf("  elbows go to and fro by %.2f and %.2f degrees, hands by %.5f m and %.3f degrees\n", left, right, hands, turned);
    check(left >= 3 && left <= 4.1 && right >= 3 && right <= 4.1, "her elbows go to and fro by as much as was said");
    check(hands <= 0.0002 && turned <= 0.05, "about hands that stay as they are");
    if (inwards > 0.0005) printf("  inwards by %.4f m\n", inwards);
    check(inwards <= 0.0005, "and never closer to her body than they were, as they may lie against it");
    if (fabs(alike) > 0.95) printf("  %.2f alike\n", alike);
    check(fabs(alike) <= 0.95, "and not both at the same time");
    nothing_else_of(&r, DRACAENE, 275, 505, "elbows that breathe let nothing slide or jump");
    free_result(&r);
}

/* ---- As upright as in the clip ---- */

/* She is made to tilt first: hips to her side, back to her front and aside, and hips off her feet. In the clip she stands with straight hips over her feet, and leans from the first spine bone on. */
#define TILTED "change 275-505 Eldreda hips turn 7 own-front\nchange 275-505 Eldreda hips place own-left 0.03\nchange 275-505 Eldreda chest turn 12 front\nchange 275-505 Eldreda head turn 9 own-front\n"
enum { FROM_THERE = 300, TO_THERE = 480 };
static const enum bone UPWARDS[][2] = { { SPINE, SPINE1 }, { SPINE1, SPINE2 }, { SPINE2, NECK }, { NECK, HEAD } };

static struct place as_she_faces(struct place way, int f) { return turned_by(undone(faces(yaw(f))), way); }
static struct place hips_off_feet(const struct posed *p, int f)
{
    return as_she_faces(off(by(sum(p->at[THIGH], p->at[THIGH + RIGHT]), 0.5), by(sum(p->at[FOOT], p->at[FOOT + RIGHT]), 0.5)), f);
}
static struct place points_to(const struct posed *p, int k, int f)      /* 0: where up is for her hips; then each bone of her back to the next */
{
    struct place way = k ? off(p->at[UPWARDS[k - 1][1]], p->at[UPWARDS[k - 1][0]]) : turned_by(p->round[ALL], (struct place){ 0, 1, 0 });
    return one_long(as_she_faces(way, f));
}
static struct place in_that_clip(int k) { return turned_by(round_about((struct place){ 1, 0, 0 }, k < 2 ? 0 : LEANS), (struct place){ 0, 1, 0 }); }
enum { POINTING = _countof(UPWARDS) + 1 };
struct on_the_whole { struct place ways[POINTING], hips; };
static struct on_the_whole on_the_whole(const struct result *r, int outfit)
{
    struct on_the_whole all = { 0 };
    for (int f = FROM_THERE; f <= TO_THERE; f++) {
        struct posed p = at_frame(r, ELDREDA, outfit, f);
        for (int k = 0; k < POINTING; k++) all.ways[k] = sum(all.ways[k], points_to(&p, k, f));
        all.hips = sum(all.hips, by(hips_off_feet(&p, f), 1.0 / (TO_THERE - FROM_THERE + 1)));
    }
    return all;
}
static struct turn turned_as_she_faces(const struct posed *is, const struct posed *was, int bone, int f)
{
    return then(undone(faces(yaw(f))), then(then(is->round[bone], undone(was->round[bone])), faces(yaw(f))));
}

static void she_stands_as_in_the_clip(void)
{
    static const enum bone SEEN[] = { ALL, SPINE1, HEAD };
    struct result tilted = changed(TILTED, "tilted"), r = changed(TILTED "change 275-505 Eldreda body stand Breath_Loop at 300-480\n", "upright");
    double off_clip = 0, off_feet = 0, unsteady = 0, sways = 0, feet = 0;
    for (int outfit = 0; outfit < 2; outfit++) {
        struct on_the_whole is = on_the_whole(&r, outfit);
        for (int k = 0; k < POINTING; k++) off_clip = fmax(off_clip, degrees_between(is.ways[k], in_that_clip(k)));
        off_feet = fmax(off_feet, hypot(is.hips.x, is.hips.z));
        struct posed first = at_frame(&r, ELDREDA, outfit, FROM_THERE), first_was = at_frame(&tilted, ELDREDA, outfit, FROM_THERE);
        struct place goes = off(hips_off_feet(&first, FROM_THERE), hips_off_feet(&first_was, FROM_THERE));
        for (int f = FROM_THERE; f <= TO_THERE; f += 5) {
            struct posed p = at_frame(&r, ELDREDA, outfit, f), was = at_frame(&tilted, ELDREDA, outfit, f);
            for (int k = 0; k < _countof(SEEN); k++) unsteady = fmax(unsteady, off_by(turned_as_she_faces(&p, &was, SEEN[k], f), turned_as_she_faces(&first, &first_was, SEEN[k], FROM_THERE)));
            struct place now = off(off(hips_off_feet(&p, f), hips_off_feet(&was, f)), goes);
            sways = fmax(sways, hypot(now.x, now.z));
            for (int right = 0; right < 2; right++) feet = fmax(feet, length_of(off(p.at[FOOT + right * RIGHT], was.at[FOOT + right * RIGHT])));
        }
    }
    if (off_clip > 0.1 || off_feet > 0.001 || unsteady > 0.1 || sways > 0.001 || feet > 0.0002) printf("  %.3f degrees off the clip, hips %.4f m; uneven by %.3f degrees and %.4f m; feet %.4f m\n", off_clip, off_feet, unsteady, sways, feet);
    check(off_clip <= 0.1, "hips, back, neck and head are on the whole as upright as in the clip, in both outfits");
    check(off_feet <= 0.001, "and her hips are as far over her feet as there");
    check(unsteady <= 0.1 && sways <= 0.001, "what is taken out is the same all the time and goes with her as she turns, so all that she does herself stays");
    check(feet <= 0.0002, "her feet stay where they are");
    nothing_else_of(&r, ELDREDA, 275, 505, "she stands upright, and nothing slides or jumps");
    free_result(&r);

    r = changed(TILTED "change 275-505 Eldreda head,chest,hips stand Breath_Loop at 300-480 sideways\n", "not-aside");
    struct on_the_whole is = on_the_whole(&r, 0), was = on_the_whole(&tilted, 0);
    double aside = 0, ahead = 0;
    for (int k = 0; k < POINTING; k++) { aside = fmax(aside, fabs(is.ways[k].x / is.ways[k].y)); ahead = fmax(ahead, fabs(is.ways[k].z / is.ways[k].y - was.ways[k].z / was.ways[k].y)); }
    aside = fmax(aside, fabs(is.hips.x));
    if (aside > 0.002 || ahead > 0.002) printf("  %.4f aside, %.4f ahead\n", aside, ahead);
    check(aside <= 0.002 && ahead <= 0.002, "with sideways she is tilted to no side, and leans to the front as she did");
    free_result(&r);

    r = changed(TILTED "change 275-505 Eldreda chest stand Breath_Loop at 300-480\n", "chest-only");
    is = on_the_whole(&r, 0);
    int same = 1;
    for (int f = FROM_THERE; f <= TO_THERE; f += 10) { struct posed p = at_frame(&r, ELDREDA, 0, f), q = at_frame(&tilted, ELDREDA, 0, f); same &= off_by(p.round[ALL], q.round[ALL]) < 0.001 && length_of(off(p.at[ALL], q.at[ALL])) < 0.0001 && off_by(p.own[NECK], q.own[NECK]) < 0.001; }
    check(degrees_between(is.ways[2], in_that_clip(2)) <= 0.1 && same, "a chest alone is as upright as there while hips and head go on as they did");
    free_result(&r);
    free_result(&tilted);
}

/* ---- From the first frame of the dance on ---- */

static void it_begins_so(void)
{
    static const char LINES[] = "change 30-250 all left-arm hand Grip 2\nchange 30-250 all body life Breath_Loop\n";
    check(change_with(LINES, "One", "from-the-first") == 0, LINES);
    struct result r = carried("from-the-first");
    double most = 0;
    for (int who = 0; who < THREE; who++) for (int f = 30; f <= 60; f++) {
        struct posed p = at_frame(&r, who, 0, f), was = at_frame(&as_it_was, who, 0, f);
        most = fmax(most, fmax(off_by(p.own[KNUCKLE], in_grip(KNUCKLE, 2)), off_by(p.own[SPINE1], then(was.own[SPINE1], round_about((struct place){ 1, 0, 0 }, BREATHES * wave(f - BEGINS))))));
    }
    if (most > 0.05) printf("  %.3f degrees\n", most);
    check(most <= 0.05, "what begins with the dance is there from its first frame on, and does not come first");
    free_result(&r);
    check(change_with("change 30-500 Eldreda body place left 0.1\n", "--frames 30-509 One", "feet-first") == 0, "she can be elsewhere from the beginning");
    r = carried("feet-first");
    struct place hips = moved_by(&r, ELDREDA, 0, 30, ALL), foot = moved_by(&r, ELDREDA, 0, 30, FOOT + RIGHT);
    check(length_of(off(hips, (struct place){ 0.1, 0, 0 })) < 0.0001 && length_of(off(foot, (struct place){ 0.1, 0, 0 })) < 0.002, "and her feet stand there from the first frame on");
    check(feet_slide(&r, ELDREDA) <= STANDS, "and do not slide");
    free_result(&r);
    check(change_with("change 30-250 Eldreda left-arm turn 60 up goes 2\n", "One", "goes-fast") != 0 && strstr(said, "The least that is none: goes "), "what is there from the first frame on and goes too fast is told how long it has to go, and nothing of coming");
    const char *least = strstr(said, "none: goes ");
    char better[128];
    sprintf_s(better, sizeof better, "change 30-250 Eldreda left-arm turn 60 up goes %d\n", least ? atoi(least + 11) : 0);
    check(change_with(better, "One", "goes-as-said") == 0, "and with that it is taken");
    sprintf_s(better, sizeof better, "change 30-250 Eldreda left-arm turn 60 up goes %d\n", least ? atoi(least + 11) - 1 : 0);
    check(change_with(better, "One", "goes-less") != 0, "and with one frame less it is not");
    check(change_with("change 30-42 Eldreda left-arm turn 60 up goes 2\n", "One", "goes-short") != 0 && strstr(said, "The least that is none: goes "), "nor is it said that there are too few frames where there are enough to go");
    check(change_with("change 30-250 Eldreda body mirror\n", "One", "steps-first") == 0, "what takes steps of its own can begin there too");
    r = carried("steps-first");
    struct posed is = at_frame(&r, ELDREDA, 0, 30), was = at_frame(&as_it_was, ELDREDA, 0, 30);
    check(off_by(is.own[SPINE1], was.own[SPINE1]) < 0.0001, "but comes softly, so that her body is not there before her feet");
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 290-480 Eldreda left-arm hand Wave 0\n", "no clip whose name ends in \"Wave\""), "a clip that she has not is refused");
    check(refused("change 290-480 Eldreda left-arm hand Grip 3\n", "only the frames 0 to 2"), "so is a frame that the clip has not");
    check(refused("change 290-480 Eldreda left-arm hand Grip\n", "hand needs") && refused("change 290-480 Eldreda left-arm hand Grip 2 middle\n", "hand needs"), "a line that says too little, or what is no hand");
    check(refused("change 290-480 Eldreda head hand Grip 2\n", "hand needs"), "a part that has no hand");
    check(refused("change 290-480 Eldreda body life Breath_End\n", "does not go round"), "and a clip in which she would jump at the end");
    check(refused("change 290-480 Eldreda arms life Breath_Loop elbows 16\n", "life needs") && refused("change 290-480 Eldreda chest life Breath_Loop elbows 3\n", "life needs"), "so are elbows that go too far, or that nobody asked for");
    check(refused("change 290-480 Eldreda body stand Breath_Loop\n", "stand needs") && refused("change 290-480 Eldreda body stand Breath_Loop at 300-480 upwards\n", "stand needs"), "one that does not say by which frames, or says more than can be meant");
    check(refused("change 290-480 Eldreda chest turn 80 left\nchange 290-480 Eldreda chest stand Breath_Loop at 320-440\n", "does not stand in the frames 320 to 440"), "and frames in which she does not stand");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    more_clips = clips_of_life;
    make_them_move();
    a_hand_closes();
    the_other_hand_as_that_one();
    she_breathes();
    not_all_at_once();
    elbows_breathe();
    she_stands_as_in_the_clip();
    it_begins_so();
    what_cannot_be();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
