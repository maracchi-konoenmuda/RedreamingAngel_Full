/* shoes.c: step 2: sets the shoes on the floor, each on the sole that is drawn, of her own body and in every outfit.
 * In:     the movement on the stored skeleton; the soles of a dancer as she stands
 * Out:    the movement with feet that stand flat: not tilted to the side, the toes flat if the heel is up, and no point of a sole deeper in the floor than when she just stands
 * Test:   tests/2_carry/test_carry.c */
#include "shoes.h"
#include "agreed.h"
#include "even.h"
#include "heel.h"
#include "legs.h"
#include "memory.h"
#include "pose.h"
#include "skin.h"
#include <stdlib.h>
#include <string.h>

static const double MAY_BE_IN = 0.002;               /* m that a sole may be in the floor: as in the game's clips when she just stands */
static const double FLAT = 5, TIPPED = 14;           /* degrees: a shoe that is tipped up less than the first stands flat, and one tipped more than the second stays as the dancer has it */
static const double UPRIGHT = 22, LEANS = 44;        /* degrees: the same of a tilt to the side, by how far the shoe is tipped up */
static const double STEEP = 60, ON_TIP = 80;         /* degrees: a foot that is tipped up less than the first goes the way that it points; one tipped more than the second, the way that its back faces */
static const double TOES_GO = 8;                     /* degrees; toes so far up go with the foot */
static const double ON_FLOOR = 0.025, OFF_FLOOR = 0.065, STANDS = 0.14, SLIDES = 0.45;    /* m, m, m/s, m/s: a shoe stands that is lower than the first and slower than the third, and none that is higher or faster than the others */
enum { STANDS_WIDE = 3 };                            /* frames: one stands as much as in the frame before or after, so that it is wholly on the floor as soon as it stands */
/* The earlier project gives no reason for the size of these, nor of the four numbers above; the accepted sections were made with them. The more they are evened
 * out, the longer before and after a shoe is raised for one frame in which it is in the floor. */
static const double BALL_EVENED = 1.2, STANDS_EVENED = 2.5, RAISE_EVENED = 1.8, AGAIN_EVENED = 1.1, LEAST_NEARLY = 0.001;    /* frames, and m at last */
enum { AGAIN = 12 };                                 /* times that what is raised is evened out */

static double heading(struct vec v) { return atan2(v.x, v.z); }
static struct quat pitch(struct vec side, double angle) { return turn_of(times(side, angle)); }

/* ---- Her soles ---- */

static struct vec place_in(const struct matrix *m) { return (struct vec){ m->row[0][3], m->row[1][3], m->row[2][3] }; }

void shoes_take(const struct character *c, struct shoe shoes[SIDES])
{
    struct skin skin;
    struct pose pose;
    skin_choose_soles(c, &skin);
    struct matrix *moved = room_for(skin.joint_count, sizeof *moved);
    struct vector *at = room_for(skin.count, sizeof *at);
    if (!pose_create(c, &pose)) stop_for_memory();
    pose_take(c, c->stands, 0, &pose);
    pose_place(c, (struct spot){ 0 }, &pose);
    skin_place(&skin, pose.places, moved, at);
    for (int side = 0; side < SIDES; side++) {
        struct shoe *shoe = &shoes[side];
        const char *const FOOT_NAME = side == LEFT ? "L Foot" : "R Foot", *const TOE_NAME = side == LEFT ? "L Toe0" : "R Toe0", *const TOES = side == LEFT ? "L Toe" : "R Toe";
        struct vec ankle = { 0 }, ball = { 0 };
        for (uint32_t i = 0; i < c->bone_count; i++) {
            const char *name = name_on_body(c->bones[i].name);
            if (name && !strcmp(name, FOOT_NAME)) ankle = place_in(&pose.places[i]);
            if (name && !strcmp(name, TOE_NAME)) ball = place_in(&pose.places[i]);
        }
        shoe->ankle_to_ball = minus(ball, ankle);
        shoe->ankle_high = ankle.y;
        shoe->ball_high = ball.y;
        for (int i = 0; i < skin.count; i++) {
            if (skin.points[i].left != (side == LEFT)) continue;
            struct vec place = { at[i].x, at[i].y, at[i].z };
            struct sole_point p = { minus(place, ankle), minus(place, ball), 0 };
            for (int k = 0; k < 4; k++) if (strstr(c->bones[skin.joints[skin.points[i].joints[k]].bone].name, TOES)) p.toes += skin.points[i].weights[k];
            shoe->points = more_room(shoe->points, shoe->count, sizeof *shoe->points);
            shoe->points[shoe->count++] = p;
        }
    }
    pose_free(&pose);
    free(moved);
    free(at);
    skin_free(&skin);
}

