/* by_video.c: the checks that hold a dancer against her dancer in the rehearsal video: missing steps, feet that slide, heads that sway.
 * In:     the scene
 * Out:    what each found, and what it could not look at
 * Test:   tests/6_check/test_check.c */
#include "checks.h"
#include "even.h"
#include "limits.h"
#include "memory.h"
#include <float.h>
#include <math.h>
#include <stdlib.h>

/* Which stretches are held against each other at all. But for NEARLY_ALL these numbers were carried over with the limits, which were
 * tried with them on the whole dance. */

static const double GOES = 0.35;            /* m/s; slower than that a foot that stands may roll and turn */
static const double SHORTEST_STEP = 0.15;   /* m; a foot that goes less far has not stepped */
static const double ALONG = 0.004;          /* m; a sole so little over the floor goes along it */
static const double SPEED_EVENED = 1.5;     /* frames; so little that a step of a tenth of a second is still one */
static const double DRAWN_IN = 0.02;        /* m; if the dancer's ankle rises less in a step, they draw that foot in along the floor, and so may she */

/* m/s, in the picture: a dancer's foot is planted once it is slower than the first, until it is faster than the second. There are two, as one whose
 * speed shakes about a single number would stand and go by turns. */
static const double STANDS_BELOW = 0.26, STANDS_UNTIL = 0.48;
enum { SHORTEST_STAND = FRAMES_A_SECOND / 10 };    /* frames; a foot that turns round in the air is slow for less */
static const double NEAR_FLOOR = 0.03;      /* m; a sole below this is as good as on the floor, for the clothes and shoes of the two outfits differ */
static const double NEARLY_ALL = 0.9;       /* of a slide; the moment that is told is the shortest that holds so much of it, for a planted foot may drift a little before and after */

static const double ON_FLOOR = 0.01, KEEPS_STILL = 0.2;    /* m, and m/s: both feet are planted if their soles are lower, as low as a sole may be deep, and their balls slower than they may roll */
static const double SHORTEST_STILL = 0.4;   /* s; in less nobody sways to and fro */
static const double SWAY_EVENED = 3;        /* frames; what shakes faster than that is no sway */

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

/* How far something gets about on the floor: across the smallest upright rectangle round all its spots. */
struct spread { double low_x, high_x, low_z, high_z; };
static const struct spread NOWHERE = { DBL_MAX, -DBL_MAX, DBL_MAX, -DBL_MAX };
static double spread_to(struct spread *s, double x, double z)
{
    s->low_x = fmin(s->low_x, x);
    s->high_x = fmax(s->high_x, x);
    s->low_z = fmin(s->low_z, z);
    s->high_z = fmax(s->high_z, z);
    return hypot(s->high_x - s->low_x, s->high_z - s->low_z);
}
static double extent(const double *x, const double *z, int count)
{
    struct spread spread = NOWHERE;
    double far = 0;
    for (int i = 0; i < count; i++) far = spread_to(&spread, x[i], z[i]);
    return far;
}

/* ---- The stretches that go by a reading ---- */

/* One dancer in one of them, frame by frame; index 0 is the first frame of the stretch that she dances. */
struct stretch { const struct reading *reading; int first, count; double picture; bool *seen; };    /* picture: which one goes with frame 0 */

static double picture_at(const struct stretch *t, int i) { return t->picture + i; }
static double picture_of(const struct scene *s, const struct reading_text *of, int frame) { return (s->text->begins + (double)frame / FRAMES_A_SECOND - of->begins) * FRAMES_A_SECOND; }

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
    *t = (struct stretch){ r, first, last - first + 1, picture_of(s, of, first), room_for((size_t)last - first + 1, sizeof *t->seen) };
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

/* Whether the dancer's foot is planted, frame by frame. */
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

/* Holds one of them against her dancer in one stretch. If there was nothing to compare, it says so. */
typedef void (*compares)(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found);

static bool in_section(const struct scene *s, const struct stretch *t, int first, int after) { return t->first + first <= s->section.last && t->first + after > s->section.first; }
static void nothing_to_compare(const struct stretch *t, struct found *found, int outfit, const char *who, const char *why) { found_not(found, t->first, t->first + t->count - 1, outfit, who, why); }

