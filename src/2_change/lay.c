/* lay.c: lays a change on a dancer: as much of it as is there in each frame, on the parts that are asked for, with feet that stand and legs that reach.
 * In:     how she goes, and how she would go if the change were wholly there, as a kind of change made it
 * Out:    how she goes with it. What the change does not touch is the same bit by bit
 * Test:   tests/2_change/test_change.c
 *         What begins with the dance, or one part after another, is tested by tests/2_change/test_change_alive.c. */
#include "lay.h"
#include "agreed.h"
#include "feet.h"
#include "joints.h"
#include "memory.h"
#include "said_words.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

static const char *const SIDE[SIDES] = { "left", "right" };

static bool is_asked(const struct change *c, int bone) { return c->her->part[bone] != OF_NO_PART && change_asks(c, c->her->part[bone]); }

/* ---- As much of it as is there ---- */

/* A turn and the rest of the round the other way about come to the same, but the way there does not: so it is chosen where the change is there, and kept from frame to frame from there on. */
static void lay_turns(const struct change *c, int bone, const double *share, struct otherwise *goes)
{
    const struct on_parent *to = c->to->rows[bone];
    struct on_parent *is = other_rows(goes, bone);   /* still as it was */
    struct quat *by = room_for(c->count, sizeof *by);
    int middle = (c->when.whole.first + c->when.whole.last) / 2 - c->when.all.first;
    for (int f = 0; f < c->count; f++) by[f] = both(to[f].turn, back(is[f].turn));
    by[middle] = near_to(by[middle], NO_TURN);
    for (int f = middle + 1; f < c->count; f++) by[f] = near_to(by[f], by[f - 1]);
    for (int f = middle - 1; f >= 0; f--) by[f] = near_to(by[f], by[f + 1]);
    for (int f = 0; f < c->count; f++)
        if (share[f] != 0 && !same_quat(is[f].turn, to[f].turn)) is[f].turn = share[f] == 1 ? to[f].turn : unit_quat(both(body_share(by[f], share[f]), is[f].turn));
    free(by);
}
static void lay_places(const struct change *c, int bone, const double *share, struct otherwise *goes)
{
    const struct on_parent *to = c->to->rows[bone];
    struct on_parent *is = other_rows(goes, bone);
    for (int f = 0; f < c->count; f++) if (share[f] != 0 && !same_vec(is[f].place, to[f].place)) is[f].place = share[f] == 1 ? to[f].place : mix_vecs(is[f].place, to[f].place, share[f]);
}

/* ---- Legs ---- */

static const double COMES_DOWN = 0.25;               /* of a leg; further down she would sit */
static const double SOFTLY_DOWN = 0.01;              /* m; within so much of a leg's reach the hips begin to come down */
static const double IS_SEEN = 0.01, TWISTED = 30;    /* m, and degrees: from so much on it is told that hips come down, and that they turn against a foot; less nobody has to know */

/* How much too high a hip is for the foot, m; below 0 if there is room left. */
static double too_high(struct vec hip, struct vec ankle, double most)
{
    double aside = (ankle.x - hip.x) * (ankle.x - hip.x) + (ankle.z - hip.z) * (ankle.z - hip.z);
    return hip.y - ankle.y - sqrt(fmax(most * most - aside, 0));
}
static double softly(double x) { return x >= SOFTLY_DOWN ? x : x <= -SOFTLY_DOWN ? 0 : (x + SOFTLY_DOWN) * (x + SOFTLY_DOWN) / (4 * SOFTLY_DOWN); }

