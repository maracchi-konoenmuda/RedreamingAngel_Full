/* test_change.c: changes a made-up section by lines in the dance's text, and looks from outside whether what was asked for came out, and nothing else.
 * In:     build/tools/change.exe, and made-up dancers who step, turn and swing their arms
 * Out:    ends with 1 if anything is wrong */
#include "made_up_moves.h"

static void she_is_turned(void)
{
    struct result r = changed("change 290-480 Eldreda body turn 20 up comes 40 goes 40\n", "turned");
    int right = 1;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = 330; f <= 440; f += 10) right &= fabs(turned_further(&r, ELDREDA, outfit, f, ALL) - 20) < 0.1 && fabs(turned_further(&r, ELDREDA, outfit, f, HEAD) - 20) < 0.1;
    check(right, "from when it is wholly there until it goes she is turned by as much as was asked for, in both outfits");
    check(only_there(&r, ELDREDA, 290, 480), "outside of the change nothing is touched");
    check(same_file(&r, &as_it_was, LINDVERNE) && same_file(&r, &as_it_was, DRACAENE), "nobody else is touched");
    check(body_is_sound(&r, ELDREDA), "her body stays sound, and nothing jumps");
    double slides = feet_slide(&r, ELDREDA);
    if (slides > STANDS) printf("  %.5f m\n", slides);
    check(slides <= STANDS, "a foot that stands does not slide");
    free_result(&r);
}

static double apart(struct place a, struct place b) { return length_of(off(a, b)); }
/* How far joints of hers are at most from where they were at another moment, seen from her hips; m. */
static double from_moment(const struct result *r, int who, int f, double moment, int first_bone, int last_bone)
{
    int below = (int)floor(moment);
    struct posed is = at_frame(r, who, 0, f), a = at_frame(&as_it_was, who, 0, below), b = at_frame(&as_it_was, who, 0, below + 1);
    double most = 0;
    for (int k = first_bone; k <= last_bone; k++) most = max(most, apart(off(is.at[k], is.at[ALL]), sum(by(off(a.at[k], a.at[ALL]), 1 - moment + below), by(off(b.at[k], b.at[ALL]), moment - below))));
    return most;
}

static void a_part_is_turned(void)
{
    struct result r = changed("change 290-480 Eldreda chest turn audience\n", "audience");
    struct posed p = at_frame(&r, ELDREDA, 0, 380);
    struct place ahead = turned_by(p.round[SPINE2], (struct place){ 0, 0, 1 });
    check(fabs(ahead.x) < 0.001 && ahead.z > 0.9, "her chest faces the audience");
    check(apart(moved_by(&r, ELDREDA, 0, 380, ALL), (struct place){ 0 }) == 0 && moved_by(&r, ELDREDA, 0, 380, FOOT).x == 0, "her hips and feet stay as they were");
    nothing_else_of(&r, ELDREDA, 290, 480, "a chest is turned, and nothing else");
    free_result(&r);
    r = changed("change 290-480 Lindverne left-arm turn 15 front\n", "arm");
    struct posed is = at_frame(&r, LINDVERNE, 1, 380), was = at_frame(&as_it_was, LINDVERNE, 1, 380);
    struct place goes = off(is.at[HAND], is.at[UPPER_ARM]), went = turned_by(round_about((struct place){ 0, 0, 1 }, 15), off(was.at[HAND], was.at[UPPER_ARM]));
    check(apart(goes, went) < 0.0005, "a whole arm goes round an axis of the stage, in Moonlit too");
    nothing_else_of(&r, LINDVERNE, 290, 480, "an arm is turned, and nothing else");
    free_result(&r);
}

