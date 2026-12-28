/* reach.c: puts a hand where the dance's text says that it is: at a cheek, at a hip, or in the hand of another dancer.
 * In:     how the dancers' own bones go in a stretch, where each stands, and the lines "reach" of the dance's text
 * Out:    the same with those arms bent for it: first the shoulder girdle helps a little, then the elbow bends, one way only. It comes and goes softly
 * Test:   tests/2_carry/test_reach.c */
#include "reach.h"
#include "arm.h"
#include "memory.h"
#include "skin.h"
#include "touch.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double SAME_POINT = 0.001;              /* m: points of the skin that lie nearer to each other are asked for once */
enum { RING_MOST = SIDES * MOST_DANCERS };           /* hands that can go one to the other */
const double SHORT_NOT_TOLD = 0.001;

/* Of the left side; x to her right, as she is built: to where the elbow goes. */
static const struct vec ELBOW[REACHES_WORDS] = { { -0.5, -1, 0.7 }, { -1, 0, -0.7 }, { 0, -0.4, -1 } };
static const double CHEEK_UNDER_EYE = 0.9, CHEEK_THICK = 0.3;  /* of the way from eye to eye: so far under them the middle of a cheek is, give or take */
static const double HIP_OVER_LEG = 0.2, HIP_THICK = 0.04;    /* of the length of a leg, and m: so far over its joint a hand on a hip lies, give or take; a skirt begins below */

static struct vec for_side(struct vec v, int side) { return side == LEFT ? v : (struct vec){ -v.x, v.y, v.z }; }

/* ---- Where her cheeks and hips are ---- */

static void find_spots(const struct character *c, const struct skin *skin, enum reaches what, int part, struct reaching *her)
{
    const struct skeleton *s = her->skeleton;
    struct vector *at = room_for(skin->count, sizeof *at);
    int bone = s->is[part];
    skin_as_built(c, skin, at);
    for (int side = 0; side < SIDES; side++) {
        struct spot_on_her *spot = &her->spots[what][side];
        struct vec out = touch_out(what, side), had = plus(turn_vec(s->round[bone], spot->at), s->at[bone]);
        double most = long_is(spot->out) > 0 ? inner(had, out) : -INFINITY, middle = s->at[s->is[on_side(THIGH, side)]].y + HIP_OVER_LEG * s->leg, thick = HIP_THICK;
        if (what == REACHES_CHEEK) {
            struct vec eye = s->at[s->is[EYE]], other = s->at[s->is[on_side(EYE, RIGHT)]];
            middle = eye.y - long_is(minus(eye, other)) * CHEEK_UNDER_EYE;
            thick = long_is(minus(eye, other)) * CHEEK_THICK;
        }
        for (int i = 0; i < skin->count; i++) {
            struct vec p = { at[i].x, at[i].y, at[i].z };
            if (inner(p, out) <= most || fabs(p.y - middle) > thick) continue;
            most = inner(p, out);
            *spot = (struct spot_on_her){ turn_vec(back(s->round[bone]), minus(p, s->at[bone])), turn_vec(back(s->round[bone]), out) };
        }
    }
    free(at);
}

void reach_spots(const struct character *c, struct reaching *her)
{
    struct skin skin;
    skin_choose_look(c, LOOK_FACE, &skin);
    find_spots(c, &skin, REACHES_CHEEK, HEAD, her);
    skin_free(&skin);
    skin_choose(c, skin_is_clothes, SAME_POINT, 1, &skin);
    find_spots(c, &skin, REACHES_HIP, PELVIS, her);
    skin_free(&skin);
}

/* ---- Two hands that go to each other ---- */

static bool is_back(const struct reach_text *one, const struct reach_text *other)
{
    return other->what == REACHES_HAND && one->dancer == other->other && one->side == other->other_side && one->other == other->dancer && one->other_side == other->side
        && one->frames.first <= other->frames.last && other->frames.first <= one->frames.last;
}

