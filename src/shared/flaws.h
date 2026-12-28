/* flaws.h: what decides about the faults that packing left in a texture: how stairs along an edge and bands go smooth, and where there are some.
 * In:     a picture and its pieces (painted.h)
 * Out:    each pixel without them; and of each tile how much of them there is. The same from C and from the graphics card, bit by bit
 * Test:   tests/9_clean/test_pixels.c
 *
 * Read by C and by CUDA. */
#pragma once
#include "painted.h"

/* ---- Stairs along an edge: each pixel becomes the mean of those along the edge that it lies on where the same is drawn as here, and none from across it ---- */

struct edge_way { float x, y, sure, strong; };    /* the way an edge goes, 1 long; how surely there is just one, from 0 to 1; and how many levels it changes by from pixel to pixel */

#define LOOKS_ROUND 2                        /* pixels, to each side: enough that the steps of a stair do not count as the edge's way */
BOTH_WAYS struct edge_way way_of_edge(const struct painted *p, int x, int y)
{
    int64_t xx = 0, yy = 0, xy = 0;
    for (int ay = y - LOOKS_ROUND; ay <= y + LOOKS_ROUND; ay++) for (int ax = x - LOOKS_ROUND; ax <= x + LOOKS_ROUND; ax++) {
        const int a = brightness(p, ax - 1, ay - 1), b = brightness(p, ax, ay - 1), c = brightness(p, ax + 1, ay - 1), d = brightness(p, ax - 1, ay), e = brightness(p, ax + 1, ay),
                  f = brightness(p, ax - 1, ay + 1), g = brightness(p, ax, ay + 1), h = brightness(p, ax + 1, ay + 1);
        const int64_t across = c - a + 2 * (e - d) + h - f, down = f - a + 2 * (g - b) + h - c;    /* eight times how it changes from pixel to pixel */
        xx += across * across; yy += down * down; xy += across * down;
    }
    struct edge_way way;
    way.x = way.y = way.sure = way.strong = 0;
    const double all = (double)(xx + yy), aside = (double)(xx - yy), apart = sqrt(aside * aside + 4.0 * (double)xy * (double)xy);
    if (!(all > 0)) return way;
    double along_x = xx >= yy ? -2.0 * (double)xy : apart - aside, along_y = xx >= yy ? aside + apart : -2.0 * (double)xy;
    const double size = sqrt(along_x * along_x + along_y * along_y);
    if (!(size > 0)) return way;
    way.x = (float)(along_x / size); way.y = (float)(along_y / size);
    way.sure = (float)(apart / all);
    way.strong = (float)(sqrt((all + apart) / 2 / ((2 * LOOKS_ROUND + 1) * (2 * LOOKS_ROUND + 1))) / (8 * LEVEL));
    return way;
}

/* Tried on trims, chains and emblems of the clothes: so the stairs are gone, and corners are as sharp as they were. */
#define GOES_ALONG 8                         /* pixels, both ways: an edge that rises by one in eight has steps so long */
#define TURNS_AWAY 0.85                      /* the cosine of 32 degrees; an edge that turns by more from pixel to pixel has a corner there */
#define SURE_FROM 0.35                       /* below that it is a corner or a weave, */
#define SURE_AT 0.75                         /* and from here on an edge for certain */
#define STRONG_FROM 2.5                      /* levels from pixel to pixel; a weaker one is shading, */
#define STRONG_AT 8.0                        /* and this one is drawn */
#define NOT_SEEN 3                           /* levels; whatever would change by less stays as it is */

