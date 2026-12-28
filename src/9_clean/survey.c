/* survey.c: goes over all color textures of the clothes, and finds where one may see a fault.
 * In:     the wardrobe, and the text of what is never touched
 * Out:    the places, the worst first, each as it is and as the card alone would make it
 * Test:   tests/9_clean/test_clean.c */
#include "survey.h"
#include "memory.h"
#include "mend.h"
#include <windows.h>
#include <stdlib.h>
#include <string.h>

enum { MOST_OF_ONE = 10, MOST_PLACES = 48 };    /* close-ups of one garment, and of all: nobody looks at more in one go */
static const double LEAST_SEEN = 40;         /* square millimetres times levels: such as a stair of 4 mm by 0.5 with 20 levels. Less than that is seen from nowhere */
static const double BAND_LEVELS = 3, SCRATCH_LEVELS = 8;    /* what one counted pixel is off by, about */
static const double BLOCK_EXCESS = 0.5;      /* levels by which the steps between packed blocks are larger than inside of them; below it is not noise but the drawing */
static const uint8_t LEFT_OUT = 128;         /* grey, where a close-up shows what is not touched */

static double amount(const struct tile_flaws *f, enum fault of)
{
    if (of == FAULT_STAIRS) return f->stairs_by;
    if (of == FAULT_BANDS) return BAND_LEVELS * f->bands;
    if (of == FAULT_SCRATCHES) return SCRATCH_LEVELS * f->scratches;
    const double excess = f->borders && f->inside ? ((double)f->borders_by / f->borders - (double)f->inside_by / f->inside) / LEVEL : 0;
    return excess > BLOCK_EXCESS ? excess * f->borders : 0;
}

/* How large a pixel is in each tile, as most of its triangles have it. */
static double mm_in(const struct cloth_table *t, int tile_x, int tile_y)
{
    double sum = 0;
    int count = 0;
    for (int y = tile_y * TILE; y < min((tile_y + 1) * TILE, t->of->high); y += 2) for (int x = tile_x * TILE; x < min((tile_x + 1) * TILE, t->of->wide); x += 2) {
        const size_t at = (size_t)y * t->of->wide + x;
        if (!t->pieces[at] || t->first[at] == NOBODY) continue;
        sum += t->triangles[t->first[at]].mm;
        count++;
    }
    return count ? sum / count : 0;
}

/* Without what lies at the border of a piece: there it goes on into the next one, or behind, and nobody sees an edge. */
enum { AT_BORDER = 3 };                      /* pixels: so far smoothing and looking for faults reach across */
static uint16_t *inside_of_pieces(const struct cloth_table *t)
{
    const size_t all = (size_t)t->of->wide * t->of->high;
    uint8_t *border = room_for(all, 1);
    struct way_there *ways = room_for(all, sizeof *ways);
    uint16_t *inside = room_for(all, sizeof *inside);
    for (size_t at = 0; at < all; at++) border[at] = t->first[at] == NOBODY || !t->pieces[at];
    nearest_to_marked(border, t->of->wide, t->of->high, ways);
    for (size_t at = 0; at < all; at++) inside[at] = is_far(ways[at]) || ways[at].x * ways[at].x + ways[at].y * ways[at].y > AT_BORDER * AT_BORDER ? t->pieces[at] : 0;
    free(border); free(ways);
    return inside;
}

struct table_of_tiles { int across, down; double (*of)[FAULTS], *mm; };
static double in_window(const struct table_of_tiles *m, int x, int y, double of[FAULTS])
{
    double all = 0;
    for (int k = 0; k < FAULTS; k++) of[k] = 0;
    for (int ty = y; ty < y + WINDOW_TILES; ty++) for (int tx = x; tx < x + WINDOW_TILES; tx++) for (int k = 0; k < FAULTS; k++) of[k] += m->of[ty * m->across + tx][k];
    for (int k = 0; k < FAULTS; k++) all += of[k];
    return all;
}

static const char *where_in(const struct cloth_table *t, int left, int top)
{
    enum { NAMES = 64 };
    struct { const char *name; int count; } seen[NAMES] = { 0 };
    int count = 0, most = 0;
    for (int y = top; y < top + WINDOW; y += 4) for (int x = left; x < left + WINDOW; x += 4) {
        const char *name = t->pieces[(size_t)y * t->of->wide + x] ? cloth_place(t, x, y) : NULL;
        int k = 0;
        if (!name) continue;
        while (k < count && strcmp(seen[k].name, name)) k++;
        if (k == count) { if (count == NAMES) continue; seen[count++].name = name; }
        if (++seen[k].count > seen[most].count) most = k;
    }
    return count ? seen[most].name : "?";
}

static rgba *cut_out(const struct cloth_table *t, const rgba *from, int left, int top)
{
    rgba *to = room_for(WINDOW * WINDOW, sizeof *to);
    for (int y = 0; y < WINDOW; y++) for (int x = 0; x < WINDOW; x++) {
        const size_t at = (size_t)(top + y) * t->of->wide + left + x;
        const bool shown = t->pieces[at] && t->first[at] != NOBODY;
        for (int k = 0; k < 3; k++) to[y * WINDOW + x][k] = shown ? from[at][k] : LEFT_OUT;
    }
    return to;
}