void shoes_free(struct shoe shoes[SIDES]) { for (int side = 0; side < SIDES; side++) { free(shoes[side].points); shoes[side] = (struct shoe){ 0 }; } }

/* ---- One shoe ---- */

struct setting {                             /* of one foot, what stays the same in all frames */
    const struct shoe *shoe;
    struct quat onto;                        /* her foot as she stands, turned so that it points as that of the stored figure does */
    struct vec ankle_to_ball;
    struct vec ahead, side;                  /* the way the stored figure's foot points as it stands, and which way is to the side of that */
    struct quat foot, toes;                  /* how that is turned then */
    double ball_high, larger;                /* m, how high the ball is then; and how much larger she is */
    double heel_room;                        /* radians that the heel can go up before the shoe stands on its tip, and the toes with it */
};

/* How high the lowest point of the sole is against the ball of her own foot, if foot and toes are turned so from how they stand. */
static double lowest(const struct setting *s, struct quat foot, struct quat toes)
{
    double least = INFINITY, ball = turn_vec(foot, s->ankle_to_ball).y;
    foot = both(foot, s->onto);
    toes = both(toes, s->onto);
    struct vec up_foot = turn_vec(back(foot), UPWARDS), up_toes = turn_vec(back(toes), UPWARDS);
    for (int i = 0; i < s->shoe->count; i++) {
        const struct sole_point *p = &s->shoe->points[i];
        least = fmin(least, (inner(up_foot, p->from_ankle) - ball) * (1 - p->toes) + inner(up_toes, p->from_ball) * p->toes);
    }
    return least;
}
static double over_floor(const struct setting *s, double ball, double low) { return (ball - s->ball_high) * s->larger + s->shoe->ball_high + low; }    /* on her own body */

/* Which shoe stands: low, and slow over the floor. */
static double *shoe_stands(const struct setting *s, const struct vec *ball, const struct quat *foot, const struct quat *toes, const double *share, int n)
{
    struct vec *even = room_for(n, sizeof *even);
    double *stands = room_for(n, sizeof *stands), *most = room_for(n, sizeof *most);
    even_columns(&ball->x, n, 3, BALL_EVENED, false, &even->x);
    for (int f = 0; f < n; f++) {
        int before = max(f - 1, 0), after = min(f + 1, n - 1);
        double goes = hypot(even[after].x - even[before].x, even[after].z - even[before].z) / max(after - before, 1) * FRAMES_A_SECOND * s->larger;
        stands[f] = fades(over_floor(s, ball[f].y, lowest(s, foot[f], toes[f])), ON_FLOOR, OFF_FLOOR) * fades(goes, STANDS, SLIDES);
    }
    largest_near(stands, n, STANDS_WIDE, most);
    even_softly(most, n, STANDS_EVENED, stands);
    for (int f = 0; f < n; f++) stands[f] *= share[f];
    free(even);
    free(most);
    return stands;
}

/* Which way toes lie that are flat under a foot. One that stands on its tip points nowhere, and beyond that backwards: by that alone toes would turn round from one frame to the next. */
static struct quat toes_flat(const struct setting *s, struct quat foot, struct vec points, double tipped)
{
    struct vec back_of_foot = turn_vec(foot, UPWARDS);
    double steep = eased((tipped - STEEP) / (ON_TIP - STEEP));
    return turn_up(heading(plus_times(points, back_of_foot, points.y < 0 ? steep : -steep)) - heading(s->ahead));
}

