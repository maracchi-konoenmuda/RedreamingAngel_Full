/* by_video.c: the checks that hold a dancer against her dancer in the rehearsal video: missing steps, feet that slide, heads that sway.
 * In:     the scene
 * Out:    what each found, and what it could not look at
 * Test:   tests/6_check/test_check.c */
#include "checks.h"
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>

static const double GOES = 0.35;            /* m/s; slower than that a foot that stands may roll and turn */
static const double SHORTEST_STEP = 0.15;   /* m; a foot that goes less far has not stepped */
static const double ALONG = 0.004;          /* m; a sole so little over the floor goes along it */
static const double SPEED_EVENED = 1.5;     /* frames; so little that a step of a tenth of a second is still one */
static const double DRAWN_IN = 0.02;        /* m; if the dancer's ankle rises less in a step, they draw that foot in along the floor, and so may she */

static const double STANDS_BELOW = 0.26, STANDS_UNTIL = 0.48;    /* m/s, in the picture: a dancer's foot stands once it is slower than the first, until it is faster than the second */
enum { SHORTEST_STAND = 6 };                /* frames */
static const double NEAR_FLOOR = 0.03;      /* m; a sole below this is as good as on the floor */

static const double ON_FLOOR = 0.01, KEEPS_STILL = 0.2;    /* m, and m/s: both feet stand if their soles are lower and their balls slower */
static const double SHORTEST_STILL = 0.4;   /* s; in less nobody sways to and fro */
static const double SWAY_EVENED = 3;        /* frames */

/* ---- Feet on the floor ---- */

/* Where a joint is on the floor, m; and how fast it goes there, m/s, from the frame before to each. */
struct on_floor { double *x, *z, *speed; };

static void on_floor_take(const struct vector *at, int count, struct on_floor *o)
{
    double *x = room_for(count, sizeof *x), *z = room_for(count, sizeof *z);
    *o = (struct on_floor){ room_for(count, sizeof *o->x), room_for(count, sizeof *o->z), room_for(count, sizeof *o->speed) };
    for (int f = 0; f < count; f++) { o->x[f] = at[f].x; o->z[f] = at[f].z; }
    even_softly(o->x, count, SPEED_EVENED, x);
    even_softly(o->z, count, SPEED_EVENED, z);
    for (int f = 1; f < count; f++) o->speed[f] = hypot(x[f] - x[f - 1], z[f] - z[f - 1]) * FRAMES_A_SECOND;
    free(x);
    free(z);
}
static void on_floor_free(struct on_floor *o)
{
    free(o->x);
    free(o->z);
    free(o->speed);
}

/* How far it gets about in so many frames: across the smallest upright rectangle round all of it. */
static double extent(const double *x, const double *z, int count)
{
    double low_x = x[0], high_x = x[0], low_z = z[0], high_z = z[0];
    for (int i = 1; i < count; i++) {
        low_x = fmin(low_x, x[i]);
        high_x = fmax(high_x, x[i]);
        low_z = fmin(low_z, z[i]);
        high_z = fmax(high_z, z[i]);
    }
    return hypot(high_x - low_x, high_z - low_z);
}

/* ---- The stretches that go by a reading ---- */

/* One dancer in one of them, frame by frame; index 0 is the first frame of the stretch that she dances. */
struct stretch { const struct reading *reading; int first, count; double picture; bool *seen; };    /* picture: which one goes with frame 0 */

static double picture_at(const struct stretch *t, int i) { return t->picture + i; }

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
    *t = (struct stretch){ r, first, last - first + 1, (s->text->begins + (double)first / FRAMES_A_SECOND - of->begins) * FRAMES_A_SECOND, room_for((size_t)last - first + 1, sizeof *t->seen) };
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

/* Whether the dancer's foot stands, frame by frame. */
static void theirs_stands(const struct stretch *t, int side, bool *stands)
{
    bool now = false, *slow = room_for(t->count, sizeof *slow);
    for (int i = 0; i < t->count; i++) {
        double speed = at_picture(t->reading->feet[side].speed, t->reading->pictures, picture_at(t, i));
        slow[i] = now = speed < (now ? STANDS_UNTIL : STANDS_BELOW);
        stands[i] = false;
    }
    for (struct run r = { 0 }; next_run(slow, t->count, &r);) if (r.after - r.first >= SHORTEST_STAND) for (int i = r.first; i < r.after; i++) stands[i] = true;
    free(slow);
}

