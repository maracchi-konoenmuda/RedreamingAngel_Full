/* by_herself.c: the checks for which one dancer alone is enough: arms in her clothes and in a chest that gives way, soles in the floor, bent feet, eyes that stay aside, chins that are too high, low shoulders, and jumps.
 * In:     the scene
 * Out:    what each found, and what it could not look at
 * Test:   tests/6_check/test_check.c */
#include "checks.h"
#include "even.h"
#include "limits.h"
#include "memory.h"
#include "moved_by.h"
#include "shoulder.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void look_for_arms_in_clothes(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        for (int side = 0; m && side < SIDES; side++) {
            char who[WHO_ROOM];
            scene_whose(s, i, side, "arm", who);
            if (m->arms[side]) found_along(found, m->arms[side], m->frames, SHORTEST_IN, outfit, who);
            else scene_not(s, found, outfit, who, "as nothing of her hangs on the bones of that arm, or of skirt and hips");
        }
    }
}

/* ---- Arms in a chest that gives way ---- */

/* Only the arm that is deepest is told of a frame. So a stretch is hers and not one arm's, or it would fall apart where the other one is deeper for a moment. */
struct in_stretch { const struct in_chest *in; int begins; };    /* begins: which frame of the timeline the dance's first is */
static void say_which_arm(const void *of, int at, char what[WHO_ROOM])
{
    const struct in_stretch *s = of;
    const struct in_chest *in = s->in;
    bool other_too = false;
    for (int way = -1; way <= 1; way += 2) for (int f = at; f >= 0 && f < in->frames && in->deep[f] > STILL_IN_CHEST.most; f += way) other_too |= in->side[f] != in->side[at];
    if (!in->bone[at]) return;                               /* nothing of any arm is in her */
    sprintf_s(what, WHO_ROOM, "%s arm, deepest in frame %d by %s%s", in->side[at] == LEFT ? "left" : "right", at + s->begins, in->bone[at], other_too ? ", the other too" : "");
}

void look_for_arms_in_chest(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; s->text->dancers[i].chest_gives > 0 && outfit < OUTFITS_WORN; outfit++) {
        if (!scene_shows(s, i, outfit, found)) continue;
        const struct in_chest *in = &s->in_chests[i][outfit];
        const char *name = s->text->dancers[i].name;
        if (!in->frames) { scene_not(s, found, outfit, name, "as she has no chest that can give way, though the dance's text says that it does"); continue; }
        if (in->frames <= s->section.last) found_not(found, in->frames, s->section.last, outfit, name, "as her dance is over before");
        found_looked(found, 0, in->frames - 1);
        const struct in_stretch says = { in, dance_text_frame(s->text->begins) };
        found_where(found, &(struct along){ .much = in->deep, .count = in->frames, .says = say_which_arm, .of = &says, .side = in->side }, SHORTEST_IN, outfit, name);
    }
}

/* ---- Soles ---- */

void look_for_soles_in_floor(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        for (int side = 0; m && side < SIDES; side++) {
            char who[WHO_ROOM];
            scene_whose(s, i, side, "shoe", who);
            if (!m->soles[side]) { scene_not(s, found, outfit, who, NO_SHOE); continue; }
            float *deep = room_for(m->frames, sizeof *deep);
            for (int f = 0; f < m->frames; f++) deep[f] = fmaxf(-m->soles[side][f], 0);
            found_along(found, deep, m->frames, 1, outfit, who);
            free(deep);
        }
    }
}

/* ---- Feet on their shins ---- */

void look_for_bent_feet(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        for (int side = 0; m && side < SIDES; side++) {
            char who[WHO_ROOM];
            scene_whose(s, i, side, "foot", who);
            found_along(found, m->bends[side], m->frames, 1, outfit, who);
        }
    }
}

/* ---- Eyes ---- */

enum { A_GLANCE = FRAMES_A_SECOND / 2 };           /* frames; the eyes are there first and the head comes after them, or she glances aside: neither lasts longer */

