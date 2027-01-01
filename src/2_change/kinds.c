/* kinds.c: the list of all kinds of change, and what they share.
 * In:     a word; a change that is being made
 * Out:    the kind; poses and directions that kinds go by
 * Test:   tests/2_change/test_change.c */
#include "kinds.h"
#include "memory.h"
#include "shoulder.h"
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

/* A new kind goes in here, and nowhere else. */
extern const struct kind KIND_BOUNCE, KIND_SOFT_KNEES, KIND_SURE_FEET, KIND_SOFT_HANDS, KIND_SOFT_ELBOWS, KIND_TIME, KIND_LATER, KIND_EARLIER, KIND_MOVING_HOLD, KIND_PLACE, KIND_TURN, KIND_SIZE, KIND_STEPS, KIND_ARC, KIND_CURVE, KIND_ROUND_ELBOWS, KIND_ROUND_KNEES, KIND_TAME, KIND_TSUME, KIND_MIRROR, KIND_TAKE, KIND_HAND, KIND_LIFE, KIND_STAND, KIND_STEP, KIND_PLANTED, KIND_FOOTWORK, KIND_BEND, KIND_PALM, KIND_HELD, KIND_LOOK, KIND_FINGERS, KIND_READ_FINGERS, KIND_MEET, KIND_POKE, KIND_THROUGH, KIND_ROLL, KIND_COUNTER, KIND_GLIDE, KIND_HOPS, KIND_DRAG, KIND_STEADY;
static const struct kind *const KINDS[] = { &KIND_BOUNCE, &KIND_SOFT_KNEES, &KIND_SURE_FEET, &KIND_SOFT_HANDS, &KIND_SOFT_ELBOWS, &KIND_TIME, &KIND_LATER, &KIND_EARLIER, &KIND_MOVING_HOLD, &KIND_PLACE, &KIND_TURN, &KIND_SIZE, &KIND_STEPS, &KIND_ARC, &KIND_CURVE, &KIND_ROUND_ELBOWS, &KIND_ROUND_KNEES, &KIND_TAME, &KIND_TSUME, &KIND_MIRROR, &KIND_TAKE, &KIND_HAND, &KIND_LIFE, &KIND_STAND, &KIND_STEP, &KIND_PLANTED, &KIND_FOOTWORK, &KIND_BEND, &KIND_PALM, &KIND_HELD, &KIND_LOOK, &KIND_FINGERS, &KIND_READ_FINGERS, &KIND_MEET, &KIND_POKE, &KIND_THROUGH, &KIND_ROLL, &KIND_COUNTER, &KIND_GLIDE, &KIND_HOPS, &KIND_DRAG, &KIND_STEADY };

const struct kind *kind_called(const char *word)
{
    for (int i = 0; i < _countof(KINDS); i++) if (!strcmp(word, KINDS[i]->word)) return KINDS[i];
    return NULL;
}
void kinds_name(char *to, size_t room)
{
    to[0] = 0;
    for (int i = 0; i < _countof(KINDS); i++) { if (i) strcat_s(to, room, ", "); strcat_s(to, room, KINDS[i]->word); }
}

bool change_asks(const struct change *c, enum changed_part part) { return c->line->parts >> part & 1; }

void change_tell(struct change *c, const char *format, ...)
{
    size_t has = strlen(c->told);
    va_list values;
    va_start(values, format);
    _vsnprintf_s(c->told + has, c->told_room - has, _TRUNCATE, format, values);
    va_end(values);
}

bool change_about(const struct change *c, int otherwise, int *frame, char *why)
{
    int about = c->line->about;
    *frame = about == ABOUT_KEY ? c->when.key : about == ABOUT_BEFORE ? c->when.before : about == NOT_SAID ? otherwise : about;
    return *frame != NO_FRAME || refuse(why, "about key and about before need a written move, in quotes; frames have no key pose.");
}

