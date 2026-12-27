/* spots.c: keeps what hangs out of a dancer: spots on it, at its ends, along it and between the strips of a skirt, are pushed out of round bodies on her bones.
 * In:     what hangs on her, and where her bones are
 * Out:    the spots; the ends of the pieces, moved so that no spot is deeper in a body than as she stands
 * Test:   tests/3_swing/test_hang.c */
#include "spots.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static const double ALONG[] = { 0.33, 0.67 };                /* of a piece: so far along it there are spots too */
static const double ACROSS[] = { 0.25, 0.5, 0.75 };          /* of the way from one strip of a skirt to the next */
static const double OVER_FLOOR = 0.01;                       /* m; so much more than half its thickness */
static const double LEAST_SQUARE = 0.15;                     /* a spot far up a piece moves that one's end by no more than if its share's square were so much */
static const double ANY = 1e-4;                              /* of 1; a smaller share is none */
static const double NO_WAY = 1e-6;                           /* m; so near to the middle of a body there is no way out */
static const double A_POINT = 1e-10;                         /* m2; a body that is no longer is a ball */

/* ---- Which there are ---- */

static void add_spot(struct hanging *h, int of, int count, const struct end *ends)
{
    struct spot_on s = { .of = of, .count = count, .deep = room_for(h->pieces[of].bodies.count, sizeof *s.deep) };
    memcpy(s.ends, ends, count * sizeof *ends);
    h->spots = more_room(h->spots, h->spot_count, sizeof *h->spots);
    h->spots[h->spot_count++] = s;
}

struct strip { int first, depth; double way; };              /* first: a piece; way: on which side of her it hangs, rad */
static int by_way(const void *a, const void *b)
{
    const struct strip *x = a, *y = b;
    return x->way != y->way ? (x->way < y->way ? -1 : 1) : x->first - y->first;
}
static int piece_at(const struct hanging *h, int strip, int depth)
{
    for (int i = 0; i < h->count; i++) if (h->pieces[i].strip == strip && h->pieces[i].depth == depth) return i;
    return -1;
}

/* The strips of a skirt lie side by side, all round her: it keeps out between one and the next as well. */
static void add_between(struct hanging *h, const struct hangs_text *how)
{
    enum { RING = 3 };                                       /* fewer go round nothing */
    struct strip *strips = room_for(h->count, sizeof *strips);
    struct vec middle = { 0 };
    int count = 0;
    for (int i = 0; i < h->count; i++) if (h->pieces[i].how == how && !h->pieces[i].depth) { strips[count++].first = i; middle = plus(middle, h->pieces[i].at); }
    middle = times(middle, 1.0 / max(count, 1));
    for (int i = 0; i < count; i++) { struct vec at = h->pieces[strips[i].first].at; strips[i].way = atan2(at.x - middle.x, at.z - middle.z); }
    qsort(strips, count, sizeof *strips, by_way);
    for (int i = 0; count >= RING && i < count; i++) {
        int first = h->pieces[strips[i].first].strip, second = h->pieces[strips[(i + 1) % count].first].strip;
        for (int depth = 0, a, b; (a = piece_at(h, first, depth)) >= 0 && (b = piece_at(h, second, depth)) >= 0; depth++) for (int k = 0; k < _countof(ACROSS); k++) {
            double p = ACROSS[k];
            const struct piece *one = &h->pieces[a], *other = &h->pieces[b];
            add_spot(h, a, 2, (struct end[]){ { a, p }, { b, 1 - p } });
            if (one->goes_on && other->goes_on) add_spot(h, a, 4, (struct end[]){ { a, p / 2 }, { b, (1 - p) / 2 }, { one->above, p / 2 }, { other->above, (1 - p) / 2 } });
        }
    }
    free(strips);
}

/* ---- Where they are ---- */

void spots_bodies(const struct hanging *h, const struct vec *at, const struct quat *round, struct line *lines)
{
    for (int i = 0; i < h->body_count; i++) {
        const struct body *b = &h->body[i];
        struct vec from = plus(at[b->bone], turn_vec(round[b->bone], b->from)), way = minus(plus(at[b->bone], turn_vec(round[b->bone], b->to)), from);
        lines[i] = (struct line){ from, way, inner(way, way) };
    }
}

