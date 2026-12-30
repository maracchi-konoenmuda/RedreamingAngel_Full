/* bounce.c: the kind of change that gives her bounce back to her: her hips go so many times as far up and down on the beat as they did, and her feet leave the floor with them if she is to hop.
 * In:     how high her hips are in the frames of the line, each against its own middle over a beat
 * Out:    the hips higher and lower, and all that hangs on them; feet that stand, or that go up with the hips: first the heel over the ball, and then the ball too. A foot that is in the air anyway goes up along with them
 * Test:   tests/2_change/test_change_bounce.c
 *
 * What was read from a video has lost some of its bounce, and `steady` takes some more, as a bounce of 3 cm is hardly more than a ripple. When she is up and when she is down stays as it was. */
#include "kinds.h"
#include "bend.h"
#include "memory.h"
#include "said_words.h"
#include "soles.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { A_BEAT = 11, SEEN_AROUND = 3 * A_BEAT };      /* frames; the middle is that of a bell so wide: a bounce on each beat of 23 frames counts wholly against it, one on every other by two thirds, and a slow way down not at all */
enum { A_WHILE = 30 };                               /* frames; how high she bounces as a rule is asked of so wide a bell */
static const double MOST_TIMES = 4, MOST_HOP = 1.2;
static const double MOST_UP = 0.10;                  /* m off the middle; a bounce is held back more and more until there. A jump is no bounce, and is written by itself */

struct asked { double times, hop; };                 /* so many times as far up and down; which share of the way up of her hips her feet go along, 0 if they stay on the floor */

static bool read_asked(const char *words, struct asked *a)
{
    int end = 0, more = 0;
    *a = (struct asked){ 0 };
    if (sscanf(words, " %lf %n", &a->times, &end) != 1 || !end || !(a->times >= 1 && a->times <= MOST_TIMES)) return false;
    if (!words[end]) return true;
    return sscanf(words + end, "hop %lf %n", &a->hop, &more) == 1 && more && !words[end + more] && a->hop > 0 && a->hop <= MOST_HOP;
}

/* ---- How her hips go ---- */

struct bouncing { double *off, *as_a_rule; };        /* m, of each frame: how far they are to be off their middle, and how far that is where they are highest */

static double *evened(const double *way, int count, int wide)    /* by a bell; beyond the ends it stays as it is there */
{
    double *to = room_for(count, sizeof *to);
    for (int f = 0; f < count; f++) {
        double sum = 0, all = 0;
        for (int k = -3 * wide; k <= 3 * wide; k++) { const double counts = exp(-0.5 * k * k / ((double)wide * wide)); all += counts; sum += counts * way[max(0, min(f + k, count - 1))]; }
        to[f] = sum / all;
    }
    return to;
}
static struct bouncing bouncing_of(const struct change *c, double times)
{
    const int all = c->count + 2 * SEEN_AROUND, hips = c->her->s.is[HIPS];
    double *high = room_for(all, sizeof *high), *squares = room_for(c->count, sizeof *squares);
    struct bouncing b = { room_for(c->count, sizeof *b.off) };
    struct posed p;
    posed_begin(&p, &c->her->s);
    for (int f = 0; f < all; f++) { change_pose_at(c, c->when.all.first + f - SEEN_AROUND, &p); high[f] = p.at[hips].y; }
    posed_end(&p);
    double *middle = evened(high, all, A_BEAT);
    for (int f = 0; f < c->count; f++) { b.off[f] = MOST_UP * tanh((high[f + SEEN_AROUND] - middle[f + SEEN_AROUND]) * times / MOST_UP); squares[f] = b.off[f] * b.off[f]; }
    b.as_a_rule = evened(squares, c->count, A_WHILE);
    for (int f = 0; f < c->count; f++) b.as_a_rule[f] = sqrt(2 * b.as_a_rule[f]);    /* of a way to and fro the highest point is so far off, against the middle of its squares */
    free(high);
    free(squares);
    free(middle);
    return b;
}

/* How far her feet go up: they set off shortly before her hips are at their middle, when her knees have pushed her up and are all but straight, and softly. */
static double feet_go_up(double off, double as_a_rule)
{
    static const double SETS_OFF = 0.2, SOFTLY_SO = 0.12;    /* times as far as she bounces as a rule */
    const double soft = as_a_rule * SOFTLY_SO;
    return soft > 0 ? soft * log1p(exp((off + as_a_rule * SETS_OFF) / soft)) : 0;
}

/* ---- Her feet ---- */

