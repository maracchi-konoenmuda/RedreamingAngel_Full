/* steadied.c: the kind of change that steadies her: ripples go out of her ways, and where she all but stands she stands still. Big ways, hits and landings stay.
 * In:     how she goes in the frames of the line and a little beyond them; by how many metres and degrees she may go elsewhere at most
 * Out:    hips, trunk, shoulders, arms and fingers on the calmest way within that. Her feet stay, and her legs bend for it; if legs are asked for, they are steadied by steady_legs.c
 * Test:   tests/2_change/test_change_steady.c
 *
 * What is steadied is how a bone is turned in the room, and not against the one on which it hangs: so no error adds to that of another along an arm. It is not called steady.c as one of src/shared is, and both go into one program. */
#include "memory.h"
#include "steady_way.h"
#include "steadied.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* So many times as far as was said each bone may be turned. What is light and far out ripples more, and moves least with it when turned: a hand turned by 4 degrees has its fingertips go by 1 cm,
 * while a chest turned so would take shoulders, head and arms along by 3 cm. */
static const double HEAD_MAY = 1.25, UPPER_ARM_MAY = 1.25, FOREARM_MAY = 1.5, HAND_MAY = 2;

static void add_bone(struct ways *w, int bone, double may, bool is_finger)
{
    if (!w->in_default.all->turned[bone]) return;     /* the dance does not turn it */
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

static void take_was(struct ways *w)
{
    const struct change *c = &w->in_default;
    const int first = c->when.all.first - AROUND, begins = c->sources[c->dancer].begins;    /* before the dance's first frame there is only the clip without the lines above, and to go over from that would be a jump that nobody sees */
    const size_t needed = c->her->s.needed_count;
    w->owns_was = first < max(begins, c->all_first) || first + w->frames > c->all_first + c->all->frames;
    if (w->owns_was) {
        danced_begin(&w->was, &c->her->s, w->frames);
        danced_follow(&w->was, 0, 1);                /* for its room */
        memcpy(w->was.placed, c->all->placed, c->her->s.count * sizeof *w->was.placed);
        memcpy(w->was.turned, c->all->turned, c->her->s.count * sizeof *w->was.turned);
    }
    else w->was = danced_part(c->all, first - c->all_first, w->frames);
    for (int f = 0; f < w->frames; f++) {
        struct danced one;
        const bool is_own = change_frame(c, max(first + f, begins), &one);    /* also notes that this frame was looked at */
        if (w->owns_was) {
            memcpy(danced_at(&w->was, f), one.hung, c->her->s.count * sizeof *one.hung);
            memcpy(w->was.is + f * needed, one.is, needed * sizeof *one.is);
            memcpy(w->was.round + f * needed, one.round, needed * sizeof *one.round);
        }
        if (is_own) danced_free(&one);
    }
}

static struct ways ways_of(const struct change *c, double metres, double degrees)
{
    const struct { int bone; enum changed_part part; double may; } ONE[] = {
        { HIPS, CHANGES_HIPS, 1 }, { PELVIS, CHANGES_HIPS, 1 }, { SPINE, CHANGES_CHEST, 1 }, { SPINE1, CHANGES_CHEST, 1 }, { SPINE2, CHANGES_CHEST, 1 }, { NECK, CHANGES_HEAD, 1 }, { HEAD, CHANGES_HEAD, HEAD_MAY },
    }, OF_TWO[] = { { CLAVICLE, CHANGES_LEFT_ARM, 1 }, { UPPER_ARM, CHANGES_LEFT_ARM, UPPER_ARM_MAY }, { FOREARM, CHANGES_LEFT_ARM, FOREARM_MAY }, { HAND, CHANGES_LEFT_HAND, HAND_MAY } };
    struct ways w = { *c, c->count + 2 * AROUND };
    w.in_default.her = c->sources[c->dancer].bodies[0];
    w.in_default.all = c->all_in_default;
    w.in_default.count = 0;                          /* it is all looked up there, and nothing in how she goes in this outfit */
    w.in_default.was = NULL;                         /* these are gone once this outfit is done, and the ways are kept for the next one */
    w.in_default.to = NULL;
    w.in_default.waits = NULL;
    w.in_default.kept = NULL;
    w.in_default.told = NULL;
    const struct skeleton *s = &w.in_default.her->s;
    w.turns = room_for(s->count, sizeof *w.turns);
    w.may = room_for(s->count, sizeof *w.may);
    w.is_finger = room_for(s->count, sizeof *w.is_finger);
    w.itself = room_for(s->count, sizeof *w.itself);
    for (int i = 0; i < s->count; i++) w.itself[i] = i;
    for (int k = 0; degrees > 0 && k < _countof(ONE); k++) if (change_asks(c, ONE[k].part)) add_bone(&w, s->is[ONE[k].bone], ONE[k].may, false);
    for (int side = 0; degrees > 0 && side < SIDES; side++) {
        for (int k = 0; k < _countof(OF_TWO); k++) if (change_asks(c, OF_TWO[k].part + side)) add_bone(&w, s->is[on_side(OF_TWO[k].bone, side)], OF_TWO[k].may, false);
        for (int i = 0; change_asks(c, CHANGES_LEFT_HAND + side) && i < s->count; i++) if (body_finger(s->names[i], side) >= 0) add_bone(&w, i, 1, true);
    }
    if (metres > 0 && change_asks(c, CHANGES_HIPS) && c->all_in_default->placed[s->is[HIPS]]) w.hips = room_for((size_t)w.frames * A_PLACE, sizeof *w.hips);
    take_was(&w);
    for (int f = 0; f < w.frames; f++) {
        for (int i = 0; i < s->count; i++) if (w.turns[i]) put_turn(w.turns[i], f, w.is_finger[i] ? danced_at(&w.was, f)[i].turn : danced_round(&w.was, f, i));
        const struct vec hips = danced_is_at(&w.was, f, s->is[HIPS]);
        if (w.hips) { double *k = w.hips + (size_t)f * A_PLACE; k[0] = hips.x, k[1] = hips.y, k[2] = hips.z; }
    }
    return w;
}
static void ways_free(struct ways *w)
{
    other_end(&w->will);
    if (w->owns_was) danced_free(&w->was);
    for (int i = 0; i < w->in_default.her->s.count; i++) free(w->turns[i]);
    free(w->turns);
    free(w->hips);
    free(w->may);
    free(w->is_finger);
    free(w->itself);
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

double leg_may_reach(const struct danced *was, int f, int side)
{
    static const double BENT = 20;                   /* degrees; from here on 1 mm bends a knee by less than a degree, and the straighter it is the more */
    const struct skeleton *s = was->s;
    const double upper = long_is(s->place[s->is[on_side(CALF, side)]]), lower = long_is(s->place[s->is[on_side(FOOT, side)]]);
    const double well_bent = sqrt(upper * upper + lower * lower + 2 * upper * lower * cos(BENT / DEGREES));
    return fmax(long_is(minus(danced_is_at(was, f, s->is[on_side(THIGH, side)]), danced_is_at(was, f, s->is[on_side(FOOT, side)]))), well_bent);
}

/* She as she will be by the ways as they now are, in all frames at once. */
static void find_will(struct ways *w)
{
    const struct skeleton *s = &w->in_default.her->s;
    const int hips = s->is[HIPS];
    int f;
    for (int i = 0; i < s->count; i++) if (w->turns[i]) other_rows(&w->will, i);    /* before several cores write to them */
    if (w->hips) other_rows(&w->will, hips);
#pragma omp parallel
    {
        struct quat *round = room_for(s->count, sizeof *round);
        struct posed was, p;
        posed_begin(&was, s);
        posed_begin(&p, s);
#pragma omp for schedule(static)
        for (f = 0; f < w->frames; f++) {
            posed_of(&was, &w->was, f);
            posed_of(&p, &w->was, f);
            turn_her(w, w->itself, &was, &p, f, round);
            if (w->hips) body_put_place(&p, hips, vec_of(w->hips + (size_t)f * A_PLACE));
            for (int k = 0; k < w->will.count; k++) other_store(&p, w->will.bones[k], &w->will, f);
        }
        posed_end(&was);
        posed_end(&p);
        free(round);
    }
    other_follow(&w->will, 0, w->frames);
}

/* Each leg is a leash from her ankle to where her hips have to be for it. Where a leg is all but straight a millimeter bends its knee by degrees: so there it gets no straighter than it was, or the knee would snap. */
static void legs_as_leashes(const struct ways *w, const struct steady_legs *legs, struct leash leashes[SIDES])
{
    const struct skeleton *s = &w->in_default.her->s;
    for (int side = 0; side < SIDES; side++) {
        const int hip = s->is[on_side(THIGH, side)], foot = s->is[on_side(FOOT, side)];
        leashes[side] = (struct leash){ room_for(w->frames, sizeof(struct vec)), room_for(w->frames, sizeof(double)) };
        for (int f = 0; f < w->frames; f++) {        /* her hips are still where they were */
            struct vec ankle = danced_is_at(&w->was, f, foot);
            steady_legs_ankle(legs, side, f, &ankle);
            leashes[side].at[f] = minus(ankle, minus(danced_is_at(&w->will.goes, f, hip), danced_is_at(&w->will.goes, f, s->is[HIPS])));
            leashes[side].is_long[f] = leg_may_reach(&w->was, f, side);
        }
    }
}

static bool stands_still(const double *way, int frames, int numbers)
{
    for (int i = numbers; i < frames * numbers; i++) if (way[i] != way[i % numbers]) return false;
    return true;
}

/* All that is worked out of a line, as she goes in the default outfit: so it is the same for each of them. */
struct steadied { struct ways w; struct steady_legs *legs; };    /* legs: NULL if they are not steadied */
static void let_go(void *made)
{
    struct steadied *all = made;
    ways_free(&all->w);
    steady_legs_free(all->legs);
    free(all);
}

static struct steadied *steady_all(const struct change *c, double metres, double degrees, bool level)
{
    struct steadied *all = room_for(1, sizeof *all);
    struct ways *w = &all->w;
    const int bones = c->sources[c->dancer].bodies[0]->s.count;
    struct known_way *known = NULL;                 /* of each bone, then of her hips' place, then of her legs */
    int i;
    if (c->known) { known_ways_room(c->known, bones + 1 + WAYS_OF_LEGS); known = c->known->of; }
    *w = ways_of(c, metres, degrees);
    other_begin(&w->will, &w->was);
#pragma omp parallel for schedule(dynamic, 1)
    for (i = 0; i < w->in_default.her->s.count; i++)    /* no bone waits for another one */
        if (w->turns[i] && !stands_still(w->turns[i], w->frames, A_TURN)) steady_way(w->turns[i], w->frames, A_TURN, sin(degrees * w->may[i] / DEGREES / 2), NULL, 0, false, known ? known + i : NULL);    /* four numbers that differ by the sine of half an angle are at most turned apart by that angle */
    const bool legs = degrees > 0 && (change_asks(c, CHANGES_LEFT_LEG) || change_asks(c, CHANGES_RIGHT_LEG)), hips = w->hips && !stands_still(w->hips, w->frames, A_PLACE);
    if (legs || hips) find_will(w);
    all->legs = steady_legs_feet(w, degrees, known ? known + bones + 1 : NULL);        /* her hips after her feet, as legs hang on both */
    if (hips) {
        struct leash leashes[SIDES];
        legs_as_leashes(w, all->legs, leashes);
        steady_way(w->hips, w->frames, A_PLACE, metres, leashes, SIDES, level, known ? known + bones : NULL);
        for (int side = 0; side < SIDES; side++) { free(leashes[side].at); free(leashes[side].is_long); }
    }
    if (all->legs) {
        if (hips) find_will(w);                      /* the knees go by hips that are steadied */
        steady_legs_knees(all->legs, w);
    }
    return all;
}

/* All rows that are written to below, before several cores do it at once. */
static void take_rows(struct change *c, const struct ways *w, const int *bones, bool legs)
{
    for (int i = 0; i < c->her->s.count; i++) if (bones[i] >= 0 && w->turns[bones[i]] && c->was->turned[i]) other_rows(c->to, i);
    if (w->hips) other_rows(c->to, c->her->s.is[HIPS]);
    for (int side = 0; side < SIDES; side++) {
        if (change_asks(c, CHANGES_LEFT_ARM + side)) change_takes_arm(c, side);
        if (legs && change_asks(c, CHANGES_LEFT_LEG + side)) change_takes_leg(c->to, c->small_ones, side);
    }
}

static bool make_steady(struct change *c, const char *words, char *why)
{
    static const double MOST_METRES = 0.05, MOST_DEGREES = 10;    /* beyond that it is no ripple any more that goes, but the dance */
    const struct skeleton *s = &c->her->s;
    double metres, degrees, most = 0, most_hips = 0;
    int end = 0;
    const bool two = sscanf(words, " %lf %lf %n", &metres, &degrees, &end) == 2 && end;
    const bool level = two && !strncmp(words + end, "level", 5) && !words[end + 5 + strspn(words + end + 5, " ")];
    if (!two || (words[end] && !level) || (level && !(metres > 0 && change_asks(c, CHANGES_HIPS))) || !(metres >= 0 && metres <= MOST_METRES) || !(degrees >= 0 && degrees <= MOST_DEGREES)) return refuse(why, "steady needs %s", c->kind->needs);
    if (!c->kept->made) *c->kept = (struct kept){ steady_all(c, metres, degrees, level), let_go };
    const struct steadied *all = c->kept->made;
    const struct ways w = all->w;
    struct steady_legs *legs = all->legs;
    int *bones = bones_of(s, &w.in_default.her->s), f;
    double *share = room_for(c->count, sizeof *share);
    when_share(&c->when, c->line->by, 0, share);
    steady_legs_begin(legs, c->her);
    if (w.hips && !legs) for (int side = 0; side < SIDES; side++) change_ankles(c, side);    /* by 0 degrees legs that were asked for are not steadied: as with hips alone, her feet stay where they were */
    take_rows(c, &w, bones, legs != NULL);
#pragma omp parallel
    {
        struct quat *round = room_for(s->count, sizeof *round);
        struct posed p, there;
        double turned = 0, goes_by = 0;
        posed_begin(&p, s);
        posed_begin(&there, &w.in_default.her->s);
#pragma omp for schedule(static)
        for (f = 0; f < c->count; f++) {
            posed_of(&p, c->was, f);
            posed_of(&there, &w.was, f + AROUND);
            if (w.hips) {
                const struct vec goes = minus(vec_of(w.hips + (size_t)(f + AROUND) * A_PLACE), there.at[there.s->is[HIPS]]);
                goes_by = fmax(goes_by, long_is(goes));
                body_put_place(&p, s->is[HIPS], plus(p.at[s->is[HIPS]], goes));
            }
            turned = fmax(turned, turn_her(&w, bones, &there, &p, f + AROUND, round));
            for (int side = 0; degrees > 0 && side < SIDES; side++) if (change_asks(c, CHANGES_LEFT_ARM + side)) change_follow_arm(c, &p, side, f);    /* before anything of it is stored, as the small bones go by how it was */
            if (w.hips) other_rows(c->to, s->is[HIPS])[f].place = p.place[s->is[HIPS]];
            for (int i = 0; i < s->count; i++) if (bones[i] >= 0 && w.turns[bones[i]] && c->was->turned[i]) other_rows(c->to, i)[f].turn = p.turn[i];
            if (legs) steady_legs_lay(legs, &w, c, &p, f, share[f]);    /* after the rest, as it goes by hips and trunk in p */
        }
#pragma omp critical(steadied)
        { most = fmax(most, turned); most_hips = fmax(most_hips, goes_by); }
        posed_end(&p);
        posed_end(&there);
        free(round);
    }
    c->legs_made = legs != NULL;
    free(bones);
    free(share);
    if (most_hips > 0) change_tell(c, "her hips go up to %.1f cm elsewhere; ", most_hips * 100);
    if (most > 0) change_tell(c, "her bones are turned up to %.1f degrees elsewhere; ", most);
    steady_legs_end(legs, c);
    return true;
}
const struct kind KIND_STEADY = { "steady", "by how many metres at most her hips may go elsewhere, up to 0.05, and by how many degrees at most a bone may be turned elsewhere, up to 10, and `level` behind them if her hips are to go calmly along the floor only, for any part of her, as in: hips,chest,head,arms steady 0.01 2, or: legs steady 0 3",
                                  AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_steady };
