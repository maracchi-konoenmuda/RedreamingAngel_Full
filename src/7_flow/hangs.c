/* hangs.c: holds what hangs against what carries it, and against how it hangs at rest.
 * In:     how she goes in a stretch of her dance, and the frames
 * Out:    a cell for each thing that hangs
 * Test:   tests/7_flow/test_flow.c */
#include "hangs.h"
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

static const double LATEST = 1;              /* beats; what hangs answers within that, or it is another move that it answers to */
static const double ALIKE = 0.5;             /* how well two rows go together, 1 being best; below it nobody can say how much later the one is */
static const double AT_REST = 5;             /* degrees from where it comes to rest */
static const double OF_THE_HOLD = 0.25;      /* the last quarter of a moving hold tells where it comes to rest */
static const double MOST = 0.99;             /* of all strands in all frames; one strand in one frame is not seen */
static const double STILL = 1;               /* degrees a second; what turns slower does not move to the eye */

/* How well the one row goes with the other so many frames later: 1 if in all, 0 if not at all. */
static double goes_with(const double *carried, const double *turns, int count, int later)
{
    double x = 0, y = 0, xx = 0, yy = 0, xy = 0;
    for (int i = 0; i < count; i++) { x += carried[i]; y += turns[i + later]; }
    x /= count; y /= count;
    for (int i = 0; i < count; i++) { double a = carried[i] - x, b = turns[i + later] - y; xx += a * a; yy += b * b; xy += a * b; }
    return xx > 0 && yy > 0 ? xy / sqrt(xx * yy) : 0;
}

static void find_late(const struct hanging *h, int first, int count, int in_all, double beat, struct hang_cell *cell)
{
    double best = ALIKE, well = 0;
    for (int later = 0; later <= LATEST * beat && first + count + later <= in_all; later++) {
        well = goes_with(h->carried + first, h->turns + first, count, later);
        if (well > best) { best = well; cell->late = later; cell->is_late_known = true; }
    }
    if (well == best) cell->is_late_known = false;    /* still going together better and better: with something later, then */
}

static double from_way(const struct hanging *h, int strands, int count, int i, const struct vector *ways)    /* the mean over the strands, degrees */
{
    double sum = 0;
    for (int k = 0; k < strands; k++) sum += acos(fmax(-1, fmin(1, dot(h->lies[(size_t)k * count + i], ways[k])))) * DEGREES;
    return sum / strands;
}

static void find_rest(const struct hanging *h, int strands, int count, int after, int held, struct hang_cell *cell)    /* both counted in the rows */
{
    int quarter = held - (int)(OF_THE_HOLD * (held - after)), i = held;
    struct vector *ways = room_for(strands, sizeof *ways);
    for (int k = 0; k < strands; k++) {
        for (int f = quarter; f <= held; f++) { struct vector v = h->lies[(size_t)k * count + f]; ways[k] = (struct vector){ ways[k].x + v.x, ways[k].y + v.y, ways[k].z + v.z }; }
        ways[k] = unit_vector(ways[k]);
    }
    while (i >= after && from_way(h, strands, count, i, ways) < AT_REST) i--;
    cell->rests = i < quarter ? RESTS : GOES_ON;
    cell->rest = i + 1 - after;
    free(ways);
}

static const struct vector DOWN = { 0, -1, 0 };
struct hang_cell hangs_so(const struct thing *thing, const struct hanging *h, const struct rows *r, struct frames in, int after, int held, double beat)
{
    struct hang_cell cell = { .rests = NO_HOLD };
    int first = max(in.first - r->frames.first, 0), count = min(in.last - r->frames.first, r->count - 1) - first + 1;
    if (!thing->strand_count || count <= 0) return cell;
    float *from_down = room_for((size_t)count * thing->strand_count, sizeof *from_down);
    int n = 0;
    cell.name = thing->name;
    for (int k = 0; k < thing->strand_count; k++) for (int i = first; i < first + count; i++) {
        double angle = acos(fmax(-1, fmin(1, dot(h->lies[(size_t)k * r->count + i], DOWN)))) * DEGREES;
        cell.mean += angle;
        from_down[n++] = (float)angle;
    }
    cell.mean /= n;
    cell.most = share_below(from_down, n, MOST);
    free(from_down);
    find_late(h, first, count, r->count, beat, &cell);
    if (after != NO_FRAME && held != NO_FRAME && held > after && held <= r->frames.last) find_rest(h, thing->strand_count, r->count, after - r->frames.first, held - r->frames.first, &cell);
    return cell;
}

bool hangs_still(const struct rows *r, struct frames in)
{
    for (int t = 0; t < r->thing_count; t++) for (int f = max(in.first, r->frames.first); r->things[t].turns && f <= min(in.last, r->frames.last); f++)
        if (r->things[t].turns[f - r->frames.first] > STILL) return false;
    return true;
}
