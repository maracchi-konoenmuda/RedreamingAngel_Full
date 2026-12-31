/* on_maps.c: asks the depth and facing maps of each picture where the dancers' joints, shoes and palms are.
 * In:     the scene, with the readings of the chosen section open; the maps; the hands as WiLoR read them
 * Out:    dancer by dancer and picture by picture what the maps show, or why they cannot tell it
 * Test:   tests/6_check/test_maps_told.c
 *
 * It stays in C: nine tenths of the time go for unpacking the .png files, each step of which waits for the one before; what is asked of a map then is a few thousand spots. All cores take a picture each. */
#include "on_maps.h"
#include "covered.h"
#include "memory.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

/* What was tried on Chorus 1 and Post-chorus 1, some 1,100 pictures of three dancers: limbs measured between joints that were found so are 1.00 to 1.05 times as long as the dancer's, a quarter of them off by more than 5 to 8 %. */
static const double AROUND = 0.02;               /* m; so far round a joint the map is asked: inside of a wrist still */
static const double LEAST_TOLD = 0.6;            /* of these spots that have to have a distance */
static const double AS_DEEP = 0.08;              /* m; if they are further apart than an arm is thick, an edge goes through them */
static const double SOMETHING_ELSE = 0.45;       /* m; so far off the reading never is, so the map shows another thing there: a wall, or an arm that the reading has elsewhere */
static const double BEHIND_IT = 0.08;            /* m; if an arm before the trunk seems to be further back than the reading has it by more, the spot has missed it, and the trunk is seen */
static const double FASTEST = 14;                /* pixels a frame; at twice that in a picture of the map the outline is a smear */
static const double SHORTEST = 0.78, LONGEST = 1.22, STRETCHED = 1.12;    /* times as long as the dancer's limb; a whole arm is never longer than straight */
static const double AT_THE_CAMERA = 0.6;         /* of its length; a limb that points to the camera by more covers the joint it hangs on */

/* From the skin or cloth to the middle of the joint, m. By these the limbs come out as long as they are. */
static double thick_at(int of_one)
{
    switch (of_one) {
    case THIGH: return 0.09;
    case UPPER_ARM: return 0.07;
    case CALF: return 0.06;
    case FOOT: return 0.05;
    case FOREARM: return 0.045;
    default: return 0.03;
    }
}
static const int ASKED[] = { THIGH, CALF, FOOT, TOE, UPPER_ARM, FOREARM, HAND };
static bool goes_on_from(int before, int joint) { return (before == UPPER_ARM && joint == FOREARM) || (before == FOREARM && joint == HAND) || (before == CALF && joint == FOOT); }

const char *why_not_said(enum why_not why)
{
    static const char *const SAID[WHY_NOTS] = {
        [NOT_BY_THE_VIDEO] = "as there is no reading of the video there", [NO_MAP_OF_IT] = "as there is no map, or the room was not found in it",
        [IS_HIDDEN] = "as the dancer is hidden behind another", [IS_BLURRED] = "as it goes so fast that it is blurred", [IS_COVERED] = "as somebody, or another part of theirs, may be before it",
        [IS_OUTSIDE] = "as it is outside of the maps or at the end of their range", [AT_AN_EDGE] = "as an edge goes through it, or the map shows something else there",
        [DOES_NOT_FIT] = "as the limb would be too long or too short", [FROM_THE_EDGE] = "as it is seen from its edge",
        [IS_CLOSED] = "as the hand is not open", [NOT_AGREED] = "as two answers do not agree", [IN_THE_AIR] = "as the foot does not stand", [NO_HANDS] = "as the hands were not read there, so that nothing tells palm from back",
    };
    return SAID[why];
}

enum { HELD_MORE = 8 };                          /* frames beyond the section: so far on_maps.h's users look round a frame */

/* ---- Spots of a map ---- */

