/* by_card.c: has the graphics card push all points of long hair off her and her cape, in many frames at once.
 * In:     the hair and what it lies on; in which frames, and how it hangs there
 * Out:    the ends of its pieces, moved as keeper_meet and keeper_push of on_her.h move them, to the last digit
 * Test:   tests/3_swing/test_hair.c
 *
 * src/card/hair.cu does it. Where her skin and her cape are is worked out here, once for all frames, on all cores. */
#include "by_card.h"
#include "card.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

/* So many at once: enough that the card is well at work, and so few that a question takes it milliseconds, as it draws the screen too; and so many are laid there at once. */
enum { FRAMES_AT_ONCE = 256, LAID_AT_ONCE = 64 };

struct by_card { const struct card_asks *asks; struct card_hair *hair; int first, pieces, bones, *bone, stops_after; };    /* bone: of those that carry points, which of hers each is; stops_after: only for a test */

/* Both outfits ask at the same time, and what opens the library is for one at a time. */
static const struct card_asks *the_card(void)
{
    const struct card_asks *asks;
#pragma omp critical (card)
    asks = card();
    return asks;
}
static void it_failed(void)
{
#pragma omp critical (card)
    if (card()) card_failed();
}

/* The points once more, which go by the few bones that carry any. */
static struct lock_point *points_by(struct by_card *b, const struct on_her *o)
{
    struct lock_point *points = room_for(o->count, sizeof *points);
    int *is = room_for(o->stage->bones, sizeof *is);         /* of each of her bones: which of those it is, and 1 more */
    b->bone = room_for(o->stage->bones, sizeof *b->bone);
    memcpy(points, o->points, o->count * sizeof *points);
    for (int i = 0; i < o->count; i++) for (int c = 0; c < points[i].carry_count; c++) {
        int *bone = &points[i].carry[c].bone;
        if (!is[*bone]) { b->bone[b->bones] = *bone; is[*bone] = ++b->bones; }
        *bone = is[*bone] - 1;
    }
    free(is);
    return points;
}

static bool lay(const struct by_card *b, const struct on_her *o, int surface, int count)
{
    const struct surface *s = &o->surfaces[surface];
    bool right = true;
    for (int from = 0; right && s->body.count && from < count; from += LAID_AT_ONCE) {
        int f, now = min(count - from, LAID_AT_ONCE);
        struct card_laid room = b->asks->hair_lay_room(b->hair, surface, now);
        if (!room.points) return false;
#pragma omp parallel
        {
            struct surface_at at;
            surface_room(&at, s, o->stage->bones);
            struct surface_at there = at;                    /* it is worked out right where the card fetches it */
#pragma omp for schedule(dynamic, 1)
            for (f = 0; f < now; f++) {
                there.points = (struct vector *)room.points[(size_t)f * s->body.skin.count];
                there.out = room.out + (size_t)f * s->spot_count;
                surface_place(s, o->stage, b->first + from + f, &there);
                room.low[f] = surface_low(s, &there);
            }
            surface_leave(&at);
        }
        card_is_asked();
        right = b->asks->hair_lay(b->hair, surface, from, now);
        card_has_answered();
    }
    return right;
}

struct by_card *by_card_begin(const struct on_her *o, int pieces, int first, int count, double off)
{
    const struct card_asks *asks = the_card();
    if (!asks) return NULL;
    struct by_card *b = room_for(1, sizeof *b);
    struct card_surface surfaces[MOST_SURFACES];
    const char *stops = getenv("CARD_STOPS_AFTER");      /* so many questions: so a test sees what happens if the card fails on the way */
    *b = (struct by_card){ .asks = asks, .first = first, .pieces = pieces, .stops_after = stops ? atoi(stops) : 0 };
    struct lock_point *points = points_by(b, o);
    for (int i = 0; i < o->surface_count; i++) {
        const struct surface *s = &o->surfaces[i];
        surfaces[i] = (struct card_surface){ s->body.skin.count, s->spot_count, s->body.count, s->body.corners, s->spot, s->border, s->neck };
    }
    b->hair = asks->hair_begin(&(struct card_hair_size){ count, o->surface_count, o->count, b->bones, pieces, off }, surfaces, points);
    free(points);
    bool right = b->hair != NULL;
    for (int i = 0; right && i < o->surface_count; i++) right = lay(b, o, i, count);
    if (right) return b;
    it_failed();
    by_card_end(b);
    return NULL;
}

bool by_card_push(struct by_card *b, struct hung *const *those, int count)
{
    for (int from = 0; from < count; from += FRAMES_AT_ONCE) {
        int i, now = min(count - from, FRAMES_AT_ONCE);
        struct card_hung room = b->asks->hair_room(b->hair, now);
        if (!room.frames) { it_failed(); return false; }
#pragma omp parallel for schedule(static)
        for (i = 0; i < now; i++) {
            const struct hung *h = those[from + i];
            room.frames[i] = h->frame - b->first;
            for (int k = 0; k < b->bones; k++) { size_t to = (size_t)i * b->bones + k; room.at[to] = h->m.at[b->bone[k]]; room.round[to] = h->m.round[b->bone[k]]; }
            for (int k = 0; k < b->pieces; k++) room.ends[(size_t)i * b->pieces + k] = h->hair.pieces[k].at;
        }
        card_is_asked();
        struct card_pushed pushed = b->asks->hair_push(b->hair, now);
        card_has_answered();
        if (!pushed.ends || (b->stops_after && !--b->stops_after)) { it_failed(); return false; }
        for (i = 0; i < now; i++) {
            struct hung *h = those[from + i];
            h->any = pushed.any[i] != 0;
            for (int k = 0; k < b->pieces; k++) h->hair.pieces[k].at = pushed.ends[(size_t)i * b->pieces + k];
        }
    }
    return true;
}

void by_card_end(struct by_card *b)
{
    if (!b) return;
    if (b->hair) b->asks->hair_end(b->hair);
    free(b->bone);
    free(b);
}
