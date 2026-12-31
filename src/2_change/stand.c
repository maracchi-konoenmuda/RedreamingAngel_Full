/* stand.c: the kind of change that has her stand as upright as in a clip in which the game's animators have her stand.
 * In:     a clip of hers, and the frames of the dance that are to be compared with it
 * Out:    how she goes with the difference between their middle poses taken out: how hips, back, neck and head tilt, and how the hips are over the feet. It is one
 *         and the same in all frames, and goes with her as she turns round; so what she does herself, such as a bow, stays on top of it. Her feet stay
 * Test:   tests/2_change/test_change_alive.c */
#include "kinds.h"
#include "memory.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

/* Each bone and the one towards which it points, from the hips upwards. Hips and head point to where up was as she was built. */
enum { POINTS_UP = -1 };
static const struct { int bone, to; enum changed_part part; } TILT[] = {
    { HIPS, POINTS_UP, CHANGES_HIPS }, { SPINE, SPINE1, CHANGES_CHEST }, { SPINE1, SPINE2, CHANGES_CHEST }, { SPINE2, NECK, CHANGES_CHEST }, { NECK, HEAD, CHANGES_HEAD }, { HEAD, POINTS_UP, CHANGES_HEAD },
};
enum { TILTS = _countof(TILT) };

/* All as if she faced the audience. */
struct stance { struct vec points[TILTS], over_feet; };    /* the middle one of some frames: where each bone points; and the middle of both hips as seen from the middle of both ankles, m */
struct upright { struct quat by[TILTS]; struct vec hips; };    /* what is taken out: turns, and m over the floor */

static struct vec between_sides(const struct posed *p, int first) { return mix_vecs(p->at[p->s->is[on_side(first, LEFT)]], p->at[p->s->is[on_side(first, RIGHT)]], 0.5); }

static void stand_up(struct change *c, struct posed *p, const struct upright *u)    /* as much of it as is asked for */
{
    const struct skeleton *s = p->s;
    struct quat faces = turn_up(body_faces(s, p->round[s->is[HIPS]], s->is[HIPS])), round[TILTS];
    for (int k = 0; k < TILTS; k++) round[k] = p->round[s->is[TILT[k].bone]];
    for (int k = 0; k < TILTS; k++) {
        int bone = s->is[TILT[k].bone];
        if (!change_asks(c, TILT[k].part)) continue;     /* it goes along with what carries it */
        struct quat to = both(both(both(faces, u->by[k]), back(faces)), round[k]);
        body_turn(p, bone, both(to, back(p->round[bone])));
    }
    if (!change_asks(c, CHANGES_HIPS)) return;
    body_put_place(p, s->is[HIPS], plus(p->at[s->is[HIPS]], turn_vec(faces, u->hips)));
    posed_follow(p);
}

static void add_pose(struct stance *sum, const struct posed *p, struct vec feet, int count)
{
    const struct skeleton *s = p->s;
    struct quat home = turn_up(-body_faces(s, p->round[s->is[HIPS]], s->is[HIPS]));
    for (int k = 0; k < TILTS; k++) {
        int bone = s->is[TILT[k].bone];
        struct vec way = TILT[k].to == POINTS_UP ? turn_vec(both(p->round[bone], back(s->round[bone])), UPWARDS) : unit_vec(minus(p->at[s->is[TILT[k].to]], p->at[bone]));
        sum->points[k] = plus_times(sum->points[k], turn_vec(home, way), 1.0 / count);
    }
    sum->over_feet = plus_times(sum->over_feet, turn_vec(home, minus(between_sides(p, THIGH), feet)), 1.0 / count);
}

