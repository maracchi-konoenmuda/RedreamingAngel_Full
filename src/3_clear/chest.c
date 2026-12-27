/* chest.c: one side of a dancer's chest: four bones side by side, which lag behind her body, swing on and come to rest, and go no further than in any clip of hers.
 * In:     her own clips; how what they hang on goes in a dance
 * Out:    where the four are and how they are turned, by how far they lag behind and how far they give way
 * Test:   tests/3_clear/test_chest.c
 *
 * The rule and its numbers are those of the earlier project, whose outcome the owner has accepted: ChestGoesAlong.cs there. */
#include "chest.h"
#include "memory.h"

static struct vec exactly(struct vector v) { return (struct vec){ v.x, v.y, v.z }; }
static struct quat quat_of(struct turn t) { return unit_quat((struct quat){ t.x, t.y, t.z, t.w }); }
static struct vec less_of(struct vec a, struct vec b) { return (struct vec){ fmin(a.x, b.x), fmin(a.y, b.y), fmin(a.z, b.z) }; }
static struct vec more_of(struct vec a, struct vec b) { return (struct vec){ fmax(a.x, b.x), fmax(a.y, b.y), fmax(a.z, b.z) }; }
static struct vec kept_between(struct vec v, struct vec least, struct vec most) { return more_of(least, less_of(most, v)); }

/* ---- What her own clips say ---- */

/* The mean over the clip in which she stands. */
static void take_standing(const struct character *her, struct chest *c)
{
    const struct clip *clip = her->stands;
    struct quat first = { 0 }, parent = { 0 };
    struct pose pose;
    if (!pose_create(her, &pose)) stop_for_memory();
    for (uint32_t f = 0; f < clip->frames; f++) {
        pose_take(her, clip, f / (double)clip->rate, &pose);
        struct quat own = near_to(quat_of(pose.placed[c->bones[0]].turn), first), round = NO_TURN;
        for (int b = c->parent; b >= 0; b = her->bones[b].parent) round = both(quat_of(pose.placed[b].turn), round);
        round = near_to(round, parent);
        first = (struct quat){ first.x + own.x, first.y + own.y, first.z + own.z, first.w + own.w };
        parent = (struct quat){ parent.x + round.x, parent.y + round.y, parent.z + round.z, parent.w + round.w };
    }
    pose_free(&pose);
    c->rest = unit_quat(first);
    c->leans = unit_quat(parent);
}

static struct vec moved_to(const struct chest *c, const struct chest_clip *clip, int side, int k, enum chest_moves what, uint32_t f)
{
    const struct chest_keys *of = &clip->of[side][k][what];
    if (!of->keys) return (struct vec){ 0 };
    const float *key = of->keys + (of->count == 1 ? 0 : (size_t)f * (what == CHEST_TURN ? 4 : 3));
    return what == CHEST_TURN ? line_of(both(back(c->turn[k]), unit_quat((struct quat){ key[0], key[1], key[2], key[3] }))) : minus((struct vec){ key[0], key[1], key[2] }, c->place[k]);
}

/* How far each goes for each radian of y and z: what fits best, by least squares. */
struct sums { double yy, yz, zz; struct vec place[CHEST_BONES][2], turn[CHEST_BONES][2]; };
static void fit(const struct sums *s, struct vec sum[2], struct vec by[2])
{
    double all = s->yy * s->zz - s->yz * s->yz;
    by[0] = times(minus(times(sum[0], s->zz), times(sum[1], s->yz)), 1 / all);
    by[1] = times(minus(times(sum[1], s->yy), times(sum[0], s->yz)), 1 / all);
}

