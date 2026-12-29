/* steady_legs.c: the legs of the kind "steady": a foot stops turning and tilting to and fro, and a knee stops swinging in and out about the line from hip to ankle.
 * In:     how she goes in the default outfit, with hips and trunk as they will be; by how many degrees at most a foot may be turned elsewhere, and a knee swung elsewhere
 * Out:    her feet turned the calmest way; on the floor over the same spots and their soles as high as they were, in the air about ankles that go as they did. Her knees swung the calmest way; hips and ankles decide how far they are bent
 * Test:   tests/2_change/test_change_steady.c */
#include "steadied.h"
#include "memory.h"
#include "soles.h"
#include "steady_number.h"
#include "steady_way.h"
#include "said_words.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

/* So many times as far as was said a knee may be swung, tried on a dance: it is about 10 cm off the line that it swings about, so 1 degree of it is 2 mm, and of a foot's turn 2 mm are seen at the heel too.
 * A foot is turned by no more than was said: further, the heels that are lifted and set down in small steps lose too much of their way. */
static const double KNEE_MAY = 1.5;
static const double SURE = 0.001;                    /* m; so much does the hinge of a knee say where the knee points, or a leg that is all but straight would point anywhere */
enum { AHEAD = 12, SHORTLY = 4 };                    /* a foot that is held back gets there, and leaves again, in twice as many frames, 0.4 s: slower than any ripple, so that this makes none; and one that is taken nearer to its hip, by no more than 3 mm, in 0.13 s */

struct steady_legs {
    bool asked[SIDES];
    int frames;
    double *foot[SIDES], *toes[SIDES], *swing[SIDES];    /* of each frame of the ways: how foot and toes are turned in the room, and by how many radians the knee is swung round */
    struct vec *ankle[SIDES];                            /* where the ankle comes, in the default outfit */
    double *nearer[SIDES];                               /* and how far it is taken nearer to the hip for that, m */
    struct sole in_default[SIDES], of_her[SIDES];
    struct known_way *known;
    double degrees, most_foot, most_knee, short_of;      /* degrees as the line says; the most that a foot was turned and a knee swung, radians; and m that a foot could not be reached by */
};

static struct quat turn_at(const double *way, int f) { const double *k = way + (size_t)f * A_TURN; return unit_quat((struct quat){ k[0], k[1], k[2], k[3] }); }
static void put_turn(double *way, int f, struct quat q)    /* written down so that it does not flip from frame to frame */
{
    double *k = way + (size_t)f * A_TURN;
    if (f) q = near_to(q, turn_at(way, f - 1));
    k[0] = q.x, k[1] = q.y, k[2] = q.z, k[3] = q.w;
}
static bool stands_still(const double *way, int frames, int numbers)
{
    for (int i = numbers; i < frames * numbers; i++) if (way[i] != way[i % numbers]) return false;
    return true;
}

/* How a foot is turned against how it is built, as three numbers, radians: which way it points, how far it is tilted and how far it lies on its side. The four numbers of a turn share one lift of a heel among them,
 * each too small a part to be told from a ripple; here all of it is in one. */
enum { FACES_TO, TILTED, LEANS, WAYS_OF_A_FOOT };
static void three_of(struct quat round, struct quat built, double three[WAYS_OF_A_FOOT])
{
    const struct quat against = both(round, back(built));
    const struct vec ahead = turn_vec(against, (struct vec){ 0, 0, 1 });
    three[FACES_TO] = atan2(ahead.x, ahead.z);
    three[TILTED] = atan2(-ahead.y, sqrt(ahead.x * ahead.x + ahead.z * ahead.z));
    const struct quat rest = both(turn_of((struct vec){ -three[TILTED], 0, 0 }), both(turn_up(-three[FACES_TO]), against));
    three[LEANS] = same_round(2 * atan2(rest.z, rest.w));
}
static struct quat turn_of_three(const double three[WAYS_OF_A_FOOT], struct quat built)
{
    return unit_quat(both(both(turn_up(three[FACES_TO]), both(turn_of((struct vec){ three[TILTED], 0, 0 }), turn_of((struct vec){ 0, 0, three[LEANS] }))), built));
}

