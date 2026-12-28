/* take.c: the kind of change in which she does what is done elsewhere: in other frames, by another dancer, or both.
 * In:     which frames or which written move, and whose; everybody before any change
 * Out:    how she goes then, beginning where she stands and faces: her joints bend as the other's, and hips and feet go by how long her legs are
 * Test:   tests/2_change/test_change.c */
#include "kinds.h"
#include "memory.h"
#include "warp.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct from { const struct body *who; struct when when; };

static const double SAME_PACE = 0.02;                /* of 1; nobody sees that something goes so little faster or slower */

static bool read_from(struct change *c, const char *words, struct from *from, char *why)
{
    struct change_text there = *c->line;
    int dancer = c->dancer;
    char name[TEXT_ROOM];
    const char *at = words + strspn(words, " ");
    int end = 0;
    there.about = there.comes = there.goes = NOT_SAID;
    if (!*at) return refuse(why, "take needs %s", c->kind->needs);
    if (strncmp(at, "from ", 5) && !dance_changes_when(c->text, &at, &there.frames, &there.move)) return refuse(why, "take needs %s", c->kind->needs);
    at += strspn(at, " ");
    if (*at) {
        if (sscanf(at, "from %63[^\n]%n", name, &end) != 1 || !end) return refuse(why, "take needs %s", c->kind->needs);
        for (size_t k = strlen(name); k && name[k - 1] == ' '; k--) name[k - 1] = 0;
        dancer = dance_changes_dancer(c->text, name);
        if (dancer < 0) return refuse(why, "a move is to be taken from %s, who is no dancer.", name);
    }
    const struct source *source = &c->sources[dancer];
    from->who = source->bodies[source->bodies[c->outfit] ? c->outfit : OUTFIT_DEFAULT];
    int last = source->begins + (int)from->who->clip->frames - 1;
    if (!when_of(c->text, &there, c->kind, &from->when, why)) return false;
    return (from->when.all.first >= source->begins && from->when.all.last <= last) || refuse(why, "the dance has no frames %d to %d to be taken.", from->when.all.first, from->when.all.last);
}

/* Which frame of the other is seen when: begin on begin, end on end, and the key pose on the key pose if both have one. */
static bool match_times(struct change *c, const struct from *from, struct warp *w, char *why)
{
    int there = from->when.all.first;
    *w = (struct warp){ .count = 1 };
    if (c->when.key != NO_FRAME && from->when.key != NO_FRAME) { w->at[1] = c->when.key - c->when.all.first; w->seen[1] = from->when.key - there; w->count = 2; }
    w->at[w->count] = c->count - 1;
    w->seen[w->count] = from->when.all.last - there;
    w->count++;
    if (!warp_make(w, 0, c->when.all.first, why)) return false;
    double pace = w->seen[w->count - 1] / w->at[w->count - 1];
    if (fabs(pace - 1) > SAME_PACE) change_tell(c, "what is taken goes at %.2f times its pace; ", pace);
    return true;
}

