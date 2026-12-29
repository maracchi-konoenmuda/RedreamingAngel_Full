/* drive.c: goes from state to state as the game does, mixes their clips, and takes her over the stage by them.
 * In:     her states and the moves between them; what she is asked for; how much time passes
 * Out:    her pose, on the stage
 * Test:   tests/5_play/test_drive.c */
#include "drive.h"

const double LONGEST_STEP = 0.1;
static const double STEP = 0.9;               /* frames; some moves lead away in one single frame, so none may be left out */
static const double SAME_FRAME = 1e-3;        /* of a frame; a moment this little before one belongs to it */
static const float TURN_WALKING = 4.2f, TURN_RUNNING = 6.3f;    /* radians a second, 240 and 360 degrees: faster, her hips leap from foot to foot. The game's own are not known */
static const float TURN_EASES = 12;           /* a second: the last 20 and 30 degrees go slower and slower */
static const float TURN_BEGINS = 0.1f;        /* s, in which she comes to turn as fast as that */
static const float CHANGES_FEET = 0.04f;      /* s; so softly she goes on round the other foot, and her hips do not leap */

enum { AS_IN_DANCE = -1 };                    /* instead of a state: the pose that the dance left her in */

static const uint32_t FOOT_BITS[FEET] = { [LEFT] = FOOT_LEFT, [RIGHT] = FOOT_RIGHT };

bool drive_can(const struct character *her) { return her->rest.state_count > 0; }

static const struct file_state *state_of(const struct character *her, const struct layer *l) { return her->rest.states[l->state]; }
static const struct clip *clip_of(const struct character *her, const struct layer *l) { return &her->clips[state_of(her, l)->clip]; }
static const struct layer *last_layer(const struct driven *d) { return &d->layers[d->count - 1]; }
static float share_of(const struct layer *l) { return l->fades > 0 ? fminf(l->since / l->fades, 1) : 1; }

static uint32_t frame_of(const struct character *her, const struct layer *l)
{
    uint32_t last = state_of(her, l)->frames - 1, frame = (uint32_t)(l->at * clip_of(her, l)->rate + SAME_FRAME);
    return frame < last ? frame : last;
}

/* Back to where the clip began. */
static void take_way_off(const struct character *her, struct spot went, struct pose *pose)
{
    struct placement *hips = &pose->placed[pose_hips(her)];
    struct spot at = spot_seen_from(went, (struct spot){ hips->position.x, hips->position.z, 0 });
    hips->position.x = at.x; hips->position.z = at.z;
    hips->turn = combine_turns(turn_round_up(-went.turn), hips->turn);
}

void drive_begin(struct driven *d, const struct character *her, struct spot mark, float leaves_dance, double stood, struct pose *now, struct pose *other)
{
    *d = (struct driven){ .is_on = true, .leaves_dance = leaves_dance };
    int idle = 0;
    while (her->rest.states[idle]->kind != STATE_STANDS) idle++;
    struct layer standing = { idle, 0, 0, leaves_dance };
    const struct clip *clip = clip_of(her, &standing);
    if (!(leaves_dance > 0)) standing.at = fmod(stood, clip->length);
    else {    /* where she would have to stand for her hips to be where they are, and to face as they do */
        uint32_t hips = pose_hips(her);
        pose_take(her, clip, 0, other);
        const struct placement *in_dance = &now->placed[hips], *in_standing = &other->placed[hips];
        d->was.turn = short_way(turned_by(combine_turns(in_dance->turn, turn_back(in_standing->turn))));
        struct spot from_there = combine_spots(d->was, (struct spot){ in_standing->position.x, in_standing->position.z, 0 });
        d->was.x = in_dance->position.x - from_there.x;
        d->was.z = in_dance->position.z - from_there.z;
    }
    d->spot = combine_spots(mark, d->was);
    d->layers[d->count++] = (struct layer){ AS_IN_DANCE };    /* always the first, and below another */
    d->layers[d->count++] = standing;
    drive_pass(d, her, 0, now, other);    /* so that her feet are somewhere from the beginning */
}

/* What is left of the turn that her clip makes by itself. */
static float still_turns(const struct character *her, const struct layer *l)
{
    const struct clip *clip = clip_of(her, l);
    return clip->goes_round ? 0 : short_way(clip_went(clip, clip->length).turn - clip_went(clip, l->at).turn);
}

static float to_turn(const struct driven *d, const struct character *her)
{
    return short_way(d->asked.way - d->spot.turn - still_turns(her, last_layer(d)));
}

