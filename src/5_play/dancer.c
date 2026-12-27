/* dancer.c: takes a dancer's pose from her dance, from the clip in which she stands or from being driven, and keeps up what swings on her.
 * In:     her files; the moment, or what she is asked for and how much time passes
 * Out:    her pose
 * Test:   tests/5_play/test_swing.c */
#include "dancer.h"
#include <stdlib.h>

const double COMES_TO_STAND = 0.35;                    /* as long as in the earlier viewer */
static const double SAME_STEP = 1e-6;                  /* of a step; a moment this little after one belongs to it, whichever picture rate has led there */
enum { STEPS_TO_SETTLE = 1250 };                       /* 10 s, as in the earlier viewer: whatever was before, all has come to hang by then as it always does while she stands */

enum { CLIPS_OF_MOMENT = 2 };                          /* the dance, and the one in which she stands */

bool dressed_make_room(struct dressed *d)
{
    d->hangs = calloc(1, swing_state_size(&d->character));
    return pose_create(&d->character, &d->now) && pose_create(&d->character, &d->other) && d->hangs;
}
void dressed_free_room(struct dressed *d)
{
    pose_free(&d->now);
    pose_free(&d->other);
    free(d->hangs);
    d->hangs = NULL;
}

static struct dressed *worn(struct dancer *d) { return &d->in[d->wears]; }

/* ---- By the moment alone ---- */

static float stands_by(const struct when *when)        /* the share of standing; softly at both ends */
{
    if (when->only_stands || when->stood >= COMES_TO_STAND) return 1;
    float share = (float)fmax(when->stood / COMES_TO_STAND, 0);
    return share * share * (3 - 2 * share);
}

/* Not placed yet: as seen from her mark. Before the first frame of her dance she waits in it. */
static void take_pose(struct dressed *d, const struct when *when)
{
    const struct character *her = &d->character;
    float stands = stands_by(when);
    if (stands < 1) pose_take(her, &d->dance.clip, when->danced, &d->now);
    if (stands > 0) pose_take(her, her->stands, when->stood, stands < 1 ? &d->other : &d->now);
    if (stands > 0 && stands < 1) pose_mix(her, &d->now, &d->other, stands);
}

/* Nothing swings in the dance itself yet. */
static void clips_at(const struct dressed *d, const struct when *when, struct in_clip in[CLIPS_OF_MOMENT])
{
    in[0] = (struct in_clip){ NULL, 1 };
    in[1] = (struct in_clip){ d->character.stands, stands_by(when) };
}

static struct when at_step(const struct when *when, int64_t step)
{
    double stood = (double)step * SWING_STEP;
    return (struct when){ when->danced + stood - when->stood, stood, when->only_stands };
}

static int64_t step_after(double seconds) { return (int64_t)ceil(seconds / SWING_STEP - SAME_STEP); }
static float share_of_step(double seconds, int64_t last) { return (float)fmin(fmax(seconds / SWING_STEP - (double)(last - 1), 0), 1); }

static void begin_swinging(struct dressed *d, const struct when *when, struct spot mark, int64_t step)
{
    take_pose(d, when);
    pose_place(&d->character, mark, &d->now);
    swing_begin(&d->character, mark, &d->now, step, d->hangs);
}

/* Up to the first step after the moment. Where there is nothing to go on from, as after a jump, it is worked out from so long before that it no longer matters
 * how it began, or from the end of the dance. Whoever goes to another moment lets go of her first. So it goes by the moment alone, as the rest of her does. */