static void see_feet(const struct danced *d, struct foot_way ways[SIDES])
{
    for (int side = 0; side < SIDES; side++) {
        const int foot = d->s->is[on_side(FOOT, side)], toe = d->s->is[on_side(TOE, side)];
        for (int f = 0; f < d->frames; f++) { ways[side].ankle[f] = danced_is_at(d, f, foot); ways[side].ball[f] = danced_is_at(d, f, toe); ways[side].turn[f] = danced_round(d, f, foot); }
    }
}
/* Where they would be if all that is asked for were there, and nothing else of what the kind has made. */
static void see_feet_asked(const struct change *c, struct foot_way ways[SIDES])
{
    struct otherwise asked;
    bool *is_so = room_for(c->her->s.count, sizeof *is_so);
    for (int i = 0; i < c->her->s.count; i++) is_so[i] = is_asked(c, i);
    other_only(&asked, c->to, is_so);
    other_follow(&asked, 0, c->count);
    see_feet(&asked.goes, ways);
    other_only_end(&asked);
    free(is_so);
}

/* By how much the hips come down in each frame so that both legs reach; soon enough before, and so long after, that they never drop at once. */
static double *come_down(const struct change *c, const struct danced *goes, const struct foot_way was[SIDES], const struct foot_way to[SIDES])
{
    enum { AHEAD = 12 };                             /* frames; a fifth of a second to come down, and as long to rise */
    const struct skeleton *s = &c->her->s;
    double *lower = room_for(c->count, sizeof *lower), *most = room_for(c->count, sizeof *most);
    int f;
    for (f = 0; f < c->count; f++) {
        double sum = 0;
        for (int side = 0; side < SIDES; side++) {
            const double reach = leg_long(s, side) * STRETCHED;
            const int hip = s->is[on_side(THIGH, side)];
            const double by = fmax(softly(too_high(danced_is_at(goes, f, hip), to[side].ankle[f], reach)) - softly(too_high(danced_is_at(c->was, f, hip), was[side].ankle[f], reach)), 0);
            sum += by * by * by * by;
        }
        lower[f] = sqrt(sqrt(sum));
    }
    for (f = 0; f < c->count; f++) for (int k = max(f - AHEAD, 0); k <= min(f + AHEAD, c->count - 1); k++) most[f] = fmax(most[f], lower[k]);
    for (f = 0; f < c->count; f++) {
        double sum = 0, all = 0;
        for (int k = -AHEAD; k <= AHEAD; k++) { double counts = 1 + cos(HALF_ROUND * k / (AHEAD + 1)); all += counts; sum += counts * most[max(0, min(f + k, c->count - 1))]; }
        lower[f] = sum / all * (when_from_the_start(&c->when) ? 1 : eased((double)f / AHEAD)) * eased((double)(c->count - 1 - f) / AHEAD);
    }
    free(most);
    return lower;
}

/* Legs that the kind has made go into what is laid as they are, with the small bones round their knees. */
static void take_made(const struct change *c, struct otherwise *goes)
{
    const struct skeleton *s = &c->her->s;
    for (int side = 0; side < SIDES; side++) {
        if (!change_asks(c, CHANGES_LEFT_LEG + side)) continue;
        const struct limb leg = limb_of(s, THIGH, side);
        const int bones[] = { leg.upper, leg.lower, leg.end, s->is[on_side(TOE, side)] };
        for (int k = 0, bone = 0; k < _countof(bones) || small_is_on(c->small_ones, LEGS, side, k - _countof(bones), &bone); k++) {
            if (k < _countof(bones)) bone = bones[k];
            struct on_parent *to = other_rows(goes, bone);
            for (int f = 0; f < c->count; f++) to[f] = *other_at(c->to, f, bone);
        }
    }
}