/* What is drawn across an edge, from a pixel or from between pixels: brightness at whole pixels to both sides. */
#define SIDEWAYS 2                             /* pixels to each side that are held against each other */
#define PROFILE (2 * SIDEWAYS + 3)             /* and one more, as a stair moves the drawing by up to one pixel */
#define OTHER_DRAWING (8 * LEVEL)            /* what is off by more is something else, such as the gap after a stitch; */
#define OF_SLOPE 0.5                         /* but where the drawing itself goes from dark to bright, half of that from pixel to pixel more, as a stair is not packed twice alike */
#define OF_EDGE 0.5                         /* and all together half of what the edge changes by: it is looked for in steps of half a pixel, and the stair is a whole one */
BOTH_WAYS void profile_at(const struct painted *p, double x, double y, double along_x, double along_y, double profile[PROFILE])
{
    for (int k = 0; k < PROFILE; k++) {
        const double ax = x - (k - PROFILE / 2) * along_y, ay = y + (k - PROFILE / 2) * along_x, left = floor(ax), top = floor(ay), fx = ax - left, fy = ay - top;
        const int l = (int)left, t = (int)top;
        profile[k] = (brightness(p, l, t) * (1 - fx) + brightness(p, l + 1, t) * fx) * (1 - fy) + (brightness(p, l, t + 1) * (1 - fx) + brightness(p, l + 1, t + 1) * fx) * fy;
    }
}
/* Is the same drawn there as here, if it may lie up to one pixel further to either side? Pixel by pixel it is not off by much; and there is as much ink in all, as half a thin stitch
 * on each of two pixels is not far from none. */
BOTH_WAYS bool goes_on_alike(const double here[PROFILE], const double there[PROFILE])
{
    for (int halves = -2; halves <= 2; halves++) {
        bool alike = true;
        double all = 0, first = 0, last = 0;
        for (int k = -SIDEWAYS; k <= SIDEWAYS && alike; k++) {
            const int at = 2 * k + halves + PROFILE - 1, one = at / 2;    /* in halves of a pixel from the first */
            const double is = at % 2 ? (here[one] + here[one + 1]) / 2 : here[one], off = there[k + PROFILE / 2] - is;
            const double before = one > 0 ? fabs(here[one] - here[one - 1]) : 0, after = one + 1 < PROFILE ? fabs(here[one + 1] - here[one]) : 0;
            alike = fabs(off) <= OTHER_DRAWING + OF_SLOPE * (before > after ? before : after);
            all += off;
            if (k == -SIDEWAYS) first = is;
            last = is;
        }
        if (alike && fabs(all) <= OTHER_DRAWING + OF_EDGE * fabs(last - first)) return true;
    }
    return false;
}

BOTH_WAYS void smooth_along(const struct painted *p, const struct edge_way *ways, int x, int y, uint8_t *to)
{
    const uint8_t *is = color_at(p, x, y);
    const struct edge_way here = ways[(size_t)y * p->wide + x];
    for (int k = 0; k < 4; k++) to[k] = is[k];
    const double share = between_ends((here.sure - SURE_FROM) / (SURE_AT - SURE_FROM)) * between_ends((here.strong - STRONG_FROM) / (STRONG_AT - STRONG_FROM));
    const int piece = piece_at(p, x, y);
    if (!piece || !(share > 0)) return;
    double sum[3], all = 1;
    for (int k = 0; k < 3; k++) sum[k] = is[k];
    for (int way = -1; way <= 1; way += 2) {
        double ax = x, ay = y, dx = way * (double)here.x, dy = way * (double)here.y, drawn_here[PROFILE], drawn_there[PROFILE];
        profile_at(p, x, y, dx, dy, drawn_here);
        for (int step = 1; step <= GOES_ALONG; step++) {
            ax += dx; ay += dy;
            const int left = (int)floor(ax), top = (int)floor(ay), near_x = (int)floor(ax + 0.5), near_y = (int)floor(ay + 0.5);
            if (piece_at(p, left, top) != piece || piece_at(p, left + 1, top) != piece || piece_at(p, left, top + 1) != piece || piece_at(p, left + 1, top + 1) != piece) break;
            const struct edge_way there = ways[(size_t)near_y * p->wide + near_x];
            const double alike = there.x * dx + there.y * dy;
            if (fabs(alike) < TURNS_AWAY || there.sure < SURE_FROM) break;
            profile_at(p, ax, ay, dx, dy, drawn_there);
            if (goes_on_alike(drawn_here, drawn_there)) {
                const double fx = ax - left, fy = ay - top, away = step / (GOES_ALONG + 1.0), weight = (1 - away * away) * (1 - away * away);
                const uint8_t *a = color_at(p, left, top), *b = color_at(p, left + 1, top), *c = color_at(p, left, top + 1), *d = color_at(p, left + 1, top + 1);
                for (int k = 0; k < 3; k++) sum[k] += weight * ((a[k] * (1 - fx) + b[k] * fx) * (1 - fy) + (c[k] * (1 - fx) + d[k] * fx) * fy);
                all += weight;
            }
            dx = alike < 0 ? -(double)there.x : there.x; dy = alike < 0 ? -(double)there.y : there.y;
        }
    }
    int made[3], most = 0;
    for (int k = 0; k < 3; k++) {
        made[k] = whole_between(0, (int)floor(is[k] + (sum[k] / all - is[k]) * share + 0.5), 255);
        most = abs(made[k] - is[k]) > most ? abs(made[k] - is[k]) : most;
    }
    if (most >= NOT_SEEN) for (int k = 0; k < 3; k++) to[k] = (uint8_t)made[k];
}

