/* held.c: holds one of the three against her dancer in one frame.
 * In:     the scene, with the readings of the chosen section open
 * Out:    where the joints of both are in the studio, and hers once more on the dancer's body
 * Test:   tests/6_check/test_place.c */
#include "held.h"
#include <math.h>
#include <stdlib.h>

static const double FLAT_ANKLE = 0.048, FLAT_BALL = 0.035;    /* m; so high the ankle of a flat shoe is over the ball of the foot, and that over the floor: the AI model's figure as it stands */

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

/* m; the AI model is right about the toes in the picture to some 5 pixels, each of which is 1 to 1.6 cm of the floor to the back. What it has wrong of both shoes alike does
 * not count for how they stand to each other, so there it is half of that. */
static const double SHOES_UNSURE = 0.08;
static struct unsure unsure(double further, double by) { return (struct unsure){ fmin(further, 0) - by, fmax(further, 0) + by }; }
struct unsure held_unsure(const struct held *h) { return unsure(h->further, SHOES_UNSURE); }
struct unsure held_feet_unsure(const struct held *h) { return unsure(h->feet_further, SHOES_UNSURE / 2); }
double held_nearest(double off, struct unsure further) { return off > further.most ? off - further.most : off < further.least ? off - further.least : 0; }

static struct vec middle(const struct vec j[JOINTS], int joint) { return mix_vecs(j[joint_of(joint, LEFT)], j[joint_of(joint, RIGHT)], 0.5); }
static struct vec reaches(struct vec from, const struct vec j[JOINTS], int a, int b, double far) { return plus_times(from, unit_vec(minus(j[b], j[a])), far); }

/* From the balls of the feet, which stay where hers are, up to the hands and the head. */
static void wear(const struct vec h[JOINTS], const struct lengths *of, const double ball_stands[SIDES], const double ankle_stands[SIDES], struct vec w[JOINTS])
{
    for (int side = 0; side < SIDES; side++) {
        int hip = joint_of(THIGH, side), knee = joint_of(CALF, side), ankle = joint_of(FOOT, side), ball = joint_of(TOE, side);
        struct vec foot = minus(h[ankle], h[ball]), along = unit_vec((struct vec){ foot.x, 0, foot.z });
        w[ball] = (struct vec){ h[ball].x, FLAT_BALL + fmax(h[ball].y - ball_stands[side], 0), h[ball].z };
        /* Her heel is high and the dancer's flat: the ankle rises by as much of a turn as hers has from how she stands. */
        double risen = asin(limit((foot.y - ankle_stands[side]) / long_is(foot), -1, 1)) + asin(limit(FLAT_ANKLE / of->foot, 0, 1));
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
    double balls[SIDES], ankles[SIDES];
    for (int side = 0; side < SIDES; side++) { balls[side] = m->ball_stands[side] / t->studio_larger; ankles[side] = m->ankle_stands[side] / t->studio_larger; }
    wear(h->hers, &l->lengths, balls, ankles, h->worn);
    h->as_long = (l->lengths.shin + l->lengths.thigh) / (legs_as_built(m) / t->studio_larger);
    h->further = (l->further[LEFT][picture] + l->further[RIGHT][picture]) / 2;
    h->feet_further = l->further[LEFT][picture] - l->further[RIGHT][picture];
    return true;
}
