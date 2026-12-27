/* by_herself.c: the checks for which one dancer alone is enough: arms in her clothes, soles in the floor, low shoulders, and jumps.
 * In:     the scene
 * Out:    what each found, and what it could not look at
 * Test:   tests/6_check/test_check.c */
#include "checks.h"
#include "even.h"
#include "limits.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

static void in_whole_section(const struct scene *s, struct found *found, int outfit, const char *who, const char *why) { found_not(found, s->section.first, s->section.last, outfit, who, why); }

void look_for_arms_in_clothes(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        for (int side = 0; m && side < SIDES; side++) {
            char who[WHO_ROOM];
            scene_whose(s, i, side, "arm", who);
            if (m->arms[side]) found_along(found, m->arms[side], m->frames, SHORTEST_IN, outfit, who);
            else in_whole_section(s, found, outfit, who, "as nothing of her hangs on the bones of that arm, or of skirt and hips");
        }
    }
}

void look_for_soles_in_floor(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        for (int side = 0; m && side < SIDES; side++) {
            char who[WHO_ROOM];
            scene_whose(s, i, side, "shoe", who);
            if (!m->soles[side]) { in_whole_section(s, found, outfit, who, NO_SHOE); continue; }
            float *deep = room_for(m->frames, sizeof *deep);
            for (int f = 0; f < m->frames; f++) deep[f] = fmaxf(-m->soles[side][f], 0);
            found_along(found, deep, m->frames, 1, outfit, who);
            free(deep);
        }
    }
}

/* ---- Shoulders ---- */

/* How high the game's animators have a shoulder go with its arm, over some 160 clips of each of the three. An arm at 0 hangs down, at 90 it is level. */
static const double ARM_AT[] = { 0, 45, 60, 75, 90, 105, 120, 135, 150, 180 }, SHOULDER_RISES[_countof(ARM_AT)] = { 2, 2, 4.5, 8, 11, 15, 20, 26, 31, 35 };    /* degrees */
static const double RAISED = 80;                   /* degrees; from here on an arm is raised */
static const double SHORTEST_RAISED = 0.3;         /* s; a shoulder may come after its arm by less */
static const double DEGREES = 57.29577951308232;   /* in a radian */

struct way { double x, y, z; };
static struct way from_to(struct vector a, struct vector b) { return (struct way){ (double)b.x - a.x, (double)b.y - a.y, (double)b.z - a.z }; }
static double cosine(struct way a, struct way b)
{
    double long_a = sqrt(a.x * a.x + a.y * a.y + a.z * a.z), long_b = sqrt(b.x * b.x + b.y * b.y + b.z * b.z);
    return fmin(fmax((a.x * b.x + a.y * b.y + a.z * b.z) / fmax(long_a * long_b, 1e-12), -1), 1);
}
/* How far the shoulder lies above the neck, seen along the back, in degrees. */
static double shoulder_lies(struct vector neck, struct vector spine, struct vector shoulder) { return asin(cosine(from_to(neck, shoulder), from_to(spine, neck))) * DEGREES; }

void look_for_low_shoulders(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        if (!m) continue;
        found_looked(found, 0, m->frames - 1);
        bool *raised = room_for(m->frames, sizeof *raised);
        double *lacks = room_for(m->frames, sizeof *lacks);
        for (int side = 0; side < SIDES; side++) {
            int upper = joint_of(UPPER_ARM, side), fore = joint_of(FOREARM, side);
            char who[WHO_ROOM];
            scene_whose(s, i, side, "shoulder", who);
            double built = shoulder_lies(m->built[NECK], m->built[SPINE1], m->built[upper]);
            for (int f = 0; f < m->frames; f++) {
                struct vector neck = m->joints[NECK][f], spine = m->joints[SPINE1][f], shoulder = m->joints[upper][f];
                double arm = acos(cosine(from_to(shoulder, m->joints[fore][f]), from_to(neck, spine))) * DEGREES;
                raised[f] = arm > RAISED;
                lacks[f] = between(arm, ARM_AT, SHOULDER_RISES, _countof(ARM_AT)) - (shoulder_lies(neck, spine, shoulder) - built);
            }
            for (struct run r = { 0 }; next_run(raised, m->frames, &r);)
                if (r.after - r.first >= SHORTEST_RAISED * FRAMES_A_SECOND) found_add(found, middle_of(lacks + r.first, r.after - r.first), r.first, r.after - 1, outfit, who, "");
        }
        free(raised);
        free(lacks);
    }
}

/* ---- Jumps ---- */

/* How far a bone turns (degrees) or goes (m), as its parent sees it, from one frame to the next. */
static double goes(const struct track *t, int f)
{
    int numbers = (int)track_numbers(t->head.moves);
    const float *a = &t->keys[(size_t)f * numbers], *b = a + numbers;
    double sum = 0;
    for (int k = 0; k < numbers; k++) sum += t->head.moves == TRACK_TURN ? (double)a[k] * b[k] : ((double)b[k] - a[k]) * ((double)b[k] - a[k]);
    return t->head.moves == TRACK_TURN ? 2 * acos(fmin(fabs(sum), 1)) * DEGREES : sqrt(sum);
}

static void look_for_jumps(const struct scene *s, enum track_moves moves, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        if (!m) continue;
        const struct body *b = &s->bodies[i][outfit];
        char who[WHO_ROOM];
        scene_whose(s, i, SOMEBODY, NULL, who);
        found_looked(found, 0, m->frames - 1);
        for (uint32_t k = 0; k < b->dance.clip.track_count; k++) {
            const struct track *t = &b->dance.clip.tracks[k];
            if (t->head.moves != (uint32_t)moves || (int)t->head.keys < m->frames) continue;    /* one key for all frames: it does not move */
            double before = m->frames > 1 ? goes(t, 0) : 0;
            for (int f = 1; f < m->frames - 1; f++) {
                double now = goes(t, f);
                found_add(found, fabs(now - before), f, f, outfit, who, b->character.bones[t->head.target].name);
                before = now;
            }
        }
    }
}
void look_for_jumps_of_turn(const struct scene *s, struct found *found) { look_for_jumps(s, TRACK_TURN, found); }
void look_for_jumps_of_place(const struct scene *s, struct found *found) { look_for_jumps(s, TRACK_POSITION, found); }