/* ---- Banding and the noise of packed blocks: the mean of all round it that is nearly of the same color ---- */

#define EVENS_ROUND 8                        /* pixels, to each side: two packed blocks of 4, so that a step goes over into the next flat place */
#define NEARLY_SAME 6                        /* levels; what is further off in red, green or blue is another color, and stays out */
BOTH_WAYS void smooth_even(const struct painted *p, int x, int y, uint8_t *to)
{
    const uint8_t *is = color_at(p, x, y);
    for (int k = 0; k < 4; k++) to[k] = is[k];
    const int piece = piece_at(p, x, y);
    if (!piece) return;
    int sum[3], all = 0;
    for (int k = 0; k < 3; k++) sum[k] = 0;
    for (int dy = -EVENS_ROUND; dy <= EVENS_ROUND; dy++) for (int dx = -EVENS_ROUND; dx <= EVENS_ROUND; dx++) {
        if (piece_at(p, x + dx, y + dy) != piece) continue;
        const uint8_t *c = color_at(p, x + dx, y + dy);
        int off = 0;
        for (int k = 0; k < 3; k++) off = abs(c[k] - is[k]) > off ? abs(c[k] - is[k]) : off;
        if (off > NEARLY_SAME) continue;
        const int weight = (NEARLY_SAME + 1 - off) * (2 * EVENS_ROUND * EVENS_ROUND + 1 - dx * dx - dy * dy);
        for (int k = 0; k < 3; k++) sum[k] += weight * c[k];
        all += weight;
    }
    for (int k = 0; k < 3; k++) to[k] = (uint8_t)((2 * sum[k] + all) / (2 * all));
}

/* ---- What there may be a fault in, counted in tiles ---- */

#define SEEN_STEP 8                          /* levels that smoothing along the edge changes a pixel by: less is no stair */
struct tile_flaws {
    int asked;                               /* pixels of any piece */
    int stairs, stairs_by;                   /* pixels that stand out of their edge, and by how many levels in all */
    int bands;                               /* pixels where a flat place jumps to another flat one, by 2 to BAND_MOST levels */
    int scratches;                           /* pixels on a thin faint line across a flat place */
    int borders, borders_by, inside, inside_by;    /* from pixel to pixel on flat places: across the border of two packed blocks and inside of one, and by how much in LEVEL */
};

#define BAND_MOST 6
#define FLAT_FOR 4                           /* pixels on each side */
BOTH_WAYS bool is_band(const struct painted *p, int x, int y, int dx, int dy)
{
    const int step = abs(brightness(p, x + dx, y + dy) - brightness(p, x, y)), piece = piece_at(p, x, y);
    if (step < 2 * LEVEL || step > BAND_MOST * LEVEL) return false;
    for (int k = 1; k <= FLAT_FOR; k++) {
        if (piece_at(p, x - k * dx, y - k * dy) != piece || piece_at(p, x + (k + 1) * dx, y + (k + 1) * dy) != piece) return false;
        if (2 * abs(brightness(p, x - k * dx, y - k * dy) - brightness(p, x, y)) > LEVEL || 2 * abs(brightness(p, x + (k + 1) * dx, y + (k + 1) * dy) - brightness(p, x + dx, y + dy)) > LEVEL) return false;
    }
    return true;
}