bool change_frame(const struct change *c, int frame, struct danced *one)
{
    const int of_all = frame - c->all_first;
    const bool is_there = of_all >= 0 && of_all < c->all->frames;
    if (c->looked && is_there) c->looked[of_all] = true;
    if (is_there) *one = danced_part(c->all, of_all, 1);
    else {                                           /* nothing is changed there */
        body_take(c->her, frame - c->sources[c->dancer].begins, 1, one);
        danced_follow(one, 0, 1);
    }
    return !is_there;
}
void change_pose_at(const struct change *c, int frame, struct posed *p)
{
    struct danced one;
    const bool is_own = change_frame(c, frame, &one);
    posed_of(p, &one, 0);
    if (is_own) danced_free(&one);
}

bool change_clip(const struct change *c, const char *name, struct body *there, char *why)
{
    *there = *c->sources[c->dancer].bodies[OUTFIT_DEFAULT];
    for (uint32_t i = 0; i < there->her->clip_count; i++) {
        const struct clip *clip = &there->her->clips[i];
        if (!clip->frames || !name_ends(clip->head->name, name)) continue;
        there->clip = clip;
        return true;
    }
    return refuse(why, "she has no clip whose name ends in \"%s\".", name);
}

const struct sole *change_soles(const struct change *c)
{
#pragma omp critical(soles_of_her)                   /* several cores may try lines on her at once */
    if (!c->soles[LEFT].points) soles_take(c->her, c->soles);
    return c->soles;
}

struct vec *change_ankles(struct change *c, int side)
{
    if (c->ankles[side]) return c->ankles[side];
    c->ankles[side] = room_for(c->count, sizeof(struct vec));
    for (int f = 0; f < c->count; f++) c->ankles[side][f] = danced_is_at(c->was, f, c->her->s.is[on_side(FOOT, side)]);
    return c->ankles[side];
}

static struct vec along_back(const struct posed *p) { return minus(p->at[p->s->is[NECK]], p->at[p->s->is[SPINE1]]); }
double change_arm_lifted(const struct posed *p, int side)
{
    struct vec arm = unit_vec(minus(p->at[p->s->is[on_side(FOREARM, side)]], p->at[p->s->is[on_side(UPPER_ARM, side)]]));
    return acos(limit(-inner(arm, unit_vec(along_back(p))), -1, 1)) * DEGREES;
}
void change_lift_shoulder(struct posed *p, int side, double lifted)
{
    int upper = p->s->is[on_side(UPPER_ARM, side)], girdle = p->s->is[on_side(CLAVICLE, side)];
    double by = shoulder_rises(change_arm_lifted(p, side)) - shoulder_rises(lifted);
    struct vec axis = across(minus(p->at[upper], p->at[girdle]), along_back(p));
    struct quat kept = p->round[upper];
    if (by == 0 || long_is(axis) == 0) return;
    body_turn(p, girdle, turn_of(times(unit_vec(axis), by / DEGREES)));
    p->turn[upper] = unit_quat(both(back(p->round[p->s->parent[upper]]), kept));    /* the arm itself goes on pointing where it did */
    posed_follow(p);
}

double change_reach(struct posed *p, int side, struct vec to)
{
    const struct limb arm = limb_of(p->s, UPPER_ARM, side);
    const double lifted = change_arm_lifted(p, side);
    limb_reach(p, arm, to);
    change_lift_shoulder(p, side, lifted);
    limb_reach(p, arm, to);
    return long_is(minus(to, p->at[arm.end]));
}

void change_follow_arm(struct change *c, struct posed *p, int side, int f)
{
    const struct skeleton *s = &c->her->s;
    struct quat before[LIMB_JOINTS];
    for (int j = 0; j < LIMB_JOINTS; j++) before[j] = other_at(c->to, f, small_joint(c->small_ones, ARMS, side, j))->turn;
    small_follow(c->small_ones, ARMS, side, before, p);
    for (int k = CLAVICLE; k <= HAND; k++) other_store(p, s->is[on_side(k, side)], c->to, f);
    for (int k = 0, bone; small_is_on(c->small_ones, ARMS, side, k, &bone); k++) other_store(p, bone, c->to, f);
}
void change_takes_arm(struct change *c, int side)
{
    for (int k = CLAVICLE; k <= HAND; k++) other_rows(c->to, c->her->s.is[on_side(k, side)]);
    for (int k = 0, bone; small_is_on(c->small_ones, ARMS, side, k, &bone); k++) other_rows(c->to, bone);
}
void change_takes_leg(struct otherwise *o, const struct small_bones *small_ones, int side)
{
    for (int k = THIGH; k <= TOE; k++) other_rows(o, o->was->s->is[on_side(k, side)]);
    for (int k = 0, bone; small_is_on(small_ones, LEGS, side, k, &bone); k++) other_rows(o, bone);
}

