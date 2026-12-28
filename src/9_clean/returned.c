/* returned.c: a picture that a model painted: whether it may be used, and laying it into the colors.
 * In:     a folder with what was sent (cloth.png), where it may paint (mask.png, white) and what came back (returned.png)
 * Out:    the colors with it laid in; or in plain words why it is refused. It is never pushed or stretched into place
 * Test:   tests/9_clean/test_painted.c */
#include "returned.h"
#include "memory.h"
#include "mend.h"
#include "png.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A picture that comes back is never quite the same, as it was packed on its way: by 1 or 2 levels here and there. */
static const double MOVED_IS_NEARER = 0.75;  /* a tile has moved if it is so much more alike when it is pushed by some pixels */
static const double HAS_DRAWING = 2;         /* levels a pixel by which a tile differs from itself pushed that way; one without a drawing cannot say whether it moved, nor an edge whether it moved along itself */
static const double MOST_MOVED_TILES = 0.1;  /* share of those that can say, beside what was asked for. Where it was asked for none may have moved */
static const double CHANGED_OUTSIDE = 5;     /* levels a pixel, in one tile, where nobody asked for a change */
static const double LINES_KEEP = 0.8;        /* of what a line stands out by: a blur over 3 pixels leaves two thirds of it at most, and packing nearly all */
enum { ENOUGH_ON_LINES = TILE / 4 };         /* pixels of a line that must be there: a shorter one may be a stitch */
enum { MASK_IS_WHITE = 128 };                /* of 255, and more: a mask is black and white only */

/* What light and what color are seen as painted on. Large tiles see a little of it over much cloth; small ones a highlight on a strap, which gets lost in a large one. A stitch of 2 pixels
 * that is 50 levels brighter moves a small tile by 12: that much has to be allowed. */
enum { SMALL_TILE = TILE / 4, ENOUGH = TILE * TILE / 4, ENOUGH_OF_SMALL = SMALL_TILE * SMALL_TILE / 2 };    /* pixels that must be there to say anything of a tile; in a small one half of it, or a single stitch would be all there is */
struct tones_allowed { int side, enough; double palette, shading; };    /* side: pixels of a tile. Levels, in one color against the others, and of all together */
static const struct tones_allowed ALLOWED[] = { { TILE, ENOUGH, 5, 7 }, { SMALL_TILE, ENOUGH_OF_SMALL, 16, 16 } };
/* Where a mask ends, a small tile holds a few of its columns only, and a single stitch may be most of them: that may move them by more, but a stripe along the mask's rim still shows. */
static const double OF_FEW = 40;             /* levels, for either */
enum { FEWEST = SMALL_TILE };                /* pixels: one column of such a tile */

struct at_pixel { int x, y; };               /* the middle of a tile */
static struct at_pixel middle_of(const struct painted *p, int tile, int side) { const int across = tiles_of(p->wide, side); return (struct at_pixel){ tile % across * side + side / 2, tile / across * side + side / 2 }; }
static int tiles_in(const struct painted *p, int side) { return tiles_of(p->wide, side) * tiles_of(p->high, side); }

enum { WAYS_ACROSS = 2 * MOST_MOVED + 1 };
static int how_far(int way) { return abs(way % WAYS_ACROSS - MOST_MOVED) + abs(way / WAYS_ACROSS - MOST_MOVED); }    /* along an edge many ways are alike: then the shortest is the one that is said */

/* How far a tile is apart where it lies, without what is the same all over it: on cloth that goes softly from dark to light, a little less light everywhere looks like a push along it. */
static double apart_but_for_light(const struct painted *sent, const struct painted *returned, int tile)
{
    const int across = tiles_of(sent->wide, TILE), left = tile % across * TILE + MOST_MOVED, top = tile / across * TILE + MOST_MOVED, inner = TILE - 2 * MOST_MOVED;
    double sum = 0, apart = 0;
    int count = 0;
    for (int y = top; y < top + inner; y++) for (int x = left; x < left + inner; x++) if (is_on(sent, x, y)) { sum += brightness(returned, x, y) - brightness(sent, x, y); count++; }
    for (int y = top; y < top + inner; y++) for (int x = left; x < left + inner; x++) if (is_on(sent, x, y)) apart += fabs(brightness(returned, x, y) - brightness(sent, x, y) - sum / count);
    return apart;
}

