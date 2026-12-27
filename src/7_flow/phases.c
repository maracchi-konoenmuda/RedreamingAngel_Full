/* phases.c: finds the phases of a move by how fast the whole body is, and the lead by which part speeds up first.
 * In:     how she goes in a stretch of her dance, and a move in it
 * Out:    the phases of the move, and how much later than the lead each part begins
 * Test:   tests/7_flow/test_flow.c */
#include "phases.h"
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* A part begins once it has come so far from its slowest to its fastest. Nobody can say how soon an eye sees it, so three are asked, and what two of them say holds. */
static const double SEEN[] = { 0.25, 0.15, 0.35 };    /* the first tells the frame */
enum { ASKED = 3, MOST_OF_THEM = 2, TOGETHER = 1 };   /* TOGETHER: frames; what begins no further apart begins together to the eye */
static const double HARDLY = 0.25, HARDLY_TURNS = 60; /* legs and degrees a second; what is never faster does not count as moving */
static const double SPEEDS_UP = 0.25;                 /* of its fastest; what speeds up by less only goes on as it did in the move before */
static const double AT_AN_END = 0.25;                 /* beats of a move; there a part is slowest before it begins, or after it ends */
static const double OF_THE_FASTEST = 0.5;             /* in the tsume the whole body is faster than this share of its fastest */
static const double SHORTEST_TAME = 0.25;             /* beats; what is shorter is only how a tsume begins */
static const double QUIET = 0.5;                      /* legs a second, the whole body; in the moving holds of the game's own dance it is slower */
static const double SHORTEST_HOLD = 2 / 3.0;          /* beats; in every key pose she is slow for a moment, and after a large move for half a beat */
static const double NEAR = 0.125;                     /* beats; so far text and dance may be apart in a key pose. Three frames: the eye sees more */
static const double NEAR_HOLD = 0.25;                 /* beats; a moving hold goes over into the next move, and nobody sees its end to the frame */
static const double LOOKS_ON = 1;                     /* beat after the move; she may be slowest late in a moving hold */
static const double GETS_READY = 0.25;                /* beats before the written move; if she is slowest there, what begins is looked for from then on */
static const double GOES_SOMEWHERE = 0.12;            /* legs; what ends nearer to where it was has no way that it could go back on */
static const double LEAST_BACK = 0.1, MOST_BACK = 0.5;    /* shares of the way; what goes back further swings round in an arc */
static const double AWAY = 0.1;                       /* legs; a part that is never further from the straight way goes straight */
static const double PLANTED = 0.17, ON_FLOOR = 0.08;  /* legs a second, and legs above where the ball of a standing foot is */
static const double ALL_THROUGH = 0.9;                /* share of a move */
enum { ENOUGH_FOR_CARDBOARD = 4, ENOUGH_FOR_DOMINOES = 5 };    /* parts; fewer are chance: in the game's own dance four begin with the same wait between them now and then */

/* ---- Which part begins when ---- */

/* Where a row has come so far from its slowest to its fastest, from its beginning on, or if back, from its end; -1 if it does not speed up. */
static int begins_at(const double *row, int count, double beat, double share, double hardly, bool back)
{
    int end = min((int)(AT_AN_END * beat) + 1, count), slowest = 0;
    double fastest = 0;
#define AT(i) row[back ? count - 1 - (i) : (i)]
    for (int i = 1; i < end; i++) if (AT(i) < AT(slowest)) slowest = i;
    for (int i = slowest; i < count; i++) fastest = fmax(fastest, AT(i));
    if (fastest < hardly || fastest - AT(slowest) < SPEEDS_UP * fastest) return -1;
    double from = AT(slowest) + share * (fastest - AT(slowest));
    for (int i = slowest; i < count; i++) if (AT(i) > from) return back ? count - 1 - i : i;
#undef AT
    return -1;
}

/* Hips, chest and head may also begin by turning. */
static void part_begins(const struct rows *r, int part, int first, int count, double beat, double share, struct cell *cell)
{
    *cell = (struct cell){ .begins = NO_FRAME };
    for (int by = 0; by < SIDES + (part <= PART_HEAD); by++) {
        const double *row = (by < SIDES ? r->speeds[part][by] : r->turns[part]) + first;
        double hardly = by < SIDES ? HARDLY : HARDLY_TURNS;
        int begins = begins_at(row, count, beat, share, hardly, false), ends = begins_at(row, count, beat, share, hardly, true);
        for (int i = 0; by < SIDES && i < count; i++) cell->fast = fmax(cell->fast, row[i]);
        if (begins < 0) continue;
        begins += r->frames.first + first;
        ends = (ends < 0 ? count - 1 : ends) + r->frames.first + first;    /* it may still speed up as the move ends */
        bool is_first = cell->begins == NO_FRAME;
        if (is_first || begins < cell->begins) { cell->begins = begins; cell->side = by < SIDES ? by : LEFT; }
        if (is_first || (part > PART_HEAD && begins > cell->last_begins)) { cell->last_begins = begins; cell->last_side = by < SIDES ? by : LEFT; }
        cell->ends = is_first ? ends : min(cell->ends, ends);
        cell->last_ends = is_first ? ends : max(cell->last_ends, ends);
    }
    if (part <= PART_HEAD) { cell->last_begins = cell->begins; cell->ends = cell->last_ends; }    /* it is one thing, whether it goes or turns */
}