struct vec change_way(const struct change *c, const struct posed *p, const char *word)
{
    static const struct { const char *word; struct vec way; } WAYS[] = {
        { "left", { 1, 0, 0 } }, { "right", { -1, 0, 0 } }, { "front", { 0, 0, 1 } }, { "back", { 0, 0, -1 } }, { "up", { 0, 1, 0 } }, { "down", { 0, -1, 0 } },    /* left and right as the audience sees them */
    };
    static const char OWN[] = "own-";
    bool own = !strncmp(word, OWN, sizeof OWN - 1);
    if (own) word += sizeof OWN - 1;
    for (int i = 0; i < _countof(WAYS); i++) {
        if (strcmp(word, WAYS[i].word)) continue;
        struct vec way = WAYS[i].way;
        if (!own) return way;
        way.x = -way.x;                              /* the left of who faces the audience is the audience's right */
        return turn_vec(turn_up(body_faces(&c->her->s, p->round[c->her->s.is[HIPS]], c->her->s.is[HIPS])), way);
    }
    return (struct vec){ 0 };
}

bool change_moments(const struct change *c, const char *words, struct frames *f, int *end)
{
    const char *at = words + strspn(words, " ");
    int move;
    bool right = *at != '"' && dance_changes_when(c->text, &at, f, &move);
    *end = (int)(at - words);
    return right;
}

static const double FARTHEST = 5;                    /* m; the stage is not larger */

/* The way that her hips go over the floor in these frames, or square to it, to the left of who goes there. */
static bool path_way(const struct change *c, bool beside, struct vec *way, char *why)
{
    static const double GOES = 0.05;                 /* m; whoever goes less has no path */
    int hips = c->her->s.is[HIPS];
    struct vec path = minus(danced_is_at(c->was, c->count - 1, hips), danced_is_at(c->was, 0, hips));
    path.y = 0;
    if (long_is(path) < GOES) return refuse(why, "she goes only %.1f cm in these frames, and so there is no path; left, front or own-left would do.", long_is(path) * 100);
    *way = unit_vec(path);
    if (beside) *way = (struct vec){ -way->z, 0, way->x };
    return true;
}

/* here: the pose that says what is her own; NULL for the key pose, or the one in which the change begins */
static bool ways_in(const struct change *c, const char *words, const struct posed *here, struct vec *by, char *why)
{
    char word[16];
    double much;
    struct posed p;
    bool right = true;
    int end = 0, said = 0;
    *by = (struct vec){ 0 };
    posed_begin(&p, &c->her->s);
    for (; right && sscanf(words, " %15s %lf%n", word, &much, &end) == 2 && end; words += end, end = 0, said++) {
        struct vec way = { 0 };
        if (!strcmp(word, "along") || !strcmp(word, "beside")) right = path_way(c, *word == 'b', &way, why);
        else if (here) way = change_way(c, here, word);
        else { change_pose_at(c, c->when.key != NO_FRAME ? c->when.key : c->when.whole.first, &p); way = change_way(c, &p, word); }
        if (long_is(way) == 0 || !(fabs(much) <= FARTHEST)) break;
        *by = plus_times(*by, way, much);
    }
    posed_end(&p);
    return right && ((said && !words[strspn(words, " ")]) || refuse(why, "%s needs %s", c->kind->word, c->kind->needs));
}
bool change_ways(const struct change *c, const char *words, struct vec *by, char *why) { return ways_in(c, words, NULL, by, why); }
struct vec change_ways_in(const struct change *c, const char *words, const struct posed *p)
{
    char why[REASON_ROOM];
    struct vec by;
    ways_in(c, words, p, &by, why);
    return by;
}
