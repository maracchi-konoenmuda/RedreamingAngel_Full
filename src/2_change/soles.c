/* soles.c: the soles of her shoes under a foot that is turned: how low they are then, and how the foot is raised or lowered so that they stay where they were.
 * In:     a dancer as built; a pose of her, and how foot and toes are to be turned in the room
 * Out:    where the ankle has to be for that
 * Test:   tests/2_change/test_change_roll.c
 *         For a foot that is steadied, tests/2_change/test_change_steady.c; for one that goes up, tests/2_change/test_change_bounce.c. */
#include "soles.h"
#include "memory.h"
#include "skin.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* Of the points on which the shoe stands as it is built, the one furthest behind. */
static struct vec heel_of(const struct sole *sole, struct quat foot, struct vec toe)
{
    static const double STANDS = 0.01;                       /* m over the lowest one: what is higher up is the back of the shoe */
    const struct vec ahead = unit_vec((struct vec){ toe.x, 0, toe.z });
    double least = INFINITY, behind = INFINITY;
    struct vec heel = { 0 };
    for (int i = 0; i < sole->count; i++) least = fmin(least, turn_vec(foot, sole->points[i].of_foot).y);
    for (int i = 0; i < sole->count; i++) {
        const struct vec at = turn_vec(foot, sole->points[i].of_foot);
        if (at.y > least + STANDS || inner(at, ahead) >= behind) continue;
        behind = inner(at, ahead);
        heel = sole->points[i].of_foot;
    }
    return heel;
}
static bool of_toes(const char *bone) { return strstr(bone, " Toe") != NULL; }
void soles_take(const struct body *b, struct sole soles[SIDES])
{
    struct skin skin;
    skin_choose_soles(b->her, &skin);
    struct vector *at = room_for(skin.count, sizeof *at);
    skin_as_built(b->her, &skin, at);
    for (int side = 0; side < SIDES; side++) {
        const int foot = b->s.is[on_side(FOOT, side)], toe = b->s.is[on_side(TOE, side)];
        soles[side] = (struct sole){ room_for(skin.count, sizeof *soles[side].points), 0 };
        for (int i = 0; i < skin.count; i++) if (point_is_of(&skin.points[i], side))
            soles[side].points[soles[side].count++] = (struct under){ turn_vec(back(b->s.round[foot]), minus(exactly(at[i]), b->s.at[foot])), turn_vec(back(b->s.round[toe]), minus(exactly(at[i]), b->s.at[toe])), point_carried(b->her, &skin, i, of_toes) };
        soles[side].heel = heel_of(&soles[side], b->s.round[foot], minus(b->s.at[toe], b->s.at[foot]));
    }
    free(at);
    skin_free(&skin);
}
void soles_free(struct sole soles[SIDES])
{
    for (int side = 0; side < SIDES; side++) free(soles[side].points);
}

double sole_lowest(const struct sole *sole, struct vec ankle, struct quat foot, struct vec ball, struct quat toes)
{
    double least = INFINITY;
    for (int i = 0; i < sole->count; i++) {
        const struct under *u = &sole->points[i];
        least = fmin(least, mix_vecs(plus(ankle, turn_vec(foot, u->of_foot)), plus(ball, turn_vec(toes, u->of_toes)), u->toes).y);
    }
    return sole->count ? least : 0;
}

struct vec sole_set_down(const struct sole *sole, double was, struct vec at, struct quat foot, struct vec ball, struct quat toes)
{
    const double up = was - sole_lowest(sole, at, foot, ball, toes);
    at.y += up;
    return at;
}

struct vec sole_over_ball(const struct sole *sole, const struct posed *p, int side, struct quat foot, struct quat toes)
{
    const int ankle = p->s->is[on_side(FOOT, side)], toe = p->s->is[on_side(TOE, side)];
    const struct vec ball = p->at[toe];
    return sole_set_down(sole, sole_lowest(sole, p->at[ankle], p->round[ankle], ball, p->round[toe]), minus(ball, turn_vec(foot, p->place[toe])), foot, ball, toes);
}

struct quat heel_up(struct quat round, double faces, double by)
{
    by /= DEGREES;
    return unit_quat(both(turn_of((struct vec){ by * cos(faces), 0, -by * sin(faces) }), round));
}

double ball_is_down(double over)
{
    static const double STANDS = 0.02, IN_THE_AIR = 0.07;    /* m */
    return fades(over, STANDS, IN_THE_AIR);
}
struct vec foot_up(struct posed *p, const struct sole *sole, int side, double ball_stands, double up)
{
    static const double HEEL_MOST = 14, HEEL_SOON = 0.045;    /* degrees: at 26, as in the animators' jumps, the ankle went 20 more to and fro than the dancers' do in these small hops; m: over the first centimetres it is the heel alone that goes up, about 12 cm behind the ball */
    static const double POINTS = 0.03;               /* m; so far off the floor her toes point as her foot does */
    const int foot = p->s->is[on_side(FOOT, side)], toe = p->s->is[on_side(TOE, side)];
    const struct vec was = p->at[foot], ball = p->at[toe];
    const double lifts = HEEL_MOST / DEGREES * (1 - exp(-up / HEEL_SOON)) * ball_is_down(ball.y - ball_stands);
    struct vec ahead = minus(ball, was);
    ahead.y = 0;
    ahead = unit_vec(ahead);
    const struct vec beside = { ahead.z, 0, -ahead.x };
    const struct quat goes = unit_quat(both(turn_of(times(beside, lifts)), p->round[foot]));
    struct vec at = sole_over_ball(sole, p, side, goes, p->round[toe]);
    const double off_floor = fmax(up - (at.y - was.y), 0);
    const struct quat toes = unit_quat(both(turn_of(times(beside, lifts * (1 - fades(off_floor, 0, POINTS)))), p->round[toe]));
    at.y += off_floor;
    p->turn[foot] = unit_quat(both(back(p->round[p->s->parent[foot]]), goes));
    p->turn[toe] = unit_quat(both(back(goes), toes));
    return at;
}