static void find_lead(const struct rows *r, int first, int count, double beat, struct phases *p)
{
    int says_so[BODY_PARTS] = { 0 };
    p->lead_at = p->last_at = NO_FRAME;
    for (int k = ASKED - 1; k >= 0; k--) {    /* the one that tells the frames comes last, and stays */
        int earliest = INT_MAX;
        for (int part = 0; part < BODY_PARTS; part++) {
            part_begins(r, part, first, count, beat, SEEN[k], &p->parts[part]);
            if (p->parts[part].begins != NO_FRAME) earliest = min(earliest, p->parts[part].begins);
        }
        for (int part = 0; part < BODY_PARTS; part++) says_so[part] += p->parts[part].begins != NO_FRAME && p->parts[part].begins <= earliest + TOGETHER;
        if (!k && earliest != INT_MAX) p->lead_at = earliest;
    }
    for (int part = BODY_PARTS - 1; part >= 0; part--) {
        struct cell *cell = &p->parts[part];
        cell->leads = says_so[part] >= MOST_OF_THEM;
        if (cell->leads) p->lead = (enum body_part)part;
        if (cell->begins != NO_FRAME && cell->last_begins >= p->last_at) { p->last = (enum body_part)part; p->last_at = cell->last_begins; p->last_side = cell->last_side; }
    }
}

/* ---- The whole body ---- */

static int fastest_in(const double *row, int count)
{
    int at = 0;
    for (int i = 1; i < count; i++) if (row[i] > row[at]) at = i;
    return at;
}

/* ends: where she is slowest at its end, which may lie a little beyond the move as it is written. */
static void find_tsume(const double *whole, int count, int ends, int begins, double beat, struct phases *p)
{
    int peak = fastest_in(whole, count), first = peak, last = peak;
    p->fast = whole[peak];
    for (int i = 0; i < count; i++) if (whole[i] > OF_THE_FASTEST * p->fast) { first = min(first, i); last = i; }
    while (last < ends && whole[last + 1] > OF_THE_FASTEST * p->fast) last++;
    p->tsume = (struct frames){ begins + first, begins + last };
    p->is_tsume_clear = first > 0 || last < ends;
    p->tame = first >= SHORTEST_TAME * beat ? first : 0;
}

/* Of the moments after the fastest one in which she is slower than before and after, the one next to the end of the move. */
static int slowest_near(const struct rows *r, int from, int end, int until)
{
    int best = -1;
    for (int i = max(from, 1); i <= min(until, r->count - 2); i++)
        if (r->whole[i] < r->whole[i - 1] && r->whole[i] <= r->whole[i + 1] && (best < 0 || abs(i - end) < abs(best - end))) best = i;
    return best;
}

static struct frames quiet_round(const struct rows *r, int at, double beat)
{
    int first = at, last = at;
    if (at < 0 || r->whole[at] >= QUIET) return (struct frames){ NO_FRAME, NO_FRAME };
    while (first > 0 && r->whole[first - 1] < QUIET) first--;
    while (last < r->count - 1 && r->whole[last + 1] < QUIET) last++;
    if (last - first + 1 < SHORTEST_HOLD * beat) return (struct frames){ NO_FRAME, NO_FRAME };
    return (struct frames){ r->frames.first + first, r->frames.first + last };
}

/* ---- The way of each part ---- */

static struct vector place_at(const struct rows *r, int part, int side, int i)
{
    const double *at = &r->places[part][side][3 * i];
    return (struct vector){ (float)at[0], (float)at[1], (float)at[2] };
}