static void put_place(const struct cloth_table *t, const rgba *tried, struct found_place place, const struct table_of_tiles *m, struct survey *s)
{
    int shared = 0, mirrored = 0, there = 0, tiles = 0;
    for (int y = place.y; y < place.y + WINDOW; y++) for (int x = place.x; x < place.x + WINDOW; x++) {
        const size_t at = (size_t)y * t->of->wide + x;
        if (!t->pieces[at] || t->first[at] == NOBODY) continue;
        there++;
        shared += t->how_many[at] > 1;
        mirrored += t->turned[at] == (TURNS_LEFT | TURNS_RIGHT);
    }
    for (int k = 1; k < FAULTS; k++) if (place.of[k] > place.of[place.worst]) place.worst = (enum fault)k;
    for (int ty = 0; ty < WINDOW_TILES; ty++) for (int tx = 0; tx < WINDOW_TILES; tx++) { const double mm = m->mm[(place.y / TILE + ty) * m->across + place.x / TILE + tx]; place.mm += mm; tiles += mm > 0; }
    place.mm /= max(tiles, 1);
    place.shared = 2 * shared > there;
    place.mirrored = 2 * mirrored > there;
    place.where = where_in(t, place.x, place.y);
    place.is = cut_out(t, (const rgba *)t->colors, place.x, place.y);
    place.tried = cut_out(t, tried, place.x, place.y);
    s->places = more_room(s->places, s->count, sizeof *s->places);
    s->places[s->count++] = place;
}

void survey_garment(const struct cloth_table *t, int garment, struct survey *s)
{
    const struct painted p = cloth_painted(t);
    struct table_of_tiles m = { tiles_of(p.wide), tiles_of(p.high), NULL, NULL };
    const size_t pixels = (size_t)p.wide * p.high;
    rgba *along = room_for(pixels, sizeof *along), *even = room_for(pixels, sizeof *even);
    struct tile_flaws *flaws = room_for((size_t)m.across * m.down, sizeof *flaws);
    m.of = room_for((size_t)m.across * m.down, sizeof *m.of);
    m.mm = room_for((size_t)m.across * m.down, sizeof *m.mm);
    smoothed_along(&p, along);
    uint16_t *inside = inside_of_pieces(t);
    flaws_in(&(struct painted){ p.colors, inside, p.wide, p.high }, (const rgba *)along, flaws);
    free(inside);
    for (int i = 0; i < m.across * m.down; i++) {
        m.mm[i] = mm_in(t, i % m.across, i / m.across);
        for (int k = 0; k < FAULTS; k++) s->all[k] += m.of[i][k] = amount(&flaws[i], (enum fault)k) * m.mm[i] * m.mm[i];
    }
    smoothed_even(&p, even);
    for (int found = 0; found < MOST_OF_ONE && m.across >= WINDOW_TILES && m.down >= WINDOW_TILES; found++) {
        struct found_place best = { .garment = garment };
        double most = 0, of[FAULTS];
        for (int y = 0; y + WINDOW_TILES <= m.down; y++) for (int x = 0; x + WINDOW_TILES <= m.across; x++) {
            const double is = in_window(&m, x, y, of);
            if (is <= most) continue;
            most = is;
            best.x = x * TILE; best.y = y * TILE;
            memcpy(best.of, of, sizeof of);
        }
        if (most < LEAST_SEEN) break;
        put_place(t, best.of[FAULT_STAIRS] >= best.of[FAULT_BANDS] + best.of[FAULT_BLOCKS] + best.of[FAULT_SCRATCHES] ? along : even, best, &m, s);
        for (int y = 0; y < WINDOW_TILES; y++) for (int x = 0; x < WINDOW_TILES; x++) memset(m.of[(best.y / TILE + y) * m.across + best.x / TILE + x], 0, sizeof *m.of);
    }
    free(along); free(even); free(flaws); free(m.of); free(m.mm);
}

static double all_of(const struct found_place *p) { double all = 0; for (int k = 0; k < FAULTS; k++) all += p->of[k]; return all; }
static int worst_first(const void *a, const void *b) { const double p = all_of(a), q = all_of(b); return p < q ? 1 : p > q ? -1 : 0; }

bool survey_of_all(const struct wardrobe *w, const struct look_text *text, struct survey *s, char why[REASON_ROOM])
{
    for (int i = 0; i < w->count; i++) {
        struct cloth_table t;
        cloth_lay_out(w, i, &t);
        const bool right = mend_leave(text, &t, why);
        if (right) survey_garment(&t, i, s);
        cloth_put_away(&t);
        if (!right) return false;
    }
    if (s->count) qsort(s->places, s->count, sizeof *s->places, worst_first);
    for (; s->count > MOST_PLACES; s->count--) { free(s->places[s->count - 1].is); free(s->places[s->count - 1].tried); }
    return true;
}

void survey_free(struct survey *s)
{
    for (int i = 0; i < s->count; i++) { free(s->places[i].is); free(s->places[i].tried); }
    free(s->places);
    *s = (struct survey){ 0 };
}