/* Has the hips come down where a leg is too short, and puts both feet where they are to be. */
enum { MANY = 1000 };                                /* frames: 6 microseconds each. For fewer it takes longer to call the other cores than to do it, as those of all dancers are at work already */
static bool put_legs(struct change *c, struct otherwise *goes, const struct foot_way was[SIDES], const struct foot_way to[SIDES], char *why)
{
    static const double SAME = 1e-7, SHORT = 0.005;    /* m, and of a turn's numbers; m that a foot may fall short without a word */
    const struct skeleton *s = &c->her->s;
    double *lowers = come_down(c, &goes->goes, was, to), down = 0, lacks[SIDES] = { 0 }, twisted = 0;
    int hips = s->is[HIPS], worst = 0, f;
    for (f = 0; f < c->count; f++) if (lowers[f] > down) { down = lowers[f]; worst = f; }
    for (int side = 0; side < SIDES; side++) change_takes_leg(goes, c->small_ones, side);    /* before several cores write to them */
    struct on_parent *of_hips = down > 0 && c->was->placed[hips] ? other_rows(goes, hips) : NULL;
#pragma omp parallel if (c->count >= MANY)
    {
        struct posed p;
        struct quat before[LIMB_JOINTS];
        double lack[SIDES] = { 0 }, twist = 0;
        posed_begin(&p, s);
#pragma omp for schedule(static)
        for (f = 0; f < c->count; f++) {
            const double lower = lowers[f];
            const double faced = body_faces(s, danced_round(c->was, f, hips), hips);
            other_pose_followed(&p, goes, f);
            if (lower > 0 && of_hips) {
                body_put_place(&p, hips, minus(p.at[hips], (struct vec){ 0, lower, 0 }));
                posed_follow(&p);
                of_hips[f].place = p.place[hips];
            }
            for (int side = 0; side < SIDES; side++) {
                struct limb leg = limb_of(s, THIGH, side);
                struct vec ankle = to[side].ankle[f];
                struct quat turn = near_to(to[side].turn[f], p.round[leg.end]);
                if (long_is(minus(p.at[leg.end], ankle)) < SAME && alike(p.round[leg.end], turn) > 1 - SAME * SAME) continue;
                small_joints(c->small_ones, LEGS, side, &p, before);
                lack[side] = fmax(lack[side], limb_put(&p, leg, ankle));
                p.turn[leg.end] = unit_quat(both(back(p.round[leg.lower]), turn));
                twist = fmax(twist, fabs(same_round((body_faces(s, p.round[hips], hips) - faced) - (body_faces(s, turn, leg.end) - body_faces(s, danced_round(c->was, f, leg.end), leg.end)))));
                small_follow(c->small_ones, LEGS, side, before, &p);
                for (int k = 0, bone; small_is_on(c->small_ones, LEGS, side, k, &bone); k++) other_store(&p, bone, goes, f);
                const int bones[] = { leg.upper, leg.lower, leg.end };
                for (int k = 0; k < _countof(bones); k++) other_store(&p, bones[k], goes, f);
                posed_follow(&p);
            }
        }
#pragma omp critical(legs_put)
        { lacks[LEFT] = fmax(lacks[LEFT], lack[LEFT]); lacks[RIGHT] = fmax(lacks[RIGHT], lack[RIGHT]); twisted = fmax(twisted, twist); }
        posed_end(&p);
    }
    free(lowers);
    other_follow(goes, 0, c->count);
    if (down > COMES_DOWN * s->leg)
        return refuse(why, "her legs are too short for that by %.0f cm at frame %d, more than she can go down for; %s.", down * 100, worst + c->when.all.first,
                      c->kind->feet == FEET_GO_OVER ? "to go over to another movement and back she has to stand about still where the change begins and where it ends, or needs longer to come and to go" : "a smaller change, or by with a smaller share, may do");
    if (down > IS_SEEN) change_tell(c, "her hips come down by up to %.0f cm so that her legs reach; ", down * 100);
    for (int side = 0; side < SIDES; side++) if (lacks[side] > SHORT) change_tell(c, "HER %s FOOT " SAYS_TOO_SHORT " by up to %.1f cm; ", side ? "RIGHT" : "LEFT", lacks[side] * 100);
    if (twisted * DEGREES > TWISTED) change_tell(c, "her hips are turned by up to %.0f degrees against a foot, further than they were; ", twisted * DEGREES);
    return true;
}