static void find_ways(const struct rows *r, int first, int count, struct phases *p)
{
    int peak = fastest_in(r->whole + first, count);
    p->wind_back = p->breakdown = (struct way_off){ .frame = NO_FRAME };
    for (int part = 0; part < BODY_PARTS; part++) for (int side = 0; side < SIDES; side++) {
        struct vector from = place_at(r, part, side, first), way = way_between(from, place_at(r, part, side, first + count - 1));
        double length = vector_length(way);
        for (int i = 0; i < count; i++) {
            struct vector gone = way_between(from, place_at(r, part, side, first + i));
            double along = length > 0 ? dot(gone, way) / length : 0, aside = sqrt(fmax(0, (double)dot(gone, gone) - along * along));
            if (aside > fmax(AWAY, p->breakdown.much)) p->breakdown = (struct way_off){ part, side, r->frames.first + first + i, aside };
        }
        if (length < GOES_SOMEWHERE) continue;
        struct way_off back = { part, side, NO_FRAME, LEAST_BACK };
        for (int i = 0; i < peak; i++) {
            double share = -dot(way_between(from, place_at(r, part, side, first + i)), way) / (length * length);
            if (share > back.much) { back.much = share; back.frame = r->frames.first + first + i; }
        }
        if (back.frame != NO_FRAME && back.much <= MOST_BACK && back.much > p->wind_back.much) p->wind_back = back;
    }
}

static struct planted planted_in(const struct rows *r, int side, int first, int count)
{
    int still = 0, from = count, until = 0;
#define STANDS(i) (r->slides[side][first + (i)] < PLANTED && r->heights[side][first + (i)] < ON_FLOOR)
    for (int i = 0; i < count; i++) still += STANDS(i);
    while (from > 0 && STANDS(from - 1)) from--;
    while (until < count && STANDS(until)) until++;
#undef STANDS
    if (still >= ALL_THROUGH * count) return (struct planted){ PLANTED_ALL_THROUGH, NO_FRAME };
    if (from < count) return (struct planted){ PLANTED_FROM, r->frames.first + first + from };
    if (until) return (struct planted){ PLANTED_UNTIL, r->frames.first + first + until - 1 };
    return (struct planted){ NEVER_PLANTED, NO_FRAME };
}

/* ---- Patterns of faults ---- */

static int by_size(const void *a, const void *b) { return *(const int *)a - *(const int *)b; }

/* Cardboard: all begin together and end together. Dominoes: each begins the same wait after the one before. */
static void find_patterns(struct phases *p)
{
    int begins[BODY_PARTS], n = 0, shortest = INT_MAX, longest = 0, first_ends = INT_MAX, last_ends = 0;
    for (int part = 0; part < BODY_PARTS; part++) if (p->parts[part].begins != NO_FRAME) {
        begins[n++] = p->parts[part].begins;
        first_ends = min(first_ends, p->parts[part].ends);
        last_ends = max(last_ends, p->parts[part].last_ends);
    }
    if (n < ENOUGH_FOR_CARDBOARD) return;
    qsort(begins, n, sizeof *begins, by_size);
    for (int i = 1; i < n; i++) { shortest = min(shortest, begins[i] - begins[i - 1]); longest = max(longest, begins[i] - begins[i - 1]); }
    p->is_cardboard = p->last_at - p->lead_at <= TOGETHER && last_ends - first_ends <= TOGETHER;
    p->is_dominoes = n >= ENOUGH_FOR_DOMINOES && shortest > TOGETHER && longest - shortest <= TOGETHER;
}

/* ---- All of it ---- */

void phases_take(const struct rows *r, struct frames move, double beat, struct phases *p)
{
    int first = move.first - r->frames.first, count = move.last - move.first + 1, end = first + count - 1;
    *p = (struct phases){ .tsume = { NO_FRAME, NO_FRAME }, .quiet = { NO_FRAME, NO_FRAME }, .key_pose = NO_FRAME };
    int ready = slowest_near(r, first - (int)(GETS_READY * beat), first, first);
    if (ready < 0) ready = first;
    find_lead(r, ready, end - ready + 1, beat, p);
    for (int side = 0; side < SIDES; side++) p->feet[side] = planted_in(r, side, first, count);
    find_ways(r, first, count, p);
    if (p->lead_at == NO_FRAME) return;
    int slowest = slowest_near(r, first + fastest_in(r->whole + first, count) + 1, end, end + (int)(LOOKS_ON * beat));
    find_tsume(r->whole + first, count, slowest < 0 ? count - 1 : slowest - first, move.first, beat, p);
    if (slowest >= 0) p->key_pose = r->frames.first + slowest;
    p->quiet = quiet_round(r, slowest, beat);
    find_patterns(p);
}

bool agrees_on_key_pose(const struct phases *p, int frame, double beat)
{
    return p->key_pose != NO_FRAME && frame >= min(p->tsume.last, p->key_pose) - NEAR * beat && frame <= p->key_pose + NEAR * beat;
}
bool agrees_on_hold(const struct phases *p, int held, double beat) { return p->quiet.first != NO_FRAME && abs(p->quiet.last - held) <= NEAR_HOLD * beat; }
int settle_of(const struct phases *p) { return p->key_pose == NO_FRAME ? NO_FRAME : max(p->key_pose - p->tsume.last, 0); }
