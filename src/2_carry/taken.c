/* taken.c: what was read of one dancer, made ready to be carried over: laid on the studio's floor, evened out, and all parts of the video joined.
 * In:     the readings of a stretch of the video, one after another, that overlap a little; the studio's camera
 * Out:    in each frame of the dance how her bones are turned and where hips and legs are, on our stage's axes; and how fast her feet go in the picture
 * Test:   tests/2_carry/test_carry.c */
#include "taken.h"
#include "calm.h"
#include "even.h"
#include "limbs.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* The figure of the AI model as it stands: how far its hips are over the floor, and how far under them these lie; its thigh and its shin. All m. */
#define HIPS_HIGH 0.965
#define ANKLE_UNDER 0.882
#define BALL_UNDER 0.930
#define TIPS_UNDER 0.946
const double READ_LEG = 0.415 + 0.385, READ_ANKLE = HIPS_HIGH - ANKLE_UNDER;

/* Which joint of the reading turns which bone, and over how many pictures that is evened out: the sigma of a bell curve. */
static const struct { enum part_of_body part; const char *joint; double evened; } READ[] = {    /* from THIGH on Left or Right stands before the name */
    { PELVIS, "Hips", 2.6 }, { SPINE, "Spine1", 2.6 }, { SPINE1, "Spine2", 2.6 }, { SPINE2, "Chest", 2.4 }, { NECK, "Neck2", 2.8 }, { HEAD, "Head", 2.8 },
    { CLAVICLE, "Shoulder", 2 }, { UPPER_ARM, "Arm", 1.8 }, { FOREARM, "ForeArm", 1.8 }, { HAND, "Hand", 2.4 }, { THIGH, "Leg", 1.8 }, { FOOT, "Foot", 1.6 }, { TOE, "ToeBase", 2 },
};
static const char *const SIDE_NAMES[SIDES] = { "Left", "Right" };
static const char *const LEG_NAMES[LEG_JOINTS_OF_ONE] = { "Hips", "Leg", "Foot", "ToeBase", "ToeEnd" };
static const double HIGH[LEG_JOINTS_OF_ONE] = { [AT_ANKLE] = HIPS_HIGH - ANKLE_UNDER, [AT_BALL] = HIPS_HIGH - BALL_UNDER, [AT_TIPS] = HIPS_HIGH - TIPS_UNDER };    /* m over the floor as it stands */

/* The numbers from here on are those of the earlier project, which gives no reason for their size. The accepted sections were made with them, and another number moves those.
 * What it does otherwise: evened over more pictures a quick step or a stop is lost, over fewer the reading's shaking stays. */
static const double SIGHT_EVENED = 1.8, REST_EVENED = 1.6;     /* pictures: the way of sight to her hips, and her joints against these */
enum { AWAY_SHAKES = 7 }; static const double AWAY_EVENED = 5;    /* pictures; how far away she is shakes more */
/* While both feet stand she is as far away as she was, however the reading jumps: it may be off by 4 cm from one picture to the next, and the sigma above leaves enough of that to be
 * seen as a twitch. What is slower goes with the feet, which are held on their spots. A foot goes somewhere if the middle of so many pictures is further on than that, in twice so many. */
enum { STILL_SHAKES = 41, STILL_AROUND = 12 }; static const double STILL_GOES = 0.03, STILL_COMES = 8;    /* pictures, m, pictures */
enum { FLOOR_SHAKES = 41 }; static const double FLOOR_EVENED = 14;    /* pictures; how high her lowest foot is over the floor: slowly, so that a leap, which is shorter, stays one */
enum { BY_BEFORE = 7 };                                        /* pictures; so many before and after say how far away she is where she is lost: enough that a single wrong one does not count */
enum { HIDDEN_JOINS = 8, HIDDEN_BESIDE = 6, WAY_SPEED = 4 };   /* pictures: a shorter one between two in which she is hidden belongs to them; and so many more on each side are not trusted;
                                                                  and over so many her speed there is taken. The more, the more of what was seen well is lost */
static const double WAY_EVENED = 2;                            /* pictures */
static const double GIVES_AWAY = 24, GIVES_FROM = 3;           /* pictures; so slowly one part of the video goes over into the next, and it begins so many after that begins. Parts overlap by 30, and both have to fit in there */

/* ---- One part of the video ---- */

