/* soft_knees.c: the kind of change by which no knee starts or stops bending within a frame: before it does so it bends a little further, as a knee does that gives.
 * In:     how far each knee is bent in the frames of the line; by how many degrees a frame at most it may begin to bend faster, or stop getting straighter, from one frame to the next
 * Out:    the least bend that keeps to that and is nowhere less than what she had; the foot nearer to the hip for it: over its spot with the heel up first if it stands, along the leg if it is in the air
 * Test:   tests/2_change/test_change_soft_knees.c
 *
 * Where legs are as long as they can be, as at the top of a hop, a knee came to a stop from 14 degrees a frame, stayed, and went off at the same speed; the animators' knees in Drop 1 change theirs by less than 4.
 * How it is found: a way that nowhere bends upwards by more than so much is, less a parabola that does so by just that, one that is hollow nowhere. The least of these over the knee's own way is a string that is
 * laid over it from above. So it is found at once, for all frames, and is the way itself wherever that is soft already. */
#include "kinds.h"
#include "bend.h"
#include "memory.h"
#include "said_words.h"
#include "soles.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double LEAST = 1, MOST = 20;            /* degrees */

/* ---- The bend ---- */

/* way: of each frame; most: by how much it may bend upwards, from one frame to the next. Afterwards it does so by no more, and is nowhere lower than it was. */
static void lay_string(double *way, int count, double most)
{
    int *holds = room_for(count, sizeof *holds), held = 0;    /* the frames that the string touches */
    for (int f = 0; f < count; f++) way[f] -= most / 2 * f * f;
    for (int f = 0; f < count; f++) {
        while (held > 1) {
            const int a = holds[held - 2], b = holds[held - 1];
            if ((way[b] - way[a]) * (f - a) > (way[f] - way[a]) * (b - a)) break;    /* b is over the line from a to here */
            held--;
        }
        holds[held++] = f;
    }
    for (int i = 0; i + 1 < held; i++) {
        const int a = holds[i], b = holds[i + 1];
        const double from = way[a], to = way[b];
        for (int f = a + 1; f < b; f++) way[f] = from + (to - from) * (f - a) / (b - a);
    }
    for (int f = 0; f < count; f++) way[f] += most / 2 * f * f;
    free(holds);
}

struct leg { double upper, lower; };                 /* m */
static double bent(struct leg l, double far)         /* radians, with hip and ankle so far apart; 0 is straight */
{
    return acos(limit((far * far - l.upper * l.upper - l.lower * l.lower) / (2 * l.upper * l.lower), -1, 1));
}
static double far_apart(struct leg l, double knee) { return sqrt(l.upper * l.upper + l.lower * l.lower + 2 * l.upper * l.lower * cos(knee)); }

/* ---- The foot ---- */

/* In p she is as she was. Where her ankle comes so that it is so far from her hip; foot and toes are turned in p for that. */
static struct vec nearer(struct posed *p, const struct sole *sole, int side, double ball_stands, double far)
{
    const struct vec hip = p->at[p->s->is[on_side(THIGH, side)]], ankle = p->at[p->s->is[on_side(FOOT, side)]], way = minus(hip, ankle);
    const double was = long_is(way), aside = hypot(way.x, way.z), stands = ball_is_down(p->at[p->s->is[on_side(TOE, side)]].y - ball_stands);
    const double up = far > aside ? fmax(way.y - sqrt(far * far - aside * aside), 0) : 0;
    const struct vec along = plus_times(ankle, way, (was - far) / was);
    return mix_vecs(along, foot_up(p, sole, side, ball_stands, up * stands), stands);
}

static double soften_leg(struct change *c, int side, double most, const double *share, const struct sole *sole)    /* how far the foot goes at most, m */
{
    const struct skeleton *s = &c->her->s;
    const int thigh = s->is[on_side(THIGH, side)], calf = s->is[on_side(CALF, side)], foot = s->is[on_side(FOOT, side)], toe = s->is[on_side(TOE, side)];
    struct vec *ankle = change_ankles(c, side);
    double *knee = room_for(c->count, sizeof *knee), *was = room_for(c->count, sizeof *was), furthest = 0;
    struct posed p;
    posed_begin(&p, s);
    posed_take(&p, c->was, 0);
    const struct leg leg = { long_is(minus(p.at[calf], p.at[thigh])), long_is(minus(p.at[foot], p.at[calf])) };
    for (int f = 0; f < c->count; f++) {
        posed_take(&p, c->was, f);
        knee[f] = was[f] = bent(leg, long_is(minus(p.at[foot], p.at[thigh]))) * DEGREES;
    }
    lay_string(knee, c->count, most);
    for (int f = 0; f < c->count; f++) {
        static const double NOTHING = 0.01;          /* degrees */
        const double further = (knee[f] - was[f]) * share[f];
        if (further < NOTHING) continue;
        posed_take(&p, c->was, f);
        const struct vec before = p.at[foot];
        ankle[f] = nearer(&p, sole, side, s->at[toe].y, far_apart(leg, (was[f] + further) / DEGREES));
        body_store(&p, foot, c->to, f);
        body_store(&p, toe, c->to, f);
        furthest = fmax(furthest, long_is(minus(ankle[f], before)));
    }
    posed_end(&p);
    free(knee);
    free(was);
    return furthest;
}

static bool make_soft_knees(struct change *c, const char *words, char *why)
{
    const unsigned legs = 1u << CHANGES_LEFT_LEG | 1u << CHANGES_RIGHT_LEG | 1u << CHANGES_LEFT_FOOT | 1u << CHANGES_RIGHT_FOOT;
    double most = 0, furthest = 0;
    int end = 0;
    if (sscanf(words, " %lf %n", &most, &end) != 1 || !end || words[end] || !(most >= LEAST && most <= MOST) || (c->line->parts & ~legs) || !(change_asks(c, CHANGES_LEFT_LEG) || change_asks(c, CHANGES_RIGHT_LEG)))
        return refuse(why, "soft-knees needs %s", c->kind->needs);
    double *share = room_for(c->count, sizeof *share);
    struct sole soles[SIDES];
    when_share(&c->when, c->line->by, 0, share);
    soles_take(c->her, soles);
    for (int side = 0; side < SIDES; side++) if (change_asks(c, CHANGES_LEFT_LEG + side)) furthest = fmax(furthest, soften_leg(c, side, most, share, &soles[side]));
    soles_free(soles);
    free(share);
    change_tell(c, "her feet go by up to %.1f cm for softer knees; ", furthest * 100);
    return true;
}
const struct kind KIND_SOFT_KNEES = { "soft-knees", "a leg or both, and by how many degrees a frame at most a knee may start to bend, or stop getting straight, from one frame to the next, from 1 to 20, as in: legs soft-knees 4.5",
                                      AT_KEY_POSE, FRAME_BY_FRAME, FEET_IN_TIME, make_soft_knees };
