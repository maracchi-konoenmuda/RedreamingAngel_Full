/* test_set_arm.c: has an arm stretch and bend again while its hand comes out of clothes, and looks whether the elbow goes on through it without a stop or a leap.
 * In:     src/3_clear/set_arm.c, and a made-up arm of three bones that hangs on a shoulder
 * Out:    ends with 1 if anything is wrong */
#include <stdio.h>
#include "../../src/3_clear/set_arm.c"

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

/* ---- An arm, instead of the whole dancer that set_arm.c asks these of ---- */

enum { GIRDLE, UPPER_BONE, FORE_BONE, HAND_BONE, OTHER_UPPER, BONES, FRAMES = 60 };
static const int PARENT[BONES] = { -1, GIRDLE, UPPER_BONE, FORE_BONE, GIRDLE };
static const double REACH = 0.24, DEGREE = 3.14159265358979 / 180;    /* m; each half of the arm */

static struct quat own(const struct pose *pose, int bone) { const struct turn t = pose->placed[bone].turn; return (struct quat){ t.x, t.y, t.z, t.w }; }
struct quat worn_round(const struct character *her, const struct pose *pose, int bone) { return bone < 0 ? (struct quat){ 0, 0, 0, 1 } : both(worn_round(her, pose, PARENT[bone]), own(pose, bone)); }
struct vec bone_in(const struct pose *pose, int bone)
{
    if (bone < 0) return (struct vec){ 0 };
    const struct vector at = pose->placed[bone].position;
    return plus(bone_in(pose, PARENT[bone]), turn_vec(worn_round(NULL, pose, PARENT[bone]), (struct vec){ at.x, at.y, at.z }));
}
void shot_place_again(const struct shots *s, struct shot *shot, struct at_work *k, int first) { (void)s; (void)shot; (void)k; (void)first; }    /* bone_in works it out each time */
struct ahead_of shot_seen(const struct shots *s, const struct pose *pose) { (void)s; (void)pose; return (struct ahead_of){ .aside = { 1, 0, 0 }, .up = { 0, 1, 0 }, .ahead = { 0, 0, 1 } }; }

static struct placement placed[BONES];
static struct shot shot = { .pose = { .placed = placed } };
static struct worn worn = { .arms = { { GIRDLE, UPPER_BONE, FORE_BONE, HAND_BONE, -1, { 0 } }, { .upper = OTHER_UPPER } } };
static struct shots shots = { .w = &worn };
static bool marked[BONES];
static struct at_work work = { .marked = marked };

/* The arm points ahead of her, bent by so many degrees; then it is set. Gives back by how much it is bent after that. */
static double set_bent(double bent, struct arm_goes goes)
{
    for (int i = 0; i < PARTS_OF_WRIST; i++) worn.arms[0].wrist[i] = -1;
    for (int i = 0; i < ARM_PARTS; i++) shots.arm_bones[0][i] = -1;
    shots.arm_bones[0][UPPER] = UPPER_BONE; shots.arm_bones[0][FORE] = FORE_BONE; shots.arm_bones[0][HAND] = HAND_BONE;
    for (int b = 0; b < BONES; b++) placed[b] = (struct placement){ { 0, 0, 0 }, { 0, 0, 0, 1 }, { 1, 1, 1 } };
    placed[FORE_BONE].position.x = placed[HAND_BONE].position.x = (float)REACH;
    placed[OTHER_UPPER].position.x = 0.3f;
    shot.arm_was[0][UPPER] = both(turn_of((struct vec){ 0, -90 * DEGREE, 0 }), turn_of((struct vec){ 0, 0, -bent / 2 * DEGREE }));
    shot.arm_was[0][FORE] = turn_of((struct vec){ 0, 0, bent * DEGREE });
    shot.arm_was[0][HAND] = turn_of((struct vec){ 20 * DEGREE, 0, 10 * DEGREE });
    arm_set(&shots, &shot, &work, 0, goes);
    const struct quat fore = own(&shot.pose, FORE_BONE);
    return 2 * atan2(fore.z, fore.w) / DEGREE;
}

/* ---- The tests ---- */

static const struct arm_goes OUT = { 0, 0.03, 0 }, NOT_AT_ALL = { 0 };

static double stretches(int f) { return 4 + 41 * (0.5 + 0.5 * cos(2 * 3.14159265358979 * f / FRAMES)); }    /* degrees; nearly straight in the middle, as Dracaene's arms at 3587 */

static void it_goes_on_through_straight(void)
{
    double least = 1, leaps = 0, by_itself = 0, straightest = 90;
    for (int f = 2; f < FRAMES; f++) {
        const double was = stretches(f) - stretches(f - 1), is = set_bent(stretches(f), OUT) - set_bent(stretches(f - 1), OUT), before = set_bent(stretches(f - 1), OUT) - set_bent(stretches(f - 2), OUT);
        if (fabs(was) > 1) least = fmin(least, is / was);
        leaps = fmax(leaps, fabs(is - before));
        by_itself = fmax(by_itself, fabs(stretches(f) - 2 * stretches(f - 1) + stretches(f - 2)));
        straightest = fmin(straightest, set_bent(stretches(f), OUT));
    }
    printf("  an elbow goes by %.2f times as much as the dance's at least; its speed changes by up to %.2f degrees a frame, the dance's by %.2f; at the straightest it is bent by %.1f\n", least, leaps, by_itself, straightest);
    check(least > 0.3, "as an arm stretches and bends the elbow never stops, also where the hand would have to go further than the arm reaches");
    check(leaps < 1.5 * by_itself, "nor does it let go at once");
    check(straightest > 1, "and it is never stretched out straight");
}

static void it_gets_where_it_has_to(void)
{
    set_bent(90, NOT_AT_ALL);
    const struct vec was = bone_in(&shot.pose, HAND_BONE);
    const struct quat turned = worn_round(NULL, &shot.pose, HAND_BONE);
    const double bent = set_bent(90, OUT);
    const struct vec goes = minus(bone_in(&shot.pose, HAND_BONE), was);
    const struct quat other = both(worn_round(NULL, &shot.pose, HAND_BONE), back(turned));
    printf("  a hand of a bent arm comes %.1f mm ahead of 30\n", goes.z * 1000);
    check(goes.z > 0.02 && goes.z <= 0.03 && hypot(goes.x, goes.y) < 1e-4 && bent < 90, "where the arm is bent well the hand comes ahead, straight and most of the way");
    check(fabs(fabs(other.w) - 1) < 1e-6, "and stays turned in the room as it was");
    check(fabs(set_bent(30, NOT_AT_ALL) - 30) < 1e-3, "an arm that is not asked to go stays");
}

int main(void)
{
    it_goes_on_through_straight();
    it_gets_where_it_has_to();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
