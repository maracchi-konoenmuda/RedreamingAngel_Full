/* returned.c: a picture that a model painted: whether it may be used, and laying it into the colors.
 * In:     a folder with what was sent (piece.png), where it may paint (mask.png, white) and what came back (returned.png)
 * Out:    the colors with it laid in; or in plain words why it is refused. It is never pushed or stretched into place
 * Test:   tests/9_clean/test_clean.c */
#include "returned.h"
#include "memory.h"
#include "mend.h"
#include "png.h"
#include <stdlib.h>
#include <string.h>

/* A picture that comes back is never quite the same, as it was packed on its way: by 1 or 2 levels here and there. */
static const double MOVED_IS_NEARER = 0.75;  /* a tile has moved if it is so much more alike when it is pushed by some pixels */
static const double HAS_DRAWING = 2;         /* levels a pixel by which a tile differs from itself pushed by one pixel; one without a drawing cannot say whether it moved */
static const double MOST_MOVED_TILES = 0.1;  /* share of those that can say */
static const double OTHER_PALETTE = 5;       /* levels, in one color, over all that was asked for: more is seen as another color */
static const double SHADING = 7;             /* levels, by which one tile went brighter or darker than all together: more is seen as light painted on */
static const double CHANGED_OUTSIDE = 5;     /* levels a pixel, in one tile, where nobody asked for a change */
enum { ENOUGH = TILE * TILE / 4 };           /* pixels of a tile that must be there to say anything of it */

static int tiles_in(const struct painted *p) { return tiles_of(p->wide) * tiles_of(p->high); }

static bool has_moved(const struct painted *sent, const struct painted *returned, char *why)
{
    enum { STAYS = WAYS_MOVED / 2, ONE_RIGHT = STAYS + 1, ONE_DOWN = STAYS + 2 * MOST_MOVED + 1, INNER = TILE - 2 * MOST_MOVED };
    const int count = tiles_in(sent);
    int64_t (*itself)[WAYS_MOVED] = room_for(count, sizeof *itself), (*apart)[WAYS_MOVED] = room_for(count, sizeof *apart);
    int can_say = 0, moved = 0, ways[WAYS_MOVED] = { 0 }, most = 0;
    moved_by(sent, sent, itself);
    moved_by(sent, returned, apart);
    for (int i = 0; i < count; i++) {
        int best = STAYS;
        if ((double)min(itself[i][ONE_RIGHT], itself[i][ONE_DOWN]) < HAS_DRAWING * LEVEL * INNER * INNER) continue;
        can_say++;
        for (int way = 0; way < WAYS_MOVED; way++) if (apart[i][way] < apart[i][best]) best = way;
        if (best == STAYS || (double)apart[i][best] > MOVED_IS_NEARER * (double)apart[i][STAYS]) continue;
        moved++;
        ways[best]++;
    }
    for (int way = 0; way < WAYS_MOVED; way++) if (ways[way] > ways[most]) most = way;
    free(itself); free(apart);
    if (moved <= MOST_MOVED_TILES * can_say) return false;
    refuse(why, "it has moved: %d of %d tiles with a drawing lie elsewhere, most of them by %d pixels to the right and %d down.", moved, can_say,
           most % (2 * MOST_MOVED + 1) - MOST_MOVED, most / (2 * MOST_MOVED + 1) - MOST_MOVED);
    return true;
}

/* Brings other tones than were sent? all: of the whole picture, before and after. */
static bool has_other_tones(const struct painted *sent, const struct tile_tones *tones, char *why)
{
    static const char *const COLORS[] = { "red", "green", "blue" };
    double all[3] = { 0 }, pixels = 0;
    for (int i = 0; i < tiles_in(sent); i++) { pixels += tones[i].pixels; for (int k = 0; k < 3; k++) all[k] += (double)(tones[i].after[k] - tones[i].before[k]); }
    for (int k = 0; k < 3; k++) if (fabs(all[k] / pixels) > OTHER_PALETTE) return !refuse(why, "it has another palette: its %s is off by %.0f levels everywhere.", COLORS[k], all[k] / pixels);
    for (int i = 0; i < tiles_in(sent); i++) {
        double off[3], light = 0, color = 0;
        if (tones[i].pixels < ENOUGH) continue;
        for (int k = 0; k < 3; k++) { off[k] = (double)(tones[i].after[k] - tones[i].before[k]) / tones[i].pixels; light += off[k] / 3; }
        for (int k = 0; k < 3; k++) color = fmax(color, fabs(off[k] - light));
        const int x = i % tiles_of(sent->wide) * TILE, y = i / tiles_of(sent->wide) * TILE;
        if (color > OTHER_PALETTE) return !refuse(why, "it has another palette: round pixel %d, %d a color is off by %.0f levels.", x + TILE / 2, y + TILE / 2, color);
        if (fabs(light) > SHADING) return !refuse(why, "it brings light or shadow that was not painted there: round pixel %d, %d it is %.0f levels %s.", x + TILE / 2, y + TILE / 2, fabs(light), light > 0 ? "brighter" : "darker");
    }
    return false;
}