static struct stance in_clip(const struct body *there)
{
    struct stance is = { 0 };
    struct danced all;
    struct posed p;
    int count = max((int)there->clip->frames - (there->clip->goes_round ? 1 : 0), 1);    /* the last key of a clip that goes round is its first */
    body_take(there, 0, count, &all);
    posed_begin(&p, &there->s);
    for (int f = 0; f < count; f++) { posed_anew(&p, &all, f); add_pose(&is, &p, between_sides(&p, FOOT), count); }
    posed_end(&p);
    danced_free(&all);
    return is;
}
static struct stance in_dance(struct change *c, struct frames at, const struct upright *with)
{
    struct stance is = { 0 };
    struct posed p;
    posed_begin(&p, &c->her->s);
    for (int f = at.first; f <= at.last; f++) {
        change_pose_at(c, f, &p);
        struct vec feet = between_sides(&p, FOOT);    /* they stay where they are, whatever is done to the hips */
        stand_up(c, &p, with);
        add_pose(&is, &p, feet, at.last - at.first + 1);
    }
    posed_end(&p);
    return is;
}

/* Where a bone is to point: as in the clip; or only as far to her side as there, and as far to the front or the back as it did. */
static struct vec point_to(struct vec is, struct vec clip, bool sideways) { return sideways ? (struct vec){ clip.x / clip.y, 1, is.z / is.y } : clip; }

static bool make_stand(struct change *c, const char *words, char *why)
{
    static const char SIDEWAYS[] = "sideways";
    static const double MOST = 45;                   /* degrees; who is tilted by more than that does not stand there, and then no difference between two poses says anything */
    const struct skeleton *s = &c->her->s;
    char clip[TEXT_ROOM], word[16];
    int end = 0, move = NO_MOVE;
    struct frames at = { 0 };
    struct body there;
    struct upright u = { 0 };
    const char *rest;
    bool right = sscanf(words, " %63s %15s%n", clip, word, &end) == 2 && end && !strcmp(word, "at");
    rest = words + end;
    right = right && dance_changes_when(c->text, &rest, &at, &move);
    rest += right ? strspn(rest, " ") : 0;
    bool sideways = right && !strncmp(rest, SIDEWAYS, sizeof SIDEWAYS - 1);
    if (sideways) rest += sizeof SIDEWAYS - 1;
    if (!right || rest[strspn(rest, " ")]) return refuse(why, "stand needs %s", c->kind->needs);
    if (!change_clip(c, clip, &there, why)) return false;

    for (int k = 0; k < TILTS; k++) u.by[k] = NO_TURN;
    struct stance to = in_clip(&there), is = in_dance(c, at, &u);
    double most = 0;
    for (int k = 0; k < TILTS; k++) {
        if (is.points[k].y > 0 && to.points[k].y > 0) u.by[k] = shortest(is.points[k], point_to(is.points[k], to.points[k], sideways));
        else most = 180;
        if (change_asks(c, TILT[k].part)) most = fmax(most, long_is(line_of(u.by[k])) * DEGREES);
    }
    if (most > MOST) return refuse(why, "she does not stand in the frames %d to %d as in %s: a bone of her back is tilted otherwise by %.0f degrees.", at.first, at.last, clip, most);
    is = in_dance(c, at, &u);                        /* the hips are turned by now, and so are where the legs begin */
    u.hips = minus(to.over_feet, is.over_feet);
    u.hips.y = 0;                                    /* how far her knees are bent is her own */
    if (sideways) u.hips.z = 0;

    if (change_asks(c, CHANGES_HIPS)) for (int side = 0; side < SIDES; side++) change_ankles(c, side);    /* her feet are to be just where they were, also between two steps */
    struct posed p;
    posed_begin(&p, s);
    for (int f = 0; f < c->count; f++) {
        posed_of(&p, c->was, f);
        stand_up(c, &p, &u);
        for (int k = 0; k < TILTS; k++) if (change_asks(c, TILT[k].part)) other_store(&p, s->is[TILT[k].bone], c->to, f);
    }
    posed_end(&p);
    change_tell(c, "up to %.1f degrees of tilt are taken out", most);
    if (change_asks(c, CHANGES_HIPS)) change_tell(c, ", and the hips go %.1f cm over her feet", long_is(u.hips) * 100);
    change_tell(c, "; ");
    return true;
}
const struct kind KIND_STAND = { "stand", "the end of the name of a clip in which she stands, and the frames of the dance that are to be on the whole as upright as that; and sideways if only that is meant, as in: body stand Stand_Loop at 600-640",
                                 AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_stand };
