/* stretches.c: goes over the stretches of a section that go by a reading of the rehearsal video, and says of all others that they do not.
 * In:     the scene
 * Out:    each dancer in each outfit in each of them, for a check that holds her against her dancer
 * Test:   tests/6_check/test_check.c */
#include "stretches.h"
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

double stretch_picture(const struct scene *s, const struct reading_text *of, int frame) { return (s->text->begins + (double)frame / FRAMES_A_SECOND - of->begins) * FRAMES_A_SECOND; }

/* False if there is nothing to compare her with; then it is said. */
static bool stretch_take(const struct scene *s, int which, int dancer, const struct measured *m, int outfit, struct found *found, struct stretch *t)
{
    const struct reading_text *of = &s->text->readings[which];
    struct frames frames = scene_frames(s, of->frames);
    int first = max(frames.first, 0), last = min(frames.last, m->frames - 1);
    if (last < s->section.first || first > s->section.last || first > last) return false;
    const char *name = s->text->dancers[dancer].name;
    const struct reading *r = &s->readings[which][dancer];
    if (!r->is_there) { found_not(found, first, last, outfit, name, r->why); return false; }
    *t = (struct stretch){ which, r, first, last - first + 1, stretch_picture(s, of, first), room_for((size_t)last - first + 1, sizeof *t->seen) };
    bool *hidden = room_for(t->count, sizeof *hidden), *beyond = room_for(t->count, sizeof *beyond);
    for (int i = 0; i < t->count; i++) {
        long picture = lrint(picture_at(t, i));
        beyond[i] = picture < 0 || picture >= r->pictures;
        hidden[i] = !beyond[i] && r->hidden[picture];
        t->seen[i] = !beyond[i] && !hidden[i];
    }
    for (struct run run = { 0 }; next_run(t->seen, t->count, &run);) found_looked(found, first + run.first, first + run.after - 1);
    for (struct run run = { 0 }; next_run(hidden, t->count, &run);) found_not(found, first + run.first, first + run.after - 1, outfit, name, "as the dancer in the video is hidden behind another");
    for (struct run run = { 0 }; next_run(beyond, t->count, &run);) found_not(found, first + run.first, first + run.after - 1, outfit, name, "as the reading has no pictures of it");
    free(hidden);
    free(beyond);
    return true;
}
static void stretch_free(struct stretch *t) { free(t->seen); }

bool in_section(const struct scene *s, const struct stretch *t, int first, int after) { return t->first + first <= s->section.last && t->first + after > s->section.first; }
void nothing_to_compare(const struct stretch *t, struct found *found, int outfit, const char *who, const char *why) { found_not(found, t->first, t->first + t->count - 1, outfit, who, why); }

void by_the_video(const struct scene *s, struct found *found, compares compare)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        if (!m) continue;
        const char *name = s->text->dancers[i].name;
        int next = s->section.first, last = min(s->section.last, m->frames - 1);    /* what of the section is not told yet */
        for (int which = 0; which < s->text->reading_count; which++) {
            struct frames frames = scene_frames(s, s->text->readings[which].frames);
            struct stretch t;
            if (frames.last < next || frames.first > last) continue;
            if (frames.first > next) found_not(found, next, frames.first - 1, outfit, name, "as she does not go by the video there");
            next = frames.last + 1;
            if (!stretch_take(s, which, i, m, outfit, found, &t)) continue;
            compare(&t, m, outfit, s, i, found);
            stretch_free(&t);
        }
        if (next <= last) found_not(found, next, last, outfit, name, "as she does not go by the video there");
    }
}