/* Steadies how a foot or its toes are turned, each of the three by itself. Where they hang all but straight down it is left as it was: which way they point and how they lie are the same there, and both jump. */
static void steady_turn(double *way, int frames, struct quat built, double degrees, struct known_way *known)
{
    static const double STEEP = 50, UPRIGHT = 70;    /* degrees of tilt: from the first on less is taken, from the second on nothing */
    if (stands_still(way, frames, A_TURN)) return;
    double *of[WAYS_OF_A_FOOT], *tilts = room_for(frames, sizeof *tilts);
    for (int k = 0; k < WAYS_OF_A_FOOT; k++) of[k] = room_for(frames, sizeof **of);
    for (int f = 0; f < frames; f++) {
        double three[WAYS_OF_A_FOOT];
        three_of(turn_at(way, f), built, three);
        for (int k = 0; k < WAYS_OF_A_FOOT; k++) of[k][f] = f ? of[k][f - 1] + same_round(three[k] - of[k][f - 1]) : three[k];    /* written down so that it does not jump by a whole round */
        tilts[f] = fabs(three[TILTED]) * DEGREES;
    }
    for (int k = 0; k < WAYS_OF_A_FOOT; k++) steady_number(of[k], frames, degrees / DEGREES, k != FACES_TO, known ? known + k : NULL);
    for (int f = 0; f < frames; f++) {
        const double three[WAYS_OF_A_FOOT] = { of[FACES_TO][f], of[TILTED][f], of[LEANS][f] };
        const struct quat was = turn_at(way, f);
        put_turn(way, f, turn_by_share(was, near_to(turn_of_three(three, built), was), fades(tilts[f], STEEP, UPRIGHT)));
    }
    for (int k = 0; k < WAYS_OF_A_FOOT; k++) free(of[k]);
    free(tilts);
}

/* Where the ankle comes under a foot that is so turned: on the floor so that the ball stays over its spot, in the air where it was, and in between a share of both. In the air a ball has no spot,
 * and to keep its way would hand every tremble of the foot on to the ankle, and so to the knee. */
static struct vec ankle_under(const struct sole *sole, const struct posed *was, int side, struct quat foot, struct quat toes)
{
    static const double ON_FLOOR = 0.01, IN_AIR_FROM = 0.05;    /* m that the lowest point of the shoe is up: what stands is up to 1 cm off the floor in the readings; and over 4 cm more a foot goes from the one to the other in some frames, and not in one */
    const int ankle = was->s->is[on_side(FOOT, side)], toe = was->s->is[on_side(TOE, side)];
    const double up = sole_lowest(sole, was->at[ankle], was->round[ankle], was->at[toe], was->round[toe]);
    return mix_vecs(sole_over_ball(sole, was, side, foot, toes), was->at[ankle], eased((up - ON_FLOOR) / (IN_AIR_FROM - ON_FLOOR)));
}

/* So far an ankle may be taken nearer to its hip, m, so that a leg that is all but straight gets no straighter: a shoe that is 3 mm off the floor is not seen, a knee that snaps is. */
static const double SLACK = 0.003;
static struct vec nearer(struct vec ankle, struct vec hip, double by) { return plus(ankle, times(unit_vec(minus(hip, ankle)), by)); }

/* Bends her leg so that its ankle comes there, swings the knee round the line from hip to ankle by so much, and turns foot and toes so in the room. */
static double put_leg(struct posed *p, int side, struct vec ankle, struct quat foot, struct quat toes, double swing)
{
    const struct skeleton *s = p->s;
    const struct limb leg = limb_of(s, THIGH, side);
    const int toe = s->is[on_side(TOE, side)];
    const double short_of = limb_put(p, leg, ankle);
    if (swing != 0) {
        body_turn(p, leg.upper, turn_of(times(unit_vec(minus(p->at[leg.end], p->at[leg.upper])), swing)));    /* hip and ankle stay, as both lie on that line */
        posed_follow(p);
    }
    p->turn[leg.end] = unit_quat(both(back(p->round[leg.lower]), foot));
    p->turn[toe] = unit_quat(both(back(foot), toes));
    posed_follow(p);
    return short_of;
}

/* What a frame of a foot's way needs of her, for one core at a time. */
struct seen { struct posed was, p; struct quat *round; };
static struct seen seen_begin(const struct ways *w)
{
    const struct skeleton *s = &w->in_default.her->s;
    struct seen see = { .round = room_for(s->count, sizeof *see.round) };
    posed_begin(&see.was, s);
    posed_begin(&see.p, s);
    return see;
}
static void seen_end(struct seen *see)
{
    posed_end(&see->was);
    posed_end(&see->p);
    free(see->round);
}