static uint32_t what_is_asked(const struct driven *d, const struct character *her)
{
    const struct file_steps *steps = her->rest.steps;
    if (!d->asked.goes) return ASKS_NOTHING;
    float turn = to_turn(d, her);
    if (d->asked.pace == PACE_WALK) {
        bool stands = state_of(her, last_layer(d))->kind == STATE_STANDS;
        return !stands || fabsf(turn) <= steps->turns_on_spot ? ASKS_WALK : turn < 0 ? ASKS_LEFT : ASKS_RIGHT;
    }
    return fabsf(turn) > steps->turns_back ? ASKS_BACK : d->asked.pace == PACE_SPRINT ? ASKS_SPRINT : ASKS_RUN;
}

static void drop_layers(struct driven *d, int first)    /* those before it */
{
    for (int i = first; i < d->count; i++) d->layers[i - first] = d->layers[i];
    d->count -= first;
}

static void add_layer(struct driven *d, struct layer layer)
{
    if (d->count == MOST_LAYERS) drop_layers(d, 1);
    d->layers[d->count++] = layer;
}

/* Of the moves that fit, the first counts. */
static void take_move(struct driven *d, const struct character *her)
{
    const struct layer *now = last_layer(d);
    uint32_t what = what_is_asked(d, her), frame = frame_of(her, now);
    for (uint32_t i = 0; i < her->rest.move_count; i++) {
        const struct file_move *m = &her->rest.moves[i];
        if (m->from != (uint32_t)now->state || frame < m->first || frame > m->last || !(m->asked & what)) continue;
        struct layer next = { (int)m->to, m->begins + m->begins_by * now->at, 0, m->fades };
        const struct clip *clip = clip_of(her, &next);
        next.at = clip->goes_round ? fmod(fmod(next.at, clip->length) + clip->length, clip->length) : fmin(fmax(next.at, 0), clip->length);
        if (d->layers[0].state == AS_IN_DANCE) next.fades = fmaxf(next.fades, d->leaves_dance);
        add_layer(d, next);
        return;
    }
}

/* Plays a clip on, and gives back how far that takes her from where she was in it. */
static struct spot play(const struct character *her, struct layer *l, double seconds)
{
    l->since += (float)seconds;
    if (l->state == AS_IN_DANCE) return (struct spot){ 0 };
    const struct clip *clip = clip_of(her, l);
    struct spot before = clip_went(clip, l->at);
    l->at += seconds;
    if (!clip->goes_round) l->at = fmin(l->at, clip->length);
    if (l->at < clip->length || !clip->goes_round) return spot_seen_from(before, clip_went(clip, l->at));
    struct spot to_its_end = spot_seen_from(before, clip_went(clip, clip->length));
    l->at = fmod(l->at, clip->length);
    return combine_spots(to_its_end, clip_went(clip, l->at));
}

static void drop_covered(struct driven *d)
{
    int first = d->count - 1;
    while (first > 0 && share_of(&d->layers[first]) < 1) first--;
    drop_layers(d, first);
}

/* How fast she has to turn to where she is asked to go. While both feet stand she waits with it, as one of them would have to slide. */
static float turn_wanted(const struct driven *d, const struct character *her, float most, float seconds)
{
    uint32_t kind = state_of(her, last_layer(d))->kind;
    if (!d->asked.goes || kind == STATE_STANDS || kind == STATE_STOPS || (d->feet[LEFT].planted && d->feet[RIGHT].planted)) return 0;
    return fminf(fmaxf(to_turn(d, her) * fminf(TURN_EASES, 1 / seconds), -most), most);
}

/* Round the planted foot. */
static void steer(struct driven *d, const struct character *her, float seconds)
{
    float most = state_of(her, last_layer(d))->pace == PACE_WALK ? TURN_WALKING : TURN_RUNNING, change = most * seconds / TURN_BEGINS;
    d->turn_speed += fminf(fmaxf(turn_wanted(d, her, most, seconds) - d->turn_speed, -change), change);
    float turn = d->turn_speed * seconds, softly = fminf(seconds / CHANGES_FEET, 1);
    const struct foot *on = d->feet[LEFT].planted ? &d->feet[LEFT] : d->feet[RIGHT].planted ? &d->feet[RIGHT] : NULL;
    struct spot round = { on ? on->at.x : d->spot.x, on ? on->at.z : d->spot.z, 0 }, from_there = spot_seen_from(round, d->spot);
    round.turn = turn;
    struct spot to = combine_spots(round, from_there);
    d->round_x += ((to.x - d->spot.x) / seconds - d->round_x) * softly;
    d->round_z += ((to.z - d->spot.z) / seconds - d->round_z) * softly;
    d->spot = (struct spot){ d->spot.x + d->round_x * seconds, d->spot.z + d->round_z * seconds, short_way(d->spot.turn + turn) };
}

