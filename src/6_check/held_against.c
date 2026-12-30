/* held_against.c: holds one of the three against her dancer in one frame.
 * In:     the scene, with the readings of the chosen section open
 * Out:    where the joints of both are in the studio, and hers once more on the dancer's body
 * Test:   tests/6_check/test_place.c */
#include "held_against.h"
#include "read_figure.h"
#include <math.h>
#include <stdlib.h>

const char *held_not(const struct scene *s, int which, int dancer)
{
    const struct reading *r = &s->readings[which][dancer];
    if (!r->is_there) return r->why;
    if (!r->laid.is_there) return r->laid.why;
    return s->text->studio_larger > 0 ? NULL : "as the dance's text has no line \"studio-floor\"";
}

struct vec held_foot(const struct vec j[JOINTS], int side) { return mix_vecs(j[joint_of(FOOT, side)], j[joint_of(TOE, side)], 0.5); }
struct vec held_feet(const struct vec j[JOINTS]) { return mix_vecs(held_foot(j, LEFT), held_foot(j, RIGHT), 0.5); }
double held_faces(const struct vec j[JOINTS]) { return view_faces(j[joint_of(THIGH, LEFT)], j[joint_of(THIGH, RIGHT)]); }

double held_bend(struct vec from, struct vec at, struct vec to) { return acos(limit(inner(unit_vec(minus(from, at)), unit_vec(minus(to, at))), -1, 1)) * DEGREES; }

/* m; the AI model is right about the toes in the picture to some 5 pixels, each of which is 1 to 1.6 cm of the floor to the back. What it has wrong of both shoes alike does
 * not count for how they stand to each other, so there it is half of that. */
static const double SHOES_UNSURE = 0.08;
static struct unsure unsure(double further, double by) { return (struct unsure){ fmin(further, 0) - by, fmax(further, 0) + by }; }
struct unsure held_unsure(const struct held *h) { return unsure(h->further, SHOES_UNSURE); }
struct unsure held_feet_unsure(const struct held *h) { return unsure(h->feet_further, SHOES_UNSURE / 2); }
double held_nearest(double off, struct unsure further) { return off > further.most ? off - further.most : off < further.least ? off - further.least : 0; }

static struct vec middle(const struct vec j[JOINTS], int joint) { return mix_vecs(j[joint_of(joint, LEFT)], j[joint_of(joint, RIGHT)], 0.5); }
static struct vec reaches(struct vec from, const struct vec j[JOINTS], int a, int b, double far) { return plus_times(from, unit_vec(minus(j[b], j[a])), far); }

/* How steeply a foot stands, radians, and which way along the floor from its ball to its heel. In a high heel it is steep already, and with the heel up it may go past upright: then the ankle is ahead of the ball, and
 * the foot has not turned round for that. ahead: which way she faces. */
static double foot_rises(struct vec foot, struct vec ahead, struct vec *along)
{
    static const double STEEP = 0.5;                         /* of 1; a foot that is further along the floor than this is not upright, whichever way it points */
    const double flat = hypot(foot.x, foot.z);
    const bool past = flat < STEEP * long_is(foot) && inner(foot, ahead) > 0;
    *along = times(unit_vec((struct vec){ foot.x, 0, foot.z }), past ? -1 : 1);
    return atan2(foot.y, past ? -flat : flat);
}