/* How much of the turn of a foot has to go in this frame so that the leg gets no straighter than so long; see holds its pose. */
static double too_much(const struct steady_legs *l, const struct seen *see, int side, int f, const double *as_it_was, const double *toes_as_were, double reaches_by)
{
    enum { HALVINGS = 16 };                          /* then the share is known to a 65,000th, far finer than anybody sees */
    const struct vec hip = see->p.at[see->p.s->is[on_side(THIGH, side)]];
    double fits = 0, too_far = 1;
    for (int k = 0; k <= HALVINGS; k++) {
        const double share = k ? (fits + too_far) / 2 : 1;
        const struct quat turned = turn_by_share(turn_at(as_it_was, f), turn_at(l->foot[side], f), share), of_toes = turn_by_share(turn_at(toes_as_were, f), turn_at(l->toes[side], f), share);
        const bool reaches = long_is(minus(hip, ankle_under(&l->in_default[side], &see->was, side, turned, of_toes))) <= reaches_by + SLACK;
        if (reaches) fits = share; else too_far = share;
        if (!k && reaches) break;
    }
    return 1 - fits;
}

/* Where the leg is all but straight, so much of the way of its foot is taken that it gets no straighter, and no more than that shortly before and after. */
static void hold_back(struct steady_legs *l, const struct ways *w, int side, const double *as_it_was, const double *toes_as_were)
{
    const int hip = w->in_default.her->s.is[on_side(THIGH, side)];
    double *takes = room_for(l->frames, sizeof *takes), *reaches_by = room_for(l->frames, sizeof *reaches_by);
    struct vec *hips = room_for(l->frames, sizeof *hips);
    int f;
#pragma omp parallel
    {
        struct seen see = seen_begin(w);
#pragma omp for schedule(static)
        for (f = 0; f < l->frames; f++) {
            ways_pose(w, f, &see.was, &see.p, see.round);
            hips[f] = see.p.at[hip];
            reaches_by[f] = leg_may_reach(&see.was, side);
            takes[f] = too_much(l, &see, side, f, as_it_was, toes_as_were, reaches_by[f]);
        }
        seen_end(&see);
    }
    widen_softly(takes, l->frames, AHEAD);
    for (f = 0; f < l->frames; f++) {                /* one after another, as each is written down near to the one before */
        put_turn(l->foot[side], f, turn_by_share(turn_at(as_it_was, f), turn_at(l->foot[side], f), 1 - takes[f]));
        put_turn(l->toes[side], f, turn_by_share(turn_at(toes_as_were, f), turn_at(l->toes[side], f), 1 - takes[f]));
    }
#pragma omp parallel
    {
        struct seen see = seen_begin(w);
#pragma omp for schedule(static)
        for (f = 0; f < l->frames; f++) {
            ways_pose(w, f, &see.was, &see.p, see.round);
            l->ankle[side][f] = ankle_under(&l->in_default[side], &see.was, side, turn_at(l->foot[side], f), turn_at(l->toes[side], f));
            l->nearer[side][f] = limit(long_is(minus(hips[f], l->ankle[side][f])) - reaches_by[f], 0, SLACK);
        }
        seen_end(&see);
    }
    widen_softly(l->nearer[side], l->frames, SHORTLY);
    for (f = 0; f < l->frames; f++) l->ankle[side][f] = nearer(l->ankle[side][f], hips[f], l->nearer[side][f]);
    free(takes);
    free(reaches_by);
    free(hips);
}

static struct known_way *known_of(const struct steady_legs *l, int side, int way) { return l->known ? l->known + side * WAYS_OF_LEGS / SIDES + way : NULL; }

static void steady_foot(struct steady_legs *l, const struct ways *w, int side)
{
    const struct skeleton *s = &w->in_default.her->s;
    const int foot = s->is[on_side(FOOT, side)], toe = s->is[on_side(TOE, side)];
    const size_t numbers = (size_t)l->frames * A_TURN;
    double *as_it_was = room_for(numbers, sizeof *as_it_was), *toes_as_were = room_for(numbers, sizeof *toes_as_were);
    struct quat *turned = room_for(l->frames, sizeof *turned), *toes = room_for(l->frames, sizeof *toes);
    int f;
    l->foot[side] = room_for(numbers, sizeof **l->foot);
    l->toes[side] = room_for(numbers, sizeof **l->toes);
    l->swing[side] = room_for(l->frames, sizeof **l->swing);
    l->ankle[side] = room_for(l->frames, sizeof **l->ankle);
    l->nearer[side] = room_for(l->frames, sizeof **l->nearer);
#pragma omp parallel
    {
        struct seen see = seen_begin(w);
#pragma omp for schedule(static)
        for (f = 0; f < l->frames; f++) { ways_pose(w, f, &see.was, &see.p, see.round); turned[f] = see.was.round[foot]; toes[f] = see.was.round[toe]; }
        seen_end(&see);
    }
    for (f = 0; f < l->frames; f++) { put_turn(as_it_was, f, turned[f]); put_turn(toes_as_were, f, toes[f]); }
    memcpy(l->foot[side], as_it_was, numbers * sizeof *as_it_was);
    memcpy(l->toes[side], toes_as_were, numbers * sizeof *toes_as_were);
    steady_turn(l->foot[side], l->frames, s->round[foot], l->degrees, known_of(l, side, 0));
    steady_turn(l->toes[side], l->frames, s->round[toe], l->degrees, known_of(l, side, WAYS_OF_A_FOOT));    /* by itself, so that toes that lie flat stay flat while the heel is steadied */
    hold_back(l, w, side, as_it_was, toes_as_were);
    free(turned);
    free(toes);
    free(as_it_was);
    free(toes_as_were);
}

