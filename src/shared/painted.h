/* painted.h: what decides about each pixel of a painted picture: how much of it a figure covers, where a border is near, how stairs along an edge go smooth, and what a change makes of it.
 * In:     pictures: red, green, blue and alpha, a byte each, row by row from the top
 * Out:    the same from C and from the graphics card, bit by bit: whole numbers wherever they do, and else doubles as in both_ways.h
 * Test:   tests/9_clean/test_pixels.c
 *
 * Read by C and by CUDA. A picture is worked on piece by piece, as it is cut up on a texture: nothing is taken over from one piece into another, and what is of no piece stays as it is. */
#pragma once
#include "both_ways.h"
#include <stdint.h>
#include <stdlib.h>

typedef uint8_t rgba[4];
struct painted { const rgba *colors; const uint16_t *pieces; int wide, high; };    /* pieces: of each pixel the number of its piece, from 1 on, or 0 if it is not to be touched; NULL if all is one */

BOTH_WAYS int whole_between(int low, int n, int high) { return n < low ? low : n > high ? high : n; }
BOTH_WAYS double between_ends(double n) { return n < 0 ? 0 : n > 1 ? 1 : n; }
BOTH_WAYS bool is_on(const struct painted *p, int x, int y) { return x >= 0 && y >= 0 && x < p->wide && y < p->high; }
BOTH_WAYS int piece_at(const struct painted *p, int x, int y) { return !is_on(p, x, y) ? 0 : p->pieces ? p->pieces[(size_t)y * p->wide + x] : 1; }
BOTH_WAYS const uint8_t *color_at(const struct painted *p, int x, int y) { return p->colors[(size_t)whole_between(0, y, p->high - 1) * p->wide + whole_between(0, x, p->wide - 1)]; }

#define LEVEL 256                            /* brightness is counted in so many parts of one of the 255 levels */
BOTH_WAYS int brightness_of(const uint8_t *c) { return 77 * c[0] + 150 * c[1] + 29 * c[2]; }
BOTH_WAYS int brightness(const struct painted *p, int x, int y) { return brightness_of(color_at(p, x, y)); }

/* ---- Color and cover ---- */

/* Of what was drawn on black and once more on white: the more of the ground is seen, the further the two are apart. Both were rounded to whole levels, so the color comes from both:
 * from one alone the layer would be off by 2 levels here and there once it lies on another ground. */
BOTH_WAYS void color_and_cover(const uint8_t *on_black, const uint8_t *on_white, uint8_t *to)
{
    int ground = 0;
    for (int k = 0; k < 3; k++) ground += on_white[k] - on_black[k];
    const int cover = 255 - whole_between(0, (2 * ground + 3) / 6, 255);
    for (int k = 0; k < 3; k++) {
        const int twice = whole_between(0, on_black[k] + on_white[k] - 255 + cover, 2 * 255);    /* what it adds to a black ground */
        to[k] = (uint8_t)(cover ? whole_between(0, (255 * twice + cover) / (2 * cover), 255) : 0);
    }
    to[3] = (uint8_t)cover;
}

/* What is seen of a layer that lies over a picture. share: of 255 */
BOTH_WAYS uint8_t laid_over_by(int below, int above, int share) { return (uint8_t)((2 * (below * (255 - share) + above * share) + 255) / 510); }

/* ---- The nearest of the pixels that are marked ---- */

#define REACHES 8                            /* pixels; what is further away than that is far */
struct way_there { int8_t x, y; };           /* from the pixel to the nearest that is marked: FAR in x if there is none */
#define FAR_AWAY 127
BOTH_WAYS bool is_far(struct way_there w) { return w.x == FAR_AWAY; }

/* Of two that are equally near the upper one counts, and in one row the left one. */
BOTH_WAYS struct way_there nearest_marked(const uint8_t *marked, int wide, int high, int x, int y)
{
    struct way_there best;
    int nearest = REACHES * REACHES + 1;
    best.x = FAR_AWAY; best.y = 0;
    if (marked[(size_t)y * wide + x]) { best.x = 0; return best; }
    for (int dy = -REACHES; dy <= REACHES; dy++) for (int dx = -REACHES; dx <= REACHES; dx++) {
        const int away = dx * dx + dy * dy;
        if (away >= nearest || x + dx < 0 || y + dy < 0 || x + dx >= wide || y + dy >= high || !marked[(size_t)(y + dy) * wide + x + dx]) continue;
        nearest = away;
        best.x = (int8_t)dx; best.y = (int8_t)dy;
    }
    return best;
}