static void she_is_elsewhere(void)
{
    struct result r = changed("change 275-505 all body place left 0.1 comes 20 goes 14\n", "aside");
    int right = 1;
    for (int who = 0; who < THREE; who++) for (int outfit = 0; outfit < 2; outfit++) {
        struct place hips = moved_by(&r, who, outfit, 390, ALL), foot = moved_by(&r, who, outfit, 390, FOOT), other = moved_by(&r, who, outfit, 390, FOOT + RIGHT);
        right &= apart(hips, (struct place){ 0.1, 0, 0 }) < 0.0001 && apart(foot, (struct place){ 0.1, 0, 0 }) < 0.0001 && apart(other, (struct place){ 0.1, 0, 0 }) < 0.0001;
        right &= only_there(&r, who, 275, 505) && body_is_sound(&r, who) && feet_slide(&r, who) <= STANDS;
    }
    check(right, "all three stand to the left by as much as was asked for, on both feet, and stay sound");
    free_result(&r);

    r = changed("change 290-480 Eldreda hips place down 0.05\n", "sunk");
    check(fabs(moved_by(&r, ELDREDA, 0, 390, ALL).y + 0.05) < 0.0001 && apart(moved_by(&r, ELDREDA, 0, 390, FOOT), (struct place){ 0 }) < 0.0001, "her hips sink, and her feet stay");
    struct posed is = at_frame(&r, ELDREDA, 0, 390), was = at_frame(&as_it_was, ELDREDA, 0, 390);
    check(knee_bends(&is, 0) > knee_bends(&was, 0) + 5, "it is her knees that bend for it");
    nothing_else_of(&r, ELDREDA, 290, 480, "she sinks, and does nothing else");
    free_result(&r);

    r = changed("change 290-480 Dracaene right-arm place up 0.04 own-front 0.03\n", "hand");
    is = at_frame(&r, DRACAENE, 0, 390);
    check(fabs(moved_by(&r, DRACAENE, 0, 390, HAND + RIGHT).y - 0.04) < 0.003 && fabs(length_of(moved_by(&r, DRACAENE, 0, 390, HAND + RIGHT)) - 0.05) < 0.003, "a hand is higher and further to the front");
    double small_bone = track_at(&r.dances[DRACAENE][0], 0, ELBOW + RIGHT, 390 - BEGINS)[1] / LARGER[DRACAENE] - built[ELBOW + RIGHT].place.y;
    if (fabs(small_bone - ELBOW_GOES * elbow_bends(&is, 1) * PI / 180) > 0.0005) printf("  the small bone is %.5f m off\n", small_bone - ELBOW_GOES * elbow_bends(&is, 1) * PI / 180);
    check(fabs(small_bone - ELBOW_GOES * elbow_bends(&is, 1) * PI / 180) <= 0.0005, "the small bone at her elbow goes with it as it always does");
    nothing_else_of(&r, DRACAENE, 290, 480, "a hand is moved, and nothing else");
    free_result(&r);
    static const char TURNS_FIRST[] = "change 290-480 Dracaene chest turn 40\n";
    char both_lines[200];
    sprintf_s(both_lines, sizeof both_lines, "%schange 290-480 Dracaene right-arm place up 0.04\n", TURNS_FIRST);
    struct result turned = changed(TURNS_FIRST, "turned-first");
    r = changed(both_lines, "turned-and-up");
    is = at_frame(&r, DRACAENE, 0, 390);
    was = at_frame(&turned, DRACAENE, 0, 390);
    check(apart(off(is.at[HAND + RIGHT], was.at[HAND + RIGHT]), (struct place){ 0, 0.04, 0 }) < 0.001, "a line goes on from where the line above has left her: the hand is higher than with the turned chest alone, and nowhere else");
    free_result(&turned);
    free_result(&r);
    r = changed("change 290-480 Dracaene right-arm turn 40 front\n", "lifted");
    check(moved_by(&r, DRACAENE, 0, 390, UPPER_ARM + RIGHT).y > 0.005, "a shoulder goes up with an arm that is lifted");
    nothing_else_of(&r, DRACAENE, 290, 480, "an arm is lifted, and nothing else");
    free_result(&r);
}