struct steady_legs *steady_legs_feet(const struct ways *w, double degrees, struct known_way *known)
{
    const struct change *c = &w->in_default;
    const bool asked[SIDES] = { change_asks(c, CHANGES_LEFT_LEG), change_asks(c, CHANGES_RIGHT_LEG) };
    int side;
    if (!(degrees > 0) || (!asked[LEFT] && !asked[RIGHT])) return NULL;
    struct steady_legs *l = room_for(1, sizeof *l);
    l->frames = w->frames;
    l->degrees = degrees;
    l->known = known;
    memcpy(l->asked, asked, sizeof asked);
    soles_take(c->her, l->in_default);
#pragma omp parallel for
    for (side = 0; side < SIDES; side++) if (l->asked[side]) steady_foot(l, w, side);
    return l;
}

bool steady_legs_ankle(const struct steady_legs *l, int side, int f, struct vec *ankle)
{
    if (!l || !l->asked[side]) return false;
    *ankle = l->ankle[side][f];
    return true;
}

/* Which way the knee points from the line between hip and ankle, 1 long. */
static struct vec knee_side(const struct posed *p, int side, struct vec *line)
{
    const struct limb leg = limb_of(p->s, THIGH, side);
    *line = unit_vec(minus(p->at[leg.end], p->at[leg.upper]));
    const struct vec off = without(minus(p->at[leg.lower], p->at[leg.upper]), *line), hinge = without(across(turn_vec(p->round[leg.lower], (struct vec){ 0, 0, 1 }), *line), *line);
    return unit_vec(plus_times(off, unit_vec(hinge), inner(hinge, off) < 0 ? -SURE : SURE));
}

/* The way of a knee is one number: how far it is swung round the line from hip to ankle, radians. It is counted from a way square to that line, which starts out to the front of the stage and is carried
 * along from frame to frame without ever turning about the line: so it is there however a leg is held, and a turn of all of her counts as a swing, which is large and stays. */
static void swings_of(const struct steady_legs *l, const struct ways *w, int side, double *way)
{
    struct vec *points = room_for(l->frames, sizeof *points), *lines = room_for(l->frames, sizeof *lines), from = { 0, 0, 1 };
    int f;
#pragma omp parallel
    {
        struct seen see = seen_begin(w);
#pragma omp for schedule(static)
        for (f = 0; f < l->frames; f++) {
            ways_pose(w, f, &see.was, &see.p, see.round);
            put_leg(&see.p, side, l->ankle[side][f], turn_at(l->foot[side], f), turn_at(l->toes[side], f), 0);
            points[f] = knee_side(&see.p, side, &lines[f]);
        }
        seen_end(&see);
    }
    for (f = 0; f < l->frames; f++) {
        from = unit_vec(without(from, lines[f]));
        const double is = atan2(inner(points[f], across(lines[f], from)), inner(points[f], from));
        way[f] = f ? way[f - 1] + same_round(is - way[f - 1]) : is;    /* written down so that it does not jump by a whole round */
    }
    free(points);
    free(lines);
}

void steady_legs_knees(struct steady_legs *l, const struct ways *w)
{
    int side;
#pragma omp parallel for
    for (side = 0; side < SIDES; side++) {
        if (!l->asked[side]) continue;
        double *way = l->swing[side], *as_it_was = room_for(l->frames, sizeof *as_it_was);
        swings_of(l, w, side, way);
        memcpy(as_it_was, way, l->frames * sizeof *way);
        steady_number(way, l->frames, l->degrees * KNEE_MAY / DEGREES, false, known_of(l, side, 2 * WAYS_OF_A_FOOT));
        for (int f = 0; f < l->frames; f++) way[f] -= as_it_was[f];
        free(as_it_was);
    }
}