/* tones: of tiles of TILE pixels */
static bool has_moved(const struct painted *sent, const struct painted *returned, const struct tile_tones *tones, char *why)
{
    enum { STAYS = WAYS_MOVED / 2, ONE_RIGHT = STAYS + 1, ONE_DOWN = STAYS + WAYS_ACROSS, INNER = TILE - 2 * MOST_MOVED };
    const double drawn = HAS_DRAWING * LEVEL * INNER * INNER;
    const int count = tiles_in(sent, TILE);
    int64_t (*itself)[WAYS_MOVED] = room_for(count, sizeof *itself), (*apart)[WAYS_MOVED] = room_for(count, sizeof *apart);
    int can_say = 0, moved = 0, ways[WAYS_MOVED] = { 0 }, most = 0, asked_for = -1, asked_way = 0;
    moved_by(sent, sent, itself);
    moved_by(sent, returned, apart);
    for (int i = 0; i < count; i++) {
        int best = STAYS;
        const bool says = (double)max(itself[i][ONE_RIGHT], itself[i][ONE_DOWN]) >= drawn;
        can_say += says;
        for (int way = 0; way < WAYS_MOVED; way++) if (apart[i][way] < apart[i][best] || (apart[i][way] == apart[i][best] && how_far(way) < how_far(best))) best = way;
        if (best == STAYS || (double)itself[i][best] < drawn || (double)apart[i][best] > MOVED_IS_NEARER * fmin((double)apart[i][STAYS], apart_but_for_light(sent, returned, i))) continue;
        can_say += !says;                    /* pushed further than by a pixel it does say so */
        moved++;
        ways[best]++;
        if (tones[i].asked.pixels >= ENOUGH) { asked_for = i; asked_way = best; }
    }
    for (int way = 0; way < WAYS_MOVED; way++) if (ways[way] > ways[most]) most = way;
    free(itself); free(apart);
    if (asked_for >= 0) {
        const struct at_pixel at = middle_of(sent, asked_for, TILE);
        return !refuse(why, "it has moved round pixel %d, %d, by %d pixels to the right and %d down.", at.x, at.y, asked_way % WAYS_ACROSS - MOST_MOVED, asked_way / WAYS_ACROSS - MOST_MOVED);
    }
    return moved > MOST_MOVED_TILES * can_say
        && !refuse(why, "it has moved: %d of %d tiles with a drawing lie elsewhere, most of them by %d pixels to the right and %d down.", moved, can_say, most % WAYS_ACROSS - MOST_MOVED, most / WAYS_ACROSS - MOST_MOVED);
}

/* Brings other tones than were sent? */
static bool has_other_tones(const struct tones *t, const struct tones_allowed *allowed, struct at_pixel at, char *why)
{
    const bool few = t->pixels < allowed->enough;
    const double palette = few ? OF_FEW : allowed->palette, shading = few ? OF_FEW : allowed->shading;
    double off[3], light = 0, color = 0;
    if (few && (allowed->side != SMALL_TILE || t->pixels < FEWEST)) return false;
    for (int k = 0; k < 3; k++) { off[k] = (double)(t->after[k] - t->before[k]) / t->pixels; light += off[k] / 3; }
    for (int k = 0; k < 3; k++) color = fmax(color, fabs(off[k] - light));
    if (color > palette) return !refuse(why, "it has another palette: round pixel %d, %d a color is off by %.0f levels.", at.x, at.y, color);
    if (fabs(light) > shading) return !refuse(why, "it brings light or shadow that was not painted there: round pixel %d, %d it is %.0f levels %s.", at.x, at.y, fabs(light), light > 0 ? "brighter" : "darker");
    return false;
}

