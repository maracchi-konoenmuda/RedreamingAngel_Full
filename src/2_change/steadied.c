/* steadied.c: the kind of change that steadies her: ripples go out of her ways, and where she all but stands she stands still. Big ways, hits and landings stay.
 * In:     how she goes in the frames of the line and a little beyond them; by how many metres and degrees she may go elsewhere at most
 * Out:    hips, trunk, shoulders, arms and fingers on the calmest way within that. Her feet stay, and her legs bend for it
 * Test:   tests/2_change/test_change_steady.c
 *
 * What is steadied is how a bone is turned in the room, and not against the one on which it hangs: so no error adds to that of another along an arm. It is not called steady.c as one of src/shared is, and both go into one program. */
#include "kinds.h"
#include "memory.h"
#include "steady_way.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

enum { AROUND = 40 };                                /* frames beyond both ends of the line that are looked at too, as a way could go anywhere in the ball at a free end; a ripple is shorter than 24 */
/* So many times as far as was said each bone may be turned. What is light and far out ripples more, and moves least with it when turned: a hand turned by 4 degrees has its fingertips go by 1 cm,
 * while a chest turned so would take shoulders, head and arms along by 3 cm. */
static const double HEAD_MAY = 1.25, UPPER_ARM_MAY = 1.25, FOREARM_MAY = 1.5, HAND_MAY = 2;

/* The way of each bone that is steadied, from AROUND frames before the line to as many after it. In the room; but that of a finger against what it hangs on, as hands stay shaped however arms go.
 * All of it as she goes in the default outfit. In another one each bone goes on being turned against that as it was: some bones of an arm have a movement of their own there and others borrow theirs,
 * and would not fit any more if one were steadied by itself. */
struct ways { struct change in_default; int frames; double **turns, *hips, *may; bool *is_finger; };    /* of each bone; NULL if it is not steadied. hips: NULL, or their place. may: times */

static void add_bone(struct ways *w, int bone, double may, bool is_finger)
{
    if (!w->in_default.all->turns[bone]) return;     /* the dance does not turn it */
    w->turns[bone] = room_for((size_t)w->frames * A_TURN, sizeof **w->turns);
    w->may[bone] = may;
    w->is_finger[bone] = is_finger;
}

static struct quat turn_at(const double *way, int f) { const double *k = way + (size_t)f * A_TURN; return unit_quat((struct quat){ k[0], k[1], k[2], k[3] }); }
static void put_turn(double *way, int f, struct quat q)    /* written down so that it does not flip from frame to frame */
{
    double *k = way + (size_t)f * A_TURN;
    if (f) q = near_to(q, turn_at(way, f - 1));
    k[0] = q.x, k[1] = q.y, k[2] = q.z, k[3] = q.w;
}

static void pose_in_default(const struct ways *w, int f, struct posed *p) { change_pose_at(&w->in_default, w->in_default.when.all.first + f - AROUND, p); }

static struct ways ways_of(const struct change *c, double metres, double degrees)
{
    const struct { int bone; enum changed_part part; double may; } ONE[] = {
        { HIPS, CHANGES_HIPS, 1 }, { PELVIS, CHANGES_HIPS, 1 }, { SPINE, CHANGES_CHEST, 1 }, { SPINE1, CHANGES_CHEST, 1 }, { SPINE2, CHANGES_CHEST, 1 }, { NECK, CHANGES_HEAD, 1 }, { HEAD, CHANGES_HEAD, HEAD_MAY },
    }, OF_TWO[] = { { CLAVICLE, CHANGES_LEFT_ARM, 1 }, { UPPER_ARM, CHANGES_LEFT_ARM, UPPER_ARM_MAY }, { FOREARM, CHANGES_LEFT_ARM, FOREARM_MAY }, { HAND, CHANGES_LEFT_HAND, HAND_MAY } };
    struct ways w = { *c, c->count + 2 * AROUND };
    w.in_default.her = c->sources[c->dancer].bodies[0];
    w.in_default.all = c->all_in_default;
    w.in_default.count = 0;                          /* it is all looked up there, and nothing in how she goes in this outfit */
    const struct skeleton *s = &w.in_default.her->s;
    w.turns = room_for(s->count, sizeof *w.turns);
    w.may = room_for(s->count, sizeof *w.may);
    w.is_finger = room_for(s->count, sizeof *w.is_finger);
    for (int k = 0; degrees > 0 && k < _countof(ONE); k++) if (change_asks(c, ONE[k].part)) add_bone(&w, s->is[ONE[k].bone], ONE[k].may, false);
    for (int side = 0; degrees > 0 && side < SIDES; side++) {
        for (int k = 0; k < _countof(OF_TWO); k++) if (change_asks(c, OF_TWO[k].part + side)) add_bone(&w, s->is[on_side(OF_TWO[k].bone, side)], OF_TWO[k].may, false);
        for (int i = 0; change_asks(c, CHANGES_LEFT_HAND + side) && i < s->count; i++) if (body_finger(s->names[i], side) >= 0) add_bone(&w, i, 1, true);
    }
    if (metres > 0 && change_asks(c, CHANGES_HIPS) && c->all_in_default->places[s->is[HIPS]]) w.hips = room_for((size_t)w.frames * A_PLACE, sizeof *w.hips);
    struct posed p;
    posed_begin(&p, s);
    for (int f = 0; f < w.frames; f++) {
        pose_in_default(&w, f, &p);
        for (int i = 0; i < s->count; i++) if (w.turns[i]) put_turn(w.turns[i], f, w.is_finger[i] ? p.turn[i] : p.round[i]);
        const struct vec hips = p.at[s->is[HIPS]];
        if (w.hips) { double *k = w.hips + (size_t)f * A_PLACE; k[0] = hips.x, k[1] = hips.y, k[2] = hips.z; }
    }
    posed_end(&p);
    return w;
}
static void ways_free(struct ways *w)
{
    for (int i = 0; i < w->in_default.her->s.count; i++) free(w->turns[i]);
    free(w->turns);
    free(w->hips);
    free(w->may);
    free(w->is_finger);
}