struct piece { double *numbers[LEG_JOINTS]; struct quat *turns[PARTS_OF_BODY]; double legs, size; int at; };    /* at: which picture of all its first one is */
struct joint_numbers { int legs[LEG_JOINTS], shins[SIDES], turns[PARTS_OF_BODY]; };

static bool find_joint(const struct seen *s, int side, const char *name, int *joint, char *why)
{
    char whole[2 * NAME_ROOM];
    sprintf_s(whole, sizeof whole, "%s%s", side < 0 ? "" : SIDE_NAMES[side], name);
    *joint = seen_joint(s, whole);
    return *joint >= 0 || refuse(why, "it has no joint \"%s\".", whole);
}

static bool find_joints(const struct seen *s, struct joint_numbers *n, char *why)
{
    for (int part = 0; part < PARTS_OF_BODY; part++) n->turns[part] = -1;
    if (!find_joint(s, -1, LEG_NAMES[AT_HIPS], &n->legs[AT_HIPS], why)) return false;
    for (int side = 0; side < SIDES; side++) {
        for (int j = AT_LEG; j < LEG_JOINTS_OF_ONE; j++) if (!find_joint(s, side, LEG_NAMES[j], &n->legs[leg_on(j, side)], why)) return false;
        if (!find_joint(s, side, "Shin", &n->shins[side], why)) return false;
        for (int i = 0; i < _countof(READ); i++) {
            bool one = READ[i].part < THIGH;
            if (!find_joint(s, one ? -1 : side, READ[i].joint, &n->turns[one ? READ[i].part : on_side(READ[i].part, side)], why)) return false;
        }
    }
    return true;
}

static const struct vec *place(const struct seen *s, int picture, int joint) { return (const struct vec *)s->one.places[(size_t)picture * s->joints + joint]; }

static struct vec in_the_studio(const struct studio *s, struct vec seen)    /* from the camera, along the studio's axes */
{
    const double v[3] = { seen.x, seen.y, seen.z };
    double to[3] = { 0 };
    for (int k = 0; k < 3; k++) for (int j = 0; j < 3; j++) to[k] += v[j] * s->turn[j][k];
    return vec_of(to);
}

static int first_frame(const struct seen *s) { return (int)floor(s->begins * FRAMES_A_SECOND + 0.5); }    /* of the timeline */

/* While she is lost she goes from as far away as she was before to as far as she is after it. If the reading has only one of the two, she stays as far away as that says. */
static void away_while_lost(double *row, int n, struct frames lost)
{
    int from = max(lost.first, 0), until = min(lost.last, n - 1), before = min(BY_BEFORE, from + 1), after = min(BY_BEFORE, n - until);
    if (from > until) return;                                /* it is of another part */
    double was = 0, is = 0;
    if (before == BY_BEFORE) was = middle_of(row + from - BY_BEFORE + 1, BY_BEFORE); else if (from) was = middle_of(row, from);
    if (after == BY_BEFORE) is = middle_of(row + until, BY_BEFORE); else if (until < n - 1) is = middle_of(row + until + 1, n - 1 - until);
    if (!from) was = is;
    if (until == n - 1) is = was;
    for (int p = from; p <= until; p++) row[p] = was + (is - was) * eased((double)(p - from) / max(until - from, 1));
}
static bool is_never_seen(const struct seen *s, const struct frames *lost, int lost_count)
{
    int begins = first_frame(s);
    for (int i = 0; i < lost_count; i++) if (lost[i].first <= begins && lost[i].last >= begins + s->pictures - 1) return true;
    return false;
}

/* How much of 1 both of her feet stand still in the picture. */
static double *stands_still(const struct seen *s, const struct studio *studio, int hips)
{
    int n = s->pictures;
    double *row[2], *even[2], *still = room_for(n, sizeof *still), *to = room_for(n, sizeof *to);
    for (int k = 0; k < 2; k++) { row[k] = room_for(n, sizeof *row[k]); even[k] = room_for(n, sizeof *even[k]); }
    for (int p = 0; p < n; p++) still[p] = 1;
    for (int side = 0; side < SIDES; side++) {
        seen_ball(s, side, row[0], row[1]);
        for (int k = 0; k < 2; k++) even_shakes(row[k], n, STILL_SHAKES, even[k]);
        for (int p = 0; p < n; p++) {
            int before = max(p - STILL_AROUND, 0), after = min(p + STILL_AROUND, n - 1);
            double pixel = place(s, p, hips)->z / studio->focal;
            if (hypot(even[0][after] - even[0][before], even[1][after] - even[1][before]) * pixel > STILL_GOES) still[p] = 0;
        }
    }
    even_softly(still, n, STILL_COMES, to);
    for (int p = 0; p < n; p++) to[p] = fmax(2 * to[p] - 1, 0);    /* wholly gone where a foot begins to go */
    for (int k = 0; k < 2; k++) { free(row[k]); free(even[k]); }
    free(still);
    return to;
}