static bool is_softer(const struct tile_tones *t, struct at_pixel at, char *why)
{
    if (t->on_lines < ENOUGH_ON_LINES || (double)t->lines_after >= LINES_KEEP * (double)t->lines_before) return false;
    return !refuse(why, "its lines went soft: round pixel %d, %d they stand out by %.0f levels, and did by %.0f.", at.x, at.y, (double)t->lines_after / t->on_lines / LEVEL, (double)t->lines_before / t->on_lines / LEVEL);
}
static bool is_changed_outside(const struct tile_tones *t, struct at_pixel at, char *why)
{
    const double by = (double)t->beside_by / (3.0 * max(t->beside.pixels, 1));
    return t->beside.pixels >= ENOUGH && by > CHANGED_OUTSIDE && !refuse(why, "it is changed where nobody asked for it: round pixel %d, %d by %.0f levels.", at.x, at.y, by);
}

static uint8_t *with_what_is_near(const uint8_t *asked, int wide, int high)
{
    const size_t all = (size_t)wide * high;
    struct way_there *ways = room_for(all, sizeof *ways);
    uint8_t *to = room_for(all, 1);
    nearest_to_marked(asked, wide, high, ways);
    for (size_t at = 0; at < all; at++) to[at] = asked[at] ? ASKED : is_far(ways[at]) ? NOT_ASKED : NEAR_ASKED;
    free(ways);
    return to;
}

bool returned_may_be_used(const struct painted *sent, const struct painted *returned, const uint8_t *asked, char why[REASON_ROOM])
{
    if (returned->wide != sent->wide || returned->high != sent->high)
        return refuse(why, "it has another size: %d by %d pixels, and %d by %d were sent.", returned->wide, returned->high, sent->wide, sent->high);
    uint8_t *near_too = with_what_is_near(asked, sent->wide, sent->high);
    bool may = true;
    for (int k = 0; may && k < _countof(ALLOWED); k++) {
        const struct tones_allowed *a = &ALLOWED[k];
        const int count = tiles_in(sent, a->side);
        struct tile_tones *tones = room_for(count, sizeof *tones);
        tones_of(sent, returned, near_too, a->side, tones);
        for (int i = 0; may && i < count; i++) may = !has_other_tones(&tones[i].asked, a, middle_of(sent, i, a->side), why);
        if (may && a->side == TILE) may = !has_moved(sent, returned, tones, why);    /* after the tones: on cloth with hardly any drawing light that was painted on looks like a move */
        for (int i = 0; may && a->side == TILE && i < count; i++) {
            const struct at_pixel at = middle_of(sent, i, TILE);
            may = !has_other_tones(&tones[i].beside, a, at, why) && !is_changed_outside(&tones[i], at, why) && !is_softer(&tones[i], at, why);
        }
        free(tones);
    }
    free(near_too);
    return may;
}

struct answer { struct painted sent, mask, returned; uint8_t *asked; };    /* asked: of each pixel, whether it may be painted */