/* From the balls of the feet, which stay where hers are, up to the hands and the head. */
static void wear(const struct vec h[JOINTS], const struct lengths *of, const double ball_stands[SIDES], const double ankle_stands[SIDES], struct vec w[JOINTS])
{
    const struct vec to_left = minus(h[joint_of(THIGH, LEFT)], h[joint_of(THIGH, RIGHT)]), ahead = unit_vec((struct vec){ to_left.z, 0, -to_left.x });    /* the camera looks along z */
    for (int side = 0; side < SIDES; side++) {
        int hip = joint_of(THIGH, side), knee = joint_of(CALF, side), ankle = joint_of(FOOT, side), ball = joint_of(TOE, side);
        struct vec foot = minus(h[ankle], h[ball]), along;
        const double rises = foot_rises(foot, ahead, &along);
        w[ball] = (struct vec){ h[ball].x, READ_BALL + fmax(h[ball].y - ball_stands[side], 0), h[ball].z };
        /* Her heel is high and the dancer's flat, as that of the AI model's figure: the ankle rises by as much of a turn as hers has from how she stands. */
        double risen = rises - asin(limit(ankle_stands[side] / long_is(foot), -1, 1)) + asin(limit((READ_ANKLE - READ_BALL) / of->foot, 0, 1));
        w[ankle] = plus(plus_times(w[ball], along, of->foot * cos(risen)), times(UPWARDS, of->foot * sin(risen)));
        w[knee] = reaches(w[ankle], h, ankle, knee, of->shin);
        w[hip] = reaches(w[knee], h, knee, hip, of->thigh);
    }
    struct vec hips = middle(w, THIGH), across_hips = times(unit_vec(minus(h[joint_of(THIGH, LEFT)], h[joint_of(THIGH, RIGHT)])), of->hips / 2);
    w[joint_of(THIGH, LEFT)] = plus(hips, across_hips);
    w[joint_of(THIGH, RIGHT)] = minus(hips, across_hips);
    w[NECK] = plus_times(hips, unit_vec(minus(h[NECK], middle(h, THIGH))), of->back);
    w[HEAD] = reaches(w[NECK], h, NECK, HEAD, of->neck);
    struct vec shoulders = plus_times(w[NECK], unit_vec(minus(middle(h, UPPER_ARM), h[NECK])), of->shoulder);
    struct vec across_them = times(unit_vec(minus(h[joint_of(UPPER_ARM, LEFT)], h[joint_of(UPPER_ARM, RIGHT)])), of->shoulders / 2);
    w[joint_of(UPPER_ARM, LEFT)] = plus(shoulders, across_them);
    w[joint_of(UPPER_ARM, RIGHT)] = minus(shoulders, across_them);
    for (int side = 0; side < SIDES; side++) {
        int upper = joint_of(UPPER_ARM, side), fore = joint_of(FOREARM, side), hand = joint_of(HAND, side);
        w[fore] = reaches(w[upper], h, upper, fore, of->upper_arm);
        w[hand] = reaches(w[fore], h, fore, hand, of->forearm);
    }
}

static double legs_as_built(const struct measured *m)
{
    double sum = 0;
    for (int side = 0; side < SIDES; side++) for (int joint = THIGH; joint < FOOT; joint++) sum += vector_length(way_between(m->built[joint_of(joint, side)], m->built[joint_of(joint + 1, side)]));
    return sum / SIDES;
}

bool held_take(const struct scene *s, int which, int dancer, const struct measured *m, int frame, struct held *h)
{
    const struct dance_text *t = s->text;
    const struct laid *l = &s->readings[which][dancer].laid;
    double at = (double)(frame + dance_text_frame(t->begins)) / FRAMES_A_SECOND;    /* s of the song: when the video shows its picture. A frame of the dance begins a little later */
    int picture = (int)lrint((at - t->readings[which].begins) * FRAMES_A_SECOND);
    if (picture < 0 || picture >= l->pictures || frame < 0 || frame >= m->frames) return false;
    double own = limit((at - t->begins) * FRAMES_A_SECOND, 0, m->frames - 1);
    int before = (int)own, after = min(before + 1, m->frames - 1);
    *h = (struct held){ .laid = l, .picture = picture };
    for (int j = 0; j < JOINTS; j++) {
        h->hers[j] = view_from_stage(t, mix_vectors(m->joints[j][before], m->joints[j][after], (float)(own - before)));
        if (l->joints[j]) h->theirs[j] = l->joints[j][picture];
    }
    if (m->face_left && l->faces) {
        const struct vector left = mix_vectors(m->face_left[before], m->face_left[after], (float)(own - before)), right = { -left.x, -left.y, -left.z };
        h->knows_faces = true;
        h->her_face = view_faces(view_from_stage(t, left), view_from_stage(t, right));
        h->their_face = l->faces[picture];
    }
    double balls[SIDES], ankles[SIDES];
    for (int side = 0; side < SIDES; side++) { balls[side] = m->ball_stands[side] / t->studio_larger; ankles[side] = m->ankle_stands[side] / t->studio_larger; }
    wear(h->hers, &l->lengths, balls, ankles, h->worn);
    h->as_long = (l->lengths.shin + l->lengths.thigh) / (legs_as_built(m) / t->studio_larger);
    h->further = (l->further[LEFT][picture] + l->further[RIGHT][picture]) / 2;
    h->feet_further = l->further[LEFT][picture] - l->further[RIGHT][picture];
    return true;
}

struct vec held_joint_moved(const struct held *h, int joint, struct vec by)
{
    double at[2] = { 0 };
    struct vec place = plus(h->worn[joint], (struct vec){ by.x, 0, by.z });
    if (!view_in_picture(&h->laid->studio, place, at)) return (struct vec){ 0 };
    const double *point = h->laid->points[joint][h->picture];
    double pixel = h->theirs[joint].z / h->laid->studio.focal;
    return (struct vec){ (at[0] - point[0]) * pixel, (at[1] - point[1]) * pixel, 0 };
}
struct vec held_joint_off(const struct held *h, int joint) { return held_joint_moved(h, joint, minus(held_feet(h->theirs), held_feet(h->worn))); }