/* up: m; in p she is as she was. Gives back where her ankle is to be, and turns foot and toes in p. */
static struct vec foot_up(struct posed *p, const struct sole *sole, int side, double ball_stands, double up)
{
    static const double HEEL_MOST = 26, HEEL_SOON = 0.054;    /* degrees, as the animators' feet in heels have it; m: over the first centimetres it is the heel alone that goes up, about 12 cm behind the ball */
    static const double STANDS = 0.02, IN_THE_AIR = 0.07, POINTS = 0.03;    /* m of its ball over where it stands: up to there it stands, and from there on it is on its way; so far off the floor her toes point as her foot does */
    const int foot = p->s->is[on_side(FOOT, side)], toe = p->s->is[on_side(TOE, side)];
    const struct vec was = p->at[foot], ball = p->at[toe];
    const double lifts = HEEL_MOST / DEGREES * (1 - exp(-up / HEEL_SOON)) * fades(ball.y - ball_stands, STANDS, IN_THE_AIR);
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

static double hop_feet(struct change *c, const struct bouncing *b, const double *share, double hop)
{
    const struct skeleton *s = &c->her->s;
    struct sole soles[SIDES];
    struct posed p;
    double highest = 0;
    soles_take(c->her, soles);
    posed_begin(&p, s);
    for (int side = 0; side < SIDES; side++) {
        struct vec *ankle = change_ankles(c, side);
        const int foot = s->is[on_side(FOOT, side)], toe = s->is[on_side(TOE, side)];
        for (int f = 0; f < c->count; f++) {
            const double up = feet_go_up(b->off[f], b->as_a_rule[f]) * hop * share[f];
            if (up <= 0) continue;
            posed_take(&p, c->was, f);
            ankle[f] = foot_up(&p, &soles[side], side, s->at[toe].y, up);
            body_store(&p, foot, c->to, f);
            body_store(&p, toe, c->to, f);
            highest = fmax(highest, up);
        }
    }
    posed_end(&p);
    soles_free(soles);
    return highest;
}

/* ---- The line ---- */

static bool make_bounce(struct change *c, const char *words, char *why)
{
    static const double DEEPER = 0.6, TALLER = 0.3;    /* of as far as she bounces as a rule: where her feet stay she goes further down rather than up, as her legs are nearly straight when she is up; who hops stretches the leg that pushes her off */
    const int hips = c->her->s.is[HIPS];
    const bool legs = change_asks(c, CHANGES_LEFT_LEG) && change_asks(c, CHANGES_RIGHT_LEG);
    struct asked a;
    if (!read_asked(words, &a) || !change_asks(c, CHANGES_HIPS) || (a.hop > 0) != legs) return refuse(why, "bounce needs %s", c->kind->needs);
    if (!c->to->places[hips]) return refuse(why, "the dance does not move her hips.");
    double *share = room_for(c->count, sizeof *share), least = 0, most = 0;
    struct bouncing b = bouncing_of(c, a.times);
    struct posed p;
    when_share(&c->when, c->line->by, 0, share);
    const double highest = a.hop > 0 ? hop_feet(c, &b, share, a.hop) : 0;
    if (a.hop == 0) for (int side = 0; side < SIDES; side++) change_ankles(c, side);    /* her feet are to be just where they were */
    posed_begin(&p, &c->her->s);
    for (int f = 0; f < c->count; f++) {
        if (share[f] == 0) continue;
        const double up = (b.off[f] + b.as_a_rule[f] * (a.hop > 0 ? TALLER : -DEEPER)) * (1 - 1 / a.times) * share[f];
        posed_take(&p, c->was, f);
        body_put_place(&p, hips, plus(p.at[hips], (struct vec){ 0, up, 0 }));
        c->to->places[hips][f] = p.place[hips];
        least = fmin(least, up);
        most = fmax(most, up);
    }
    posed_end(&p);
    free(share);
    free(b.off);
    free(b.as_a_rule);
    change_tell(c, "her hips go up to %.1f cm further down and %.1f further up; ", -least * 100, most * 100);
    if (highest > 0) change_tell(c, "her feet go up by up to %.1f cm with them; ", highest * 100);
    return true;
}
const struct kind KIND_BOUNCE = { "bounce", "hips, or hips,legs with hop, and how many times as far they go up and down on the beat, from 1 to 4; and with hop which share of their way up her feet go along, up to 1.2, as in: hips bounce 1.6 or hips,legs bounce 2 hop 0.8",
                                  AT_KEY_POSE, FRAME_BY_FRAME, FEET_IN_TIME, make_bounce };
