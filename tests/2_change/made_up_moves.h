/* made_up_moves.h: three dancers who step, turn and swing their arms, so that a test knows of each frame where all of them is.
 * In:     lines "change" that a test writes into the dance's text
 * Out:    what change.exe made of it; and by how much bodies, feet and what lies outside of a change are still as they have to be
 *
 * All frames here are those of the timeline. All dance alike, but one of them holds her elbows further bent, and is a frame behind with her arms.
 * Both feet go STEP to one side one after the other, and later back. */
#pragma once
#ifndef OWN_FOLDER
#define OWN_FOLDER "change"
#endif
#ifndef PROGRAM
#define PROGRAM "change"
#endif
#include "../2_carry/run_carry.h"

enum { BEGINS = 30, FROM = FIRST + BEGINS, TO = LAST + BEGINS };    /* which frame of the timeline is the dance's first; the section Two: 270 to 509 */
static const double PI = 3.14159265358979;

/* ---- How they dance ---- */

static const double STEP = 0.2, FOOT_UP = 0.06, HIPS_UP = 0.88;     /* m, as the stored figure is built */
static const struct { int from, until; } STEPS[2][2] = { { { 340, 370 }, { 420, 450 } }, { { 300, 330 }, { 460, 490 } } };    /* of the left and of the right foot; there, and back */
static int in_air(int right, int f) { return (f > STEPS[right][0].from && f < STEPS[right][0].until) || (f > STEPS[right][1].from && f < STEPS[right][1].until); }
static struct place foot_is(int right, int f)                       /* her ankle */
{
    double there = from_to(f, STEPS[right][0].from, STEPS[right][0].until), home = from_to(f, STEPS[right][1].from, STEPS[right][1].until), high = sin(PI * there) + sin(PI * home);
    return (struct place){ (right ? 0.1 : -0.1) + STEP * (there - home), 0.1 + FOOT_UP * high * high, 0 };
}
static double hips_turn = 15;                                        /* degrees to either side; a test may set it */
static double yaw(int f) { return hips_turn * sin(0.03 * f); }       /* degrees, of her hips */
static struct turn faces(double degrees) { return round_about((struct place){ 0, 1, 0 }, degrees); }
static struct place hips_are(int who, int f)
{
    (void)who;
    f += BEGINS;
    struct place left = foot_is(0, f), right = foot_is(1, f);
    return (struct place){ (left.x + right.x) / 2, HIPS_UP + 0.01 * sin(0.1 * f), 0.03 * sin(0.05 * f) };
}
static double elbow_is(int who, int f) { return (who == DRACAENE ? 60 : 40) + 20 * sin(0.06 * (f - (who == DRACAENE))); }    /* degrees */

static int they_move(int who, int moonlit, int b, int at, struct turn *own)
{
    int right = b >= OF_LEFT && b < SKIRT, of = right ? b - RIGHT : b, f = at + BEGINS;
    (void)moonlit;
    if (b >= SKIRT) return 0;
    if (of == ALL) *own = faces(yaw(f));
    else if (of == SPINE1) *own = round_about((struct place){ 0.3, 1, 0 }, 12 * sin(0.05 * f + 1));
    else if (of == HEAD) *own = round_about((struct place){ 0.2, 1, 0 }, 10 * sin(0.04 * f));
    else if (of == UPPER_ARM) *own = then(built[b].turn, then(round_about((struct place){ 0, 1, 0 }, (right ? -25 : 25) * sin(0.06 * (f - (who == DRACAENE)))), round_about((struct place){ 0, 0, 1 }, right ? 15 : 5)));
    else if (of == FOREARM) *own = then(built[b].turn, round_about((struct place){ 0, 0, 1 }, elbow_is(who, f)));
    else if (of == HAND) *own = then(built[b].turn, round_about((struct place){ 1, 0, 0 }, 10 * sin(0.05 * f)));
    else if (of >= THIGH && of <= FOOT) {
        struct turn hips = faces(yaw(f));
        struct place ankle = foot_is(right, f), hip = sum(hips_go(who, at), turned_by(hips, (struct place){ right ? 0.1 : -0.1, -0.05, 0 })), way = off(ankle, hip), ahead = turned_by(hips, (struct place){ 0, 0, 1 });
        double length = length_of(way), aside = sqrt(0.16 - length * length / 4);    /* both halves of a leg are 0.4 m long */
        way = one_long(way);
        ahead = one_long(off(ahead, by(way, times_each(ahead, way))));
        struct place hinge = square_to(ahead, way), knee = sum(hip, sum(by(way, length / 2), by(ahead, aside))), x = one_long(off(hip, knee)), below = one_long(off(knee, ankle));
        struct turn thigh = to_axes(x, square_to(hinge, x), hinge), calf = to_axes(below, square_to(hinge, below), hinge);
        *own = of == THIGH ? then(undone(hips), thigh) : of == CALF ? then(undone(thigh), calf) : then(undone(calf), built[b].round);
    } else return 0;
    return MOVES;
}
static const double ELBOW_GOES = 0.02;                               /* m for each radian by which an elbow is bent */
static double elbow_bone_goes(int who, int moonlit, int f, int right) { (void)moonlit; (void)right; return ELBOW_GOES * elbow_is(who, f + BEGINS) * PI / 180; }