/* How she stands flat in her own shoes, which are as high as they are: that is seen in her dance. */
struct flat { double ankle; struct quat foot, toe; };    /* ankle: m above the floor; foot: turned in the room, as if she faced the audience; toe: against the foot */
static int by_size(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
static void stands_flat(const struct body *b, struct flat flat[SIDES])
{
    enum { EACH_FRAME = 8, OF_ALL = 10 };            /* each so-manieth frame is looked at; and lower than now and then, in one of so many, no ankle is for long */
    static const double AS_LOW = 0.005;              /* m */
    int count = ((int)b->clip->frames + EACH_FRAME - 1) / EACH_FRAME;
    double *high = room_for((size_t)SIDES * count, sizeof *high), *sorted = room_for(count, sizeof *sorted);
    struct moves whole;
    struct posed p;
    body_take(b, 0, (int)b->clip->frames, &whole);
    posed_begin(&p, &b->s);
    for (int f = 0; f < count; f++) { posed_take(&p, &whole, f * EACH_FRAME); for (int side = 0; side < SIDES; side++) high[side * count + f] = p.at[b->s.is[on_side(FOOT, side)]].y; }
    for (int side = 0; side < SIDES; side++) {
        const int foot = b->s.is[on_side(FOOT, side)], toe = b->s.is[on_side(TOE, side)];
        struct quat sums[2] = { { 0 } };
        memcpy(sorted, high + side * count, count * sizeof *sorted);
        qsort(sorted, count, sizeof *sorted, by_size);
        flat[side].ankle = sorted[count / OF_ALL];
        for (int f = 0; f < count; f++) {
            if (fabs(high[side * count + f] - flat[side].ankle) > AS_LOW) continue;
            posed_take(&p, &whole, f * EACH_FRAME);
            const struct quat are[2] = { both(turn_up(-body_faces(&b->s, p.round[foot], foot)), p.round[foot]), p.turn[toe] };
            for (int k = 0; k < 2; k++) { struct quat q = near_to(are[k], sums[k]); sums[k] = (struct quat){ sums[k].x + q.x, sums[k].y + q.y, sums[k].z + q.z, sums[k].w + q.w }; }
        }
        flat[side].foot = unit_quat(sums[0]);
        flat[side].toe = unit_quat(sums[1]);
    }
    posed_end(&p);
    moves_free(&whole);
    free(high);
    free(sorted);
}

static bool make_take(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    struct from from;
    struct warp w;
    struct moves theirs, now;
    if (!read_from(c, words, &from, why) || !match_times(c, &from, &w, why)) return false;
    const struct skeleton *t = &from.who->s;
    int hips = s->is[HIPS], *of = room_for(s->count, sizeof *of);    /* which bone of the other each is, or -1 */
    bool *as_it_is = room_for(s->count, sizeof *as_it_is);
    double larger = s->leg / t->leg;
    for (int i = 0; i < s->count; i++) of[i] = c->her->part[i] == OF_NO_PART ? -1 : s == t ? i : skeleton_find(t, s->names[i]);
    for (int i = 0; i < s->count; i++) as_it_is[i] = s == t;
    for (int k = 0; k < PARTS_OF_BODY; k++) { of[s->is[k]] = t->is[k]; as_it_is[s->is[k]] = true; }    /* the body's own bones lie alike in all figures; a small one goes from how it was built */

    struct posed p, theirs_now;
    posed_begin(&p, s);
    posed_begin(&theirs_now, t);
    body_take(from.who, from.when.all.first - c->sources[c->dancer].begins, from.when.all.last - from.when.all.first + 1, &theirs);
    moves_begin(&now, t, 1);
    /* Of the stage: theirs is turned and moved so that both begin on one spot, and face as much one way at both ends as can be. */
    posed_take(&p, c->was, c->count - 1);
    posed_take(&theirs_now, &theirs, theirs.frames - 1);
    double ends = body_faces(s, p.round[hips], hips) - body_faces(t, theirs_now.round[t->is[HIPS]], t->is[HIPS]);
    posed_take(&p, c->was, 0);
    posed_take(&theirs_now, &theirs, 0);
    double begins = body_faces(s, p.round[hips], hips) - body_faces(t, theirs_now.round[t->is[HIPS]], t->is[HIPS]);
    struct vec here = p.at[hips], there = theirs_now.at[t->is[HIPS]];
    struct quat round = turn_up(begins + same_round(ends - begins) / 2);
    here.y = there.y = 0;
    struct flat hers[SIDES], others[SIDES];
    stands_flat(c->her, hers);
    if (from.who == c->her) memcpy(others, hers, sizeof others); else stands_flat(from.who, others);
    for (int f = 0; f < c->count; f++) {
        double moment = warp_at(&w, f);
        for (int i = 0; i < t->count; i++) {
            if (theirs.places[i]) moves_place(&now, t, i)[0] = place_seen(theirs.places[i], theirs.frames, moment);
            if (theirs.turns[i]) moves_turn(&now, t, i)[0] = turn_seen(theirs.turns[i], theirs.frames, moment);
        }
        posed_take(&theirs_now, &now, 0);
        posed_take(&p, c->was, f);
        for (int i = 0; i < s->count; i++) {
            if (of[i] < 0 || i == hips) continue;
            struct quat turn = turn_in(t, &now, of[i], 0);
            for (int side = 0; s != t && side < SIDES; side++) {
                if (i == s->is[on_side(FOOT, side)]) turn = unit_quat(both(turn, both(back(others[side].foot), hers[side].foot)));
                if (i == s->is[on_side(TOE, side)]) turn = unit_quat(both(turn, both(back(others[side].toe), hers[side].toe)));
            }
            if (c->to->turns[i]) c->to->turns[i][f] = as_it_is[i] ? turn : unit_quat(both(s->turn[i], both(back(t->turn[of[i]]), turn)));
            if (c->to->places[i]) c->to->places[i][f] = s == t ? place_of(t, &now, of[i], 0) : plus_times(s->place[i], minus(place_of(t, &now, of[i], 0), t->place[of[i]]), larger);
        }
        int on = s->parent[hips];
        struct quat turned = both(round, theirs_now.round[t->is[HIPS]]);
        for (int side = -1; side < SIDES; side++) {    /* the hips and both ankles; heights count from where the ankles of a foot are that stands */
            int bone = side < 0 ? hips : s->is[on_side(FOOT, side)], other = side < 0 ? t->is[HIPS] : t->is[on_side(FOOT, side)];
            double stands = (hers[LEFT].ankle + hers[RIGHT].ankle) / 2, stands_there = (others[LEFT].ankle + others[RIGHT].ankle) / 2;
            struct vec off = minus(theirs_now.at[other], there), at = plus(here, turn_vec(round, times((struct vec){ off.x, 0, off.z }, larger)));
            at.y = stands + (theirs_now.at[other].y - stands_there) * larger;
            if (side >= 0) { change_ankles(c, side)[f] = at; continue; }
            body_put_place(&p, bone, at);
            if (c->to->places[bone]) c->to->places[bone][f] = p.place[bone];
            if (c->to->turns[bone]) c->to->turns[bone][f] = unit_quat(on < 0 ? turned : both(back(p.round[on]), turned));
        }
    }
    posed_end(&p);
    posed_end(&theirs_now);
    moves_free(&theirs);
    moves_free(&now);
    free(of);
    free(as_it_is);
    return true;
}
const struct kind KIND_TAKE = { "take", "which frames or which move, in quotes, and if it is another dancer's, from and her name, as in: take 700-760 from <her name>, or: take from <her name>", AT_KEY_POSE, SOFTLY, FEET_GO_OVER, make_take };