/* foot, toes: how they are turned from how the stored figure's stand; ball: where the ball of the foot is. All of it changes. */
static void set_shoe(const struct setting *s, struct vec *ball, struct quat *foot, struct quat *toes, const double *share, int n)
{
    double *stands = shoe_stands(s, ball, foot, toes, share, n), *raise = room_for(n, sizeof *raise), *least = room_for(n, sizeof *least), *by = room_for(n, sizeof *by);
    for (int f = 0; f < n; f++) {
        struct vec points = turn_vec(foot[f], s->ahead);
        struct quat round = turn_up(heading(points) - heading(s->ahead));
        double up = asin(limit(points.y, -1, 1)), tipped = fabs(up) * DEGREES;
        double roll = inner(line_of(both(back(pitch(s->side, up)), both(back(round), foot[f]))), s->ahead);
        double up_now = up * (1 - stands[f] * (1 - eased((tipped - FLAT) / (TIPPED - FLAT))));
        double upright = stands[f] * (1 - eased((tipped - UPRIGHT) / (LEANS - UPRIGHT)));
        const struct quat level = tipped > STEEP ? toes_flat(s, foot[f], points, tipped) : round, flat = both(level, pitch(s->side, -fmax(-up - s->heel_room, 0)));
        foot[f] = both(both(round, pitch(s->side, up_now)), turn_of(times(s->ahead, roll * (1 - upright))));
        toes[f] = turn_by_share(toes[f], turn_by_share(flat, foot[f], eased(up_now * DEGREES / TOES_GO)), stands[f]);
        double needed = (-MAY_BE_IN - lowest(s, foot[f], toes[f]) - s->shoe->ball_high) / s->larger + s->ball_high - ball[f].y;
        least[f] = fmax(needed, 0) * share[f];
        raise[f] = (stands[f] * needed + (1 - stands[f]) * fmax(needed, 0)) * share[f];
    }
    even_softly(raise, n, RAISE_EVENED, by);
    for (int time = 0; time < AGAIN; time++) {
        for (int f = 0; f < n; f++) raise[f] = fmax(by[f], least[f]);
        even_softly(raise, n, AGAIN_EVENED, by);
    }
    for (int f = 0; f < n; f++) ball[f].y += fmax(by[f], least[f] - LEAST_NEARLY);
    free(stands);
    free(raise);
    free(least);
    free(by);
}

/* ---- Both shoes, and the legs ---- */

struct walk { struct vec *hips, *offs[SIDES], *ankles[SIDES]; struct quat *over, *thighs[SIDES], *feet[SIDES], *toes[SIDES]; };    /* in the room; over: what the thighs hang on */

static void walk_begin(struct walk *w, const struct skeleton *s, const struct moves *m)
{
    int n = m->frames;
    struct vec *at = room_for(s->count, sizeof *at);
    struct quat *round = room_for(s->count, sizeof *round);
    w->hips = room_for(n, sizeof *w->hips);
    w->over = room_for(n, sizeof *w->over);
    for (int side = 0; side < SIDES; side++) {
        w->offs[side] = room_for(n, sizeof *w->offs[side]);
        w->ankles[side] = room_for(n, sizeof *w->ankles[side]);
        w->thighs[side] = room_for(n, sizeof *w->thighs[side]);
        w->feet[side] = room_for(n, sizeof *w->feet[side]);
        w->toes[side] = room_for(n, sizeof *w->toes[side]);
    }
    for (int f = 0; f < n; f++) {
        skeleton_pose(s, m, f, at, round);
        w->hips[f] = at[s->is[HIPS]];
        w->over[f] = round[s->is[PELVIS]];
        for (int side = 0; side < SIDES; side++) {
            w->offs[side][f] = minus(at[s->is[on_side(THIGH, side)]], w->hips[f]);
            w->ankles[side][f] = at[s->is[on_side(FOOT, side)]];
            w->thighs[side][f] = round[s->is[on_side(THIGH, side)]];
            w->feet[side][f] = round[s->is[on_side(FOOT, side)]];
            w->toes[side][f] = round[s->is[on_side(TOE, side)]];
        }
    }
    free(at);
    free(round);
}
static void walk_end(struct walk *w)
{
    free(w->hips);
    free(w->over);
    for (int side = 0; side < SIDES; side++) { free(w->offs[side]); free(w->ankles[side]); free(w->thighs[side]); free(w->feet[side]); free(w->toes[side]); }
}