/* Goes over all stretches that go by a reading, and says of all others that they do not. */
static void by_the_video(const struct scene *s, struct found *found, compares compare)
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
            double picture = picture_of(s, &s->text->readings[which], f);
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
            if (!m->soles[side]) { scene_not(s, found, outfit, who, NO_SHOE); continue; }
            found_looked(found, 0, m->frames - 1);
            look_at_steps(s, i, m, side, outfit, who, found);
        }
    }
}

/* ---- Feet that slide ---- */

/* Where her foot and the dancer's are on the floor, frame by frame, m. */
struct both_feet { double *x, *z, *theirs_x, *theirs_z; };

/* How much further hers gets about in so many frames. */
static double slides(const struct both_feet *b, int from, int count) { return extent(b->x + from, b->z + from, count) - extent(b->theirs_x + from, b->theirs_z + from, count); }

/* The shortest stretch in a run in which that much sliding is done. */
static struct run moment_of(const struct both_feet *b, struct run within, double much)
{
    struct run shortest = within;
    for (int from = within.first; from < within.after; from++) {
        struct spread hers = NOWHERE, theirs = NOWHERE;
        for (int f = from; f < within.after && f + 1 - from < shortest.after - shortest.first; f++)
            if (spread_to(&hers, b->x[f], b->z[f]) - spread_to(&theirs, b->theirs_x[f], b->theirs_z[f]) >= much) shortest = (struct run){ from, f + 1 };
    }
    return shortest;
}

/* Where the dancer's foot is planted in the picture and hers is on the floor or as good as, hers gets about no further than theirs. */
static void compare_foot(const struct stretch *t, const struct measured *m, int side, int outfit, const struct scene *s, const char *who, struct found *found)
{
    const struct foot_seen *foot = &t->reading->feet[side];
    const struct vector *ball = m->joints[joint_of(TOE, side)] + t->first;
    bool any = false, *both = room_for(t->count, sizeof *both);
    struct both_feet b = { room_for(t->count, sizeof *b.x), room_for(t->count, sizeof *b.z), room_for(t->count, sizeof *b.theirs_x), room_for(t->count, sizeof *b.theirs_z) };
    theirs_stands(t, side, both);
    for (int i = 0; i < t->count; i++) {
        both[i] = both[i] && t->seen[i] && m->soles[side][t->first + i] < NEAR_FLOOR;
        b.theirs_x[i] = at_picture(foot->x, t->reading->pictures, picture_at(t, i));
        b.theirs_z[i] = at_picture(foot->z, t->reading->pictures, picture_at(t, i));
        b.x[i] = ball[i].x;
        b.z[i] = ball[i].z;
    }
    for (struct run r = { 0 }; next_run(both, t->count, &r);) {
        if (r.after - r.first < SHORTEST_STAND) continue;
        struct run inner = { r.first + 1, r.after - 1 };    /* its first and last frame are of the step before and after */
        double more = fmax(slides(&b, inner.first, inner.after - inner.first), 0);
        struct run moment = more > FOOT_SLIDES.most ? moment_of(&b, inner, NEARLY_ALL * more) : inner;
        found_add(found, more, t->first + moment.first, t->first + moment.after - 1, outfit, who, "");
        any |= in_section(s, t, r.first, r.after);
    }
    if (!any) nothing_to_compare(t, found, outfit, who, "as that foot is never planted there, the dancer's and hers");
    free(both);
    free(b.x);
    free(b.z);
    free(b.theirs_x);
    free(b.theirs_z);
}

static void compare_slides(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
{
    for (int side = 0; side < SIDES; side++) {
        char who[WHO_ROOM];
        scene_whose(s, dancer, side, "foot", who);
        if (m->soles[side]) compare_foot(t, m, side, outfit, s, who, found);
        else nothing_to_compare(t, found, outfit, who, NO_SHOE);
    }
}

void look_for_sliding_feet(const struct scene *s, struct found *found) { by_the_video(s, found, compare_slides); }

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

static void compare_sways(const struct stretch *t, const struct measured *m, int outfit, const struct scene *s, int dancer, struct found *found)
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
            any |= in_section(s, t, from, after);
        }
    }
    free(still);
    free(hers);
    free(theirs);
    if (!any) nothing_to_compare(t, found, outfit, who, "as both feet are never planted there for long enough, the dancer's and hers");
}

void look_for_swaying_heads(const struct scene *s, struct found *found) { by_the_video(s, found, compare_sways); }