static void it_is_larger(void)
{
    struct result r = changed("change 290-480 Eldreda chest,head size 1.5 about 335\n", "larger");
    int right = 1;
    for (int f = 320; f <= 450; f += 10) {
        struct posed is = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f), there = at_frame(&as_it_was, ELDREDA, 0, 335);
        float a[4], b[4], c[4];
        for (int k = 0; k < 4; k++) { a[k] = (float)(&is.own[SPINE1].x)[k]; b[k] = (float)(&was.own[SPINE1].x)[k]; c[k] = (float)(&there.own[SPINE1].x)[k]; }
        double now = turned_apart(a, c), before = turned_apart(b, c);
        right &= fabs(now - 1.5 * before) < 0.05;
    }
    check(right, "each turn is so many times as far from the pose that was named");
    nothing_else_of(&r, ELDREDA, 290, 480, "a turn is larger, and nothing else");
    free_result(&r);

    r = changed("change 275-505 Eldreda body steps 1.3 comes 20 goes 14\n", "longer");
    struct posed is = at_frame(&r, ELDREDA, 0, 395), was = at_frame(&as_it_was, ELDREDA, 0, 395), first = at_frame(&as_it_was, ELDREDA, 0, 275);
    right = fabs(is.at[ALL].x - first.at[ALL].x - 1.3 * (was.at[ALL].x - first.at[ALL].x)) < 0.0005;
    for (int side = 0; side <= RIGHT; side += RIGHT) right &= fabs(is.at[FOOT + side].x - first.at[ALL].x - 1.3 * (was.at[FOOT + side].x - first.at[ALL].x)) < 0.0005;
    check(right, "her hips and her feet go so many times as far from where she began");
    nothing_else_of(&r, ELDREDA, 275, 505, "steps are longer, and nothing else");
    free_result(&r);

    r = changed("change 290-350 Dracaene right-arm arc 1.6\nchange 298-332 Lindverne right-leg arc 1.5\n", "wider");
    double high[2] = { 0 }, wide = 0, wrong = 0;           /* where the arc is wholly there: its first and last pose stay, and so does the straight way between them */
    struct place ways[2][61];
    for (int now = 0; now < 2; now++) for (int f = 290; f <= 350; f++) {
        struct posed p = at_frame(now ? &r : &as_it_was, DRACAENE, 0, f);
        ways[now][f - 290] = turned_by(undone(p.round[SPINE2]), off(p.at[HAND + RIGHT], p.at[SPINE2]));
        high[now] = max(high[now], bone_at(now ? &r : &as_it_was, LINDVERNE, 0, f - BEGINS, FOOT + RIGHT).y);
    }
    struct place along = one_long(off(ways[0][60], ways[0][0]));
    for (int k = 20; k <= 40; k++) {
        double aside[2];
        for (int now = 0; now < 2; now++) { struct place from = off(ways[now][k], ways[0][0]); aside[now] = length_of(off(from, by(along, times_each(from, along)))); }
        wide = max(wide, aside[0]);
        wrong = max(wrong, fabs(aside[1] - 1.6 * aside[0]));
    }
    if (wrong > 0.002 || wide < 0.02) printf("  the hand goes %.4f m off the straight way, and is up to %.4f m wrong\n", wide, wrong);
    check(wrong <= 0.002 && wide >= 0.02, "a hand goes so many times as far off the straight way");
    check(fabs((high[1] - 0.11) / (high[0] - 0.11) - 1.5) <= 0.02, "a foot is lifted so many times as high");
    may_jerk *= 1.5;                                       /* what goes so much further in the same time */
    check(only_there(&r, DRACAENE, 290, 350) && body_is_sound(&r, DRACAENE) && only_there(&r, LINDVERNE, 298, 332) && body_is_sound(&r, LINDVERNE) && feet_slide(&r, LINDVERNE) <= STANDS, "arcs are wider, and nothing else changes");
    may_jerk /= 1.5;
    free_result(&r);
}