/* A check that needs the dancer in the video, and what of the stretch it compared. */
typedef bool (*compares)(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found);

/* Goes over all stretches that go by a reading, and says of all others that they do not. nothing: what is said if there was nothing in one to compare. */
static void by_the_video(const struct scene *s, struct found *found, compares compare, const char *nothing)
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
            if (!compare(&t, m, outfit, s, i, found)) found_not(found, t.first, t.first + t.count - 1, outfit, name, nothing);
            stretch_free(&t);
        }
        if (next <= last) found_not(found, next, last, outfit, name, "as she does not go by the video there");
    }
}

/* ---- Steps ---- */

/* Whether the dancer in the video draws the foot in along the floor in that step too, and is seen to. */
static bool is_drawn_in(const struct scene *s, int dancer, int side, struct run step)
{
    for (int which = 0; which < s->text->reading_count; which++) {
        struct frames frames = scene_frames(s, s->text->readings[which].frames);
        const struct reading *r = &s->readings[which][dancer];
        int first = max(step.first, frames.first), last = min(step.after - 1, frames.last), seen = 0;
        if (!r->is_there || 2 * (last - first + 1) <= step.after - step.first) continue;
        double from = 0, to = 0, highest = 0;
        for (int f = first; f <= last; f++) {
            double picture = (s->text->begins + (double)f / FRAMES_A_SECOND - s->text->readings[which].begins) * FRAMES_A_SECOND;
            long nearest = min(max(lrint(picture), 0), r->pictures - 1);
            to = at_picture(r->feet[side].ankle, r->pictures, picture);
            if (f == first) from = highest = to;
            highest = fmax(highest, to);
            seen += !r->hidden[nearest];
        }
        return 2 * seen > last - first + 1 && highest - fmax(from, to) < DRAWN_IN;
    }
    return false;
}

/* A foot steps: it does not go along the floor from one spot to the next. */
static void look_at_steps(const struct scene *s, int dancer, const struct measured *m, int side, int outfit, const char *who, struct found *found)
{
    struct on_floor foot;
    bool *goes = room_for(m->frames, sizeof *goes);
    on_floor_take(m->joints[joint_of(TOE, side)], m->frames, &foot);
    for (int f = 0; f < m->frames; f++) goes[f] = foot.speed[f] > GOES;
    for (struct run r = { 0 }; next_run(goes, m->frames, &r);) {
        if (r.first > s->section.last || r.after <= s->section.first) continue;    /* the readings of other sections are not open */
        if (extent(foot.x + r.first, foot.z + r.first, r.after - r.first) <= SHORTEST_STEP || is_drawn_in(s, dancer, side, r)) continue;
        double way = 0, along = 0;
        for (int f = r.first; f < r.after; f++) { way += foot.speed[f]; along += m->soles[side][f] < ALONG ? foot.speed[f] : 0; }
        found_add(found, along / way, r.first, r.after - 1, outfit, who, "");
    }
    on_floor_free(&foot);
    free(goes);
}

void look_for_missing_steps(const struct scene *s, struct found *found)
{
    for (int i = 0; i < s->text->dancer_count; i++) for (int outfit = 0; outfit < OUTFITS; outfit++) {
        const struct measured *m = scene_look(s, i, outfit, found);
        for (int side = 0; m && side < SIDES; side++) {
            char who[WHO_ROOM];
            scene_whose(s, i, side, "foot", who);
            if (!m->soles[side]) { found_not(found, s->section.first, s->section.last, outfit, who, NO_SHOE); continue; }
            found_looked(found, 0, m->frames - 1);
            look_at_steps(s, i, m, side, outfit, who, found);
        }
    }
}

/* ---- Feet that slide ---- */