/* Another movement ends elsewhere than she has to. So its way over the floor is led from where she is at the first frame to where she is at the last; nothing else of it changes. */
static struct vec *lead_over_floor(struct change *c)
{
    const struct skeleton *s = &c->her->s;
    int hips = s->is[HIPS], last = c->count - 1;
    if (c->kind->feet != FEET_GO_OVER || c->line->about != NOT_SAID || !change_asks(c, CHANGES_HIPS) || !c->was->placed[hips]) return NULL;
    struct vec *led = room_for(c->count, sizeof *led), ends[2];
    struct posed p;
    posed_begin(&p, s);
    for (int end = 0; end < 2; end++) {
        other_pose(&p, c->to, end * last);
        ends[end] = minus(danced_is_at(c->was, end * last, hips), p.at[hips]);
        ends[end].y = 0;
    }
    for (int f = 0; f <= last; f++) {
        led[f] = mix_vecs(ends[0], ends[1], (double)f / last);
        other_pose(&p, c->to, f);
        body_put_place(&p, hips, plus(p.at[hips], led[f]));
        other_rows(c->to, hips)[f].place = p.place[hips];
    }
    posed_end(&p);
    return led;
}
static void lead_foot(const struct footing *of, const struct vec *led, struct foot_way *way)    /* one spot for each of its stands */
{
    struct foot_way there, goes;
    struct footing all = *of;
    double *share = room_for(of->count, sizeof *share);
    foot_way_begin(&there, of->count);
    foot_way_begin(&goes, of->count);
    for (int f = 0; f < of->count; f++) { share[f] = 1; there.ankle[f] = plus(way->ankle[f], led[f]); there.ball[f] = plus(way->ball[f], led[f]); there.turn[f] = way->turn[f]; }
    all.share = share;
    all.feet = FEET_KEEP_SPOTS;
    all.ends_too = true;
    foot_goes(&all, way, &there, NULL, &goes);
    for (int f = 0; f < of->count; f++) { way->ball[f] = plus(way->ball[f], minus(goes.ankle[f], way->ankle[f])); way->ankle[f] = goes.ankle[f]; way->turn[f] = goes.turn[f]; }
    foot_way_end(&there);
    foot_way_end(&goes);
    free(share);
}