static int by_size(const void *a, const void *b) { const double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
static double share_of(double *sorted, int count, double share) { return sorted[(int)(share * (count - 1) + 0.5)]; }

struct asked { const struct map *map; const struct view *view; double larger; };    /* larger: how many times as large as in the studio everything is on our stage, of which the maps have the metres */
static enum map_says far_at(const struct asked *a, double x, double y, double *z)
{
    const enum map_says says = map_distance(a->map, x, y, z);
    *z /= a->larger;
    return says;
}
static struct vec lifted(const struct view *v, double x, double y, double z) { return view_place(v, vec_is((x - v->studio.middle[0]) / v->studio.focal * z, (y - v->studio.middle[1]) / v->studio.focal * z, z)); }
static struct vec way_in_studio(const struct view *v, struct vec seen) { return minus(view_place(v, seen), view_place(v, vec_is(0, 0, 0))); }
static bool looks(const struct asked *a, double x, double y, struct vec *way)    /* in the studio */
{
    double to[3];
    if (map_facing(a->map, x, y, to) != MAP_KNOWS) return false;
    *way = way_in_studio(a->view, vec_is(to[0], -to[1], -to[2]));
    return true;
}

/* ---- Joints ---- */

enum { MOST_SPOTS = 40 };                        /* on a side of what is asked round a joint */
static enum why_not joint_there(const struct asked *a, const struct on_view *on, int joint, int of_one, struct vec *to)
{
    double far[MOST_SPOTS * MOST_SPOTS];
    const struct in_view it = on->at[joint];
    const int round = (int)limit(a->view->studio.focal * AROUND / it.seen.z + 0.5, 1, MOST_SPOTS / 2 - 1);
    int told = 0, beyond = 0, all = 0;
    for (int y = -round; y <= round; y++) for (int x = -round; x <= round; x++) {
        if (x * x + y * y > round * round) continue;
        all++;
        const enum map_says says = far_at(a, it.x + x, it.y + y, &far[told]);
        if (says == MAP_KNOWS) told++; else beyond++;
    }
    if (told < LEAST_TOLD * all) return IS_OUTSIDE;
    qsort(far, told, sizeof *far, by_size);
    if (share_of(far, told, 0.85) - share_of(far, told, 0.15) > AS_DEEP) return AT_AN_EDGE;
    const double z = share_of(far, told, 0.5), slant = long_is(vec_is(it.seen.x / it.seen.z, it.seen.y / it.seen.z, 1)), middle = z + thick_at(of_one) / slant;
    if (fabs(middle - it.seen.z) > SOMETHING_ELSE) return AT_AN_EDGE;
    if ((of_one == FOREARM || of_one == HAND) && middle > it.seen.z + BEHIND_IT && is_on_trunk(on, it.x, it.y)) return AT_AN_EDGE;
    *to = lifted(a->view, it.x, it.y, middle);
    return MAPS_TELL;
}

static double long_as(const struct laid *l, int a, int b)    /* of the dancer */
{
    if (a == CALF && b == FOOT) return l->lengths.shin;
    return a == UPPER_ARM ? l->lengths.upper_arm : l->lengths.forearm;
}
static bool points_to_camera(const struct on_view *on, int from, int to)
{
    const struct vec limb = minus(on->at[to].seen, on->at[from].seen);
    return -limb.z > AT_THE_CAMERA * long_is(limb);
}

static void take_joints(const struct asked *a, const struct on_view all[MOST_DANCERS], int dancers, int who, const struct laid *l, int picture, struct on_map *m)
{
    const struct on_view *on = &all[who], before = on_view_of(l, max(picture - 1, 0)), after = on_view_of(l, min(picture + 1, l->pictures - 1));
    for (int side = 0; side < SIDES; side++) for (int k = 0; k < _countof(ASKED); k++) {
        const int j = joint_of(ASKED[k], side);
        const struct in_view it = on->at[j];
        const bool own_limb_ahead = ASKED[k] == UPPER_ARM ? points_to_camera(on, j, joint_of(FOREARM, side)) : ASKED[k] == FOREARM && points_to_camera(on, j, joint_of(HAND, side));
        if (hypot(after.at[j].x - before.at[j].x, after.at[j].y - before.at[j].y) / 2 > FASTEST) m->joint_not[j] = IS_BLURRED;
        else if (own_limb_ahead || is_covered(all, dancers, who, ASKED[k], side, it.x, it.y, it.seen.z - thick_at(ASKED[k]))) m->joint_not[j] = IS_COVERED;
        else m->joint_not[j] = joint_there(a, on, j, ASKED[k], &m->joints[j]);
    }
    /* What was found has to fit to the joint before it on the same limb. */
    for (int side = 0; side < SIDES; side++) for (int k = 1; k < _countof(ASKED); k++) {
        const int j = joint_of(ASKED[k], side), b = joint_of(ASKED[k - 1], side), shoulder = joint_of(UPPER_ARM, side);
        if (m->joint_not[j]) continue;
        if (goes_on_from(ASKED[k - 1], ASKED[k]) && !m->joint_not[b]) {
            const double is = long_is(minus(m->joints[j], m->joints[b])) / long_as(l, ASKED[k - 1], ASKED[k]);
            if (is < SHORTEST || is > LONGEST) m->joint_not[j] = DOES_NOT_FIT;
        } else if (ASKED[k] == HAND && !m->joint_not[shoulder] && long_is(minus(m->joints[j], m->joints[shoulder])) > STRETCHED * (l->lengths.upper_arm + l->lengths.forearm)) m->joint_not[j] = DOES_NOT_FIT;
    }
}

/* ---- Shoes ---- */

/* Which way a shoe points: the long way of all that the map has of it, seen from above. Held against 140 stands that marks in the picture tell, half of them are within 8 degrees and 95 of 100 within 22;
 * which way the surface looks tells nothing of it. */
static const double SHOE_AROUND = 0.26, SHOE_HIGH = 0.08, SHOE_LONG = 0.28;    /* m; above that is the trouser's hem, and further off another shoe */
static const double OFF_THE_FLOOR = 0.03, FLOOR_UP = 0.75;    /* m, and of 1: what is lower and looks up as much is floor */
enum { LEAST_OF_SHOE = 50 };                     /* spots */
static bool is_nearer_to_another(const struct on_view all[MOST_DANCERS], int dancers, int who, const struct in_view *shoe, double x, double y)
{
    for (int d = 0; d < dancers; d++) for (int side = 0; d != who && all[d].is_there && side < SIDES; side++) {
        const struct in_view *ankle = &all[d].at[joint_of(FOOT, side)], *ball = &all[d].at[joint_of(TOE, side)];
        if (hypot(x - (ankle->x + ball->x) / 2, y - (ankle->y + ball->y) / 2) < hypot(x - shoe->x, y - shoe->y)) return true;
    }
    return false;
}
static bool shoe_there(const struct asked *a, const struct on_view all[MOST_DANCERS], int dancers, int who, const struct held *h, int side, double *points)
{
    const struct on_view *on = &all[who];
    const struct vec ankle = h->theirs[joint_of(FOOT, side)], ball = h->theirs[joint_of(TOE, side)], ahead = minus(ball, ankle);
    const struct in_view shoe = in_view_of(a->view, held_foot(h->theirs, side)), other = in_view_of(a->view, held_foot(h->theirs, 1 - side)), toes = on->at[joint_of(TOE, side)];
    const int round = (int)(a->view->studio.focal * SHOE_AROUND / shoe.seen.z);
    int count = 0;
    double z = 0;
    if (far_at(a, toes.x, toes.y, &z) != MAP_KNOWS) return false;
    const double toes_z = lifted(a->view, toes.x, toes.y, z).z;
    double sum_x = 0, sum_z = 0, xx = 0, xz = 0, zz = 0;
    for (int y = -round; y <= round; y++) for (int x = -round; x <= round; x++) {
        const double px = floor(shoe.x) + x + 0.5, py = floor(shoe.y) + y + 0.5;
        struct vec way;
        if (hypot(px - shoe.x, py - shoe.y) >= hypot(px - other.x, py - other.y) || is_nearer_to_another(all, dancers, who, &shoe, px, py) || far_at(a, px, py, &z) != MAP_KNOWS) continue;
        const struct vec at = lifted(a->view, px, py, z);
        if (at.y > SHOE_HIGH || at.y < -OFF_THE_FLOOR || fabs(at.z - toes_z) > SHOE_LONG) continue;
        if (at.y < OFF_THE_FLOOR && (!looks(a, px, py, &way) || way.y > FLOOR_UP)) continue;
        count++;
        sum_x += at.x; sum_z += at.z; xx += at.x * at.x; xz += at.x * at.z; zz += at.z * at.z;
    }
    if (count < LEAST_OF_SHOE) return false;
    xx = xx / count - sum_x * sum_x / count / count; xz = xz / count - sum_x * sum_z / count / count; zz = zz / count - sum_z * sum_z / count / count;
    const double along = atan2(2 * xz, xx - zz) / 2;
    const double back = cos(along) * ahead.x + sin(along) * ahead.z < 0 ? -1 : 1;    /* heel or toe: that the reading knows */
    *points = atan2(back * cos(along), -back * sin(along)) * DEGREES;
    return true;
}

/* ---- Palms ---- */

static const double PALM_SEEN = 0.5;             /* of 1; the less a palm looks to the camera or away, the more it is only its edge that is seen: from 60 degrees on */
static const double OPEN_HAND = 60;              /* degrees by which the four fingers are bent. The surface of a fist is that of its fingers: there map and model were 40 apart in the middle */
static const double SIZES_AGREE = 35, MODELS_AGREE = 45, SURFACE_EVEN = 25;    /* degrees; three of four open hands that a person could tell stay within them */
static const double HAND_DEEP = 0.10;            /* m; what is further off than the hand is wide is no part of it */
static const double INNER = 0.8;                 /* of the palm; its edge is rounded */
enum { LEAST_OF_PALM = 15, MOST_OF_PALM = 1024 };

/* The hand model has it as a camera does, so there the same roots tell the way into the palm. */
static struct vec seen_at(hand_seen *hand, int joint) { return vec_is((*hand)[joint][0], (*hand)[joint][1], (*hand)[joint][2]); }
static int root_of(int finger) { return HAND_FINGERS + finger * HAND_FINGER_JOINTS; }    /* 0 is the thumb */
static double apart(struct vec a, struct vec b) { return acos(limit(inner(unit_vec(a), unit_vec(b)), -1, 1)) * DEGREES; }
static double hand_bent(hand_seen *hand)
{
    double sum = 0;
    for (int f = 1; f < 5; f++) sum += apart(minus(seen_at(hand, root_of(f)), seen_at(hand, HAND_WRIST)), minus(seen_at(hand, root_of(f) + 2), seen_at(hand, root_of(f) + 1)));
    return sum / 4;
}
struct patch { int corners; double at[4][2]; };          /* of the picture, bulging everywhere; pixels */
static bool is_inside(const struct patch *patch, double x, double y)
{
    int left = 0, right = 0;
    for (int i = 0; i < patch->corners; i++) {
        const double *p = patch->at[i], *q = patch->at[(i + 1) % patch->corners], turns = (q[0] - p[0]) * (y - p[1]) - (q[1] - p[1]) * (x - p[0]);
        left += turns > 0; right += turns < 0;
    }
    return !left || !right;
}
static void box_of(const struct patch *patch, int from[2], int to[2])
{
    for (int k = 0; k < 2; k++) {
        double least = patch->at[0][k], most = least;
        for (int i = 1; i < patch->corners; i++) { least = fmin(least, patch->at[i][k]); most = fmax(most, patch->at[i][k]); }
        from[k] = (int)floor(least);
        to[k] = (int)ceil(most);
    }
}

static enum why_not palm_there(const struct asked *a, const struct on_view all[MOST_DANCERS], int dancers, int who, const struct hands *hands, int dancer, int side, int frame, struct on_map *m)
{
    const struct in_view wrist = all[who].at[joint_of(HAND, side)];
    hand_seen *size[HAND_SIZES];
    struct vec out[HAND_SIZES], ways[MOST_OF_PALM];
    struct patch palm = { 3 };                               /* wrist, and roots of index and little finger */
    double middle[2] = { 0 }, far[MOST_OF_PALM];
    for (int k = 0; k < HAND_SIZES; k++) {
        size[k] = hands_at(hands, dancer, side, frame, k);
        if (!size[k] || !isfinite((*size[k])[0][0])) return NO_HANDS;
        out[k] = times(palm_out(seen_at(size[k], HAND_WRIST), seen_at(size[k], root_of(1)), seen_at(size[k], root_of(4)), side), -1);
    }
    if (hand_bent(size[1]) > OPEN_HAND) return IS_CLOSED;
    if (apart(out[0], out[1]) > SIZES_AGREE || apart(out[1], out[2]) > SIZES_AGREE || apart(out[0], out[2]) > SIZES_AGREE) return NOT_AGREED;
    const struct vec model = unit_vec(plus(plus(out[0], out[1]), out[2])), to_hand = unit_vec(wrist.seen);
    const double shows = -inner(model, to_hand);             /* its palm if more than 0, else its back */
    if (fabs(shows) < PALM_SEEN) return FROM_THE_EDGE;
    if (is_covered(all, dancers, who, HAND, side, wrist.x, wrist.y, wrist.seen.z - thick_at(HAND))) return IS_COVERED;
    for (int c = 0; c < palm.corners; c++) {
        const struct vec j = plus(wrist.seen, seen_at(size[1], c == 0 ? HAND_WRIST : root_of(c == 1 ? 1 : 4)));
        palm.at[c][0] = a->view->studio.focal * j.x / j.z + a->view->studio.middle[0];
        palm.at[c][1] = a->view->studio.focal * j.y / j.z + a->view->studio.middle[1];
        for (int k = 0; k < 2; k++) middle[k] += palm.at[c][k] / palm.corners;
    }
    for (int c = 0; c < palm.corners; c++) for (int k = 0; k < 2; k++) palm.at[c][k] = middle[k] + (palm.at[c][k] - middle[k]) * INNER;
    int from[2], to[2], all_spots = 0, count = 0, told = 0;
    box_of(&palm, from, to);
    const int step = 1 + (int)sqrt((to[0] - from[0]) * (double)(to[1] - from[1]) / MOST_OF_PALM);    /* so that there is room for all */
    for (int y = from[1]; y <= to[1]; y += step) for (int x = from[0]; x <= to[0]; x += step) {
        double z;
        if (!is_inside(&palm, x + 0.5, y + 0.5) || count == MOST_OF_PALM) continue;
        all_spots++;
        const enum map_says says = far_at(a, x + 0.5, y + 0.5, &z);
        if (says == OUTSIDE_THE_CUT || !looks(a, x + 0.5, y + 0.5, &ways[count])) continue;
        if (says == MAP_KNOWS) far[told++] = z;              /* a hand that is thrust at the camera may be nearer than a map can tell; which way it looks is known all the same */
        count++;
    }
    if (all_spots < LEAST_OF_PALM || count < 0.8 * all_spots) return IS_OUTSIDE;
    if (told > count / 2) {
        qsort(far, told, sizeof *far, by_size);
        if (share_of(far, told, 0.9) - share_of(far, told, 0.1) > HAND_DEEP || fabs(share_of(far, told, 0.5) - wrist.seen.z) > SOMETHING_ELSE) return AT_AN_EDGE;
    }
    struct vec mean = { 0 };
    for (int turn = 0; turn < 2; turn++) {                   /* once more without what is far from the first answer, as a thumb or a sleeve is */
        struct vec sum = { 0 };
        for (int i = 0; i < count; i++) if (!turn || apart(ways[i], mean) < 2 * SURFACE_EVEN) sum = plus(sum, ways[i]);
        mean = unit_vec(sum);
    }
    double off = 0;
    for (int i = 0; i < count; i++) off += apart(ways[i], mean) / count;
    if (off > SURFACE_EVEN) return NOT_AGREED;
    m->palms[side] = shows > 0 ? mean : times(mean, -1);
    m->models_palm[side] = unit_vec(way_in_studio(a->view, model));
    return apart(m->palms[side], m->models_palm[side]) > MODELS_AGREE ? NOT_AGREED : MAPS_TELL;
}

/* ---- All pictures ---- */

static bool goes_by(const struct scene *s, int reading, int frame)
{
    const struct frames f = scene_frames(s, s->text->readings[reading].frames);
    return scene_needs(s, reading) && frame >= f.first && frame <= f.last;
}
static void hold_all(const struct scene *s, const struct measured *const measured[MOST_DANCERS], struct on_maps *on)
{
    for (int who = 0; who < s->text->dancer_count; who++) {
        on->held[who] = room_for(on->held_count, sizeof *on->held[who]);
        on->hidden[who] = room_for(on->held_count, sizeof *on->hidden[who]);
        for (int side = 0; side < SIDES; side++) on->stands[who][side] = room_for(on->held_count, sizeof *on->stands[who][side]);
        for (int i = 0; measured[who] && i < on->held_count; i++) for (int r = 0; r < s->text->reading_count; r++) {
            const int frame = on->held_first + i;
            struct held h;
            if (goes_by(s, r, frame) && !held_not(s, r, who) && held_take(s, r, who, measured[who], frame, &h)) {
                on->held[who][i] = h;
                on->hidden[who][i] = s->readings[r][who].hidden[h.picture];
                for (int side = 0; side < SIDES; side++) on->stands[who][side][i] = s->readings[r][who].feet[side].stands[h.picture];
            }
        }
    }
}
const struct held *on_maps_held(const struct on_maps *on, int dancer, int frame)
{
    const int i = frame - on->held_first;
    return i >= 0 && i < on->held_count && on->held[dancer] && on->held[dancer][i].laid ? &on->held[dancer][i] : NULL;
}

static void none_of(struct on_map *m, enum why_not why)
{
    *m = (struct on_map){ 0 };
    for (int j = 0; j < JOINTS; j++) m->joint_not[j] = why;
    for (int side = 0; side < SIDES; side++) m->palm_not[side] = why;
}

static void ask_one(const struct scene *s, const struct map *map, const struct hands *hands, const int *whose_hands, struct on_maps *on, int i)
{
    const int frame = on->first + i * MAP_EACH, dancers = s->text->dancer_count;
    struct on_view all[MOST_DANCERS] = { 0 };
    for (int who = 0; who < dancers; who++) {
        const struct held *h = on_maps_held(on, who, frame);
        if (h) all[who] = on_view_of(h->laid, h->picture);
    }
    for (int who = 0; who < dancers; who++) {
        struct on_map *m = &on->of[who][i];
        const struct held *h = on_maps_held(on, who, frame);
        if (!h || !map || on->hidden[who][frame - on->held_first]) { none_of(m, !h ? NOT_BY_THE_VIDEO : !map ? NO_MAP_OF_IT : IS_HIDDEN); continue; }
        const struct asked a = { map, &h->laid->views[h->picture], s->text->studio_larger };
        take_joints(&a, all, dancers, who, h->laid, h->picture, m);
        for (int side = 0; side < SIDES; side++) {
            m->stands[side] = on->stands[who][side][frame - on->held_first];
            m->has_shoe[side] = m->stands[side] && shoe_there(&a, all, dancers, who, h, side, &m->shoe[side]);
            m->palm_not[side] = whose_hands[who] < 0 ? NO_HANDS : palm_there(&a, all, dancers, who, hands, whose_hands[who], side, map->frame, m);
        }
    }
}

bool on_maps_take(const struct scene *s, const struct maps *maps, const struct hands *hands, const struct measured *const measured[MOST_DANCERS], struct on_maps *on, char why[REASON_ROOM])
{
    const int begins = dance_text_frame(s->text->begins);
    int whose[MOST_DANCERS];
    bool right = true;
    *on = (struct on_maps){ .first = s->section.first + (s->section.first + begins) % MAP_EACH };    /* the maps count as the timeline does, from its frame 0 on */
    on->count = max(0, (s->section.last - on->first) / MAP_EACH + 1);
    on->held_first = s->section.first - HELD_MORE;
    on->held_count = s->section.last - s->section.first + 1 + 2 * HELD_MORE;
    hold_all(s, measured, on);
    for (int who = 0; who < s->text->dancer_count; who++) {
        on->of[who] = room_for(on->count, sizeof *on->of[who]);
        whose[who] = hands ? hands_whose(hands, s->text->dancers[who].name) : -1;
    }
    int i;
#pragma omp parallel for schedule(dynamic, 4)
    for (i = 0; i < on->count; i++) {
        const int frame = on->first + i * MAP_EACH + begins;
        char because[REASON_ROOM];
        struct map map;
        bool is_needed = false;
        for (int who = 0; who < s->text->dancer_count; who++) is_needed |= on_maps_held(on, who, on->first + i * MAP_EACH) != NULL;
        if (!right) continue;
        if (!is_needed || !maps_know(maps, frame)) { ask_one(s, NULL, hands, whose, on, i); continue; }
        if (map_take(maps, frame, DEPTH_MAP | FACING_MAP, &map, because)) { ask_one(s, &map, hands, whose, on, i); map_free(&map); continue; }
#pragma omp critical
        right = refuse(why, "%s", because);
    }
    if (!right) on_maps_free(on);
    return right;
}

void on_maps_free(struct on_maps *on)
{
    for (int i = 0; i < MOST_DANCERS; i++) { free(on->of[i]); free(on->held[i]); free(on->hidden[i]); free(on->stands[i][LEFT]); free(on->stands[i][RIGHT]); }
    *on = (struct on_maps){ 0 };
}