/* Where the dancer's foot stands in the picture and hers is on the floor or as good as, hers gets about no further than theirs. */
static bool compare_slides(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    bool any = false, *both = room_for(t->count, sizeof *both);
    double *theirs_x = room_for(t->count, sizeof *theirs_x), *theirs_z = room_for(t->count, sizeof *theirs_z), *x = room_for(t->count, sizeof *x), *z = room_for(t->count, sizeof *z);
    for (int side = 0; side < SIDES; side++) {
        const struct foot_seen *foot = &t->reading->feet[side];
        const struct vector *ball = m->joints[joint_of(TOE, side)] + t->first;
        char who[WHO_ROOM];
        scene_whose(s, dancer, side, "foot", who);
        if (!m->soles[side]) { found_not(found, t->first, t->first + t->count - 1, outfit, who, NO_SHOE); any = true; continue; }
        theirs_stands(t, side, both);
        for (int i = 0; i < t->count; i++) {
            both[i] = both[i] && t->seen[i] && m->soles[side][t->first + i] < NEAR_FLOOR;
            theirs_x[i] = at_picture(foot->x, t->reading->pictures, picture_at(t, i));
            theirs_z[i] = at_picture(foot->z, t->reading->pictures, picture_at(t, i));
            x[i] = ball[i].x;
            z[i] = ball[i].z;
        }
        for (struct run r = { 0 }; next_run(both, t->count, &r);) {
            if (r.after - r.first < SHORTEST_STAND) continue;
            int from = r.first + 1, count = r.after - r.first - 2;    /* its first and last frame are of the step before and after */
            double more = extent(x + from, z + from, count) - extent(theirs_x + from, theirs_z + from, count);
            found_add(found, fmax(more, 0), t->first + r.first, t->first + r.after - 1, outfit, who, "");
            any |= t->first + r.first <= s->section.last && t->first + r.after > s->section.first;
        }
    }
    free(both);
    free(theirs_x);
    free(theirs_z);
    free(x);
    free(z);
    return any;
}

void look_for_sliding_feet(const struct scene *s, struct found *found) { by_the_video(s, found, compare_slides, "as no foot stands there, the dancer's and hers"); }

/* ---- Heads that sway ---- */

/* How far something goes to the side and comes back again. Going over to one side and staying there is none. */
static double to_and_fro(const double *way, int count)
{
    double *even = room_for(count, sizeof *even), all = 0;
    even_softly(way, count, SWAY_EVENED, even);
    for (int i = 1; i < count; i++) all += fabs(even[i] - even[i - 1]);
    all -= fabs(even[count - 1] - even[0]);
    free(even);
    return all / 2;
}

/* Where both feet stand, the dancer's and hers. */
static void both_feet_stand(const struct stretch *t, const struct measured *m, bool *still)
{
    bool *stands = room_for(t->count, sizeof *stands);
    for (int i = 0; i < t->count; i++) still[i] = t->seen[i] && m->soles[LEFT] && m->soles[RIGHT];
    for (int side = 0; side < SIDES; side++) {
        struct on_floor foot;
        theirs_stands(t, side, stands);
        on_floor_take(m->joints[joint_of(TOE, side)] + t->first, t->count, &foot);
        for (int i = 0; i < t->count; i++) still[i] = still[i] && stands[i] && m->soles[side][t->first + i] < ON_FLOOR && foot.speed[i] < KEEPS_STILL;    /* without a shoe it is false already */
        on_floor_free(&foot);
    }
    free(stands);
}

static bool compare_sways(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    bool any = false, *still = room_for(t->count, sizeof *still);
    double *hers = room_for(t->count, sizeof *hers), *theirs = room_for(t->count, sizeof *theirs);
    char who[WHO_ROOM];
    scene_whose(s, dancer, SOMEBODY, NULL, who);
    both_feet_stand(t, m, still);
    for (int i = 0; i < t->count; i++) {
        hers[i] = m->joints[HEAD][t->first + i].x;
        theirs[i] = at_picture(t->reading->head, t->reading->pictures, picture_at(t, i));
    }
    /* Second by second, each half over the one before. */
    for (struct run r = { 0 }; next_run(still, t->count, &r);) {
        if (r.after - r.first < SHORTEST_STILL * FRAMES_A_SECOND) continue;
        for (int from = r.first; from < max(r.after - FRAMES_A_SECOND / 2, r.first + 1); from += FRAMES_A_SECOND / 2) {
            int after = min(from + FRAMES_A_SECOND, r.after);
            found_add(found, fmax(to_and_fro(hers + from, after - from) - to_and_fro(theirs + from, after - from), 0), t->first + from, t->first + after - 1, outfit, who, "");
            any |= t->first + from <= s->section.last && t->first + after > s->section.first;
        }
    }
    free(still);
    free(hers);
    free(theirs);
    return any;
}

void look_for_swaying_heads(const struct scene *s, struct found *found) { by_the_video(s, found, compare_sways, "as both feet never stand still there, the dancer's and hers"); }