static void keep_up(struct dancer *d, const struct when *when, struct spot mark)
{
    if (!when->only_stands && when->stood <= 0) { d->swings = false; return; }
    int64_t last = step_after(when->stood), first = last - STEPS_TO_SETTLE;
    if (!when->only_stands && first < 0) first = 0;
    for (int i = 0; i < OUTFITS; i++) {
        struct dressed *in = &d->in[i];
        if (!in->is_there) continue;
        struct when at = at_step(when, first);
        if (!d->swings || in->hangs->step < first) begin_swinging(in, &at, mark, first);
        while (in->hangs->step < last) {
            struct in_clip clips[CLIPS_OF_MOMENT];
            at = at_step(when, in->hangs->step + 1);
            clips_at(in, &at, clips);
            take_pose(in, &at);
            pose_place(&in->character, mark, &in->now);
            swing_step(&in->character, clips, CLIPS_OF_MOMENT, mark, &in->now, in->hangs);
        }
    }
    d->swings = true;
}

/* ---- Driven ---- */

static void pose_driven(struct dressed *in, const struct driven *driven, const struct when *when)
{
    take_pose(in, when);
    drive_pose(driven, &in->character, &in->now, &in->other);
}

static void drive_on(struct dancer *d, const struct when *when)    /* by a step */
{
    struct dressed *hers = worn(d);
    d->before = d->driven;
    take_pose(hers, when);
    drive_pass(&d->driven, &hers->character, SWING_STEP, &hers->now, &hers->other);
    for (int i = 0; i < OUTFITS; i++) {    /* in both, so that nothing begins to swing as she changes */
        struct dressed *in = &d->in[i];
        if (!in->is_there) continue;
        struct in_clip clips[MOST_LAYERS + CLIPS_OF_MOMENT];
        clips_at(in, when, clips);
        int count = drive_clips(&d->driven, &in->character, clips, CLIPS_OF_MOMENT);
        pose_driven(in, &d->driven, when);
        swing_step(&in->character, clips, count, d->driven.spot, &in->now, in->hangs);
    }
    d->steps++;
}

static void drive(struct dancer *d, const struct when *when, double seconds)
{
    struct dressed *hers = worn(d);
    d->driven_for += fmin(seconds, LONGEST_STEP);
    for (int64_t last = step_after(d->driven_for); d->steps < last;) drive_on(d, when);
    d->shown = d->before;
    take_pose(hers, when);
    drive_pass(&d->shown, &hers->character, share_of_step(d->driven_for, d->steps) * SWING_STEP, &hers->now, &hers->other);
}

void dancer_ask(struct dancer *d, const struct when *when, struct spot mark, struct asked asked)
{
    struct dressed *hers = worn(d);
    if (!d->driven.is_on) {
        if (!asked.goes || !drive_can(&hers->character)) return;
        keep_up(d, when, mark);
        for (int i = 0; i < OUTFITS && !d->swings; i++) if (d->in[i].is_there) begin_swinging(&d->in[i], when, mark, 0);
        d->swings = true;
        take_pose(hers, when);
        drive_begin(&d->driven, &hers->character, mark, when->only_stands ? 0 : (float)COMES_TO_STAND, when->stood, &hers->now, &hers->other);
        d->before = d->shown = d->driven;
        d->driven_for = 0;
        d->steps = 0;
    }
    d->driven.asked = asked;
}

void dancer_let_go(struct dancer *d) { d->driven.is_on = d->swings = false; }

void dancer_go_on(struct dancer *d, const struct when *when, struct spot mark, double seconds)
{
    if (d->driven.is_on) drive(d, when, seconds);
    else keep_up(d, when, mark);
}

const struct pose *dancer_pose(struct dancer *d, const struct when *when, struct spot mark)
{
    struct dressed *hers = worn(d);
    if (d->driven.is_on) {
        pose_driven(hers, &d->shown, when);
        swing_show(&hers->character, hers->hangs, share_of_step(d->driven_for, d->steps), d->shown.spot, &hers->now);
        return &hers->now;
    }
    keep_up(d, when, mark);    /* the moment may be another since time passed last */
    take_pose(hers, when);
    if (d->swings) swing_show(&hers->character, hers->hangs, share_of_step(when->stood, hers->hangs->step), mark, &hers->now);
    else pose_place(&hers->character, mark, &hers->now);
    return &hers->now;
}