bool chest_learn(const struct character *her, const struct own_clips *own, uint32_t but, int side, struct chest *c)
{
    struct sums sums = { 0 };
    *c = (struct chest){ 0 };
    int theirs[CHEST_BONES];
    for (int k = 0; k < CHEST_BONES; k++) {
        c->bones[k] = chest_bone(her, side, k);
        theirs[k] = chest_bone(&own->her, side, k);
        if (c->bones[k] < 0 || theirs[k] < 0 || her->bones[c->bones[k]].parent != her->bones[c->bones[0]].parent) return false;
        c->place[k] = exactly(her->bones[c->bones[k]].built.position);
        c->turn[k] = quat_of(her->bones[c->bones[k]].built.turn);
    }
    c->parent = her->bones[c->bones[0]].parent;
    if (c->parent < 0 || (c->hangs_on = her->bones[c->parent].parent) < 0) return false;
    c->base = exactly(her->bones[c->parent].built.position);
    c->base_turn = quat_of(her->bones[c->parent].built.turn);
    take_standing(her, c);
    for (int i = 0; i < own->count; i++) {
        const struct chest_clip *clip = &own->clips[i];
        if (clip->frames < 2 || clip->frames == but || clip->of[side][0][CHEST_TURN].count < 2) continue;
        for (uint32_t f = 0; f < clip->frames; f++) {
            struct vec first = moved_to(c, clip, side, 0, CHEST_TURN, f);
            sums.yy += first.y * first.y, sums.yz += first.y * first.z, sums.zz += first.z * first.z;
            for (int k = 0; k < CHEST_BONES; k++) {
                struct vec place = moved_to(c, clip, side, k, CHEST_PLACE, f), turn = moved_to(c, clip, side, k, CHEST_TURN, f);
                c->least_place[k] = less_of(c->least_place[k], place), c->most_place[k] = more_of(c->most_place[k], place);
                c->least_turn[k] = less_of(c->least_turn[k], turn), c->most_turn[k] = more_of(c->most_turn[k], turn);
                sums.place[k][0] = plus_times(sums.place[k][0], place, first.y), sums.place[k][1] = plus_times(sums.place[k][1], place, first.z);
                sums.turn[k][0] = plus_times(sums.turn[k][0], turn, first.y), sums.turn[k][1] = plus_times(sums.turn[k][1], turn, first.z);
            }
        }
    }
    if (sums.yy * sums.zz - sums.yz * sums.yz <= 0) return false;
    for (int k = 0; k < CHEST_BONES; k++) { fit(&sums, sums.place[k], c->places_by[k]); fit(&sums, sums.turn[k], c->turns_by[k]); }
    return true;
}

/* ---- It lags behind ---- */

static const double DRAWN_BACK = 9, SWINGS_ON = 0.4, AIR = 1, DOWN = 14;    /* 1/s; of 1: how much of its swinging on is taken; 1/s: how much the air holds it; m/s2: how it is drawn down as she leans */
static const double FAR_FROM_IT = 0.2, FURTHEST_LAG = 0.24;                 /* m: how far from its bone what lags behind is; rad: so far it turns at most, and gets there ever more slowly */
enum { STEPS = 4 };                                                         /* in each frame */

struct swinging { struct vec begins, goal; struct quat parent; };
static struct swinging where_it_hangs(const struct chest *c, const struct hung *frames, int count, int f, double share)
{
    const struct hung *a = &frames[f], *b = &frames[f + 1 < count ? f + 1 : f];
    struct quat parent = mix_quats(a->round, b->round, share);
    struct vec begins = plus(mix_vecs(a->at, b->at, share), turn_vec(parent, c->place[0]));
    return (struct swinging){ begins, plus(begins, turn_vec(both(parent, c->rest), (struct vec){ -FAR_FROM_IT, 0, 0 })), parent };
}