/* Where her hips are: the way of sight is seen well and how far away she is badly, so each is evened out by itself. */
static void take_hips(const struct seen *s, const struct studio *studio, int hips, const struct frames *lost, int lost_count, struct vec *to)
{
    int n = s->pictures, begins = first_frame(s);
    double *row[3], *even = room_for(n, sizeof *even), *slow = room_for(n, sizeof *slow), *still = stands_still(s, studio, hips);
    for (int k = 0; k < 3; k++) row[k] = room_for(n, sizeof *row[k]);
    for (int p = 0; p < n; p++) {
        struct vec v = *place(s, p, hips);
        row[0][p] = v.x / v.z;
        row[1][p] = v.y / v.z;
        row[2][p] = v.z;
    }
    for (int i = 0; i < lost_count; i++) away_while_lost(row[2], n, (struct frames){ lost[i].first - begins, lost[i].last - begins });
    even_softly(row[0], n, SIGHT_EVENED, even);
    memcpy(row[0], even, n * sizeof *even);
    even_softly(row[1], n, SIGHT_EVENED, even);
    memcpy(row[1], even, n * sizeof *even);
    even_shakes(row[2], n, STILL_SHAKES, even);
    even_softly(even, n, SLOW_WAY, slow);
    even_shakes(row[2], n, AWAY_SHAKES, even);
    even_softly(even, n, AWAY_EVENED, row[2]);
    for (int p = 0; p < n; p++) row[2][p] += (slow[p] - row[2][p]) * still[p];
    for (int p = 0; p < n; p++) to[p] = (struct vec){ row[0][p] * row[2][p], row[1][p] * row[2][p], row[2][p] };
    calm_places(to, n);
    for (int k = 0; k < 3; k++) free(row[k]);
    free(even);
    free(slow);
    free(still);
}

static double lowest(struct vec *const joints[LEG_JOINTS], int p, double size)    /* how high her feet are over how they are when she stands */
{
    double least = INFINITY;
    for (int side = 0; side < SIDES; side++) for (int j = AT_ANKLE; j < LEG_JOINTS_OF_ONE; j++) least = fmin(least, joints[leg_on(j, side)][p].y - HIGH[j] * size);
    return least;
}

/* As large as she has to be for her feet to be on the floor, seen from the camera; and then along the line of sight until they are. */
static double set_on_floor(struct vec *const joints[LEG_JOINTS], int n, double height)
{
    double *row = room_for(n, sizeof *row), *even = room_for(n, sizeof *even);
    const struct vec eye = { 0, height, 0 };
    for (int p = 0; p < n; p++) row[p] = height / (height - lowest(joints, p, 1));
    double size = middle_of(row, n);
    for (int j = 0; j < LEG_JOINTS; j++) for (int p = 0; p < n; p++) joints[j][p] = plus_times(eye, minus(joints[j][p], eye), size);
    for (int p = 0; p < n; p++) row[p] = lowest(joints, p, size);
    even_shakes(row, n, FLOOR_SHAKES, even);
    even_softly(even, n, FLOOR_EVENED, row);
    for (int p = 0; p < n; p++) {
        struct vec sight = minus(mix_vecs(joints[leg_on(AT_ANKLE, LEFT)][p], joints[leg_on(AT_ANKLE, RIGHT)][p], 0.5), eye), by = times(sight, -row[p] / sight.y);
        for (int j = 0; j < LEG_JOINTS; j++) joints[j][p] = plus(joints[j][p], by);
    }
    free(row);
    free(even);
    return size;
}

/* From a picture to another on a smooth way that sets off and arrives as fast as she goes there. */
static double on_smooth_way(const double (*way)[2], int a, int z, int axis, int p)
{
    double all = z - a, s = (p - a) / all, off = (way[a][axis] - way[a - WAY_SPEED][axis]) / WAY_SPEED, on = (way[z + WAY_SPEED][axis] - way[z][axis]) / WAY_SPEED;
    return (2 * s * s * s - 3 * s * s + 1) * way[a][axis] + (s * s * s - 2 * s * s + s) * off * all + (3 * s * s - 2 * s * s * s) * way[z][axis] + (s * s * s - s * s) * on * all;
}