/* Where a spot of hers is, seen from the middle between where she stood, as if she faced the audience. */
static struct place on_plane(const struct posed *p, int b, struct place middle, double degrees) { return turned_by(faces(-degrees), off(p->at[b], middle)); }
static void it_is_mirrored(void)
{
    struct result r = changed("change 275-505 Eldreda body mirror about 345\n", "mirrored");
    int right = 1;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = 380; f <= 415; f += 5) {
        struct posed is = at_frame(&r, ELDREDA, outfit, f), was = at_frame(&as_it_was, ELDREDA, outfit, f), at = at_frame(&as_it_was, ELDREDA, 0, 345);
        struct place middle = { at.at[ALL].x, 0, at.at[ALL].z };
        for (int b = ALL; b < SKIRT; b++) {
            int other = b < THIGH ? b : b < OF_LEFT ? b + RIGHT : b - RIGHT, of = b < OF_LEFT ? b : b - RIGHT;
            if (of >= CHEST || of == TWIST || of == TWIST3 || of == EYE || of == ELBOW || of == FINGER || of == KNUCKLE) continue;    /* small ones have a dance of their own here */
            struct place a = on_plane(&is, b, middle, yaw(345)), c = on_plane(&was, other, middle, yaw(345));
            c.x = -c.x;
            if (outfit && (of == HAND || of == UPPER_ARM)) continue;    /* in Moonlit the left arm is her own, and the same here */
            if (apart(a, c) > 0.001) { if (right) printf("  frame %d: %s is %.4f m off its mirror picture\n", f, built[b].name, apart(a, c)); right = 0; }
        }
    }
    check(right, "she does with her left what she did with her right, about the middle that was named");
    check(only_there(&r, ELDREDA, 275, 505) && body_is_sound(&r, ELDREDA), "she goes over to it and back without a jump, and nothing else changes");
    check(strstr(said, "of its own") != NULL, "it says by how many steps of their own her feet go over");
    free_result(&r);
}

static void it_is_taken_from_elsewhere(void)
{
    struct result r = changed("change 290-480 Eldreda arms take from Dracaene\n", "from-another");
    int right = 1;
    for (int outfit = 0; outfit < 2; outfit++) for (int f = 340; f < 440; f += 10) { struct posed p = at_frame(&r, ELDREDA, outfit, f), other = at_frame(&as_it_was, DRACAENE, outfit, f); right &= fabs(elbow_bends(&p, 0) - elbow_bends(&other, 0)) < 0.05 && fabs(elbow_bends(&p, 1) - elbow_bends(&other, 1)) < 0.05; }
    check(right, "her arms do what the other's do");
    nothing_else_of(&r, ELDREDA, 290, 480, "arms are taken from another, and nothing else changes");
    free_result(&r);

    r = changed("change 275-505 Dracaene body take 275-505 from Eldreda\n", "whole");
    struct posed is = at_frame(&r, DRACAENE, 0, 395), was = at_frame(&as_it_was, DRACAENE, 0, 395);
    double most = 0;
    for (int b = ALL; b <= TOE; b++) most = max(most, apart(is.at[b], was.at[b]));    /* both step alike, as far as each is large */
    if (most > 0.001) printf("  %.4f m\n", most);
    check(most <= 0.001, "steps that are taken from a smaller dancer are as much larger as she is");
    nothing_else_of(&r, DRACAENE, 275, 505, "all is taken from another, and nothing slides or jumps");
    free_result(&r);

    r = changed("change 290-410 Lindverne chest,head,arms take 330-450\n", "other-frames");
    check(from_moment(&r, LINDVERNE, 350, 390, SPINE1, SPINE1) < 0.0001, "she does what she does elsewhere in the dance");
    struct posed at = at_frame(&r, LINDVERNE, 0, 350), there = at_frame(&as_it_was, LINDVERNE, 0, 390);
    check(fabs(elbow_bends(&at, 0) - elbow_bends(&there, 0)) < 0.05, "she does what she does elsewhere in the dance");
    nothing_else_of(&r, LINDVERNE, 290, 410, "some of her is taken from elsewhere, and nothing else changes");
    free_result(&r);
}

