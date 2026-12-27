/* tight.c: lifts a short tight skirt off her about where it hangs, as a hinged flap is: pushed straight away from the middle of a thigh, a strip at the front of her, between both, would slip off to one side.
 * In:     its strips, and where her bones and the round bodies on them are
 * Out:    the ends of the strips, moved so that none is deeper in a body than as she stands
 * Test:   tests/3_swing/test_tight.c */
#include "tight.h"

static const double FURTHEST = 1;                    /* rad; the settings allow 20 degrees from where her animators have it, but here a thigh may be lifted as in none of their clips */
static const double TIED = 0.1;                      /* of 1; so much of the way back two strips go at a time, as the game's own settings have it */
static const double SLIDES = 0.02;                   /* m for each radian; so far what is lifted off comes away from her at the waist too, or her thighs would cut its upper part */
static const double MOST_LIFTED = 0.05;              /* m at a time */
static const double HARDLY = 0.02;                   /* m2 for each m2; a spot that lifting hardly moves away from the body stays */
static const double A_POINT = 1e-10;                 /* m2; a body that is no longer is a ball */

static struct vec level(struct vec v) { return (struct vec){ v.x, 0, v.z }; }

void tight_hinge(struct hanging *h, int piece, const struct standing *stands)
{
    struct piece *p = &h->pieces[piece];
    struct vec away = level(minus(stands->at[p->bone], stands->at[h->pieces[p->root].parent]));
    struct quat sees = back(stands->round[p->parent]);
    p->outwards = turn_vec(sees, unit_vec(away));
    p->hinge = turn_vec(sees, unit_vec(across(turn_vec(stands->round[p->bone], p->tip), away)));
    p->furthest = FURTHEST;
}

/* Where a spot is, seen from the line within a body, and how it goes as its ends are lifted. */
struct lifted { struct vec way, goes, lifts[MOST_ENDS]; double far, need; };    /* way: from the line to the spot; lifts: of each end; far, need: m */
static struct lifted look(const struct hanging *h, const struct spot_on *s, const struct body *b, const struct line *line, const struct vec *at, const struct quat *round)
{
    struct lifted l = { 0 };
    const struct piece *of = &h->pieces[s->of];
    struct vec place = { 0 };
    for (int i = 0; i < s->count; i++) {
        const struct piece *p = &h->pieces[s->ends[i].piece];
        double share = s->ends[i].share;
        struct vec begins = piece_begins(p, at, round), way = minus(p->at, begins);
        l.lifts[i] = times(unit_vec(across(turn_vec(round[p->parent], p->hinge), way)), share);
        place = plus_times(place, plus_times(begins, way, s->down), share);
        l.goes = plus_times(l.goes, l.lifts[i], share * s->down);
    }
    double along = line->square < A_POINT ? 0 : limit(inner(minus(place, line->from), line->way) / line->square, 0, 1);
    l.way = minus(place, plus_times(line->from, line->way, along));
    l.far = long_is(l.way);
    l.need = b->from_thick + (b->to_thick - b->from_thick) * along + of->thick + of->how->off;
    if (along > 0 && along < 1) l.goes = plus_times(l.goes, line->way, -inner(l.goes, line->way) / line->square);    /* going along the body takes it no further out */
    return l;
}

void tight_note(const struct hanging *h, struct spot_on *s, const struct line *lines, const struct vec *at, const struct quat *round)
{
    struct bodies in = h->pieces[s->of].bodies;
    for (int i = 0; i < in.count; i++) {
        struct lifted l = look(h, s, &h->body[in.first + i], &lines[i], at, round);
        s->deep[i] = fmax(l.need - l.far, 0);
    }
}

void tight_lift(struct hanging *h, const struct spot_on *s, const struct line *lines, const struct vec *at, const struct quat *round)
{
    struct bodies in = h->pieces[s->of].bodies;
    for (int i = 0; i < in.count; i++) {
        struct lifted l = look(h, s, &h->body[in.first + i], &lines[i], at, round);
        double need = l.need - s->deep[i], square = inner(l.goes, l.goes), towards = inner(l.way, l.goes);
        if (l.far >= need || square < HARDLY) continue;
        double by = fmin((-towards + sqrt(towards * towards - square * (l.far * l.far - need * need))) / square, MOST_LIFTED);    /* so far along that way it is as far off as it has to be */
        for (int e = 0; e < s->count; e++) { struct vec *end = &h->pieces[s->ends[e].piece].at; *end = plus_times(*end, l.lifts[e], by); }
    }
}

void tight_tie(struct hanging *h)
{
    for (int i = 0; i < h->tie_count; i++) {
        struct piece *a = &h->pieces[h->ties[i].a], *b = &h->pieces[h->ties[i].b];
        struct vec way = minus(b->at, a->at);
        way = times(way, TIED * (1 - long_is(minus(b->goal, a->goal)) / long_is(way)) / 2);
        a->at = plus(a->at, way);
        b->at = minus(b->at, way);
    }
}

struct vec tight_place(const struct piece *p, struct vec led, double lifted) { return plus_times(led, p->outwards, SLIDES * lifted); }