/* ---- The command ---- */

static struct result as_it_was;
static void make_them_move(void)
{
    hips_go = hips_are;
    danced = they_move;
    elbow_goes = elbow_bone_goes;
    make_all();
    as_it_was = read_result("movement", "6_characters_and_dance");
}
static int change_with(const char *lines, const char *options, const char *into)    /* what it ended with */
{
    more_text = lines;
    write_text();
    more_text = "";
    return run_on("dance.txt", "", options, into);
}
static struct result changed(const char *lines, const char *into)
{
    check(change_with(lines, "Two", into) == 0, lines);
    return carried(into);
}
static int refused(const char *lines, const char *because)
{
    int code = change_with(lines, "Two", "refused");
    return code == 1 && strstr(said, because) != NULL && GetFileAttributesA(HERE_NARROW "\\out\\refused") == INVALID_FILE_ATTRIBUTES;
}

/* The text that came out, with one line another; NULL: without it. */
static void put_line(const char *folder, const char *begins, const char *line)
{
    char path[MAX_PATH], to[1 << 14];
    struct bytes b = read_bytes(folder, "dance.txt");
    char *at = b.at ? strstr((char *)b.at, begins) : NULL, *end = at ? strchr(at, '\n') + 1 : NULL;
    check(at != NULL, begins);
    if (!at) return;
    sprintf_s(to, sizeof to, "%.*s%s%s", (int)(at - (char *)b.at), (char *)b.at, line ? line : "", end);
    sprintf_s(path, sizeof path, HERE_NARROW "\\%s\\dance.txt", folder);
    FILE *file = fopen(path, "wb");
    fwrite(to, 1, strlen(to), file);
    fclose(file);
    free(b.at);
}

/* ---- What has to hold whatever is changed ---- */

static int same_file(const struct result *a, const struct result *b, int who) { return same_bytes(a->dances[who][0], b->dances[who][0]) && same_bytes(a->dances[who][1], b->dances[who][1]); }
static int same_dances(const struct result *a, const struct result *b) { return same_file(a, b, 0) && same_file(a, b, 1) && same_file(a, b, 2); }

/* All that is stored of her outside of these frames, and of bones that no change is for, bit by bit. */
static int only_there(const struct result *r, int who, int from, int until)
{
    static const int NUMBERS[] = { 3, 4 };
    for (int outfit = 0; outfit < 2; outfit++) for (uint32_t b = ALL; b < MOONLIT_BONES; b++) for (uint32_t moves = 0; moves < 2; moves++) for (int f = 0; f < FRAMES; f++) {
        if (f + BEGINS > from && f + BEGINS < until) continue;
        const float *was = track_at(&as_it_was.dances[who][outfit], moves, b, f), *is = track_at(&r->dances[who][outfit], moves, b, f);
        if (!was != !is || (is && memcmp(was, is, NUMBERS[moves] * sizeof *is))) { printf("  %s: %s is not as it was in frame %d\n", MADE_UP[who].name, built[b].name, f + BEGINS); return 0; }
    }
    return 1;
}

static struct posed at_frame(const struct result *r, int who, int outfit, int f) { return pose(r, who, outfit, f - BEGINS); }
static double knee_bends(const struct posed *p, int right)
{
    struct turn t = p->own[CALF + right * RIGHT];
    return 2 * atan2(t.w < 0 ? -t.z : t.z, fabs(t.w)) * 180 / PI;
}

