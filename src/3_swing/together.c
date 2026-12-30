/* together.c: locks that hang side by side go as one: each takes on some of the speed of those beside it, and they get neither into one another nor far apart.
 * In:     what hangs, as she stands and at the moment; the lines "goes-together" of the dance's text
 * Out:    the speeds and the ends of the pieces that such a line names
 * Test:   tests/3_swing/test_kept_off.c
 *
 * That is what a fluid of hair would do, of which each lock is a drop: what is near goes alike, and what is there keeps its room. */
#include "together.h"
#include "bone_name.h"
#include "memory.h"
#include <stdlib.h>

static const double BESIDE = 0.08;                           /* m; ends that are further apart as she stands have nothing to do with each other */
static const double NEAREST = 0.6, FURTHEST = 1.5;           /* times as far apart as she stands: so much they may close up or spread before they are held */
static const double GIVES = 0.15;                            /* of what is missing, in each push: softly, as an arm may go between two locks */
static const double SOFTER = 0.75;                           /* of 1, for each piece further down: the roots go as a sheet, and the tips swing by themselves, or all of it would be one stiff bag */
static const double AT_ONE = 1e-4;                           /* m; ends so near each other show no way */

double together_by(const struct dance_text *text, int dancer, const char *settings)
{
    for (int i = 0; i < text->goes_together_count; i++) if (text->goes_together[i].dancer == dancer && name_fits(settings, text->goes_together[i].settings)) return text->goes_together[i].shares;
    return 0;
}

void together_find(struct hanging *h)
{
    for (int a = 0; a < h->count; a++) for (int b = a + 1; b < h->count; b++) {
        const struct piece *one = &h->pieces[a], *other = &h->pieces[b];
        double far = long_is(minus(one->at, other->at));
        if (!(one->shares > 0) || !(other->shares > 0) || one->strip == other->strip || other->above == a || far >= BESIDE) continue;
        h->pairs = more_room(h->pairs, h->pair_count, sizeof *h->pairs);
        h->pairs[h->pair_count++] = (struct side_by_side){ a, b, far, (1 - far / BESIDE) * (1 - far / BESIDE) * pow(SOFTER, max(one->down, other->down)) };
    }
}

/* What the one takes on the other gives, so that all of them together go as fast as before. */
void together_share(struct hanging *h, double step)
{
    for (int i = 0; i < h->pair_count; i++) {
        const struct side_by_side *p = &h->pairs[i];
        struct piece *a = &h->pieces[p->a], *b = &h->pieces[p->b];
        struct vec apart = times(minus(b->speed, a->speed), fmin(fmin(a->shares, b->shares) * step * p->counts, 0.5));
        a->speed = plus(a->speed, apart);
        b->speed = minus(b->speed, apart);
    }
}

void together_space(struct hanging *h)
{
    for (int i = 0; i < h->pair_count; i++) {
        const struct side_by_side *p = &h->pairs[i];
        struct piece *a = &h->pieces[p->a], *b = &h->pieces[p->b];
        struct vec way = minus(b->at, a->at);
        double far = long_is(way), due = limit(far, NEAREST * p->far, FURTHEST * p->far);
        if (far < AT_ONE || due == far) continue;
        struct vec by = times(way, (due - far) / far * GIVES * p->counts / 2);
        a->at = minus(a->at, by);
        b->at = plus(b->at, by);
    }
}