/* Half way between the two palms, or as near to that as both arms reach. */
static struct vec meeting(const struct posed *poses, const struct reaching *all, const struct reach_text *r)
{
    static const double ARM_REACHES = 0.92;    /* of its length: the last bit it gives only slowly, and a bent wrist takes some */
    enum { TIMES = 40 };                       /* first within one's reach, then within the other's, until both agree */
    const int who[] = { r->dancer, r->other }, side[] = { r->side, r->other_side };
    struct vec shoulder[2], palm[2];
    double far[2];
    for (int i = 0; i < 2; i++) {
        const struct skeleton *s = all[who[i]].skeleton;
        struct limb arm = limb_of(s, UPPER_ARM, side[i]);
        shoulder[i] = plus(poses[who[i]].at[arm.upper], all[who[i]].mark);
        palm[i] = plus(palm_at(&poses[who[i]], side[i]), all[who[i]].mark);
        far[i] = (long_is(s->place[arm.lower]) + long_is(s->place[arm.end]) + long_is(arm_grip(s, side[i]))) * ARM_REACHES;
    }
    struct vec at = mix_vecs(palm[0], palm[1], 0.5);
    for (int time = 0; time < TIMES; time++) {
        struct vec within[2];
        for (int i = 0; i < 2; i++) {
            struct vec way = minus(at, shoulder[i]);
            within[i] = long_is(way) > far[i] ? plus_times(shoulder[i], unit_vec(way), far[i]) : at;
        }
        at = mix_vecs(within[0], within[1], 0.5);    /* of both alike, so that it is the same point whoever asks */
    }
    return at;
}

static double is_there(const struct reach_text *r, int f) { return touch_there(r->frames, f); }

/* How much of 1 a hand goes to where both meet, and not to where the other hand is: while both lines hold. If hers holds longer than the other's, she goes over softly from the one to the other. */
static double both_go(const struct reach_text *r, const struct reach_text *other, int f)
{
    struct frames both = { max(r->frames.first, other->frames.first), min(r->frames.last, other->frames.last) };
    int softly = min(both.last - both.first, TOUCH_COMES);
    double share = 1;
    f = max(r->frames.first, min(f, r->frames.last));        /* on its way there, and back, it goes as where it is held first, and last */
    if (f < both.first || f > both.last) return 0;
    if (softly && both.first > r->frames.first) share *= eased((double)(f - both.first) / softly);
    if (softly && both.last < r->frames.last) share *= eased((double)(both.last - f) / softly);
    return share;
}

struct meets { double share; struct vec at, looks; };    /* of a line in a frame: how much of 1 she goes there; where; and how her palm looks */

static struct goal goal_of(const struct reaching *all, const struct posed *poses, const struct reach_text *r, const struct meets *meets)
{
    const struct reaching *her = &all[r->dancer];
    const struct posed *p = &poses[r->dancer], *other = &poses[r->other];
    int chest = her->skeleton->is[SPINE2];
    struct goal g = { .elbow = turn_vec(both(p->round[chest], back(her->skeleton->round[chest])), for_side(ELBOW[r->what], r->side)) };
    if (r->what != REACHES_HAND) {
        const struct spot_on_her *spot = &her->spots[r->what][r->side];
        int bone = her->skeleton->is[r->what == REACHES_CHEEK ? HEAD : PELVIS];
        g.at = plus(p->at[bone], turn_vec(p->round[bone], spot->at));
        g.palm = times(turn_vec(p->round[bone], spot->out), -1);
        return g;
    }
    struct vec there = plus(palm_at(other, r->other_side), all[r->other].mark), looks = times(palm_looks(other, r->other_side), -1);
    g.at = minus(meets->share >= 1 ? meets->at : mix_vecs(there, meets->at, meets->share), her->mark);
    g.palm = meets->share >= 1 ? meets->looks : meets->share > 0 ? unit_vec(mix_vecs(looks, meets->looks, meets->share)) : looks;
    return g;
}