/* ---- Which triangles lie on a pixel ---- */

#define PARTS_OF_PIXEL 256
struct flat_triangle { int32_t at[3][2]; };  /* its corners on the picture, in PARTS_OF_PIXEL; what goes beyond the picture's edge comes in again on the other side */
enum { TURNS_RIGHT = 1, TURNS_LEFT = 2 };

BOTH_WAYS int64_t side_of_edge(const int32_t *a, const int32_t *b, int64_t x, int64_t y) { return (int64_t)(b[0] - a[0]) * (y - a[1]) - (int64_t)(b[1] - a[1]) * (x - a[0]); }
BOTH_WAYS int way_it_turns(const struct flat_triangle *t) { const int64_t all = side_of_edge(t->at[0], t->at[1], t->at[2][0], t->at[2][1]); return all > 0 ? TURNS_RIGHT : all < 0 ? TURNS_LEFT : 0; }

/* Whether the middle of a pixel is in it. On an edge that two triangles share it is in one of them alone. */
BOTH_WAYS bool lies_on(const struct flat_triangle *t, int x, int y)
{
    const int64_t mx = (int64_t)x * PARTS_OF_PIXEL + PARTS_OF_PIXEL / 2, my = (int64_t)y * PARTS_OF_PIXEL + PARTS_OF_PIXEL / 2;
    const int way = way_it_turns(t);
    if (!way) return false;
    for (int k = 0; k < 3; k++) {
        const int32_t *a = t->at[way == TURNS_RIGHT ? k : (3 - k) % 3], *b = t->at[way == TURNS_RIGHT ? (k + 1) % 3 : (5 - k) % 3];
        const int64_t side = side_of_edge(a, b, mx, my);
        if (side < 0 || (side == 0 && !(b[1] < a[1] || (b[1] == a[1] && b[0] > a[0])))) return false;
    }
    return true;
}
BOTH_WAYS int pixel_under(int32_t at) { return (int)((at - PARTS_OF_PIXEL / 2) >> 8); }    /* the last whose middle is not beyond it */
BOTH_WAYS int come_in_again(int at, int size) { at %= size; return at < 0 ? at + size : at; }

/* ---- Lines and edges of the drawing ---- */

#define INK_DARKER (20 * LEVEL)              /* a line of ink is at least so much darker than what lies on both its sides */
#define HARD_EDGE (32 * LEVEL)               /* from one pixel to the second next */
/* Where a soft edge has to stop, as beyond it something else is painted. */
BOTH_WAYS bool is_drawn_border(const struct painted *p, int x, int y)
{
    const int here = brightness(p, x, y);
    for (int k = 0; k < 4; k++) {
        const int dx = k == 1 ? 0 : 1, dy = k == 0 ? 0 : k == 3 ? -1 : 1;
        int one = 0, other = 0;
        for (int away = 2; away <= 3; away++) {
            const int a = brightness(p, x - away * dx, y - away * dy), b = brightness(p, x + away * dx, y + away * dy);
            one = a > one ? a : one; other = b > other ? b : other;
        }
        if (one - here >= INK_DARKER && other - here >= INK_DARKER) return true;
        if (abs(brightness(p, x + dx, y + dy) - brightness(p, x - dx, y - dy)) >= HARD_EDGE) return true;
    }
    return false;
}

/* How much of a change is laid on, of 255: all of it where it is asked for, and round that less from pixel to pixel; but nothing beyond something drawn. to_asked: the way to the nearest
 * pixel that is asked for; stops: of each pixel, whether something is drawn there. */
#define FADES_OVER 3                         /* pixels; the owner's text allows 2 to 4 */
BOTH_WAYS uint8_t share_of_change(struct way_there to_asked, const uint8_t *stops, const uint16_t *pieces, int wide, int x, int y)
{
    const size_t here = (size_t)y * wide + x;
    if (!pieces[here] || is_far(to_asked) || pieces[(size_t)(y + to_asked.y) * wide + x + to_asked.x] != pieces[here]) return 0;
    if (!to_asked.x && !to_asked.y) return 255;
    const double away = sqrt((double)(to_asked.x * to_asked.x + to_asked.y * to_asked.y));
    if (away > FADES_OVER || stops[here]) return 0;
    const int steps = abs(to_asked.x) > abs(to_asked.y) ? abs(to_asked.x) : abs(to_asked.y);
    for (int k = 1; k < steps; k++) {
        const int sx = (2 * k * to_asked.x + (to_asked.x > 0 ? steps : -steps)) / (2 * steps), sy = (2 * k * to_asked.y + (to_asked.y > 0 ? steps : -steps)) / (2 * steps);
        const size_t there = (size_t)(y + sy) * wide + x + sx;
        if (stops[there] || pieces[there] != pieces[here]) return 0;
    }
    return (uint8_t)(255 * (1 - away / (FADES_OVER + 1)) + 0.5);
}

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

