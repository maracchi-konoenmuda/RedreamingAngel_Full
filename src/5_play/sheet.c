/* sheet.c: a row of the reference sheet in place of the stage: dancers side by side on plain ground, seen from far away.
 * In:     the words of a hidden run after "sheet"; the dancers as they are now
 * Out:    the picture: only them, each in her place whoever else is there, without floor, marks, glow or writing
 * Test:   tests/9_sheet/test_sheet.c */
#include "sheet.h"
#include "floor.h"
#include "report.h"
#include "sheet_measures.h"
#include "space.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* From so far away nobody is seen from aside, wherever in the row she stands, and heights can be compared. */
static const float AWAY = 200, NOTHING_BEFORE = 190;    /* m; the second is where it begins to draw: from 0.05 m on, depth would be too coarse out there. At 40 m an arm held forward still came to lie 4 pixels aside */
static const float QUARTER = 1.57079633f;
static const struct { const char *name; int quarters; } SIDES[] = { { "front", 0 }, { "side", 1 }, { "behind", 2 } };    /* by how much she is turned round. Side: she faces to the left */

static bool chosen;
static float ground;                       /* from 0, black, to 1 */
static int stands[SHEET_PLACES];           /* which dancer, from left to right; -1 for nobody */
static float way_round;

bool sheet_choose(const char *words, int dancers)
{
    int bright, letters;
    char who[8], side[8];
    chosen = false;
    if (!strcmp(words, "off")) { gpu_ground(FLOOR_BACKGROUND); return true; }
    if (sscanf_s(words, "%d %7s %7s%n", &bright, who, (unsigned)sizeof who, side, (unsigned)sizeof side, &letters) != 3 || words[letters]) return false;
    if (bright < 0 || bright > 255 || strlen(who) != SHEET_PLACES) return false;
    for (int i = 0; i < SHEET_PLACES; i++) {
        stands[i] = who[i] == '-' ? -1 : who[i] - '1';
        if (stands[i] < -1 || stands[i] >= dancers) return false;
        for (int k = 0; k < i; k++) if (stands[i] >= 0 && stands[k] == stands[i]) return false;
    }
    for (int i = 0; i < _countof(SIDES); i++) if (!strcmp(side, SIDES[i].name)) { way_round = SIDES[i].quarters * QUARTER; chosen = true; }
    ground = (float)bright / 255;
    if (chosen) gpu_ground((const float[4]){ ground, ground, ground, 1 });
    return chosen;
}

bool sheet_is_chosen(void) { return chosen; }

/* From her mark on the stage into her place in the row, and turned there. */
static struct matrix into_place(const struct dancer_text *d, int place)
{
    const float c = cosf(way_round), s = sinf(way_round), x = ((SHEET_PLACES - 1) / 2.0f - (float)place) * SHEET_SPACING;    /* the audience sees +x at its left */
    return (struct matrix){ {
        { c, 0, s, x - c * d->mark_x - s * d->mark_z },
        { 0, 1, 0, 0 },
        { -s, 0, c, s * d->mark_x - c * d->mark_z },
    } };
}

void sheet_draw(struct window_size window, const struct dance_text *text, struct figure *const worn[MOST_DANCERS], const struct pose *const poses[MOST_DANCERS], const struct pressed_in *const pressed[MOST_DANCERS],
                const uint32_t bones[MOST_DANCERS])
{
    struct figure *there[MOST_DANCERS] = { 0 };
    struct pose placed[MOST_DANCERS] = { 0 };
    const struct pose *so[MOST_DANCERS] = { 0 };
    for (int place = 0; place < SHEET_PLACES; place++) {
        const int who = stands[place];
        if (who < 0 || !worn[who]) continue;
        const struct matrix into = into_place(&text->dancers[who], place);
        placed[who] = *poses[who];
        placed[who].places = malloc((bones[who] + 1) * sizeof *placed[who].places);
        if (!placed[who].places) report_stop("There is no memory for a pose.");
        for (uint32_t i = 0; i < bones[who]; i++) placed[who].places[i] = combine(&into, &poses[who]->places[i]);
        there[who] = worn[who];
        so[who] = &placed[who];
    }
    const struct camera from = { .target = { 0, SHEET_HIGH / 2 - SHEET_FLOOR, 0 }, .distance = AWAY, .narrower = 2 * camera_half_height() * AWAY / SHEET_HIGH, .nothing_before = NOTHING_BEFORE };
    picture_draw(&(struct picture){
        .window = window, .areas = { .dance = { 0, 0, window.width, window.height } }, .camera = &from, .dancers = text->dancer_count, .figures = there, .poses = so, .pressed = pressed, .only_dancers = true,
    });
    for (int i = 0; i < MOST_DANCERS; i++) free(placed[i].places);
}