static bool is_changed_outside(const struct painted *sent, const struct tile_tones *tones, char *why)
{
    for (int i = 0; i < tiles_in(sent); i++) {
        if (tones[i].outside < ENOUGH || (double)tones[i].outside_by <= CHANGED_OUTSIDE * 3 * tones[i].outside) continue;
        return !refuse(why, "it is changed where nobody asked for it: round pixel %d, %d by %.0f levels.", i % tiles_of(sent->wide) * TILE + TILE / 2, i / tiles_of(sent->wide) * TILE + TILE / 2,
                       (double)tones[i].outside_by / (3.0 * tones[i].outside));
    }
    return false;
}

/* What the model may have touched beside the mask, as its makers say that it does. */
static uint8_t *asked_with_edge(const uint8_t *asked, int wide, int high)
{
    const size_t all = (size_t)wide * high;
    struct way_there *ways = room_for(all, sizeof *ways);
    uint8_t *with_edge = room_for(all, 1);
    nearest_to_marked(asked, wide, high, ways);
    for (size_t at = 0; at < all; at++) with_edge[at] = !is_far(ways[at]);
    free(ways);
    return with_edge;
}

bool returned_may_be_used(const struct painted *sent, const struct painted *returned, const uint8_t *asked, char why[REASON_ROOM])
{
    if (returned->wide != sent->wide || returned->high != sent->high)
        return refuse(why, "it has another size: %d by %d pixels, and %d by %d were sent.", returned->wide, returned->high, sent->wide, sent->high);
    if (has_moved(sent, returned, why)) return false;
    struct tile_tones *tones = room_for(tiles_in(sent), sizeof *tones);
    uint8_t *with_edge = asked_with_edge(asked, sent->wide, sent->high);
    tones_of(sent, returned, with_edge, tones);
    const bool may = !has_other_tones(sent, tones, why) && !is_changed_outside(sent, tones, why);
    free(tones); free(with_edge);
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
    if (!open_picture(folder, L"piece.png", &a->sent, why) || !open_picture(folder, L"mask.png", &a->mask, why) || !open_picture(folder, L"returned.png", &a->returned, why)) return false;
    if (a->mask.wide != a->sent.wide || a->mask.high != a->sent.high) return refuse(why, "%ls: mask.png and piece.png do not have the same size.", folder);
    const size_t all = (size_t)a->sent.wide * a->sent.high;
    a->asked = room_for(all, 1);
    for (size_t at = 0; at < all; at++) a->asked[at] = a->mask.colors[at][0] >= 128;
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

bool returned_lay_in(const struct cloth_table *t, const struct look_line *l, const wchar_t *data, rgba *colors, long long *asked_for, char why[REASON_ROOM])
{
    struct answer a = { 0 };
    wchar_t folder[PATH_ROOM];
    char because[REASON_ROOM];
    if (_snwprintf_s(folder, _countof(folder), _TRUNCATE, L"%s/%s", data, l->painted) < 0) return refuse(why, "The path of %ls is too long.", l->painted);
    bool right = open_answer(folder, &a, why);
    if (right && (!l->wide || l->wide > a.sent.wide || l->high > a.sent.high || l->x + l->wide > t->of->wide || l->y + l->high > t->of->high))
        right = refuse(why, "%ls: picture and the line in the text do not have the same size.", folder);
    if (right && !returned_may_be_used(&a.sent, &a.returned, a.asked, because)) right = refuse(why, "%ls is refused: %s The old colors can stay if its line goes out of the text.", folder, because);
    if (right) {
        const size_t all = (size_t)t->of->wide * t->of->high;
        rgba *made = room_for(all, sizeof *made);
        uint8_t *asked = room_for(all, 1);
        memcpy(made, colors, all * sizeof *made);
        for (int y = 0; y < l->high; y++) for (int x = 0; x < l->wide; x++) {
            const size_t there = (size_t)(l->y + y) * t->of->wide + l->x + x, here = (size_t)y * a.sent.wide + x;
            memcpy(made[there], a.returned.colors[here], 3);
            asked[there] = a.asked[here] && t->pieces[there];
            *asked_for += asked[there];
        }
        lay_over(t, (const rgba *)made, asked, colors);
        free(made); free(asked);
    }
    close_answer(&a);
    return right;
}
