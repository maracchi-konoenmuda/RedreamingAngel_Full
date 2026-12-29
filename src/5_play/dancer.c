/* dancer.c: takes a dancer's pose from her dance, from the clip in which she stands or from being driven, and keeps up what swings on her.
 * In:     her files; the moment, or what she is asked for and how much time passes
 * Out:    her pose
 * Test:   tests/5_play/test_swing.c */
#include "dancer.h"
#include <stdlib.h>

const double COMES_TO_STAND = 0.35;                    /* as long as in the earlier viewer */
static const double SAME_STEP = 1e-6;                  /* of a step; a moment this little after one belongs to it, whichever picture rate has led there */
static const double SETTLES = 10;                      /* s, as in the earlier viewer: whatever was before, all has come to hang by then as it always does while she stands */
static const int64_t MANY_STEPS = 100;                  /* for fewer it does not pay to wake another core: a picture brings one to three */
static const int64_t GOES_BACK = 12;                   /* steps, a tenth of a second: so little the sound card's clock may waver; whatever goes back further is another moment */

enum { CLIPS_OF_MOMENT = 2 };                          /* the dance, and the one in which she stands */

bool dressed_make_room(struct dressed *d)
{
    d->hangs = calloc(1, swing_state_size(&d->character));
    return pose_create(&d->character, &d->now) && pose_create(&d->character, &d->other) && pose_create(&d->character, &d->after) && d->hangs;
}
void dressed_free_room(struct dressed *d)
{
    pose_free(&d->now);
    pose_free(&d->other);
    pose_free(&d->after);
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
static void take_pose(struct dressed *d, const struct when *when, struct pose *pose)
{
    const struct character *her = &d->character;
    float stands = stands_by(when);
    if (stands < 1) pose_take(her, &d->dance.clip, when->danced, pose);
    if (stands > 0) pose_take(her, her->stands, when->stood, stands < 1 ? &d->other : pose);
    if (stands > 0 && stands < 1) pose_mix(her, pose, &d->other, stands);
}

/* What the dance keys goes by that; what it leaves still swings in it too. */
static void clips_at(const struct dressed *d, const struct when *when, struct in_clip in[CLIPS_OF_MOMENT])
{
    in[0] = (struct in_clip){ &d->dance.clip, 1 };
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
    take_pose(d, when, &d->now);
    pose_place(&d->character, mark, &d->now);
    swing_begin(&d->character, mark, &d->now, step, d->hangs);
}

bool dancer_far_from(const struct dancer *d, const struct when *when)
{
    int64_t left = step_after(when->stood) - d->in[OUTFIT_DEFAULT].hangs->step;
    return !d->driven.is_on && (!d->swings || left > MANY_STEPS || left < -GOES_BACK);
}

/* Up to the first step after the moment. Where there is nothing to go on from, as after a jump, it is worked out from so long before that it no longer matters
 * how it began. Whoever goes to another moment lets go of her first; where a section is repeated the song goes back by itself. So it goes by the moment alone, as the rest of her does. */
static void keep_up(struct dancer *d, const struct when *when, struct spot mark)
{
    int64_t last = step_after(when->stood), first = last - (int64_t)(SETTLES / SWING_STEP);
    int i;
#pragma omp parallel for num_threads(OUTFITS_WORN) if (dancer_far_from(d, when))
    for (i = 0; i < OUTFITS_WORN; i++) {
        struct dressed *in = &d->in[i];
        if (!in->is_there) continue;
        struct when at = at_step(when, first);
        if (!d->swings || in->hangs->step < first || in->hangs->step > last + GOES_BACK) begin_swinging(in, &at, mark, first);
        while (in->hangs->step < last) {
            struct in_clip clips[CLIPS_OF_MOMENT];
            at = at_step(when, in->hangs->step + 1);
            clips_at(in, &at, clips);
            take_pose(in, &at, &in->now);
            pose_place(&in->character, mark, &in->now);
            swing_step(&in->character, clips, CLIPS_OF_MOMENT, mark, &in->now, in->hangs);
        }
    }
    d->swings = true;
}

/* ---- Driven ---- */

static void pose_driven(struct dressed *in, const struct driven *driven, const struct when *when)
{
    take_pose(in, when, &in->now);
    drive_pose(driven, &in->character, &in->now, &in->other);
}

static void drive_on(struct dancer *d, const struct when *when)    /* by a step */
{
    struct dressed *hers = worn(d);
    d->before = d->driven;
    take_pose(hers, when, &hers->now);
    drive_pass(&d->driven, &hers->character, SWING_STEP, &hers->now, &hers->other);
    for (int i = 0; i < OUTFITS_WORN; i++) {    /* in all of them, so that nothing begins to swing as she changes */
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

static float share_of_drive(const struct dancer *d) { return share_of_step(d->driven_for, d->steps); }

float dancer_dances_by(const struct dancer *d, const struct when *when)
{
    const float left = d->driven.is_on ? mix(drive_in_dance(&d->before), drive_in_dance(&d->driven), share_of_drive(d)) : 1;
    return left * (1 - stands_by(when));
}

static void drive(struct dancer *d, const struct when *when, double seconds)
{
    d->driven_for += fmin(seconds, LONGEST_STEP);
    for (int64_t last = step_after(d->driven_for); d->steps < last;) drive_on(d, when);
    d->shown = drive_between(&d->before, &d->driven, share_of_drive(d));
}

void dancer_ask(struct dancer *d, const struct when *when, struct spot mark, struct asked asked)
{
    struct dressed *hers = worn(d);
    if (!d->driven.is_on) {
        if (!asked.goes || !drive_can(&hers->character)) return;
        keep_up(d, when, mark);
        for (int i = 0; i < OUTFITS_WORN && !d->swings; i++) if (d->in[i].is_there) begin_swinging(&d->in[i], when, mark, 0);
        d->swings = true;
        take_pose(hers, when, &hers->now);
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
        take_pose(hers, when, &hers->after);
        drive_clips_pose(&d->driven, &hers->character, &hers->after, &hers->other);
        take_pose(hers, when, &hers->now);
        drive_clips_pose(&d->before, &hers->character, &hers->now, &hers->other);
        drive_pose_between(&d->shown, &hers->character, share_of_drive(d), &hers->now, &hers->after);
        swing_show(&hers->character, hers->hangs, share_of_drive(d), d->shown.spot, &hers->now);
        return &hers->now;
    }
    keep_up(d, when, mark);    /* the moment may be another since time passed last */
    take_pose(hers, when, &hers->now);
    if (d->swings) swing_show(&hers->character, hers->hangs, share_of_step(when->stood, hers->hangs->step), mark, &hers->now);
    else pose_place(&hers->character, mark, &hers->now);
    return &hers->now;
}