/* share: of 1, how much of it is taken; the rest stays as it was. */
static void put_turn(struct on_stage *who, const struct skeleton *s, int part, int f, struct quat over, struct quat own, double share)
{
    struct quat *to = &moves_turn(&who->moves, s, s->is[part])[f], q = near_to(both(back(over), own), *to);
    *to = unit_quat((struct quat){ to->x + (q.x - to->x) * share, to->y + (q.y - to->y) * share, to->z + (q.z - to->z) * share, to->w + (q.w - to->w) * share });
    who->moved[s->is[part]] = true;
}

void shoes_on_floor(struct on_stage *who, const struct stored *stored, const struct shoe shoes[SIDES], struct stretch of)
{
    const struct skeleton *s = &stored->skeleton;
    int n = of.count;
    struct walk w;
    struct vec *still = room_for(s->count, sizeof *still), *ball = room_for(n, sizeof *ball);
    struct quat *still_round = room_for(s->count, sizeof *still_round), *foot = room_for(n, sizeof *foot), *toes = room_for(n, sizeof *toes);
    double *share = room_for(n, sizeof *share);
    skeleton_pose(s, &stored->clips[0], 0, still, still_round);
    walk_begin(&w, s, &who->moves);
    for (int f = 0; f < n; f++) share[f] = (of.free_in ? 1 : eased((double)f / OVER_AT_ENDS)) * (of.free_out ? 1 : eased((double)(n - 1 - f) / OVER_AT_ENDS));
    for (int side = 0; side < SIDES; side++) {
        int ankle = s->is[on_side(FOOT, side)], toe = s->is[on_side(TOE, side)];
        double points = heading(minus(still[toe], still[ankle]));
        struct setting set = { &shoes[side], turn_up(points - heading(shoes[side].ankle_to_ball)), .ahead = { sin(points), 0, cos(points) }, .foot = still_round[ankle], .toes = still_round[toe],
                               .ball_high = still[toe].y, .larger = who->larger, .heel_room = heel_room(s, side) };
        set.ankle_to_ball = turn_vec(set.onto, shoes[side].ankle_to_ball);
        set.side = across(set.ahead, UPWARDS);
        for (int f = 0; f < n; f++) {
            ball[f] = plus(w.ankles[side][f], turn_vec(w.feet[side][f], s->place[toe]));
            foot[f] = both(w.feet[side][f], back(set.foot));
            toes[f] = both(w.toes[side][f], back(set.toes));
        }
        set_shoe(&set, ball, foot, toes, share, n);
        for (int f = 0; f < n; f++) {
            w.feet[side][f] = turn_by_share(w.feet[side][f], both(foot[f], set.foot), share[f]);
            w.toes[side][f] = turn_by_share(w.toes[side][f], both(toes[f], set.toes), share[f]);
            w.ankles[side][f] = minus(ball[f], turn_vec(w.feet[side][f], s->place[toe]));
        }
    }
    struct vec *hips = room_for(n, sizeof *hips), *to = moves_place(&who->moves, s, s->is[HIPS]);
    memcpy(hips, w.hips, n * sizeof *hips);
    hips_within_reach(s, hips, w.offs, w.ankles, n);
    for (int f = 0; f < n; f++) {
        double taken = fmin(share[f] * OVER_AT_ENDS, 1);    /* the turns are wholly there almost at once, as they are of what comes in slowly by itself */
        if (share[f] <= 0) continue;
        hips[f] = mix_vecs(w.hips[f], hips[f], share[f]);
        to[f] = hips[f];
        for (int side = 0; side < SIDES; side++) {
            struct quat thigh = w.thighs[side][f], calf;
            leg_bend(s, side, &thigh, &calf, plus(hips[f], w.offs[side][f]), w.ankles[side][f]);
            put_turn(who, s, on_side(THIGH, side), f, w.over[f], thigh, taken);
            put_turn(who, s, on_side(CALF, side), f, thigh, calf, taken);
            put_turn(who, s, on_side(FOOT, side), f, calf, w.feet[side][f], taken);
            put_turn(who, s, on_side(TOE, side), f, w.feet[side][f], w.toes[side][f], taken);
        }
    }
    free(hips);
    free(still);
    free(still_round);
    free(ball);
    free(foot);
    free(toes);
    free(share);
    walk_end(&w);
}