/* Behind another dancer she goes from where she was last seen to where she is seen again. There are no steps in that. */
static void go_behind_another(const struct seen *s, struct vec *const joints[LEG_JOINTS])
{
    int n = s->pictures;
    double (*raw)[2] = room_for(n, sizeof *raw), (*way)[2] = room_for(n, sizeof *way);
    for (int first = 0; first < n; first++) {
        if (!s->hidden[first]) continue;
        int last = first;
        for (int p = first; p < n && p - last <= HIDDEN_JOINS; p++) if (s->hidden[p]) last = p;
        int a = max(first - HIDDEN_BESIDE, WAY_SPEED), z = min(last + HIDDEN_BESIDE, n - 1 - WAY_SPEED);
        first = last;
        if (z <= a) continue;
        for (int p = 0; p < n; p++) { raw[p][0] = joints[AT_HIPS][p].x; raw[p][1] = joints[AT_HIPS][p].z; }
        even_columns(raw[0], n, 2, WAY_EVENED, false, way[0]);
        for (int p = a; p <= z; p++) {
            double x = on_smooth_way(way, a, z, 0, p) - way[p][0], z_by = on_smooth_way(way, a, z, 1, p) - way[p][1];
            for (int j = 0; j < LEG_JOINTS; j++) { joints[j][p].x += x; joints[j][p].z += z_by; }
        }
    }
    free(raw);
    free(way);
}

/* The AI model's figure is right-handed and looks at the camera; ours is left-handed and looks at the audience, where the camera is. */
static struct quat turn_on_stage(const struct studio *studio, const double *turned)
{
    struct quat q = unit_quat((struct quat){ turned[0], turned[1], turned[2], turned[3] });
    struct vec axes[3] = { turn_vec(q, (struct vec){ -1, 0, 0 }), turn_vec(q, (struct vec){ 0, 1, 0 }), turn_vec(q, (struct vec){ 0, 0, 1 }) };
    for (int k = 0; k < 3; k++) {
        axes[k] = in_the_studio(studio, axes[k]);
        axes[k].x = -axes[k].x;
        axes[k].z = -axes[k].z;
    }
    return turn_of_axes(axes[0], axes[1], axes[2]);
}

static struct quat *take_turns(const struct seen *s, const struct studio *studio, int joint, double evened)
{
    int n = s->pictures;
    struct quat *raw = room_for(n, sizeof *raw), *to = room_for(n, sizeof *to);
    for (int p = 0; p < n; p++) raw[p] = turn_on_stage(studio, s->one.turns[(size_t)p * s->joints + joint]);
    turns_same_way_round(raw, n);
    even_columns(&raw->x, n, 4, evened, false, &to->x);
    calm_turns(to, n);
    for (int p = 0; p < n; p++) to[p] = unit_quat(to[p]);
    free(raw);
    return to;
}

static bool take_part(const struct seen *s, const struct studio *studio, const struct frames *lost, int lost_count, struct piece *part, char *why)
{
    struct joint_numbers numbers;
    if (!find_joints(s, &numbers, why)) return false;
    if (is_never_seen(s, lost, lost_count))
        return refuse(why, "it goes from frame %d to %d, and by a line \"lost\" nobody is seen in any of them: so nothing says how far away they are.", first_frame(s), first_frame(s) + s->pictures - 1);
    int n = s->pictures;
    enum { LOOKED_AT = LEG_JOINTS + SIDES };    /* the knees too, for how long her legs are */
    struct vec *hips = room_for(n, sizeof *hips), *raw = room_for(n, sizeof *raw), *joints[LOOKED_AT];
    take_hips(s, studio, numbers.legs[AT_HIPS], lost, lost_count, hips);
    for (int j = 0; j < LOOKED_AT; j++) {
        int joint = j < LEG_JOINTS ? numbers.legs[j] : numbers.shins[j - LEG_JOINTS];
        joints[j] = room_for(n, sizeof *joints[j]);
        for (int p = 0; p < n; p++) raw[p] = minus(*place(s, p, joint), *place(s, p, numbers.legs[AT_HIPS]));
        even_columns(&raw->x, n, 3, REST_EVENED, false, &joints[j]->x);
        calm_places(joints[j], n);
        for (int p = 0; p < n; p++) joints[j][p] = plus(in_the_studio(studio, plus(hips[p], joints[j][p])), (struct vec){ 0, studio->height, 0 });
    }
    double legs = 0;
    for (int side = 0; side < SIDES; side++) for (int p = 0; p < n; p++)
        legs += long_is(minus(joints[leg_on(AT_LEG, side)][p], joints[LEG_JOINTS + side][p])) + long_is(minus(joints[LEG_JOINTS + side][p], joints[leg_on(AT_ANKLE, side)][p]));
    part->size = set_on_floor(joints, n, studio->height);
    part->legs = legs / (SIDES * n) * part->size / READ_LEG;
    go_behind_another(s, joints);
    for (int j = 0; j < LEG_JOINTS; j++) {
        for (int p = 0; p < n; p++) joints[j][p] = (struct vec){ -joints[j][p].x, joints[j][p].y, -joints[j][p].z };
        part->numbers[j] = &joints[j]->x;
    }
    for (int k = LEG_JOINTS; k < LOOKED_AT; k++) free(joints[k]);
    free(hips);
    free(raw);
    for (int i = 0; i < _countof(READ); i++) for (int side = 0; side < (READ[i].part < THIGH ? 1 : SIDES); side++) {
        int to = READ[i].part < THIGH ? READ[i].part : on_side(READ[i].part, side);
        part->turns[to] = take_turns(s, studio, numbers.turns[to], READ[i].evened);
    }
    return true;
}