/* In the dance both feet count as standing: nobody has written down there which do, and feet_pass sees which are down. */
static void look_at_feet(const struct character *her, const struct layer *l, float share, const struct pose *pose, struct footing *footing)
{
    uint32_t feet = l->state == AS_IN_DANCE ? FOOT_LEFT | FOOT_RIGHT : rest_feet(state_of(her, l))[frame_of(her, l)];
    for (int foot = 0; foot < FEET; foot++) {
        footing->lands[foot] = feet & FOOT_BITS[foot];
        footing->stands[foot] = mix(footing->stands[foot], footing->lands[foot] ? 1.0f : 0.0f, share);
        footing->high[foot] = mix(footing->high[foot], feet_ball(her, pose, foot).y, share);
    }
}

/* footing: what the clips say of her feet; or NULL, if nobody asks. */
static void mix_layers(const struct driven *d, const struct character *her, struct pose *now, struct pose *other, struct footing *footing)
{
    for (int i = 0; i < d->count; i++) {
        const struct layer *l = &d->layers[i];
        struct pose *into = i ? other : now;
        float share = i ? share_of(l) : 1;
        if (l->state == AS_IN_DANCE) take_way_off(her, d->was, into);    /* the pose is there already */
        else {
            pose_take(her, clip_of(her, l), l->at, into);
            take_way_off(her, clip_went(clip_of(her, l), l->at), into);
        }
        if (footing) { pose_place(her, d->spot, into); look_at_feet(her, l, share, into, footing); }
        if (i) pose_mix(her, now, other, share);
    }
}

static void step(struct driven *d, const struct character *her, double seconds)
{
    struct spot goes = { 0 };
    for (int i = 0; i < d->count; i++) {
        struct spot by = play(her, &d->layers[i], seconds);
        float share = share_of(&d->layers[i]);
        goes = i ? (struct spot){ mix(goes.x, by.x, share), mix(goes.z, by.z, share), mix(goes.turn, by.turn, share) } : by;
    }
    d->spot = combine_spots(d->spot, goes);
    steer(d, her, (float)seconds);
    take_move(d, her);
    drop_covered(d);
}

void drive_pass(struct driven *d, const struct character *her, double seconds, struct pose *now, struct pose *other)
{
    int steps = (int)ceil(seconds * clip_of(her, last_layer(d))->rate / STEP);
    for (int i = 0; i < steps; i++) step(d, her, seconds / steps);

    struct footing footing = { 0 };
    mix_layers(d, her, now, other, &footing);
    pose_place(her, d->spot, now);
    feet_pass(d->feet, her, now, &footing, (float)seconds);
}

void drive_pose(const struct driven *d, const struct character *her, struct pose *now, struct pose *other)
{
    drive_clips_pose(d, her, now, other);
    pose_place(her, d->spot, now);
    feet_bend_legs(d->feet, her, d->spot, now);
}

void drive_clips_pose(const struct driven *d, const struct character *her, struct pose *now, struct pose *other) { mix_layers(d, her, now, other, NULL); }

struct driven drive_between(const struct driven *before, const struct driven *after, float share)
{
    struct driven between = *after;
    between.spot = (struct spot){ mix(before->spot.x, after->spot.x, share), mix(before->spot.z, after->spot.z, share), before->spot.turn + short_way(after->spot.turn - before->spot.turn) * share };
    feet_between(before->feet, after->feet, share, between.feet);
    return between;
}

void drive_pose_between(const struct driven *between, const struct character *her, float share, struct pose *now, const struct pose *after)
{
    pose_mix(her, now, after, share);
    pose_place(her, between->spot, now);
    feet_bend_legs(between->feet, her, between->spot, now);
}

int drive_clips(const struct driven *d, const struct character *her, struct in_clip in[], int count)
{
    for (int i = 0; i < d->count; i++) {
        const struct layer *l = &d->layers[i];
        if (l->state != AS_IN_DANCE) in[count++] = (struct in_clip){ clip_of(her, l), i ? share_of(l) : 1 };
    }
    return count;
}

float drive_in_dance(const struct driven *d)
{
    float left = d->layers[0].state == AS_IN_DANCE ? 1.0f : 0.0f;
    for (int i = 1; i < d->count; i++) left *= 1 - share_of(&d->layers[i]);
    return left;
}

const char *drive_does(const struct driven *d, const struct character *her)
{
    static const char *const GOES[PACES] = { "walks", "runs", "sprints" };
    const struct file_state *state = state_of(her, last_layer(d));
    switch (state->kind) {
    case STATE_STANDS: return "stands";
    case STATE_STOPS: return "stops";
    case STATE_TURNS_BACK: case STATE_TURNS_ON_SPOT: return "turns";
    default: return GOES[state->pace];
    }
}
