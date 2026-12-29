/* arms_in.c: how deep a dancer's own arms are in her as she is drawn, clothes and all, in very many poses at once.
 * In:     a character, and poses of her
 * Out:    of each pose and each arm how much deeper it is than an arm may be
 * Test:   tests/2_wish/test_numbers.c
 *
 * The same question as when arms are cleared (src/3_clear/shots.c), and an arm may be as deep. All poses go to the graphics card together. */
#include "arms_in.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

static const double NEAR_ENOUGH = 0.07;                      /* m; what is further in her than that, besides what her chest gives, is on another side of her */
enum { EACH = 4 };                                           /* so manieth point of her arms is asked for: they lie some millimetres apart */

static struct quat stands_turned(const struct matrix *m)            /* a bone's axes as they stand in the room */
{
    #define AXIS(k) unit_vec((struct vec){ m->row[0][k], m->row[1][k], m->row[2][k] })
    return unit_quat(turn_of_axes(AXIS(0), AXIS(1), AXIS(2)));
    #undef AXIS
}
static struct vec at_bone(const struct pose *p, int bone) { return exactly(bone_place(&p->places[bone])); }
static bool moves_chest(const char *bone) { return strstr(bone, "_Chest_Cj_") != NULL; }

static void choose(struct arms_in *a)
{
    static const double SAME = 1e-5;                         /* m; points of different parts at one place are one */
    drawn_body_choose(a->her, moves_trunk, &a->body);
    skin_choose_carried(a->her, moves_arm, WHOLLY_OF_ARM, &a->arms, NULL);
    skin_one_of_each(a->her, SAME, &a->arms);
    int kept = 0;
    for (int i = 0; i < a->arms.count; i += EACH) a->arms.points[kept++] = a->arms.points[i];
    a->arms.count = kept;
    a->is_upper = room_for(kept, sizeof *a->is_upper);
    for (int i = 0; i < kept; i++) a->is_upper[i] = point_carried(a->her, &a->arms, i, moves_upper_arm) > 0.5;
    a->of_chest = room_for(a->body.count, sizeof *a->of_chest);
    for (int t = 0; t < a->body.count; t++) for (int n = 0; n < 3; n++) a->of_chest[t] += point_carried(a->her, &a->body.skin, a->body.corners[t][n], moves_chest) / 3;
    a->moved_room = max(a->body.skin.joint_count, a->arms.joint_count);
}

bool arms_in_open(struct arms_in *a, const struct character *her, double chest_gives, char *why)
{
    static const char *const FEET[SIDES] = { "L Foot", "R Foot" }, *const TOES[SIDES] = { "L Toe0", "R Toe0" };
    struct pose built;
    struct vec ahead = { 0 };
    *a = (struct arms_in){ .her = her, .chest_gives = chest_gives, .spine = character_bone_of_body(her, "Spine2") };
    if (a->spine < 0) return refuse(why, "she has no bone \"Spine2\", by which it is seen where ahead is.");
    if (!pose_create(her, &built)) stop_for_memory();
    pose_take(her, &NOTHING_MOVES, 0, &built);
    pose_place(her, (struct spot){ 0 }, &built);
    for (int side = 0; side < SIDES; side++) {
        const int foot = character_bone_of_body(her, FEET[side]), toe = character_bone_of_body(her, TOES[side]);
        if (foot < 0 || toe < 0) { pose_free(&built); return refuse(why, "she has no whole foot, by which it is seen where ahead is."); }
        ahead = plus(ahead, minus(at_bone(&built, toe), at_bone(&built, foot)));
    }
    ahead.y = 0;
    ahead = unit_vec(ahead);
    const struct quat sees = back(stands_turned(&built.places[a->spine]));
    a->ahead = turn_vec(sees, ahead);
    a->aside = turn_vec(sees, across(UPWARDS, ahead));
    a->up = turn_vec(sees, UPWARDS);
    pose_free(&built);
    choose(a);
    return true;
}

void arms_in_close(struct arms_in *a)
{
    if (!a->is_upper) return;
    drawn_body_free(&a->body);
    skin_free(&a->arms);
    free(a->is_upper);
    free(a->of_chest);
    *a = (struct arms_in){ 0 };
}

struct in_pose_of arms_in_take(const struct arms_in *a, const struct pose *pose)
{
    struct in_pose_of p = { room_for(a->body.skin.count, sizeof *p.body), room_for(a->arms.count, sizeof *p.arms) };
    struct matrix *moved = room_for(a->moved_room, sizeof *moved);
    skin_place(&a->body.skin, pose->places, moved, p.body);
    skin_place(&a->arms, pose->places, moved, p.arms);
    const struct quat spine = stands_turned(&pose->places[a->spine]);
    p.of = (struct ahead_of){ at_bone(pose, a->spine), turn_vec(spine, a->aside), turn_vec(spine, a->up), turn_vec(spine, a->ahead) };
    free(moved);
    return p;
}

void arms_in_leave(struct in_pose_of *p)
{
    free(p->body);
    free(p->arms);
    *p = (struct in_pose_of){ 0 };
}

void arms_in_ask(const struct arms_in *a, const struct in_pose_of *poses, int count, double (*deep)[SIDES])
{
    const int points = a->arms.count;
    int p, *triangles = room_for((size_t)count * points + 1, sizeof *triangles);
    struct in_pose *asked = room_for((size_t)count + 1, sizeof *asked);
    for (p = 0; p < count; p++) asked[p] = (struct in_pose){ poses[p].body, poses[p].arms, poses[p].of };
    in_body_ask(&a->body, points, NEAR_ENOUGH + a->chest_gives, asked, count, triangles);
#pragma omp parallel for schedule(static)
    for (p = 0; p < count; p++) {
        deep[p][LEFT] = deep[p][RIGHT] = 0;
        for (int i = 0; i < points; i++) {
            const int t = triangles[(size_t)p * points + i];
            if (t == NOT_IN_HER) continue;
            const double far = in_body_nearest(&a->body, poses[p].body, exactly(poses[p].arms[i]), t).far - (a->is_upper[i] ? 0 : a->chest_gives * a->of_chest[t]);
            const int side = a->arms.points[i].left ? LEFT : RIGHT;
            if (far <= NEAR_ENOUGH) deep[p][side] = fmax(deep[p][side], far - arm_may_be_in(a->is_upper[i], a->of_chest[t]));
        }
    }
    free(triangles);
    free(asked);
}