/* So hard it is for both wrists, over all the frames in which they are held, if the palms look so at one another; 2 if all is at its end. */
static double strain(const struct reaching *all, struct posed *poses, const struct reach_text *const pair[2], struct frames held, struct vec looks)
{
    enum { EVERY = 10 };                       /* frames; an arm goes softly */
    double sum = 0;
    int asked = 0;
    for (int f = held.first; f <= held.last; f += EVERY, asked++) {
        for (int i = 0; i < 2; i++) posed_take(&poses[pair[i]->dancer], all[pair[i]->dancer].moves, f);
        struct vec at = meeting(poses, all, pair[0]);
        for (int i = 0; i < 2; i++) {
            struct meets to = { 1, at, times(looks, i ? -1 : 1) };
            struct posed *p = &poses[pair[i]->dancer];
            posed_take(p, all[pair[i]->dancer].moves, f);
            struct goal g = goal_of(all, poses, pair[i], &to);
            sum += arm_strain(p, pair[i]->side, &g);
        }
    }
    return sum / asked;
}

/* Two palms that meet look at one another the same way as long as they are together: so a hand does not turn with what the reading shakes. It is the way that is easiest
 * for both wrists, and among those that are alike the one that was read most. As it was read alone, a hand might have to go further round than any wrist does. */
static struct vec looks_while_held(const struct reaching *all, struct posed *poses, const struct reach_text *r, const struct reach_text *other, struct frames held)
{
    enum { WAYS = 200 };                       /* some 10 degrees from one to the next, on half a ball; the other half are the same the other way about */
    static const double AS_READ = 0.3;         /* so much a way that is square to what was read counts, beside the strain */
    static const double GOLDEN = 2.39996322972865332;
    bool turned = r->dancer * SIDES + r->side > other->dancer * SIDES + other->side;    /* the same whichever of both asks */
    const struct reach_text *const pair[2] = { turned ? other : r, turned ? r : other };
    struct vec sum = { 0 }, best = UPWARDS;
    double least = INFINITY;
    held = (struct frames){ max(held.first, 0), min(held.last, all[r->dancer].moves->frames - 1) };
    if (held.last < held.first) return UPWARDS;
    for (int f = held.first; f <= held.last; f++) {
        for (int i = 0; i < 2; i++) posed_take(&poses[pair[i]->dancer], all[pair[i]->dancer].moves, f);
        sum = plus(sum, minus(palm_looks(&poses[pair[0]->dancer], pair[0]->side), palm_looks(&poses[pair[1]->dancer], pair[1]->side)));
    }
    struct vec read = long_is(sum) > 0 ? unit_vec(sum) : UPWARDS;
    for (int i = 0; i < WAYS * 2; i++) {
        double y = (i / 2 + 0.5) / WAYS, wide = sqrt(1 - y * y), round = i / 2 * GOLDEN;
        struct vec way = times((struct vec){ wide * cos(round), y, wide * sin(round) }, i % 2 ? -1 : 1);
        double is = strain(all, poses, pair, held, way) + AS_READ * (1 - inner(way, read));
        if (is >= least) continue;
        least = is;
        best = way;
    }
    return times(best, turned ? -1 : 1);
}

/* By how the arms were read, so that it is the same whoever asks, and whatever becomes of them. */
static struct meets *find_meeting(const struct reaching *all, struct posed *poses, const struct reach_text *lines, int line_count, int nth, int frames)
{
    const struct reach_text *r = &lines[nth];
    struct meets *to = room_for(frames, sizeof *to);
    for (int k = 0; k < line_count && r->what == REACHES_HAND; k++) {
        if (!is_back(r, &lines[k])) continue;
        struct vec looks = looks_while_held(all, poses, r, &lines[k], (struct frames){ max(r->frames.first, lines[k].frames.first), min(r->frames.last, lines[k].frames.last) });
        for (int f = 0; f < frames; f++) {
            double share = is_there(r, f) > 0 ? both_go(r, &lines[k], f) : 0;
            if (share <= to[f].share) continue;
            posed_take(&poses[r->dancer], all[r->dancer].moves, f);
            posed_take(&poses[r->other], all[r->other].moves, f);
            to[f] = (struct meets){ share, meeting(poses, all, r), looks };
        }
    }
    return to;
}