static bool lay_legs(struct change *c, const double *share, const struct vec *led, struct otherwise *goes, char *why)
{
    static const double TOLD = 0.03;                 /* m; what is nearer than that to where it was asked for is there */
    const struct skeleton *s = &c->her->s;
    bool hips = change_asks(c, CHANGES_HIPS), legs[SIDES] = { change_asks(c, CHANGES_LEFT_FOOT), change_asks(c, CHANGES_RIGHT_FOOT) }, in_time = c->kind->feet == FEET_IN_TIME, *taken = room_for(c->count, sizeof *taken);
    if ((!hips && !legs[LEFT] && !legs[RIGHT]) || (in_time && hips && legs[LEFT] && legs[RIGHT] && !c->ankles[LEFT] && !c->ankles[RIGHT])) { free(taken); return true; }    /* nothing of them, or all of it at once, moves against the floor, and the kind does not say where her feet are to be */
    struct foot_way was[SIDES], would[SIDES], to[SIDES];
    for (int side = 0; side < SIDES; side++) { foot_way_begin(&was[side], c->count); foot_way_begin(&would[side], c->count); foot_way_begin(&to[side], c->count); }
    see_feet(c->was, was);
    if (in_time) { other_follow(c->to, 0, c->count); see_feet(&c->to->goes, would); } else see_feet_asked(c, would);
    struct foot_way made[SIDES];                     /* where the kind has put them */
    for (int side = 0; side < SIDES; side++) foot_way_begin(&made[side], c->count);
    if (c->legs_made) see_feet(&goes->goes, made);
    for (int side = 0; side < SIDES; side++) {
        const struct footing of = { c->count, s->leg, s->at[s->is[on_side(TOE, side)]].y, share, { c->when.whole.first - c->when.all.first, c->when.whole.last - c->when.all.first }, c->kind->feet, when_from_the_start(&c->when), false };
        for (int f = 0; c->ankles[side] && f < c->count; f++) {
            const struct foot_way *turned = of.feet == FEET_KEEP_SPOTS ? &was[side] : &would[side];    /* a foot of her own is turned as before then */
            would[side].ball[f] = plus(turned->ball[f], minus(c->ankles[side][f], turned->ankle[f]));
            would[side].turn[f] = turned->turn[f];
            would[side].ankle[f] = c->ankles[side][f];
        }
        for (int f = 0; led && !c->ankles[side] && f < c->count; f++) {    /* these went along with the hips, and so slide where they stand */
            would[side].ankle[f] = minus(would[side].ankle[f], led[f]);
            would[side].ball[f] = minus(would[side].ball[f], led[f]);
        }
        if (of.feet == FEET_GO_OVER) {               /* another's foot in her shoe: neither its ball nor its ankle goes lower than hers do in these frames */
            double ball = INFINITY, ankle = INFINITY;
            for (int f = 0; f < c->count; f++) { ball = fmin(ball, was[side].ball[f].y); ankle = fmin(ankle, was[side].ankle[f].y); }
            for (int f = 0; f < c->count; f++) { double by = fmax(fmax(ball - would[side].ball[f].y, ankle - would[side].ankle[f].y), 0); would[side].ball[f].y += by; would[side].ankle[f].y += by; }
        }
        if (led && legs[side]) lead_foot(&of, led, &would[side]);
        if (!legs[side]) {
            for (int f = 0; f < c->count; f++) { to[side].ankle[f] = was[side].ankle[f]; to[side].turn[f] = was[side].turn[f]; }
            continue;
        }
        if (c->legs_made) {
            for (int f = 0; f < c->count; f++) { to[side].ankle[f] = made[side].ankle[f]; to[side].turn[f] = made[side].turn[f]; }
            continue;
        }
        struct foot_said said = foot_goes(&of, &was[side], &would[side], taken, &to[side]);
        if (said.kept_back > TOLD) change_tell(c, "her %s foot stands, and so stays up to %.0f cm from where the change alone would have it; ", SIDE[side], said.kept_back * 100);
        if (said.steps) change_tell(c, "her %s foot goes over by %d step%s of its own; ", SIDE[side], said.steps, said.steps == 1 ? "" : "s");
        if (said.kept_up * 1000 > SOLE_MAY_BE_IN) change_tell(c, "her %s foot goes no further down than with by 1, as it would be up to %.0f cm in the floor; ", SIDE[side], said.kept_up * 100);
        double slides = of.feet == FEET_GO_OVER ? foot_slides(&to[side], &was[side], c->count) : 0;
        if (slides > foot_slides(&was[side], &was[side], c->count) + TOLD)
            change_tell(c, "HER %s FOOT " SAYS_SLIDES " by up to %.0f cm%s; ", side ? "RIGHT" : "LEFT", slides * 100, hips ? "" : ", as her hips go on as before: body, or hips,legs, would take them along");
    }
    bool right = put_legs(c, goes, was, to, why);
    for (int side = 0; side < SIDES; side++) { foot_way_end(&was[side]); foot_way_end(&would[side]); foot_way_end(&to[side]); foot_way_end(&made[side]); }
    free(taken);
    return right;
}

bool change_lay(struct change *c, struct otherwise *goes, char *why)
{
    double *share = room_for(c->count, sizeof *share), *late = room_for(c->count, sizeof *late);
    when_share(&c->when, c->line->by, 0, share);
    for (int f = 0; c->kind->comes != SOFTLY && f < c->count; f++) share[f] = 1;
    struct vec *led = lead_over_floor(c);
    for (int k = 0; k < c->to->count; k++) {         /* no other bone goes otherwise */
        const int i = c->to->bones[k];
        if (!is_asked(c, i)) continue;
        if (c->waits[i] > 0) when_share(&c->when, c->line->by, c->waits[i], late);
        if (c->was->turned[i]) lay_turns(c, i, c->waits[i] > 0 ? late : share, goes);
        if (c->was->placed[i]) lay_places(c, i, share, goes);
    }
    bool right = c->kind->comes == BY_ITSELF || joints_hold(c, goes, why);
    if (right && c->legs_made) take_made(c, goes);
    if (right) other_follow(goes, 0, c->count);
    right = right && lay_legs(c, share, led, goes, why);
    free(share);
    free(late);
    free(led);
    return right;
}
