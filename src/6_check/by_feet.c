/* by_feet.c: the checks of where a foot points while the dancer's stands, against a table that was measured in the picture.
 * In:     the scene
 * Out:    each stand over which hers points elsewhere, with where both point and the lines of the dance's text that move that leg there, and what it could not look at
 * Test:   tests/6_check/test_feet_point.c
 *
 * There are two, as what marks in the picture say is known better than what somebody saw. A stand is judged as a whole: the table has one number for it, and a foot may turn a little on it. */
#include "checks.h"
#include "exact.h"
#include "limits.h"
#include "moved_by.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

static bool in_it(const struct scene *s, const struct foot_stand *it)
{
    const struct frames f = scene_frames(s, it->frames);
    return f.first <= s->section.last && f.last >= s->section.first;
}

/* What is hidden is told with what was told by eye. */
static bool is_of(const struct foot_stand *it, bool marked) { return (it->told == FOOT_MARKED) == marked; }
static bool table_has(const struct scene *s, bool marked)
{
    if (s->is_clip) return false;                            /* the dancers in the video dance something else there */
    if (s->foot_table.why[0]) return marked;                 /* one of the two says it */
    for (int i = 0; i < s->foot_table.count; i++) if (is_of(&s->foot_table.stands[i], marked) && in_it(s, &s->foot_table.stands[i])) return true;
    return false;
}
bool feet_are_marked(const struct scene *s) { return table_has(s, true); }
bool feet_told_by_eye(const struct scene *s) { return table_has(s, false); }

static double points_on_the_whole(const float *points, struct frames f)
{
    double right = 0, ahead = 0;
    for (int i = f.first; i <= f.last; i++) { right += sin(points[i] / DEGREES); ahead += cos(points[i] / DEGREES); }
    return atan2(right, ahead) * DEGREES;
}

static void look_at_stand(const struct scene *s, const struct foot_stand *it, int outfit, struct found *found)
{
    const struct measured *m = &s->measured[it->dancer][outfit];
    const struct frames whole = scene_frames(s, it->frames), f = { max(whole.first, 0), min(whole.last, m->frames - 1) };
    char who[WHO_ROOM], what[WHO_ROOM];
    if (f.last < f.first) return;                            /* her dance is over before; scene_look says so */
    scene_whose(s, it->dancer, it->side, "foot", who);
    if (it->told == FOOT_HIDDEN) { found_not(found, f.first, f.last, outfit, who, "as the picture does not show how the dancer's stands"); return; }
    const double hers = points_on_the_whole(m->points[it->side], f);
    sprintf_s(what, WHO_ROOM, "points to %ld, the dancer's to %ld", lround(hers), lround(it->points));
    moved_by_lines(s, it->dancer, LIMB_LEG, it->side, f, what);
    found_looked(found, f.first, f.last);
    found_add(found, fabs(remainder(hers - it->points, 360)), f.first, f.last, outfit, who, what);
}

static void look_at_feet(const struct scene *s, bool marked, struct found *found)
{
    const struct foot_table *t = &s->foot_table;
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        if (t->why[0]) { scene_not(s, found, outfit, s->text->dancers[i].name, t->why); continue; }
        if (!scene_look(s, i, outfit, found)) continue;
        for (int k = 0; k < t->count; k++) if (t->stands[k].dancer == i && is_of(&t->stands[k], marked) && in_it(s, &t->stands[k])) look_at_stand(s, &t->stands[k], outfit, found);
    }
}
void look_for_marked_feet(const struct scene *s, struct found *found) { look_at_feet(s, true, found); }
void look_for_feet_by_eye(const struct scene *s, struct found *found) { look_at_feet(s, false, found); }