struct asides { const struct scene *scene; int dancer; const float *aside; };
static void say_aside(const void *of, int at, char what[WHO_ROOM])
{
    const struct asides *a = of;
    strcpy_s(what, WHO_ROOM, a->aside[at] > 0 ? "to her own left" : "to her own right");
    moved_by_lines(a->scene, a->dancer, LIMB_HEAD, LEFT, (struct frames){ at, at }, what);
}
void look_for_eyes_aside(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        const char *name = s->text->dancers[i].name;
        if (!m) continue;
        if (!m->eyes_aside) { scene_not(s, found, outfit, name, "as she has no eyes that turn"); continue; }
        float *far = room_for(m->frames, sizeof *far);
        for (int f = 0; f < m->frames; f++) far[f] = fabsf(m->eyes_aside[f]);
        found_looked(found, 0, m->frames - 1);
        found_where(found, &(struct along){ .much = far, .count = m->frames, .says = say_aside, .of = &(struct asides){ s, i, m->eyes_aside }, .short_is_nothing = true }, A_GLANCE, outfit, name);
        free(far);
    }
}

/* ---- Chins ---- */

enum { CHIN_IS_UP = FRAMES_A_SECOND / 10 };        /* frames; a jerk of the head is over in less */

struct chin { const struct scene *scene; int dancer; };
static void say_tipped(const void *of, int at, char what[WHO_ROOM])
{
    const struct chin *c = of;
    strcpy_s(what, WHO_ROOM, "tipped back");
    moved_by_lines(c->scene, c->dancer, LIMB_HEAD, LEFT, (struct frames){ at, at }, what);
}
void look_for_high_chins(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        if (!m) continue;
        found_looked(found, 0, m->frames - 1);
        found_where(found, &(struct along){ .much = m->face_up, .count = m->frames, .says = say_tipped, .of = &(struct chin){ s, i }, .short_is_nothing = true }, CHIN_IS_UP, outfit, s->text->dancers[i].name);
    }
}

/* ---- Shoulders ---- */

static const double RAISED = 80;                   /* degrees; from here on an arm is raised: a little below level, where the shoulder begins to go up with it */
enum { MAY_COME_LATE = FRAMES_A_SECOND * 3 / 10 };    /* frames; a shoulder may come after its arm by so many, so a raise that is shorter is not judged, and in a longer one the middle of so many counts */

struct way { double x, y, z; };
static struct way from_to(struct vector a, struct vector b) { return (struct way){ (double)b.x - a.x, (double)b.y - a.y, (double)b.z - a.z }; }
static double cosine(struct way a, struct way b)
{
    double long_a = sqrt(a.x * a.x + a.y * a.y + a.z * a.z), long_b = sqrt(b.x * b.x + b.y * b.y + b.z * b.z);
    return fmin(fmax((a.x * b.x + a.y * b.y + a.z * b.z) / fmax(long_a * long_b, 1e-12), -1), 1);
}
/* How far the shoulder lies above the neck, seen along the back, in degrees. */
static double shoulder_lies(struct vector neck, struct vector spine, struct vector shoulder) { return asin(cosine(from_to(neck, shoulder), from_to(spine, neck))) * DEGREES; }

/* How much a shoulder lacks to be as high as the animators have it, frame by frame, in degrees; 0 where the arm is not raised for long enough. */
static void shoulder_lacks(const struct measured *m, int side, float *low)
{
    int upper = joint_of(UPPER_ARM, side), fore = joint_of(FOREARM, side);
    double built = shoulder_lies(m->built[NECK], m->built[SPINE1], m->built[upper]), *lacks = room_for(m->frames, sizeof *lacks), *even = room_for(m->frames, sizeof *even);
    bool *raised = room_for(m->frames, sizeof *raised);
    for (int f = 0; f < m->frames; f++) {
        struct vector neck = m->joints[NECK][f], spine = m->joints[SPINE1][f], shoulder = m->joints[upper][f];
        double arm = acos(cosine(from_to(shoulder, m->joints[fore][f]), from_to(neck, spine))) * DEGREES;
        raised[f] = arm > RAISED;
        lacks[f] = shoulder_rises(arm) - (shoulder_lies(neck, spine, shoulder) - built);
    }
    for (struct run r = { 0 }; next_run(raised, m->frames, &r);) {
        if (r.after - r.first < MAY_COME_LATE) continue;
        even_shakes(lacks + r.first, r.after - r.first, MAY_COME_LATE | 1, even);
        for (int f = r.first; f < r.after; f++) low[f] = (float)fmax(even[f - r.first], 0);
    }
    free(lacks);
    free(even);
    free(raised);
}

void look_for_low_shoulders(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        for (int side = 0; m && side < SIDES; side++) {
            char who[WHO_ROOM];
            scene_whose(s, i, side, "shoulder", who);
            float *low = room_for(m->frames, sizeof *low);
            shoulder_lacks(m, side, low);
            found_along(found, low, m->frames, 1, outfit, who);
            free(low);
        }
    }
}