static struct vec fixed_part(const struct hanging *h, const struct spot_on *s, const struct vec *at, const struct quat *round)    /* the share that goes with where the first piece begins */
{
    double left = 1;
    for (int i = 0; i < s->count; i++) left -= s->ends[i].share;
    return left > ANY ? times(piece_begins(&h->pieces[s->ends[0].piece], at, round), left) : (struct vec){ 0 };
}
static struct vec spot_at(const struct hanging *h, const struct spot_on *s, struct vec fixed)
{
    for (int i = 0; i < s->count; i++) fixed = plus_times(fixed, h->pieces[s->ends[i].piece].at, s->ends[i].share);
    return fixed;
}

/* How much too near a place is to a body, if it may not be in it at all, and which way is out. far: how long that way is. */
static double too_near(const struct piece *p, const struct body *b, const struct line *line, struct vec place, struct vec *out, double *far)
{
    struct vec way = minus(place, line->from);
    double along = line->square < A_POINT ? 0 : limit(inner(way, line->way) / line->square, 0, 1);
    *out = plus_times(way, line->way, -along);
    *far = long_is(*out);
    return b->from_thick + (b->to_thick - b->from_thick) * along + p->thick + p->how->off - *far;
}

void spots_push(struct hanging *h, const struct line *lines, const struct vec *at, const struct quat *round)
{
    for (int k = 0; k < h->spot_count; k++) {
        const struct spot_on *s = &h->spots[k];
        const struct piece *of = &h->pieces[s->of];
        struct vec fixed = fixed_part(h, s, at, round);
        double square = 0, high = spot_at(h, s, fixed).y;
        for (int i = 0; i < s->count; i++) square += s->ends[i].share * s->ends[i].share;
        square = fmax(square, LEAST_SQUARE);
        for (int i = 0; i < s->count && high < s->lowest; i++) h->pieces[s->ends[i].piece].at.y += (s->lowest - high) * s->ends[i].share / square;
        for (int i = 0; i < of->bodies.count; i++) {
            struct vec out;
            double far, missing = too_near(of, &h->body[of->bodies.first + i], &lines[of->bodies.first + i], spot_at(h, s, fixed), &out, &far) - s->deep[i];
            if (missing <= 0 || far < NO_WAY) continue;
            for (int e = 0; e < s->count; e++) { struct vec *end = &h->pieces[s->ends[e].piece].at; *end = plus_times(*end, out, missing / far * s->ends[e].share / square); }
        }
    }
}

/* As she stands some of it lies in a body, and lower than it is thick over the floor. So deep it may always be: pushed out all the way, the back of a skirt stands off her in a bump. */
static void note_as_she_stands(struct hanging *h, const struct standing *stands)
{
    struct line *lines = room_for(h->body_count, sizeof *lines);
    spots_bodies(h, stands->at, stands->round, lines);
    for (int k = 0; k < h->spot_count; k++) {
        struct spot_on *s = &h->spots[k];
        const struct piece *of = &h->pieces[s->of];
        struct vec place = spot_at(h, s, fixed_part(h, s, stands->at, stands->round)), out;
        double far;
        s->lowest = fmin(place.y, of->thick + OVER_FLOOR);
        for (int i = 0; i < of->bodies.count; i++) s->deep[i] = fmax(too_near(of, &h->body[of->bodies.first + i], &lines[of->bodies.first + i], place, &out, &far), 0);
    }
    free(lines);
}

void spots_find(struct hanging *h, const struct standing *stands)
{
    for (int i = 0; i < h->count; i++) {
        const struct piece *p = &h->pieces[i];
        int above = p->above;
        bool goes_on = p->goes_on;
        add_spot(h, i, 1, &(struct end){ i, 1 });
        for (int k = 0; k < _countof(ALONG) && p->how->lies != LIES_STRAND; k++) add_spot(h, i, goes_on ? 2 : 1, (struct end[]){ { i, ALONG[k] }, { above, 1 - ALONG[k] } });
    }
    for (int i = 0; i < h->count; i++) {                     /* once for each skirt */
        const struct hangs_text *how = h->pieces[i].how;
        int first = 0;
        while (h->pieces[first].how != how) first++;
        if (first == i && how->lies == LIES_RING) add_between(h, how);
    }
    note_as_she_stands(h, stands);
}