void steady_legs_free(struct steady_legs *l)
{
    if (!l) return;
    for (int side = 0; side < SIDES; side++) { free(l->foot[side]); free(l->toes[side]); free(l->swing[side]); free(l->ankle[side]); free(l->nearer[side]); }
    soles_free(l->in_default);
    free(l);
}

void steady_legs_begin(struct steady_legs *l, const struct body *hers)
{
    if (!l) return;
    soles_take(hers, l->of_her);
    l->most_foot = l->most_knee = l->short_of = 0;
}

void steady_legs_lay(struct steady_legs *l, const struct ways *w, struct change *c, const struct posed *p, int f, double share)
{
    const struct skeleton *s = &c->her->s;
    const int at = f + AROUND;
    double most_foot = 0, most_knee = 0, short_of = 0;
    if (share == 0) return;
    struct posed was, there, now;
    struct quat *turns = room_for(s->count, sizeof *turns);
    posed_begin(&was, s);
    posed_begin(&there, &w->in_default.her->s);
    posed_begin(&now, s);
    posed_take(&was, c->was, f);
    change_pose_at(&w->in_default, c->when.all.first + f, &there);
    posed_take(&now, c->was, f);
    for (int i = 0; i < s->count; i++) {             /* hips and trunk as far as they will have gone, as lay.c has it */
        if (!same_quat(p->turn[i], was.turn[i])) now.turn[i] = turn_by_share(was.turn[i], p->turn[i], share);
        if (!same_vec(p->place[i], was.place[i])) now.place[i] = mix_vecs(was.place[i], p->place[i], share);
    }
    posed_follow(&now);
    for (int side = 0; side < SIDES; side++) {
        if (!l->asked[side]) continue;
        const int foot = s->is[on_side(FOOT, side)], toe = s->is[on_side(TOE, side)], there_foot = w->in_default.her->s.is[on_side(FOOT, side)], there_toe = w->in_default.her->s.is[on_side(TOE, side)];
        /* In another outfit each goes on being turned against that of the default outfit as it was. */
        const struct quat to = unit_quat(both(both(was.round[foot], back(there.round[there_foot])), turn_at(l->foot[side], at))), of_toes = unit_quat(both(both(was.round[toe], back(there.round[there_toe])), turn_at(l->toes[side], at)));
        const struct quat goes = turn_by_share(was.round[foot], near_to(to, was.round[foot]), share), toes = turn_by_share(was.round[toe], near_to(of_toes, was.round[toe]), share);
        const struct limb leg = limb_of(s, THIGH, side);
        memcpy(turns, now.turn, s->count * sizeof *turns);
        const struct vec ankle = nearer(ankle_under(&l->of_her[side], &was, side, goes, toes), now.at[leg.upper], share * l->nearer[side][at]);
        short_of = fmax(short_of, put_leg(&now, side, ankle, goes, toes, share * l->swing[side][at]));
        most_knee = fmax(most_knee, fabs(share * l->swing[side][at]));
        most_foot = fmax(most_foot, long_is(line_of(both(goes, back(was.round[foot])))));
        small_follow(c->small_ones, LEGS, side, turns, &now);
        for (int k = 0, bone; small_is_on(c->small_ones, LEGS, side, k, &bone); k++) body_store(&now, bone, c->to, f);
        const int bones[] = { leg.upper, leg.lower, leg.end, toe };
        for (int k = 0; k < _countof(bones); k++) body_store(&now, bones[k], c->to, f);
    }
    posed_end(&was);
    posed_end(&there);
    posed_end(&now);
    free(turns);
#pragma omp critical(legs_laid)                      /* several frames are laid at once */
    { l->most_foot = fmax(l->most_foot, most_foot); l->most_knee = fmax(l->most_knee, most_knee); l->short_of = fmax(l->short_of, short_of); }
}

void steady_legs_end(struct steady_legs *l, struct change *c)
{
    static const double SHORT = 0.005;               /* m that a foot may fall short without a word */
    if (!l) return;
    soles_free(l->of_her);
    if (l->most_foot > 0 || l->most_knee > 0) change_tell(c, "her feet are turned up to %.1f degrees elsewhere, and her knees swung up to %.1f; ", l->most_foot * DEGREES, l->most_knee * DEGREES);
    if (l->short_of > SHORT) change_tell(c, "A FOOT of hers " SAYS_TOO_SHORT " by up to %.1f cm; ", l->short_of * 100);
}