/* Turns her in p, in whatever outfit, as she would be. there: the same frame in the default outfit, as it was; bones: of each of her bones, which one it is there, or -1. round: room for all her bones.
 * Gives back by how much the bone that is turned most goes elsewhere, degrees. */
static double turn_her(const struct ways *w, const int *bones, const struct posed *there, struct posed *p, int f, struct quat *round)
{
    double most = 0;
    for (int i = 0; i < p->s->count; i++) {          /* a parent before its children: by then it is turned as it will be */
        const struct quat on = p->s->parent[i] < 0 ? NO_TURN : round[p->s->parent[i]], was = p->turn[i];
        const int k = bones[i];
        if (k >= 0 && w->turns[k]) {
            const struct quat before = w->is_finger[k] ? was : p->round[i], before_there = w->is_finger[k] ? there->turn[k] : there->round[k];
            const struct quat to = unit_quat(both(both(before, back(before_there)), turn_at(w->turns[k], f)));
            most = fmax(most, long_is(line_of(both(to, back(before)))) * DEGREES);
            p->turn[i] = near_to(w->is_finger[k] ? to : unit_quat(both(back(on), to)), was);
        }
        round[i] = both(on, p->turn[i]);
    }
    return most;
}
static int *bones_of(const struct skeleton *s, const struct skeleton *there)
{
    int *bones = room_for(s->count, sizeof *bones);
    for (int i = 0; i < s->count; i++) bones[i] = skeleton_find(there, s->names[i]);
    return bones;
}

static double leg_bent_by(const struct skeleton *s, int side, double degrees)    /* m from hip to ankle */
{
    const double upper = long_is(s->place[s->is[on_side(CALF, side)]]), lower = long_is(s->place[s->is[on_side(FOOT, side)]]);
    return sqrt(upper * upper + lower * lower + 2 * upper * lower * cos(degrees / DEGREES));
}

/* Each leg is a leash from her ankle to where her hips have to be for it. Where a leg is all but straight a millimeter bends its knee by degrees: so there it gets no straighter than it was, or the knee would snap. */
static void legs_as_leashes(const struct ways *w, struct leash leashes[SIDES])
{
    static const double BENT = 20;                   /* degrees; from here on 1 mm bends a knee by less than half a degree */
    const struct skeleton *s = &w->in_default.her->s;
    int *bones = bones_of(s, s);
    struct quat *round = room_for(s->count, sizeof *round);
    struct posed was, p;
    posed_begin(&was, s);
    posed_begin(&p, s);
    for (int side = 0; side < SIDES; side++) leashes[side] = (struct leash){ room_for(w->frames, sizeof(struct vec)), room_for(w->frames, sizeof(double)) };
    for (int f = 0; f < w->frames; f++) {
        pose_in_default(w, f, &was);
        pose_in_default(w, f, &p);
        turn_her(w, bones, &was, &p, f, round);
        posed_follow(&p);
        for (int side = 0; side < SIDES; side++) {
            const int hip = s->is[on_side(THIGH, side)];
            const struct vec ankle = was.at[s->is[on_side(FOOT, side)]];
            leashes[side].at[f] = minus(ankle, minus(p.at[hip], p.at[s->is[HIPS]]));
            leashes[side].is_long[f] = fmax(long_is(minus(was.at[hip], ankle)), leg_bent_by(s, side, BENT));
        }
    }
    posed_end(&was);
    posed_end(&p);
    free(round);
    free(bones);
}

