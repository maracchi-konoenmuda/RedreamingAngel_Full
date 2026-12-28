/* stretches.c: goes over the stretches of a section that go by readings of the rehearsal video, and says of all others that they do not.
 * In:     the scene
 * Out:    each dancer in each outfit in each of them, for a check that holds her against her dancer
 * Test:   tests/6_check/test_check.c */
#include "stretches.h"
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

double stretch_picture(const struct scene *s, const struct reading_text *of, int frame) { return (s->text->begins + (double)frame / FRAMES_A_SECOND - of->begins) * FRAMES_A_SECOND; }

/* The frames of her dance that go by that reading. */
static struct frames frames_by(const struct scene *s, int which, const struct measured *m)
{
    struct frames frames = scene_frames(s, s->text->readings[which].frames);
    return (struct frames){ max(frames.first, 0), min(frames.last, m->frames - 1) };
}

/* From this reading on, how many follow each other without a gap, are opened for this section, and can be used of her. */
static int how_many_together(const struct scene *s, int which, int dancer, const struct measured *m)
{
    int after = which + 1;
    while (after < s->text->reading_count && scene_needs(s, after) && s->readings[after][dancer].is_there && frames_by(s, after, m).first == frames_by(s, after - 1, m).last + 1) after++;
    return after - which;
}

static void stretch_take(const struct scene *s, int which, int readings, int dancer, const struct measured *m, int outfit, struct found *found, struct stretch *t)
{
    const char *name = s->text->dancers[dancer].name;
    int first = frames_by(s, which, m).first, count = frames_by(s, which + readings - 1, m).last - first + 1;
    *t = (struct stretch){ first, count, room_for(count, sizeof *t->filmed), room_for(count, sizeof *t->seen) };
    bool *hidden = room_for(count, sizeof *hidden), *beyond = room_for(count, sizeof *beyond);
    for (int i = 0; i < count; i++) {
        while (first + i > frames_by(s, which, m).last) which++;
        const struct reading *r = &s->readings[which][dancer];
        t->filmed[i] = (struct filmed){ which, r, stretch_picture(s, &s->text->readings[which], first + i) };
        long picture = lrint(t->filmed[i].picture);
        beyond[i] = picture < 0 || picture >= r->pictures;
        hidden[i] = !beyond[i] && r->hidden[picture];
        t->seen[i] = !beyond[i] && !hidden[i];
    }
    for (struct run run = { 0 }; next_run(t->seen, count, &run);) found_looked(found, first + run.first, first + run.after - 1);
    for (struct run run = { 0 }; next_run(hidden, count, &run);) found_not(found, first + run.first, first + run.after - 1, outfit, name, "as the dancer in the video is hidden behind another");
    for (struct run run = { 0 }; next_run(beyond, count, &run);) found_not(found, first + run.first, first + run.after - 1, outfit, name, "as the reading has no pictures of it");
    free(hidden);
    free(beyond);
}
static void stretch_free(struct stretch *t)
{
    free(t->filmed);
    free(t->seen);
}

void theirs_along(const struct stretch *t, row_of of, int side, double *row)
{
    for (int i = 0; i < t->count; i++) row[i] = at_picture(of(t->filmed[i].reading, side), t->filmed[i].reading->pictures, t->filmed[i].picture);
}
void theirs_go_along(const struct stretch *t, row_of of, int side, double *row)
{
    double by = 0;
    theirs_along(t, of, side, row);
    for (int i = 1; i < t->count; i++) {
        if (t->filmed[i].which != t->filmed[i - 1].which) by = row[i - 1] - row[i];
        row[i] += by;
    }
}

bool in_section(const struct scene *s, const struct stretch *t, int first, int after) { return t->first + first <= s->section.last && t->first + after > s->section.first; }
void nothing_to_compare(const struct stretch *t, struct found *found, int outfit, const char *who, const char *why) { found_not(found, t->first, t->first + t->count - 1, outfit, who, why); }

void by_the_video(const struct scene *s, struct found *found, compares compare)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        if (!m) continue;
        const char *name = s->text->dancers[i].name;
        int next = s->section.first, last = min(s->section.last, m->frames - 1);    /* what of the section is not told yet */
        for (int which = 0, readings; which < s->text->reading_count; which += readings) {
            struct frames frames = frames_by(s, which, m);
            struct stretch t;
            readings = 1;
            if (frames.last < frames.first || !scene_needs(s, which)) continue;
            if (!s->readings[which][i].is_there) found_not(found, frames.first, frames.last, outfit, name, s->readings[which][i].why);
            else readings = how_many_together(s, which, i, m);
            struct frames all = { frames.first, frames_by(s, which + readings - 1, m).last };
            if (all.last < next || all.first > last) continue;
            if (all.first > next) found_not(found, next, all.first - 1, outfit, name, "as she does not go by the video there");
            next = all.last + 1;
            if (!s->readings[which][i].is_there) continue;
            stretch_take(s, which, readings, i, m, outfit, found, &t);
            compare(&t, m, outfit, s, i, found);
            stretch_free(&t);
        }
        if (next <= last) found_not(found, next, last, outfit, name, "as she does not go by the video there");
    }
}
