/* drive.c: goes from state to state as the game does, mixes their clips, and takes her over the stage by them.
 * In:     her states and the moves between them; what she is asked for; how much time passes
 * Out:    her pose, on the stage
 * Test:   tests/5_play/test_drive.c */
#include "drive.h"

static const double MOST_AT_ONCE = 0.1;       /* s; after a halt she goes on from where she is, without a leap */
static const double STEP = 0.9;               /* frames; some moves lead away in one single frame, so none may be left out */
static const double SAME_FRAME = 1e-3;        /* of a frame; a moment this little before one belongs to it */
static const float LEAVES_DANCE = 0.35f;      /* s, in which she goes over from the dance; as long as she takes to stand after it */
static const float TURN_WALKING = 4.2f, TURN_RUNNING = 6.3f;    /* radians a second, 240 and 360 degrees: faster, her hips leap from foot to foot. The game's own are not known */
static const float TURN_EASES = 12;           /* a second: the last 20 and 30 degrees go slower and slower */
static const float TURN_BEGINS = 0.1f;        /* s, in which she comes to turn as fast as that */

enum { AS_IN_DANCE = -1 };                    /* instead of a state: the pose that the dance left her in */

bool drive_can(const struct character *her) { return her->rest.state_count > 0; }

static const struct file_state *state_of(const struct character *her, const struct layer *l) { return her->rest.states[l->state]; }
static const struct clip *clip_of(const struct character *her, const struct layer *l) { return &her->clips[state_of(her, l)->clip]; }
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

void drive_begin(struct driven *d, const struct character *her, struct spot mark, double stands, const struct pose *now, struct pose *other)
{
    *d = (struct driven){ .is_on = true };
    int idle = 0;
    while (her->rest.states[idle]->kind != STATE_STANDS) idle++;
    struct layer standing = { idle, 0, 0, stands >= 0 ? 0 : LEAVES_DANCE };
    const struct clip *clip = clip_of(her, &standing);
    if (stands >= 0) standing.at = fmod(stands, clip->length);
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
}

/* What is left of the turn that her clip makes by itself. */
static float still_turns(const struct character *her, const struct layer *l)
{
    const struct clip *clip = clip_of(her, l);
    return clip->goes_round ? 0 : short_way(clip_went(clip, clip->length).turn - clip_went(clip, l->at).turn);
}

static float to_turn(const struct driven *d, const struct character *her)
{
    return short_way(d->asked.way - d->spot.turn - still_turns(her, &d->layers[d->count - 1]));
}

static uint32_t asks(const struct driven *d, const struct character *her)
{
    const struct file_steps *steps = her->rest.steps;
    if (!d->asked.goes) return ASKS_NOTHING;
    float turn = to_turn(d, her);
    if (d->asked.pace == PACE_WALK) {
        bool stands = state_of(her, &d->layers[d->count - 1])->kind == STATE_STANDS;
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
    const struct layer *now = &d->layers[d->count - 1];
    uint32_t asked = asks(d, her), frame = frame_of(her, now);
    for (uint32_t i = 0; i < her->rest.move_count; i++) {
        const struct file_move *m = &her->rest.moves[i];
        if (m->from != (uint32_t)now->state || frame < m->first || frame > m->last || !(m->asked & asked)) continue;
        struct layer next = { (int)m->to, m->begins + m->begins_by * now->at, 0, m->fades };
        const struct clip *clip = clip_of(her, &next);
        next.at = clip->goes_round ? fmod(fmod(next.at, clip->length) + clip->length, clip->length) : fmin(fmax(next.at, 0), clip->length);
        if (d->layers[0].state == AS_IN_DANCE && d->layers[1].fades > 0) next.fades = fmaxf(next.fades, LEAVES_DANCE);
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
    uint32_t kind = state_of(her, &d->layers[d->count - 1])->kind;
    if (!d->asked.goes || kind == STATE_STANDS || kind == STATE_STOPS || (d->feet[LEFT].held && d->feet[RIGHT].held)) return 0;
    return fminf(fmaxf(to_turn(d, her) * fminf(TURN_EASES, 1 / seconds), -most), most);
}

/* On the foot that stands. */
static void steer(struct driven *d, const struct character *her, float seconds)
{
    float most = state_of(her, &d->layers[d->count - 1])->pace == PACE_WALK ? TURN_WALKING : TURN_RUNNING, change = most * seconds / TURN_BEGINS;
    d->turns += fminf(fmaxf(turn_wanted(d, her, most, seconds) - d->turns, -change), change);
    const struct foot *on = d->feet[LEFT].held ? &d->feet[LEFT] : d->feet[RIGHT].held ? &d->feet[RIGHT] : NULL;
    struct spot round = { on ? on->x : d->spot.x, on ? on->z : d->spot.z, 0 };
    struct spot from_there = spot_seen_from(round, d->spot);
    round.turn = d->turns * seconds;
    d->spot = combine_spots(round, from_there);
}

static void mix_layers(const struct driven *d, const struct character *her, struct pose *now, struct pose *other)
{
    for (int i = 0; i < d->count; i++) {
        const struct layer *l = &d->layers[i];
        struct pose *into = i ? other : now;
        if (l->state == AS_IN_DANCE) { take_way_off(her, d->was, into); continue; }    /* it is there already */
        pose_take(her, clip_of(her, l), l->at, into);
        take_way_off(her, clip_went(clip_of(her, l), l->at), into);
        if (i) pose_mix(her, now, other, share_of(l));
    }
    pose_place(her, d->spot, now);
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
    seconds = fmin(seconds, MOST_AT_ONCE);
    int steps = (int)ceil(seconds * clip_of(her, &d->layers[d->count - 1])->rate / STEP);
    for (int i = 0; i < steps; i++) step(d, her, seconds / steps);

    struct footing footing = { 0 };
    for (int i = 0; i < d->count; i++) {
        const struct layer *l = &d->layers[i];
        uint32_t feet = l->state == AS_IN_DANCE ? 0 : rest_feet(state_of(her, l))[frame_of(her, l)];
        for (int foot = 0; foot < FEET; foot++) {
            footing.lands[foot] = feet >> foot & 1;
            footing.stands[foot] = mix(footing.stands[foot], footing.lands[foot] ? 1.0f : 0.0f, share_of(l));
        }
    }
    mix_layers(d, her, now, other);
    feet_pass(d->feet, her, now, &footing, (float)seconds);
}

void drive_pose(const struct driven *d, const struct character *her, struct pose *now, struct pose *other)
{
    mix_layers(d, her, now, other);
    feet_bend_legs(d->feet, her, d->spot, now);
}

const char *drive_does(const struct driven *d, const struct character *her)
{
    static const char *const GOES[PACES] = { "walks", "runs", "sprints" };
    const struct file_state *state = state_of(her, &d->layers[d->count - 1]);
    switch (state->kind) {
    case STATE_STANDS: return "stands";
    case STATE_STOPS: return "stops";
    case STATE_TURNS_BACK: case STATE_TURNS_ON_SPOT: return "turns";
    default: return GOES[state->pace];
    }
}