static bool stands_still(const double *way, int frames, int numbers)
{
    for (int i = numbers; i < frames * numbers; i++) if (way[i] != way[i % numbers]) return false;
    return true;
}

static void steady_all(struct ways *w, double metres, double degrees)
{
    for (int i = 0; i < w->in_default.her->s.count; i++)
        if (w->turns[i] && !stands_still(w->turns[i], w->frames, A_TURN)) steady_way(w->turns[i], w->frames, A_TURN, sin(degrees * w->may[i] / DEGREES / 2), NULL, 0);    /* four numbers that differ by the sine of half an angle are at most turned apart by that angle */
    if (!w->hips || stands_still(w->hips, w->frames, A_PLACE)) return;
    struct leash leashes[SIDES];
    legs_as_leashes(w, leashes);                     /* her hips last, as legs hang on how these are turned */
    steady_way(w->hips, w->frames, A_PLACE, metres, leashes, SIDES);
    for (int side = 0; side < SIDES; side++) { free(leashes[side].at); free(leashes[side].is_long); }
}

static bool make_steady(struct change *c, const char *words, char *why)
{
    static const double MOST_METRES = 0.05, MOST_DEGREES = 10;    /* beyond that it is no ripple any more that goes, but the dance */
    const unsigned may_be = 1u << CHANGES_HIPS | 1u << CHANGES_CHEST | 1u << CHANGES_HEAD | 1u << CHANGES_LEFT_ARM | 1u << CHANGES_RIGHT_ARM | 1u << CHANGES_LEFT_HAND | 1u << CHANGES_RIGHT_HAND;
    const struct skeleton *s = &c->her->s;
    double metres, degrees, most = 0, most_hips = 0;
    int end = 0;
    if (c->line->parts & ~may_be) return refuse(why, "steady is not for legs and feet: these keep their spots, and bend for hips that are steadied, by themselves; say hips,chest,head,arms.");
    if (sscanf(words, " %lf %lf %n", &metres, &degrees, &end) != 2 || !end || words[end] || !(metres >= 0 && metres <= MOST_METRES) || !(degrees >= 0 && degrees <= MOST_DEGREES)) return refuse(why, "steady needs %s", c->kind->needs);
    struct ways w = ways_of(c, metres, degrees);
    struct quat *round = room_for(s->count, sizeof *round);
    int *bones = bones_of(s, &w.in_default.her->s);
    struct posed p, there;
    steady_all(&w, metres, degrees);
    posed_begin(&p, s);
    posed_begin(&there, &w.in_default.her->s);
    for (int f = 0; f < c->count; f++) {
        posed_take(&p, c->was, f);
        pose_in_default(&w, f + AROUND, &there);
        if (w.hips) {
            const struct vec goes = minus(vec_of(w.hips + (size_t)(f + AROUND) * A_PLACE), there.at[there.s->is[HIPS]]);
            most_hips = fmax(most_hips, long_is(goes));
            body_put_place(&p, s->is[HIPS], plus(p.at[s->is[HIPS]], goes));
        }
        most = fmax(most, turn_her(&w, bones, &there, &p, f + AROUND, round));
        for (int side = 0; degrees > 0 && side < SIDES; side++) if (change_asks(c, CHANGES_LEFT_ARM + side)) change_follow_arm(c, &p, side, f);    /* before anything of it is stored, as the small bones go by how it was */
        if (w.hips) c->to->places[s->is[HIPS]][f] = p.place[s->is[HIPS]];
        for (int i = 0; i < s->count; i++) if (bones[i] >= 0 && w.turns[bones[i]] && c->to->turns[i]) c->to->turns[i][f] = p.turn[i];
    }
    posed_end(&p);
    posed_end(&there);
    free(round);
    free(bones);
    ways_free(&w);
    if (most_hips > 0) change_tell(c, "her hips go up to %.1f cm elsewhere; ", most_hips * 100);
    if (most > 0) change_tell(c, "her bones are turned up to %.1f degrees elsewhere; ", most);
    return true;
}
const struct kind KIND_STEADY = { "steady", "by how many metres at most her hips may go elsewhere, up to 0.05, and by how many degrees at most a bone may be turned elsewhere, up to 10, for hips, chest, head, arms or hands, as in: hips,chest,head,arms steady 0.01 2",
                                  AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_steady };