#define TILE 32                              /* pixels, each way */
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

/* ---- A picture that came back from somewhere: whether it still lies where it did, and has the same tones ---- */

#define MOST_MOVED 4                         /* pixels, each way, that are looked at */
#define WAYS_MOVED ((2 * MOST_MOVED + 1) * (2 * MOST_MOVED + 1))
/* How far the two are apart in a tile if the second lies that much further right and down, in LEVEL for all its pixels. Whatever would be taken from beyond the edge stays out. */
BOTH_WAYS int64_t apart_if_moved(const struct painted *before, const struct painted *after, int tile_x, int tile_y, int way)
{
    const int dx = way % (2 * MOST_MOVED + 1) - MOST_MOVED, dy = way / (2 * MOST_MOVED + 1) - MOST_MOVED;
    int64_t sum = 0;
    for (int y = tile_y * TILE + MOST_MOVED; y < (tile_y + 1) * TILE - MOST_MOVED; y++) for (int x = tile_x * TILE + MOST_MOVED; x < (tile_x + 1) * TILE - MOST_MOVED; x++)
        if (is_on(before, x, y)) sum += abs(brightness(after, x + dx, y + dy) - brightness(before, x, y));
    return sum;
}

struct tile_tones { int64_t before[3], after[3]; int pixels, outside; int64_t outside_by; };    /* outside: pixels that were not asked for, and how many levels these are apart in all */
BOTH_WAYS struct tile_tones tones_of_tile(const struct painted *before, const struct painted *after, const uint8_t *asked, int tile_x, int tile_y)
{
    struct tile_tones t;
    for (int k = 0; k < 3; k++) t.before[k] = t.after[k] = 0;
    t.pixels = t.outside = 0;
    t.outside_by = 0;
    for (int y = tile_y * TILE; y < (tile_y + 1) * TILE; y++) for (int x = tile_x * TILE; x < (tile_x + 1) * TILE; x++) {
        if (!is_on(before, x, y)) continue;
        const uint8_t *was = color_at(before, x, y), *is = color_at(after, x, y);
        const bool outside = !asked[(size_t)y * before->wide + x];
        t.pixels++;
        t.outside += outside;
        for (int k = 0; k < 3; k++) { t.before[k] += was[k]; t.after[k] += is[k]; if (outside) t.outside_by += abs(is[k] - was[k]); }
    }
    return t;
}

/* ---- The smaller sizes of a texture ---- */

/* Each pixel of the next smaller size is made of four. What changes in these four is added to it, in light and not in the bytes, as the eye sees the mean of light. So where nothing
 * changes it stays as the game has it, whatever filter that was made by. light: of each byte, from 0 to 65535. */
BOTH_WAYS uint8_t byte_of_light(const uint16_t *light, int is)
{
    int low = 0, high = 255;
    while (low < high) { const int middle = (low + high + 1) / 2; if (light[middle] <= is) low = middle; else high = middle - 1; }
    return (uint8_t)(low < 255 && light[low + 1] - is < is - light[low] ? low + 1 : low);
}
struct sizes { int large_wide, large_high, wide, high; };
BOTH_WAYS void make_smaller(const rgba *was_large, const rgba *is_large, const rgba *was_small, const uint16_t *light, struct sizes of, int x, int y, uint8_t *to)
{
    const uint8_t *was = was_small[(size_t)y * of.wide + x];
    for (int k = 0; k < 4; k++) to[k] = was[k];
    for (int k = 0; k < 3; k++) {
        int more = 0;
        bool changed = false;
        for (int i = 0; i < 4; i++) {
            const size_t at = (size_t)whole_between(0, 2 * y + i / 2, of.large_high - 1) * of.large_wide + whole_between(0, 2 * x + i % 2, of.large_wide - 1);
            changed = changed || is_large[at][k] != was_large[at][k];
            more += light[is_large[at][k]] - light[was_large[at][k]];
        }
        if (changed) to[k] = byte_of_light(light, whole_between(0, light[was[k]] + (more + (more < 0 ? -2 : 2)) / 4, 65535));
    }
}
