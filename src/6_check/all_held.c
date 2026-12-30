/* all_held.c: holds one of the three against her dancer in all frames of a stretch, reading by reading.
 * In:     the scene, and a stretch that goes by readings of the rehearsal video
 * Out:    frame by frame both as held_against.h has them, and whether the dancer is seen; and what is wrong of it, told to found
 * Test:   tests/6_check/test_place.c */
#include "all_held.h"
#include "even.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

void all_held_free(struct all_held *all)
{
    free(all->at);
    free(all->there);
    free(all->much);
}

bool all_held_take(const struct scene *s, const struct stretch *t, const struct measured *m, int outfit, int dancer, struct found *found, struct all_held *all)
{
    const char *name = s->text->dancers[dancer].name;
    if (s->is_clip) { nothing_to_compare(t, found, outfit, name, "as the game's own clip is danced there, and the way out of it leads from that into the video"); return false; }
    *all = (struct all_held){ room_for(t->count, sizeof *all->at), room_for(t->count, sizeof *all->there), room_for(t->count, sizeof *all->much), t->count };
    bool any = false;    /* whether some reading of the section can be used */
    for (int i = 0, after; i < t->count; i = after) {    /* reading by reading */
        int which = t->filmed[i].which;
        const char *why = held_not(s, which, dancer);
        for (after = i; after < t->count && t->filmed[after].which == which; after++) all->there[after] = !why && held_take(s, which, dancer, m, t->first + after, &all->at[after]) && t->seen[after];
        if (why) found_not(found, t->first + i, t->first + after - 1, outfit, name, why);
        any |= !why && in_section(s, t, i, after);
    }
    if (!any) all_held_free(all);
    return any;
}

bool all_held_planted(const struct stretch *t, const struct all_held *all, int i, int side) { return t->filmed[i].reading->feet[side].stands[all->at[i].picture]; }

static struct vec in_picture(const struct held *h, struct vec place)
{
    double at[2] = { 0 };
    view_in_picture(&h->laid->studio, place, at);
    return (struct vec){ at[0], at[1], 0 };
}
static struct vec in_their_picture(const struct held *h, int joint) { return (struct vec){ h->laid->points[joint][h->picture][0], h->laid->points[joint][h->picture][1], 0 }; }
static void even_out(double *row, int count, double *room)
{
    even_softly(row, count, JOINTS_EVENED, room);
    memcpy(row, room, count * sizeof *row);
}

void all_held_bends(const struct all_held *all, struct bent j, bool flat, double *hers, double *theirs, bool *shown)
{
    double *room = room_for(all->count, sizeof *room);
    for (int i = 0; i < all->count; i++) {
        const struct held *h = &all->at[i];
        shown[i] = all->there[i];
        if (!h->laid) continue;
        if (flat) shown[i] = shown[i] && h->laid->shown[j.from][h->picture] && h->laid->shown[j.at][h->picture] && h->laid->shown[j.to][h->picture];
        hers[i] = flat ? held_bend(in_picture(h, h->worn[j.from]), in_picture(h, h->worn[j.at]), in_picture(h, h->worn[j.to])) : held_bend(h->hers[j.from], h->hers[j.at], h->hers[j.to]);
        theirs[i] = flat ? held_bend(in_their_picture(h, j.from), in_their_picture(h, j.at), in_their_picture(h, j.to)) : held_bend(h->theirs[j.from], h->theirs[j.at], h->theirs[j.to]);
    }
    even_out(hers, all->count, room);
    if (flat) even_out(theirs, all->count, room);    /* those in space are even already */
    free(room);
}

void all_held_tell(const struct stretch *t, const struct all_held *all, struct found *found, int least, int outfit, const char *who, says words)
{
    found_where(found, &(struct along){ .much = all->much, .there = all->there, .from = t->first, .count = all->count, .says = words, .of = all, .short_is_nothing = true }, least, outfit, who);
}