/* Her body in both outfits: limbs as long as they were, elbows and knees that bend one way, and no joint that jumps or changes its speed at once. */
static double may_jerk = 0.005;                                      /* m a frame, by which a joint's way from one frame to the next may differ from the way before that; in the dance itself it is less than 0.002 */
static int body_is_sound(const struct result *r, int who)
{
    static const int JOINTS[] = { ALL, HEAD, CALF, FOOT, TOE, FOREARM, HAND, CALF + RIGHT, FOOT + RIGHT, TOE + RIGHT, FOREARM + RIGHT, HAND + RIGHT };
    for (int outfit = 0; outfit < 2; outfit++) {
        struct posed before[2] = { at_frame(r, who, outfit, FROM - 4), at_frame(r, who, outfit, FROM - 3) };
        for (int f = FROM - 2; f < TO + 4; f++) {
            struct posed p = at_frame(r, who, outfit, f);
            for (int right = 0; right < 2; right++) {
                double knee = knee_bends(&p, right), elbow = elbow_bends(&p, right);
                if (knee < 1 || knee > 155 || elbow < 1 || elbow > 155) { printf("  frame %d: a knee is bent by %.1f degrees and an elbow by %.1f\n", f, knee, elbow); return 0; }
            }
            for (int i = 0; i < _countof(JOINTS); i++) {
                int b = JOINTS[i];
                double jerk = length_of(off(off(p.at[b], before[1].at[b]), off(before[1].at[b], before[0].at[b]))), is = length_of(off(p.at[b], p.at[built[b].parent])), built_so = LARGER[who] * length_of(built[b].place);
                if (jerk > may_jerk * LARGER[who]) { printf("  frame %d: %s changes its way by %.4f m a frame\n", f, built[b].name, jerk); return 0; }
                if (b != ALL && fabs(is - built_so) > 0.0001) { printf("  frame %d: %s is %.4f m from where it hangs, and was built %.4f m from it\n", f, built[b].name, is, built_so); return 0; }
            }
            before[0] = before[1];
            before[1] = p;
        }
    }
    return 1;
}

/* How far a foot that stood goes at most from one frame to the next while it did, m; both feet, and ankle and ball of each. */
static double feet_slide(const struct result *r, int who)
{
    double most = 0;
    for (int outfit = 0; outfit < 2; outfit++) for (int right = 0; right < 2; right++) for (int f = FROM; f <= TO; f++) {
        if (in_air(right, f) || in_air(right, f - 1)) continue;
        struct posed p = at_frame(r, who, outfit, f), before = at_frame(r, who, outfit, f - 1);
        for (int b = FOOT; b <= TOE; b++) most = max(most, length_of(off(p.at[b + right * RIGHT], before.at[b + right * RIGHT])));
    }
    return most;
}
static const double STANDS = 0.0002;                                  /* m a frame; so much a dance's numbers leave open */

/* What holds for every change of one dancer, whatever it is; from and until: its first and last frame, which stay. */
static void nothing_else_of(const struct result *r, int who, int from, int until, const char *what)
{
    int others = 1;
    for (int other = 0; other < THREE; other++) others &= other == who || same_file(r, &as_it_was, other);
    double slides = feet_slide(r, who);
    int right = only_there(r, who, from, until) && others;
    if (!right) printf("  others as they were: %d\n", others);
    check(right, what);
    right = body_is_sound(r, who);
    if (slides > STANDS) printf("  a standing foot slides by %.5f m a frame\n", slides);
    check(right && slides <= STANDS, what);
}

/* By how many degrees a bone is turned further to its left than it was, seen from above. */
static double turned_further(const struct result *r, int who, int outfit, int f, int bone)
{
    struct posed is = at_frame(r, who, outfit, f), was = at_frame(&as_it_was, who, outfit, f);
    struct turn t = then(is.round[bone], undone(was.round[bone]));
    return 2 * atan2(t.w < 0 ? -t.y : t.y, fabs(t.w)) * 180 / PI;
}
static struct place moved_by(const struct result *r, int who, int outfit, int f, int bone)
{
    struct posed is = at_frame(r, who, outfit, f), was = at_frame(&as_it_was, who, outfit, f);
    return off(is.at[bone], was.at[bone]);
}
static double turned_apart(const float *a, const float *b)            /* degrees */
{
    struct turn t = then((struct turn){ a[0], a[1], a[2], a[3] }, undone((struct turn){ b[0], b[1], b[2], b[3] }));
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / PI;
}