void chest_lags(const struct chest *c, const struct hung *frames, int count, double rate, struct lag *lags)
{
    double step = 1 / (rate * STEPS), slowed = 2 * SWINGS_ON * DRAWN_BACK, held = 1 / (1 + step * (slowed + AIR) + step * step * DRAWN_BACK * DRAWN_BACK);
    struct vec rest = unit_vec(turn_vec(c->rest, (struct vec){ -1, 0, 0 })), at = where_it_hangs(c, frames, count, 0, 0).goal, goal = at, speed = { 0 };
    for (int f = 0; f < count; f++) {
        struct swinging now = where_it_hangs(c, frames, count, f, 0);
        struct vec way = unit_vec(turn_vec(back(now.parent), minus(at, now.begins)));
        double off = acos(limit(inner(way, rest), -1, 1));
        struct quat turned = mix_quats(NO_TURN, shortest(rest, way), off < 1e-5 ? 1 : FURTHEST_LAG * tanh(off / FURTHEST_LAG) / off);
        struct vec line = line_of(both(back(c->turn[0]), both(turned, c->rest)));
        lags[f] = (struct lag){ line.y, line.z };
        for (int s = 1; s <= STEPS; s++) {
            now = where_it_hangs(c, frames, count, f, s / (double)STEPS);
            struct vec was = at, down = times(UPWARDS, -1), leans = turn_vec(both(now.parent, back(c->leans)), down);
            struct vec drawn = plus(plus(times(minus(now.goal, at), DRAWN_BACK * DRAWN_BACK), times(minus(now.goal, goal), slowed / step)), times(minus(down, leans), DOWN));
            speed = times(plus_times(speed, drawn, step), held);
            at = plus_times(at, speed, step);
            at = plus_times(now.begins, unit_vec(minus(at, now.begins)), FAR_FROM_IT);
            speed = times(minus(at, was), 1 / step);
            goal = now.goal;
        }
    }
}

/* ---- Laid on her ---- */

static const double SET_BACK = 0.02;    /* m; so far a side is set back at most: with an arm against it no bone of it is further from where it is as she stands, in her own clips */

/* It is set back no further than leaves each of the four where some clip of hers has it; all four by the same share, so that none goes against another. */
static double share_of_way(const struct chest *c, const struct vec *goes, struct vec way)
{
    double share = 1;
    for (int k = 0; k < CHEST_BONES; k++) for (int axis = 0; axis < 3; axis++) {
        double far = (&way.x)[axis];
        if (fabs(far) > 1e-7) share = fmin(share, ((far > 0 ? &c->most_place[k].x : &c->least_place[k].x)[axis] - (&goes[k].x)[axis]) / far);
    }
    return fmax(share, 0);
}

static void put(struct placement *to, struct vec place, struct quat turn)
{
    *to = (struct placement){ { (float)place.x, (float)place.y, (float)place.z }, { (float)turn.x, (float)turn.y, (float)turn.z, (float)turn.w }, { 1, 1, 1 } };
}

void chest_set(const struct chest *c, struct lag lag, struct vec up_inwards, struct giving *g, struct pose *pose)
{
    g->turned = limit(g->turned, 0, CHEST_TURNS / DEGREES);
    put(&pose->placed[c->parent], c->base, unit_quat(both(turn_of(times(up_inwards, g->turned)), c->base_turn)));
    double y = limit(lag.y, c->least_turn[0].y, c->most_turn[0].y), z = limit(lag.z, c->least_turn[0].z, c->most_turn[0].z);
    struct vec goes[CHEST_BONES];
    for (int k = 0; k < CHEST_BONES; k++) goes[k] = kept_between(plus(times(c->places_by[k][0], y), times(c->places_by[k][1], z)), c->least_place[k], c->most_place[k]);
    struct vec way = times(g->set_back, fmin(1, SET_BACK / fmax(long_is(g->set_back), 1e-6)));
    g->set_back = times(way, share_of_way(c, goes, way));
    for (int k = 0; k < CHEST_BONES; k++) {
        struct vec line = k ? plus(times(c->turns_by[k][0], y), times(c->turns_by[k][1], z)) : (struct vec){ 0, y, z };
        put(&pose->placed[c->bones[k]], plus(plus(c->place[k], goes[k]), g->set_back), unit_quat(both(c->turn[k], turn_of(kept_between(line, c->least_turn[k], c->most_turn[k])))));
    }
}