/* ---- All of them ---- */

/* From where the hand is held outwards, so that both ways begin with what was chosen there. Gives back by how much the arm is too short while it is held, m. */
static double put_line(struct reaching *her, struct posed *p, const struct reach_text *r, const struct goal *goals, const double *share, int frames)
{
    int held = (int)limit(r->frames.first, 0, frames - 1);
    struct arm_way there = { false }, before = there;
    double lacks = 0;
    if (!her->share[r->side]) her->share[r->side] = room_for(frames, sizeof *her->share[r->side]);
    for (int step = 1; step >= -1; step -= 2) for (int f = step > 0 ? held : held - 1; f >= 0 && f < frames && is_there(r, f) > 0; f += step) {
        double by = share[f] * is_there(r, f), off;
        posed_take(p, her->moves, f);
        off = arm_put(her->skeleton, her->moves, p, r->side, f, &goals[f], by, step > 0 ? &there : &before);
        if (by >= 1) lacks = fmax(lacks, off);
        her->share[r->side][f] = fmax(her->share[r->side][f], by);
        if (f == held) { before = there; before.begun = true; }
    }
    return lacks;
}

/* As it came out: in which frames the hand is held wholly, and how far it is from where it is to be. */
static struct reached look_at(const struct reaching *all, struct posed *poses, const struct reach_text *r, const double *share, int frames, bool too_short)
{
    static const struct meets NOWHERE = { 0 };               /* it is asked where the other hand is, and not where they were to meet */
    struct reached is = { { 0, -1 }, 0, too_short };
    for (int f = max(r->frames.first, 0); f <= min(r->frames.last, frames - 1); f++) {
        if (share[f] < 1) continue;
        if (is.held.last < is.held.first) is.held.first = f;
        is.held.last = f;
        posed_take(&poses[r->dancer], all[r->dancer].moves, f);
        if (r->what == REACHES_HAND) posed_take(&poses[r->other], all[r->other].moves, f);
        is.off = fmax(is.off, long_is(minus(palm_at(&poses[r->dancer], r->side), goal_of(all, poses, r, &NOWHERE).at)));
    }
    return is;
}

static void copy_turns(struct moves *to, const struct moves *from, const struct skeleton *s)
{
    for (int i = 0; i < s->count; i++) if (from->turns[i]) memcpy(moves_turn(to, s, i), from->turns[i], from->frames * sizeof *from->turns[i]);
}

/* Where a hand goes to one that itself goes somewhere, it can only be known where that is once that has come there. So all is done over from how it was read, each time by
 * where the hands came to the time before, until nothing changes: of a row of hands each time one more is right. Two of which the one comes as the other lets go
 * would change places for ever; so after as many times as a row can have hands each goes only half way to where the other was, and they come together. */