/* ---- Jumps ---- */

/* How much more or less a bone turns (degrees) or goes (m) from one frame to the next than from the one before to it, as its parent sees it.
 * Which way counts too: one that flips to and fro goes equally fast all the time, and jumps in each frame. at: its keys from the frame before on. */
static double turn_jumps(const float *at)
{
    const float *a = at, *b = at + 4, *c = at + 8;
    /* As turns, with x, y, z and w: b goes on to c as a went on to b if c is b * inverse(a) * b. */
    double ab = (double)a[0] * b[0] + (double)a[1] * b[1] + (double)a[2] * b[2] + (double)a[3] * b[3], same = 0;
    for (int k = 0; k < 4; k++) same += (2 * ab * b[k] - a[k]) * c[k];
    return 2 * acos(fmin(fabs(same), 1)) * DEGREES;
}
static double place_jumps(const float *at)
{
    double sum = 0;
    for (int k = 0; k < 3; k++) { double by = (double)at[k + 6] - 2.0 * at[k + 3] + at[k]; sum += by * by; }
    return sqrt(sum);
}

/* A borrowed track of the default outfit that this outfit has one of its own for: hers comes after it, and is the one that is seen. */
static bool is_covered(const struct clip *clip, uint32_t which)
{
    for (uint32_t k = clip->borrowed; which < clip->borrowed && k < clip->track_count; k++)
        if (clip->tracks[k].head.moves == clip->tracks[which].head.moves && clip->tracks[k].head.target == clip->tracks[which].head.target) return true;
    return false;
}

/* Of each bone, whether it moves something, but nothing that is drawn: as those of a cape that she takes off. */
static bool *find_unseen(const struct character *c)
{
    bool *unseen = room_for(c->bone_count, sizeof *unseen), *seen = room_for(c->bone_count, sizeof *seen);
    for (uint32_t p = 0; p < c->part_count; p++) for (uint32_t j = 0; j < c->parts[p].head->joints; j++)
        (c->parts[p].shown ? seen : unseen)[c->parts[p].joints[j].bone] = true;
    for (uint32_t b = c->bone_count; b-- > 0;) {             /* children first, as a parent comes before them */
        if (seen[b] && c->bones[b].parent >= 0) seen[c->bones[b].parent] = true;
        unseen[b] &= !seen[b];
    }
    free(seen);
    return unseen;
}

static void look_for_jumps(const struct scene *s, enum track_moves moves, double (*jumps)(const float *at), struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        if (!m) continue;
        const struct body *b = &s->bodies[i][outfit];
        char who[WHO_ROOM];
        scene_whose(s, i, SOMEBODY, NULL, who);
        bool *unseen = find_unseen(&b->character);
        found_looked(found, 0, m->frames - 1);
        for (uint32_t k = 0; k < b->dance.clip.track_count; k++) {
            const struct track *t = &b->dance.clip.tracks[k];
            if (t->head.moves != (uint32_t)moves || (int)t->head.keys < m->frames) continue;    /* one key for all frames: it does not move */
            if (is_covered(&b->dance.clip, k) || unseen[t->head.target]) continue;
            for (int f = 1; f < m->frames - 1; f++)
                found_add(found, jumps(&t->keys[(size_t)(f - 1) * track_numbers(moves)]), f, f, outfit, who, b->character.bones[t->head.target].name);
        }
        free(unseen);
    }
}
void look_for_jumps_of_turn(const struct scene *s, struct found *found) { look_for_jumps(s, TRACK_TURN, turn_jumps, found); }
void look_for_jumps_of_place(const struct scene *s, struct found *found) { look_for_jumps(s, TRACK_POSITION, place_jumps, found); }

/* A leg turns a little in thigh and knee, and its foot leaps by as much as the leg is long: no bone says so by itself. So here the foot is looked at where it is on the
 * stage, by its ankle or its ball, whichever jumps more. */
void look_for_jumps_of_feet(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        if (!m) continue;
        found_looked(found, 0, m->frames - 1);
        for (int side = 0; side < SIDES; side++) {
            const struct vector *ankle = m->joints[joint_of(FOOT, side)], *ball = m->joints[joint_of(TOE, side)];
            char who[WHO_ROOM];
            scene_whose(s, i, side, "foot", who);
            for (int f = 1; f < m->frames - 1; f++) found_add(found, fmax(place_jumps(&ankle[f - 1].x), place_jumps(&ball[f - 1].x)), f, f, outfit, who, "");
        }
    }
}