static bool open_picture(const wchar_t *folder, const wchar_t *name, struct painted *p, char *why)
{
    wchar_t path[PATH_ROOM];
    rgba *colors;
    if (_snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s", folder, name) < 0) return refuse(why, "The path of %ls is too long.", folder);
    if (!png_read(path, &colors, &p->wide, &p->high, why)) return false;
    p->colors = (const rgba *)colors;
    return true;
}

static bool open_answer(const wchar_t *folder, struct answer *a, char *why)
{
    *a = (struct answer){ 0 };
    if (!open_picture(folder, L"cloth.png", &a->sent, why) || !open_picture(folder, L"mask.png", &a->mask, why) || !open_picture(folder, L"returned.png", &a->returned, why)) return false;
    if (a->mask.wide != a->sent.wide || a->mask.high != a->sent.high) return refuse(why, "%ls: mask.png and cloth.png do not have the same size.", folder);
    const size_t all = (size_t)a->sent.wide * a->sent.high;
    a->asked = room_for(all, 1);
    for (size_t at = 0; at < all; at++) a->asked[at] = a->mask.colors[at][0] >= MASK_IS_WHITE;
    return true;
}
static void close_answer(struct answer *a) { free(a->asked); free((void *)a->sent.colors); free((void *)a->mask.colors); free((void *)a->returned.colors); }

bool returned_judge(const wchar_t *folder, char why[REASON_ROOM])
{
    struct answer a;
    const bool right = open_answer(folder, &a, why) && returned_may_be_used(&a.sent, &a.returned, a.asked, why);
    close_answer(&a);
    return right;
}

/* What was sent has to be what lies there now, to the bit: else the line was moved, or the texture is another one, and it would be laid in at a wrong place. */
static bool is_cut_out_there(const struct cloth_table *t, const struct look_line *l, const struct answer *a)
{
    if (!l->wide || l->wide > a->sent.wide || l->high > a->sent.high) return false;
    for (int y = 0; y < a->sent.high; y++) for (int x = 0; x < a->sent.wide; x++) {
        const size_t here = (size_t)y * a->sent.wide + x;
        if (a->asked[here] && (x >= l->wide || y >= l->high || memcmp(a->sent.colors[here], t->colors[(size_t)(l->y + y) * t->of->wide + l->x + x], 3))) return false;
    }
    return true;
}

/* The soft edge lies inside of the mask: a pixel is taken as it was painted only if all of its piece within FADES_OVER was asked for too. So nothing from beside the mask is laid in, which was never judged. */
static bool is_well_inside(const struct cloth_table *t, const struct look_line *l, const struct answer *a, int x, int y)
{
    const int at_x = l->x + x, at_y = l->y + y, piece = t->pieces[(size_t)at_y * t->of->wide + at_x];
    if (!piece) return false;
    for (int dy = -FADES_OVER; dy <= FADES_OVER; dy++) for (int dx = -FADES_OVER; dx <= FADES_OVER; dx++) {
        if (dx * dx + dy * dy > FADES_OVER * FADES_OVER || at_x + dx < 0 || at_y + dy < 0 || at_x + dx >= t->of->wide || at_y + dy >= t->of->high) continue;
        const bool was_asked = x + dx >= 0 && y + dy >= 0 && x + dx < l->wide && y + dy < l->high && a->asked[(size_t)(y + dy) * a->sent.wide + x + dx];
        if (!was_asked && t->pieces[(size_t)(at_y + dy) * t->of->wide + at_x + dx] == piece) return false;
    }
    return true;
}

bool returned_lay_in(const struct cloth_table *t, const struct look_line *l, const wchar_t *data, rgba *colors, long long *asked_for, char why[REASON_ROOM])
{
    struct answer a = { 0 };
    wchar_t folder[PATH_ROOM];
    char because[REASON_ROOM];
    if (_snwprintf_s(folder, _countof(folder), _TRUNCATE, L"%s/%s", data, l->painted) < 0) return refuse(why, "The path of %ls is too long.", l->painted);
    if (!open_answer(folder, &a, because) || !returned_may_be_used(&a.sent, &a.returned, a.asked, because)) {
        printf("  %-36s the game's own colors stay for \"%s\", as what %ls holds cannot be used: %s\n", l->texture, l->what, l->painted, because);
        close_answer(&a);
        return true;
    }
    const bool right = is_cut_out_there(t, l, &a) || refuse(why, "%ls: what was sent was not cut out where this line lies on %s, or its size is another one.", folder, l->texture);
    if (right) {
        const size_t all = (size_t)t->of->wide * t->of->high;
        rgba *made = room_for(all, sizeof *made);
        uint8_t *asked = room_for(all, 1);
        memcpy(made, colors, all * sizeof *made);
        for (int y = 0; y < l->high; y++) for (int x = 0; x < l->wide; x++) {
            const size_t there = (size_t)(l->y + y) * t->of->wide + l->x + x, here = (size_t)y * a.sent.wide + x;
            memcpy(made[there], a.returned.colors[here], 3);
            asked[there] = is_well_inside(t, l, &a, x, y);
            *asked_for += a.asked[here] && t->pieces[there];
        }
        lay_over(t, (const rgba *)made, asked, colors);
        free(made); free(asked);
    }
    close_answer(&a);
    return right;
}