/* ---- All parts joined ---- */

struct joined { const struct seen *seen; struct piece *parts; int part_count, pictures; };

/* How much a part counts in one of its pictures: where two overlap the one goes over into the other. */
static double counts(const struct joined *all, int k, int picture)
{
    double count = k ? eased((picture - GIVES_FROM) / GIVES_AWAY) : 1;
    if (k + 1 < all->part_count) count *= 1 - eased((picture - (all->parts[k + 1].at - all->parts[k].at) - GIVES_FROM) / GIVES_AWAY);
    return count;
}

/* The two pictures between which a frame of the dance lies, and where between them. */
static double picture_of(double begins, struct stretch of, int frame, double first) { return (begins + (double)(of.first + frame) / FRAMES_A_SECOND - first) * FRAMES_A_SECOND; }

static struct vec *join_joint(const struct joined *all, int joint, double legs)
{
    struct vec *to = room_for((size_t)all->pictures + 1, sizeof *to);
    for (int k = 0; k < all->part_count; k++) {
        const struct piece *part = &all->parts[k];
        const struct vec *hips = (const struct vec *)part->numbers[AT_HIPS], *own = (const struct vec *)part->numbers[joint];
        for (int p = 0; p < all->seen[k].pictures && part->at + p < all->pictures; p++) {
            struct vec over_floor = { hips[p].x, 0, hips[p].z };
            struct vec v = plus(times(over_floor, 1 / legs), times(minus(own[p], over_floor), 1 / part->legs));
            to[part->at + p] = plus_times(to[part->at + p], v, counts(all, k, p));
        }
    }
    return to;
}

static struct quat *join_turn(const struct joined *all, int bone)
{
    struct quat *to = room_for((size_t)all->pictures + 1, sizeof *to);
    for (int k = 0; k < all->part_count; k++) for (int p = 0; p < all->seen[k].pictures && all->parts[k].at + p < all->pictures; p++) {
        struct quat *sum = &to[all->parts[k].at + p], q = near_to(all->parts[k].turns[bone][p], *sum);
        double by = counts(all, k, p);
        *sum = (struct quat){ sum->x + q.x * by, sum->y + q.y * by, sum->z + q.z * by, sum->w + q.w * by };
    }
    for (int p = 0; p < all->pictures; p++) to[p] = unit_quat(to[p]);
    turns_same_way_round(to, all->pictures);
    return to;
}

static double *join_fast(const struct joined *all, const struct studio *studio, int side)
{
    double *to = room_for((size_t)all->pictures + 1, sizeof *to);
    for (int k = 0; k < all->part_count; k++) {
        const struct seen *s = &all->seen[k];
        double *x = room_for(s->pictures, sizeof *x), *y = room_for(s->pictures, sizeof *y), *speed = room_for(s->pictures, sizeof *speed);
        seen_ball(s, side, x, y);
        seen_speed(s, studio, x, y, speed);
        for (int p = 0; p < s->pictures && all->parts[k].at + p < all->pictures; p++) to[all->parts[k].at + p] += speed[p] * counts(all, k, p);
        free(x);
        free(y);
        free(speed);
    }
    return to;
}