void reach_put(struct reaching *all, int count, const struct reach_text *lines, int line_count, const double *share, int frames, struct reached *reached)
{
    static const double SETTLED = 1e-7;                      /* m; far less than anybody sees */
enum { TIMES = 100 };                                    /* seldom more than three are needed; those two need them */
    struct posed *poses = room_for(count, sizeof *poses);
    struct moves *read = room_for(count, sizeof *read);
    struct goal **goals = room_for(line_count, sizeof *goals);
    struct meets **meets = room_for(line_count, sizeof *meets);
    bool *too_short = room_for(line_count, sizeof *too_short);
    for (int i = 0; i < count; i++) {
        posed_begin(&poses[i], all[i].skeleton);
        moves_begin(&read[i], all[i].skeleton, frames);
        copy_turns(&read[i], all[i].moves, all[i].skeleton);
    }
    for (int i = 0; i < line_count; i++) {
        goals[i] = room_for(frames, sizeof *goals[i]);
        meets[i] = find_meeting(all, poses, lines, line_count, i, frames);
    }
    for (int time = 0; time < TIMES; time++) {
        double changed = 0;
        for (int f = 0; f < frames; f++) {
            bool any = false;
            for (int i = 0; i < line_count; i++) any |= is_there(&lines[i], f) > 0;
            for (int i = 0; i < count && any; i++) posed_take(&poses[i], all[i].moves, f);
            for (int i = 0; i < line_count; i++) {
                if (is_there(&lines[i], f) <= 0) continue;
                struct goal g = goal_of(all, poses, &lines[i], &meets[i][f]);
                if (time > RING_MOST) g.at = mix_vecs(g.at, goals[i][f].at, 0.5);
                changed = fmax(changed, fmax(long_is(minus(g.at, goals[i][f].at)), long_is(minus(g.palm, goals[i][f].palm))));
                goals[i][f] = g;
            }
        }
        if (time && changed < SETTLED) break;
        for (int i = 0; i < count; i++) copy_turns(all[i].moves, &read[i], all[i].skeleton);
        for (int i = 0; i < line_count; i++) too_short[i] = put_line(&all[lines[i].dancer], &poses[lines[i].dancer], &lines[i], goals[i], share, frames) > SHORT_NOT_TOLD;
    }
    for (int i = 0; i < line_count; i++) reached[i] = look_at(all, poses, &lines[i], share, frames, too_short[i]);
    for (int i = 0; i < count; i++) { posed_end(&poses[i]); moves_free(&read[i]); }
    for (int i = 0; i < line_count; i++) { free(goals[i]); free(meets[i]); }
    free(poses);
    free(read);
    free(goals);
    free(meets);
    free(too_short);
}

/* ---- What cannot be done ---- */

/* From one line on to that of the hand that it goes to, until it comes back to where it began. Gives back how many lines are in the ring, or 0. */
static int ring_from(const struct dance_text *t, int row[RING_MOST], int long_now, struct frames *when)
{
    const struct reach_text *r = &t->reaches[row[long_now - 1]];
    for (int k = 0; k < t->reach_count; k++) {
        const struct reach_text *next = &t->reaches[k];
        struct frames both = { max(when->first, next->frames.first), min(when->last, next->frames.last) }, was = *when;
        if (next->what != REACHES_HAND || next->dancer != r->other || next->side != r->other_side || both.first > both.last || is_back(r, next)) continue;
        if (k == row[0]) return long_now;
        if (long_now == RING_MOST) continue;
        *when = both;
        row[long_now] = k;
        int found = ring_from(t, row, long_now + 1, when);
        if (found) return found;
        *when = was;
    }
    return 0;
}

bool reach_can_be(const struct dance_text *t, char why[REASON_ROOM])
{
    static const char *const SIDE[SIDES] = { "left", "right" };
    for (int i = 0; i < t->reach_count; i++) {
        int row[RING_MOST] = { i }, at = 0;
        struct frames when = t->reaches[i].frames;
        char who[REASON_ROOM] = "";
        int found = t->reaches[i].what == REACHES_HAND ? ring_from(t, row, 1, &when) : 0;
        for (int k = 0; k < found && at < REASON_ROOM / 2; k++)
            at += sprintf_s(who + at, sizeof who - at, "%sthe %s hand of %s", k ? ", " : "", SIDE[t->reaches[row[k]].side], t->dancers[t->reaches[row[k]].dancer].name);
        if (found) return refuse(why, "from %d to %d each of these is to be at the next, and the last at the first: %s. So none has a place to go to. Take one of these lines \"reach\" out.", when.first, when.last, who);
    }
    return true;
}

void reach_free(struct reaching *all, int count)
{
    for (int i = 0; i < count; i++) for (int side = 0; side < SIDES; side++) free(all[i].share[side]);
}