#define SCRATCH_LEAST (4 * LEVEL)            /* it differs by so much from both sides: less is not seen, */
#define SCRATCH_MOST (24 * LEVEL)            /* and more is drawn */
#define SCRATCH_LEAST_LONG 9                 /* pixels: a shorter one is a dot of the grain, */
#define SCRATCH_MOST_LONG 48                 /* and a longer one was drawn, as a pleat or a seam */
BOTH_WAYS int thin_line(const struct painted *p, int x, int y, int ax, int ay)    /* ax, ay: across it. How much it differs, or 0 */
{
    const int one = brightness(p, x - 3 * ax, y - 3 * ay), other = brightness(p, x + 3 * ax, y + 3 * ay), by = brightness(p, x, y) - (one + other) / 2;
    if (abs(one - other) > 2 * LEVEL || abs(by) < SCRATCH_LEAST || abs(by) > SCRATCH_MOST) return 0;
    return by;
}
/* How many pixels the line goes on that way. It may go over to the next row from pixel to pixel, as few lie just along the pixels. */
BOTH_WAYS int line_goes_on(const struct painted *p, int x, int y, int dx, int dy, int by, int most)
{
    const int piece = piece_at(p, x, y);
    int length = 0;
    while (length < most) {
        int found = -1;
        for (int k = 0; k < 3 && found < 0; k++) {
            const int aside = (k + 1) / 2 * (k == 1 ? 1 : -1), nx = x + dx - aside * dy, ny = y + dy + aside * dx;
            const int there = piece_at(p, nx, ny) == piece ? thin_line(p, nx, ny, -dy, dx) : 0;
            if (by > 0 ? there > 0 : there < 0) { x = nx; y = ny; found = k; }
        }
        if (found < 0) break;
        length++;
    }
    return length;
}
BOTH_WAYS bool is_scratch(const struct painted *p, int x, int y)
{
    int longest = 0;
    for (int k = 0; k < 4; k++) {
        const int dx = k == 1 ? 0 : 1, dy = k == 0 ? 0 : k == 3 ? -1 : 1, by = thin_line(p, x, y, -dy, dx);
        const int length = by ? 1 + line_goes_on(p, x, y, dx, dy, by, SCRATCH_MOST_LONG) + line_goes_on(p, x, y, -dx, -dy, by, SCRATCH_MOST_LONG) : 0;
        longest = length > longest ? length : longest;
    }
    return longest >= SCRATCH_LEAST_LONG && longest <= SCRATCH_MOST_LONG;
}

#define FLAT_STEP (4 * LEVEL)
/* smoothed: the same picture after smooth_along. */
BOTH_WAYS void add_flaws(const struct painted *p, const rgba *smoothed, int x, int y, struct tile_flaws *to)
{
    const int piece = piece_at(p, x, y);
    if (!piece) return;
    to->asked++;
    const uint8_t *is = color_at(p, x, y), *made = smoothed[(size_t)y * p->wide + x];
    int most = 0;
    for (int k = 0; k < 3; k++) most = abs(made[k] - is[k]) > most ? abs(made[k] - is[k]) : most;
    if (most >= SEEN_STEP) { to->stairs++; to->stairs_by += most; }
    to->bands += is_band(p, x, y, 1, 0) || is_band(p, x, y, 0, 1);
    to->scratches += is_scratch(p, x, y);
    for (int way = 0; way < 2; way++) {
        const int nx = x + !way, ny = y + way, at = way ? y : x;
        if (piece_at(p, nx, ny) != piece) continue;
        const int by = abs(brightness(p, nx, ny) - brightness(p, x, y));
        if (by > FLAT_STEP) continue;
        if (at % 4 == 3) { to->borders++; to->borders_by += by; } else { to->inside++; to->inside_by += by; }
    }
}