static void it_is_at_another_time(void)
{
    struct result r = changed("change 280-500 Eldreda body later 10 at 390\n", "later");
    check(from_moment(&r, ELDREDA, 400, 390, PELVIS, HAND + RIGHT) < 0.0001, "what was to be seen in one frame is seen so many later");
    check(only_there(&r, ELDREDA, 280, 500) && body_is_sound(&r, ELDREDA), "a pose is later, and nothing jumps");
    free_result(&r);

    r = changed("change 280-500 Eldreda chest,head later 8 at 390\n", "overlap");
    struct posed is = at_frame(&r, ELDREDA, 0, 398), then_was = at_frame(&as_it_was, ELDREDA, 0, 390);
    check(fabs(is.own[SPINE1].y - then_was.own[SPINE1].y) < 0.0001 && fabs(is.own[HEAD].y - then_was.own[HEAD].y) < 0.0001, "a chest comes later than her hips");
    nothing_else_of(&r, ELDREDA, 280, 500, "a part of her is later, and nothing else changes");
    free_result(&r);

    r = changed("change \"Step to the side\" Eldreda body moving-hold 10\n", "held");
    check(from_moment(&r, ELDREDA, 370, 360, PELVIS, HAND + RIGHT) < 0.0001 && from_moment(&r, ELDREDA, 345, 345, PELVIS, HAND + RIGHT) < 0.0001, "a moving hold is longer, and begins when it did");
    check(only_there(&r, ELDREDA, 290, 460) && body_is_sound(&r, ELDREDA), "and nothing jumps");
    free_result(&r);
    r = changed("change 280-500 Eldreda body time 380-400 to 376-404\n", "slower");
    check(from_moment(&r, ELDREDA, 376, 380, PELVIS, HAND + RIGHT) < 0.0001 && from_moment(&r, ELDREDA, 404, 400, PELVIS, HAND + RIGHT) < 0.0001, "some frames take longer");
    free_result(&r);
}

/* On a written move it comes on the way to its key pose, is wholly there as long as she holds that, and goes on the way to the next. */
static void a_written_move(void)
{
    struct result r = changed("change \"Step to the side\" Lindverne chest turn 12\nchange \"Step back\" Dracaene chest size 1.4 about key\n", "of-a-move");
    check(fabs(turned_further(&r, LINDVERNE, 0, 345, SPINE2) - 12) < 0.05 && fabs(turned_further(&r, LINDVERNE, 0, 360, SPINE2) - 12) < 0.05, "a change of a written move is there from its key pose until she has held it");
    double half = turned_further(&r, LINDVERNE, 0, 318, SPINE2);
    check(half > 4 && half < 8, "and comes on the way to it");
    check(only_there(&r, LINDVERNE, 290, 380) && body_is_sound(&r, LINDVERNE) && same_file(&r, &as_it_was, ELDREDA), "a written move is changed, and nothing else");
    check(only_there(&r, DRACAENE, 400, 460) && body_is_sound(&r, DRACAENE), "what goes by a key pose changes only the way there");
    check(!same_file(&r, &as_it_was, DRACAENE), "what goes by a key pose changes only the way there");
    free_result(&r);
}

