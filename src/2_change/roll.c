/* roll.c: the kind of change in which a foot turns at the ankle over the ball that it stands on: on to an edge of its shoe, with its toes out or in, or with its heel up; or over its heel, with its toes up.
 * In:     by how many degrees each, further than it goes as it is
 * Out:    the foot so, its ball, or its heel if the toes go up, over the same spot, its sole as high over the floor as it was; and the leg, bent for where the ankle comes. All but that leg stays as it was
 * Test:   tests/2_change/test_change_roll.c */
#include "kinds.h"
#include "memory.h"
#include "skin.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---- Her soles ---- */

struct under { struct vec of_foot, of_toes; double toes; };    /* a point of a sole as the foot sees it and as the toes do, and by which share it goes with the toes */
struct sole { struct under *points; int count; struct vec heel; };    /* heel: where the shoe ends behind on the floor, as the foot sees it */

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
static void take_soles(const struct body *b, struct sole soles[SIDES])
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
static double lowest(const struct sole *sole, struct vec ankle, struct quat foot, struct vec ball, struct quat toes)    /* m */
{
    double least = INFINITY;
    for (int i = 0; i < sole->count; i++) {
        const struct under *u = &sole->points[i];
        least = fmin(least, mix_vecs(plus(ankle, turn_vec(foot, u->of_foot)), plus(ball, turn_vec(toes, u->of_toes)), u->toes).y);
    }
    return sole->count ? least : 0;
}

/* ---- roll ---- */

enum { EDGE, TOES, HEEL, WAYS };
static bool read_roll(const char *words, double to[WAYS])
{
    static const struct { const char *word; int way, sign; double most; } SAID[] = { { "inner", EDGE, 1, 60 }, { "outer", EDGE, -1, 40 }, { "out", TOES, 1, 80 }, { "in", TOES, -1, 50 }, { "heel", HEEL, 1, 60 }, { "toes", HEEL, -1, 40 } };    /* degrees; further no ankle and no hip goes */
    char word[16];
    double much;
    int end = 0, said = 0;
    bool is_said[WAYS] = { false };
    for (; sscanf(words, " %15s %lf%n", word, &much, &end) == 2 && end; words += end, end = 0, said++) {
        int k = 0;
        while (k < _countof(SAID) && strcmp(word, SAID[k].word)) k++;
        if (k == _countof(SAID) || is_said[SAID[k].way] || !(much >= 0 && much <= SAID[k].most)) return false;
        is_said[SAID[k].way] = true;
        to[SAID[k].way] = much * SAID[k].sign / DEGREES;
    }
    return said && !words[strspn(words, " ")];
}

static void roll_foot(struct change *c, int side, const double by[WAYS], const double *share, const struct sole *sole)
{
    const struct skeleton *s = &c->her->s;
    const int foot = s->is[on_side(FOOT, side)], toe = s->is[on_side(TOE, side)], mirrored = side == LEFT ? -1 : 1;    /* her left is where x goes down as she faces the audience */
    struct vec *ankle = change_ankles(c, side);
    struct posed p;
    posed_begin(&p, s);
    for (int f = 0; f < c->count; f++) {
        if (share[f] == 0) continue;
        posed_take(&p, c->was, f);
        struct vec ahead = minus(p.at[toe], p.at[foot]), ball = p.at[toe];
        ahead.y = 0;
        ahead = unit_vec(ahead);
        const struct vec beside = { ahead.z, 0, -ahead.x };
        const struct quat turned = both(turn_up(by[TOES] * mirrored * share[f]), turn_of(times(ahead, by[EDGE] * mirrored * share[f])));
        const struct quat lifts = both(turned, turn_of(times(beside, by[HEEL] * share[f]))), goes = unit_quat(both(lifts, p.round[foot]));
        const bool on_heel = by[HEEL] < 0;
        const struct quat toes = unit_quat(both(on_heel ? lifts : turned, p.round[toe]));    /* a heel goes up over toes that stay on the floor; toes go up with the whole shoe */
        const double was = lowest(sole, p.at[foot], p.round[foot], ball, p.round[toe]);
        struct vec at = on_heel ? minus(plus(p.at[foot], turn_vec(p.round[foot], sole->heel)), turn_vec(goes, sole->heel)) : minus(ball, turn_vec(goes, p.place[toe]));
        if (on_heel) ball = plus(at, turn_vec(goes, p.place[toe]));
        const double up = was - lowest(sole, at, goes, ball, toes);
        at.y += up;
        ankle[f] = at;
        p.turn[foot] = unit_quat(both(back(p.round[s->parent[foot]]), goes));
        p.turn[toe] = unit_quat(both(back(goes), toes));
        body_store(&p, foot, c->to, f);
        body_store(&p, toe, c->to, f);
    }
    posed_end(&p);
}

static bool make_roll(struct change *c, const char *words, char *why)
{
    double by[WAYS] = { 0 }, *share;
    struct sole soles[SIDES];
    const unsigned feet = 1u << CHANGES_LEFT_FOOT | 1u << CHANGES_RIGHT_FOOT;
    if ((c->line->parts & ~feet) || !read_roll(words, by)) return refuse(why, "roll needs %s", c->kind->needs);
    share = room_for(c->count, sizeof *share);
    when_share(&c->when, c->line->by, 0, share);
    take_soles(c->her, soles);
    for (int side = 0; side < SIDES; side++) {
        if (change_asks(c, CHANGES_LEFT_FOOT + side)) roll_foot(c, side, by, share, &soles[side]);
        free(soles[side].points);
    }
    free(share);
    return true;
}
const struct kind KIND_ROLL = { "roll", "left-foot, right-foot or feet, and how many degrees further it goes: on to its inner edge (up to 60) or its outer one (40), with its toes out (80) or in (50), with its heel up (60) or its toes (40), "
                                        "as in: left-foot roll inner 35 out 50 heel 10", AT_KEY_POSE, FRAME_BY_FRAME, FEET_IN_TIME, make_roll, .turns_feet = true };