static void into_frames(const struct joined *all, const struct studio *studio, double begins, struct stretch of, struct taken *t)
{
    double first = all->seen[0].begins;
    for (int j = 0; j < LEG_JOINTS; j++) {
        struct vec *whole = join_joint(all, j, t->legs);
        t->joints[j] = room_for(of.count, sizeof *t->joints[j]);
        for (int f = 0; f < of.count; f++) {
            double at = picture_of(begins, of, f, first);
            t->joints[j][f] = mix_vecs(whole[(int)at], whole[(int)at + 1], at - (int)at);
        }
        free(whole);
    }
    for (int bone = 0; bone < PARTS_OF_BODY; bone++) {
        if (!all->parts[0].turns[bone]) continue;
        struct quat *whole = join_turn(all, bone);
        t->turns[bone] = room_for(of.count, sizeof *t->turns[bone]);
        for (int f = 0; f < of.count; f++) {
            double at = picture_of(begins, of, f, first), share = at - (int)at;
            struct quat a = whole[(int)at], b = whole[(int)at + 1];
            t->turns[bone][f] = unit_quat((struct quat){ a.x * (1 - share) + b.x * share, a.y * (1 - share) + b.y * share, a.z * (1 - share) + b.z * share, a.w * (1 - share) + b.w * share });
        }
        free(whole);
    }
    for (int side = 0; side < SIDES; side++) {
        double *whole = join_fast(all, studio, side);
        t->fast[side] = room_for(of.count, sizeof *t->fast[side]);
        for (int f = 0; f < of.count; f++) t->fast[side][f] = at_picture(whole, all->pictures, picture_of(begins, of, f, first));
        free(whole);
    }
}

static bool covers(const struct seen *parts, int count, double begins, struct stretch of, int pictures, char *why)
{
    double first = picture_of(begins, of, 0, parts[0].begins), last = picture_of(begins, of, of.count - 1, parts[0].begins);
    if (first < 0 || (int)last + 1 >= pictures) return refuse(why, "it goes from %.2f to %.2f s of the song, and the frames asked for need %.2f to %.2f s.",
                                                             parts[0].begins, parts[0].begins + (double)pictures / FRAMES_A_SECOND, begins + (double)of.first / FRAMES_A_SECOND, begins + (double)(of.first + of.count) / FRAMES_A_SECOND);
    for (int k = 1; k < count; k++) if (parts[k].begins > parts[k - 1].begins + (double)parts[k - 1].pictures / FRAMES_A_SECOND)
        return refuse(why, "there is a hole in it before %.2f s of the song.", parts[k].begins);
    return true;
}

bool taken_make(const struct seen *parts, int count, const struct studio *studio, double begins, struct stretch of, const struct frames *lost, int lost_count,
                struct taken *t, char why[REASON_ROOM])
{
    struct piece made[MOST_READINGS] = { 0 };
    const struct seen *last = &parts[count - 1];
    struct joined all = { parts, made, count, (int)floor((last->begins + (double)last->pictures / FRAMES_A_SECOND - parts[0].begins) * FRAMES_A_SECOND + 0.5) };
    *t = (struct taken){ .count = of.count };
    bool right = covers(parts, count, begins, of, all.pictures, why);
    for (int k = 0; k < count && right; k++) {
        made[k].at = (int)floor((parts[k].begins - parts[0].begins) * FRAMES_A_SECOND + 0.5);
        right = seen_has_feet(&parts[k], why) && take_part(&parts[k], studio, lost, lost_count, &made[k], why);
        t->legs += made[k].legs / count;
        t->legs_rounded += thousandth(made[k].legs) / count;
        t->feet += made[k].size / count;
    }
    if (right) {
        t->feet /= t->legs;
        into_frames(&all, studio, begins, of, t);
    }
    for (int k = 0; k < count; k++) {
        for (int j = 0; j < LEG_JOINTS; j++) free(made[k].numbers[j]);
        for (int bone = 0; bone < PARTS_OF_BODY; bone++) free(made[k].turns[bone]);
    }
    return right;
}

void taken_free(struct taken *t)
{
    for (int j = 0; j < LEG_JOINTS; j++) free(t->joints[j]);
    for (int bone = 0; bone < PARTS_OF_BODY; bone++) free(t->turns[bone]);
    for (int side = 0; side < SIDES; side++) free(t->fast[side]);
    *t = (struct taken){ 0 };
}