/* One change is laid on what the one above it made: its own front is where she faces by then. */
static void one_on_another(void)
{
    static const char TURN[] = "change 290-480 Eldreda body turn 60 comes 50 goes 50\n", WALK[] = "change 290-480 Eldreda hips place own-front 0.05 comes 50 goes 50\n";
    char both_ways[2][256];
    sprintf_s(both_ways[0], 256, "%s%s", TURN, WALK);
    sprintf_s(both_ways[1], 256, "%s%s", WALK, TURN);
    struct result first = changed(both_ways[0], "turned-first"), last = changed(both_ways[1], "turned-last");
    check(strstr(said, "1. line 23: 290-480 Eldreda hips place") && strstr(said, "2. line 24: 290-480 Eldreda body turn"), "it says in which order they are laid on");
    struct place a = moved_by(&first, ELDREDA, 0, 390, ALL), b = moved_by(&last, ELDREDA, 0, 390, ALL), way = turned_by(faces(yaw(340)), (struct place){ 0, 0, 0.05 });
    check(apart(b, way) < 0.001 && apart(a, turned_by(faces(60), way)) < 0.001, "each is laid on what those above it made");
    check(only_there(&first, ELDREDA, 290, 480) && body_is_sound(&first, ELDREDA) && feet_slide(&first, ELDREDA) <= STANDS, "changes on one another keep her sound");
    free_result(&first);
    free_result(&last);
}

/* While she turns round herself, what is her own left goes with her. */
static void her_own_goes_with_her(void)
{
    struct result r = changed("change 290-480 Eldreda chest turn 20 own-left comes 40 goes 40\n", "own-left");
    double most = 0;
    for (int f = 335; f <= 435; f += 10) {
        struct posed is = at_frame(&r, ELDREDA, 0, f), was = at_frame(&as_it_was, ELDREDA, 0, f);
        struct turn by_now = then(is.round[SPINE2], undone(was.round[SPINE2]));
        struct place about = one_long((struct place){ by_now.x, by_now.y, by_now.z }), left = turned_by(faces(yaw(f)), (struct place){ -1, 0, 0 });
        most = fmax(most, acos(fmin(fabs(about.x * left.x + about.y * left.y + about.z * left.z), 1)) * 180 / PI);
    }
    if (most >= 1) printf("  it is turned about a line that is %.1f degrees off her own left\n", most);
    check(most < 1, "a chest leans to where she faces in each frame, also while she turns");
    free_result(&r);
}

static void as_much_as_is_asked(void)
{
    struct result r = changed("change 290-480 Eldreda body turn 20 by 0.5\n", "half");
    check(fabs(turned_further(&r, ELDREDA, 0, 390, ALL) - 10) < 0.05, "half of a change is half of it");
    free_result(&r);
    r = changed("change 290-480 Eldreda body turn 20 by 1.5\n", "more");
    check(fabs(turned_further(&r, ELDREDA, 0, 390, ALL) - 30) < 0.05, "more than all of a change is more of it");
    free_result(&r);
    r = changed("change 290-480 all body turn 20 by 0\nchange 290-480 all body mirror by 0\nchange 280-500 all body later 9 at 390 by 0\n", "none");
    check(same_dances(&r, &as_it_was), "none of a change leaves every file as it was, bit by bit");
    free_result(&r);
}

/* ---- Always from the movement before ---- */

static void put_folder(const char *from, const char *to)
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"(if exist " HERE_NARROW "\\%s rd /s /q " HERE_NARROW "\\%s) & md " HERE_NARROW "\\%s & copy " HERE_NARROW "\\%s\\* " HERE_NARROW "\\%s >nul\"", to, to, to, from, to);
    system(command);
}
static struct result again(const char *folder, const char *options, const char *into)
{
    char dance[128];
    sprintf_s(dance, sizeof dance, "%s\\dance.txt", folder);
    check(run_on(dance, "", options, into) == 0, "a changed dance is changed again");
    return carried(into);
}

static int times_in(const struct bytes *text, const char *word)
{
    int count = 0;
    for (const char *at = text->at ? strstr((const char *)text->at, word) : NULL; at; at = strstr(at + 1, word)) count++;
    return count;
}

#define TURNS_HER "change 310-420 Dracaene chest turn 10\n"    /* also what stands still in the dance else, and so has one key alone */
static void never_on_a_changed_dance(void)
{
    static const char ONE[] = "change 290-480 Eldreda body turn 20\nchange 300-400 all chest later 6 at 350\n" TURNS_HER, OTHER[] = "change 290-480 Eldreda body turn 35\nchange 300-400 all chest later 6 at 350\n" TURNS_HER;
    struct result once = changed(ONE, "once"), otherwise = changed(OTHER, "otherwise"), r = again("out\\once", "Two", "twice");
    check(!same_dances(&once, &as_it_was) && same_dances(&r, &once), "to change a dance twice is to change it once");
    struct bytes a = read_bytes("out\\once", "dance.txt"), b = read_bytes("out\\twice", "dance.txt");
    check(a.at && strstr((char *)a.at, "changed    270-509 ") && strstr((char *)a.at, "changed-by 290-480 Eldreda body turn 20") && strstr((char *)a.at, "changed-by 300-400 all chest later"), "the text says which changes are in the dance");
    check(times_in(&b, "\nchanged-by ") == 3 && times_in(&b, "\nchanged ") == 1, "and says each of them once");
    free(a.at);
    free(b.at);
    free_result(&r);

    put_folder("out\\once", "out\\altered");
    put_line("out\\altered", "change 290-480", "change 290-480 Eldreda body turn 35\n");
    r = again("out\\altered", "Two", "altered-again");
    check(same_dances(&r, &otherwise), "a line that is altered is worked out from the dance before, not from the changed one");
    free_result(&r);
    put_line("out\\altered", "change 290-480", NULL);
    put_line("out\\altered", "change 300-400", NULL);
    put_line("out\\altered", "change 310-420", NULL);
    r = again("out\\altered", "Two", "taken-out");
    check(same_dances(&r, &as_it_was), "with its lines taken out the dance is as it was, bit by bit");
    b = read_bytes("out\\taken-out", "dance.txt");
    check(b.at && !strstr((char *)b.at, "changed"), "and says of no change any more");
    free(b.at);
    free_result(&r);

    check(run_on("out\\altered\\dance.txt", "", "--frames 280-450 Two", "part") == 1 && strstr(said, "only be made anew together"), "a part of a stretch that holds changes is refused");
    put_folder("out\\once", "out\\lost");
    put_line("out\\lost", "changed    270-509", "changed    270-509 0badc0de 6_characters_and_dance\n");    /* as if the dance before were another by now */
    check(run_on("out\\lost\\dance.txt", "", "Two", "never") == 1 && strstr(said, "no longer the one"), "a dance whose dance before is no longer the same is refused");
    free_result(&once);
    free_result(&otherwise);
}

static void on_one_core(void)
{
    static const char LINES[] = "change 275-505 all body mirror\nchange 300-460 Eldreda,Dracaene arms place up 0.05\n";
    struct result many = changed(LINES, "on-all");
    check(run_on("dance.txt", "set OMP_THREAD_LIMIT=1&& ", "Two", "on-one") == 0, "it runs on one core");
    struct result one = carried("on-one");
    check(same_dances(&many, &one) && !same_dances(&many, &as_it_was), "one core makes the same bytes as all of them");
    free_result(&many);
    free_result(&one);
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    check(body_is_sound(&as_it_was, ELDREDA) && body_is_sound(&as_it_was, DRACAENE) && feet_slide(&as_it_was, DRACAENE) <= STANDS, "the test itself: they are sound before any change");
    she_is_turned();
    a_part_is_turned();
    she_is_elsewhere();
    it_is_larger();
    it_is_mirrored();
    it_is_taken_from_elsewhere();
    it_is_at_another_time();
    a_written_move();
    one_on_another();
    her_own_goes_with_her();
    as_much_as_is_asked();
    never_on_a_changed_dance();
    on_one_core();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
