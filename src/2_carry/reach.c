/* reach.c: puts a hand where the dance's text says that it is: at a cheek, at a hip, or in the hand of another dancer.
 * In:     how the dancers' own bones go in a stretch, where each stands, and the lines "reach" of the dance's text
 * Out:    the same with those arms bent for it: first the shoulder girdle helps a little, then the elbow bends, one way only. It comes and goes softly
 * Test:   tests/2_carry/test_carry.c */
#include "reach.h"
#include "bend.h"
#include "memory.h"
#include "skin.h"
#include "wrists.h"
#include <stdlib.h>

enum { COMES = 20 };                                 /* frames before and after in which the hand is on its way; a third of a second, as a dancer's is */
static const double GIRDLE_SHARE = 0.15, GIRDLE_MOST = 6;    /* of the angle by which the arm turns, and degrees at most: more looks like a shrug */
static const double BENT_LEAST = 4, BENT_MOST = 150;         /* degrees that an elbow is bent at least and at most, as in the earlier project's held hands */
static const double PALM = 0.75, DEEP = 0.018;       /* the middle of a palm: that share of the way from wrist to knuckle, and m below that; the skin is there or up to 7 mm deeper */
enum { TRIES = 8 };                                  /* the hand goes on as the forearm does, and that goes by where the hand is: so often it is worked out */

/* Of the left side; x to her right, as she is built. Which part of her skin it is, and to where the elbow goes. */
static const struct vec OUT[REACHES_HAND] = { { -0.85, -0.1, 0.5 }, { -0.95, 0, 0.3 } };
static const struct vec ELBOW[REACHES_WORDS] = { { -0.5, -1, 0.7 }, { -1, 0, -0.7 }, { 0, -0.4, -1 } };
static const double CHEEK_UNDER_EYE = 0.9, CHEEK_THICK = 0.3;  /* of the way from eye to eye: so far under them the middle of a cheek is, give or take */
static const double HIP_OVER_LEG = 0.2, HIP_THICK = 0.04;    /* of the length of a leg, and m: so far over its joint a hand on a hip lies, give or take; a skirt begins below */

static struct vec for_side(struct vec v, int side) { return side == LEFT ? v : (struct vec){ -v.x, v.y, v.z }; }

/* ---- Where her cheeks and hips are ---- */

static void find_spots(const struct character *c, const struct skin *skin, enum reaches what, int part, struct reaching *her)
{
    const struct skeleton *s = her->skeleton;
    struct vector *at = room_for(skin->count, sizeof *at);
    int bone = s->is[part];
    skin_as_built(c, skin, at);
    for (int side = 0; side < SIDES; side++) {
        struct spot_on_her *spot = &her->spots[what][side];
        struct vec out = unit_vec(for_side(OUT[what], side)), had = plus(turn_vec(s->round[bone], spot->at), s->at[bone]);
        double most = long_is(spot->out) > 0 ? inner(had, out) : -INFINITY, middle = s->at[s->is[on_side(THIGH, side)]].y + HIP_OVER_LEG * s->leg, thick = HIP_THICK;
        if (what == REACHES_CHEEK) {
            struct vec eye = s->at[s->is[EYE]], other = s->at[s->is[on_side(EYE, RIGHT)]];
            middle = eye.y - long_is(minus(eye, other)) * CHEEK_UNDER_EYE;
            thick = long_is(minus(eye, other)) * CHEEK_THICK;
        }
        for (int i = 0; i < skin->count; i++) {
            struct vec p = { at[i].x, at[i].y, at[i].z };
            if (inner(p, out) <= most || fabs(p.y - middle) > thick) continue;
            most = inner(p, out);
            *spot = (struct spot_on_her){ turn_vec(back(s->round[bone]), minus(p, s->at[bone])), turn_vec(back(s->round[bone]), out) };
        }
    }
    free(at);
}

void reach_spots(const struct character *c, struct reaching *her)
{
    struct skin skin;
    skin_choose_look(c, LOOK_FACE, &skin);
    find_spots(c, &skin, REACHES_CHEEK, HEAD, her);
    skin_free(&skin);
    skin_choose(c, skin_is_clothes, 0.001, 1, &skin);
    find_spots(c, &skin, REACHES_HIP, PELVIS, her);
    skin_free(&skin);
}

/* ---- One arm ---- */

/* In all figures an arm's bones lie along -x, an elbow bends about z, and a palm looks along y. */
static const struct vec PALM_LOOKS = { 0, 1, 0 };
static struct quat lies(struct vec along, struct vec hinge) { struct vec x = times(along, -1); return turn_of_axes(x, across(hinge, x), hinge); }

struct goal { struct vec at, palm, elbow; };         /* in the room: where the middle of the palm is to be, which way the palm looks, and to where the elbow goes */

static struct vec grip(const struct skeleton *s, int side) { return plus_times(times(s->place[s->is[on_side(FINGER, side)]], PALM), PALM_LOOKS, DEEP); }
static struct vec palm_at(const struct posed *p, int side)
{
    int hand = p->s->is[on_side(HAND, side)];
    return plus(p->at[hand], turn_vec(p->round[hand], grip(p->s, side)));
}
static struct vec palm_looks(const struct posed *p, int side) { return turn_vec(p->round[p->s->is[on_side(HAND, side)]], PALM_LOOKS); }

/* Turns the arm wholly for it. Gives back by how much it is too short, m. */
static double bend_for(struct posed *p, int side, const struct goal *g)
{
    const struct skeleton *s = p->s;
    int girdle = s->is[on_side(CLAVICLE, side)], hand_bone = s->is[on_side(HAND, side)];
    struct limb arm = limb_of(s, UPPER_ARM, side);
    struct vec line = line_of(shortest(minus(p->at[arm.end], p->at[girdle]), minus(g->at, p->at[girdle])));
    struct vec helps = times(unit_vec(line), fmin(long_is(line) * GIRDLE_SHARE, GIRDLE_MOST / DEGREES));
    p->turn[girdle] = unit_quat(both(back(p->round[s->parent[girdle]]), both(turn_of(helps), p->round[girdle])));
    posed_follow(p);

    double a = long_is(s->place[arm.lower]), b = long_is(s->place[arm.end]), lacks = 0;
    double most = sqrt(a * a + b * b + 2 * a * b * cos(BENT_LEAST / DEGREES)), least = sqrt(a * a + b * b + 2 * a * b * cos(BENT_MOST / DEGREES));
    struct vec from = p->at[arm.upper], fingers = minus(g->at, from);
    struct quat upper = NO_TURN, lower = NO_TURN, hand = NO_TURN;
    for (int i = 0; i < TRIES; i++) {
        struct vec x = times(unit_vec(without(fingers, g->palm)), -1);
        hand = turn_of_axes(x, g->palm, across(x, g->palm));
        struct vec whole = minus(minus(g->at, turn_vec(hand, grip(s, side))), from), way = unit_vec(whole), aside = unit_vec(without(g->elbow, way));
        double far = limit(long_is(whole), least, most), along = (a * a + far * far - b * b) / (2 * far);
        struct vec joint = plus(times(way, along), times(aside, sqrt(fmax(a * a - along * along, 0)))), hinge = across(aside, way);
        fingers = unit_vec(minus(times(way, far), joint));
        upper = lies(unit_vec(joint), hinge);
        lower = lies(fingers, hinge);
        lacks = fabs(long_is(whole) - far);
    }
    p->turn[arm.upper] = both(back(p->round[girdle]), upper);
    p->turn[arm.lower] = both(back(upper), lower);
    p->turn[hand_bone] = both(back(lower), hand);
    posed_follow(p);
    return lacks;
}

static const int PARTS[] = { CLAVICLE, UPPER_ARM, FOREARM, HAND };
enum { OF_ARM = 4 };

/* By what the arm's bones are turned when they are wholly there. A turn and the rest of the round the other way about come to the same, but the way there does not:
 * so it is chosen while the hand is held, and kept from frame to frame from there on, back to where it comes from and on to where it goes. Else an arm would flip over. */
struct way { bool begun; struct quat by[OF_ARM]; };

static struct quat share_of_way(struct quat by, double share)
{
    struct vec about = { by.x, by.y, by.z };
    double sine = long_is(about), half = atan2(sine, by.w);
    if (sine < 1e-9) return NO_TURN;
    about = times(about, sin(half * share) / sine);
    return (struct quat){ about.x, about.y, about.z, cos(half * share) };
}

static void put_arm(struct reaching *her, struct posed *p, int side, int f, const struct goal *g, double share, struct way *way, double *off)
{
    const struct skeleton *s = her->skeleton;
    struct quat was[OF_ARM];
    for (int i = 0; i < OF_ARM; i++) was[i] = p->turn[s->is[on_side(PARTS[i], side)]];
    double lacks = bend_for(p, side, g), wrist = 0;
    if (share >= 1) *off = fmax(*off, lacks);
    for (int i = 0; i < OF_ARM; i++) {
        int bone = s->is[on_side(PARTS[i], side)];
        struct quat by = both(p->turn[bone], back(was[i]));
        if (way->begun) by = near_to(by, way->by[i]);
        else if (PARTS[i] == HAND) by = wrist_way(by, was[i], s->turn[bone]);
        else by = near_to(by, NO_TURN);
        way->by[i] = by;
        by = share_of_way(by, share);
        if (PARTS[i] == HAND) wrist = wrist_turns(by, was[i]);
        moves_turn(her->moves, s, bone)[f] = p->turn[bone] = unit_quat(both(by, was[i]));
    }
    way->begun = share < 1;
    wrist_goes_along(s, her->moves, side, f, wrist);
    if (!her->share[side]) her->share[side] = room_for(her->moves->frames, sizeof *her->share[side]);
    her->share[side][f] = fmax(her->share[side][f], share);
}

/* ---- All of them ---- */

static bool is_back(const struct reach_text *one, const struct reach_text *other)
{
    return other->what == REACHES_HAND && one->dancer == other->other && one->side == other->other_side && one->other == other->dancer && one->other_side == other->side
        && one->frames.first <= other->frames.last && other->frames.first <= one->frames.last;
}

/* Two palms that meet look at one another as they do most while they are together: so a hand does not turn with what the reading shakes. */
static struct vec looks_while_held(const struct reaching *all, const struct reach_text *r, struct frames held)
{
    struct vec sum = { 0 };
    struct posed one, other;
    posed_begin(&one, all[r->dancer].skeleton);
    posed_begin(&other, all[r->other].skeleton);
    for (int f = max(held.first, 0); f <= min(held.last, all[r->dancer].moves->frames - 1); f++) {
        posed_take(&one, all[r->dancer].moves, f);
        posed_take(&other, all[r->other].moves, f);
        sum = plus(sum, minus(palm_looks(&one, r->side), palm_looks(&other, r->other_side)));
    }
    posed_end(&one);
    posed_end(&other);
    return long_is(sum) > 0 ? unit_vec(sum) : UPWARDS;
}

/* Half way between the two palms, or as near to that as both arms reach. */
static struct vec meeting(const struct posed *poses, const struct reaching *all, const struct reach_text *r)
{
    static const double ARM_REACHES = 0.95;    /* of its length: an elbow stays a little bent */
    enum { TIMES = 40 };                       /* first within one's reach, then within the other's, until both agree */
    const int who[] = { r->dancer, r->other }, side[] = { r->side, r->other_side };
    struct vec shoulder[2], palm[2];
    double far[2];
    for (int i = 0; i < 2; i++) {
        const struct skeleton *s = all[who[i]].skeleton;
        struct limb arm = limb_of(s, UPPER_ARM, side[i]);
        shoulder[i] = plus(poses[who[i]].at[arm.upper], all[who[i]].mark);
        palm[i] = plus(palm_at(&poses[who[i]], side[i]), all[who[i]].mark);
        far[i] = (long_is(s->place[arm.lower]) + long_is(s->place[arm.end]) + long_is(grip(s, side[i]))) * ARM_REACHES;
    }
    struct vec at = mix_vecs(palm[0], palm[1], 0.5);
    for (int time = 0; time < TIMES; time++) {
        struct vec within[2];
        for (int i = 0; i < 2; i++) {
            struct vec way = minus(at, shoulder[i]);
            within[i] = long_is(way) > far[i] ? plus_times(shoulder[i], unit_vec(way), far[i]) : at;
        }
        at = mix_vecs(within[0], within[1], 0.5);    /* of both alike, so that it is the same point whoever asks */
    }
    return at;
}

static struct goal goal_of(const struct reaching *all, const struct posed *poses, const struct reach_text *r, bool mutual, struct vec looks)
{
    const struct reaching *her = &all[r->dancer];
    const struct posed *p = &poses[r->dancer];
    int chest = her->skeleton->is[SPINE2];
    struct goal g = { .elbow = turn_vec(both(p->round[chest], back(her->skeleton->round[chest])), for_side(ELBOW[r->what], r->side)) };
    if (r->what != REACHES_HAND) {
        const struct spot_on_her *spot = &her->spots[r->what][r->side];
        int bone = her->skeleton->is[r->what == REACHES_CHEEK ? HEAD : PELVIS];
        g.at = plus(p->at[bone], turn_vec(p->round[bone], spot->at));
        g.palm = times(turn_vec(p->round[bone], spot->out), -1);
        return g;
    }
    const struct posed *other = &poses[r->other];
    g.at = minus(mutual ? meeting(poses, all, r) : plus(palm_at(other, r->other_side), all[r->other].mark), her->mark);
    g.palm = mutual ? looks : times(palm_looks(other, r->other_side), -1);
    return g;
}

static double is_there(const struct reach_text *r, int f)     /* 1 while the hand is held, 0 before it comes and after it has gone */
{
    double outside = fmax(fmax(r->frames.first - f, f - r->frames.last), 0);
    return eased(1 - outside / COMES);
}

/* From where the hand is held outwards, so that both ways begin with what was chosen there. */
static void put_line(struct reaching *her, struct posed *p, const struct reach_text *r, const struct goal *goals, const double *share, int frames, double *off)
{
    int held = (int)limit(r->frames.first, 0, frames - 1);
    struct way there = { false }, before = there;
    for (int f = held; f < frames && is_there(r, f) > 0; f++) {
        posed_take(p, her->moves, f);
        put_arm(her, p, r->side, f, &goals[f], share[f] * is_there(r, f), &there, off);
        if (f == held) { before = there; before.begun = true; }
    }
    for (int f = held - 1; f >= 0 && is_there(r, f) > 0; f--) {
        posed_take(p, her->moves, f);
        put_arm(her, p, r->side, f, &goals[f], share[f] * is_there(r, f), &before, off);
    }
}

void reach_put(struct reaching *all, int count, const struct reach_text *lines, int line_count, const double *share, int frames, double *off)
{
    struct posed *poses = room_for(count, sizeof *poses);
    struct goal **goals = room_for(line_count, sizeof *goals);
    bool *mutual = room_for(line_count, sizeof *mutual);
    struct vec *looks = room_for(line_count, sizeof *looks);
    for (int i = 0; i < count; i++) posed_begin(&poses[i], all[i].skeleton);
    for (int i = 0; i < line_count; i++) {
        off[i] = 0;
        goals[i] = room_for(frames, sizeof *goals[i]);
        for (int k = 0; k < line_count && lines[i].what == REACHES_HAND; k++) {
            if (!is_back(&lines[i], &lines[k])) continue;
            mutual[i] = true;
            looks[i] = looks_while_held(all, &lines[i], (struct frames){ max(lines[i].frames.first, lines[k].frames.first), min(lines[i].frames.last, lines[k].frames.last) });
        }
    }
    for (int f = 0; f < frames; f++) {                        /* all go by where the others were, whoever comes first */
        bool any = false;
        for (int i = 0; i < line_count; i++) any |= is_there(&lines[i], f) > 0;
        for (int i = 0; i < count && any; i++) posed_take(&poses[i], all[i].moves, f);
        for (int i = 0; i < line_count; i++) if (is_there(&lines[i], f) > 0) goals[i][f] = goal_of(all, poses, &lines[i], mutual[i], looks[i]);
    }
    for (int i = 0; i < line_count; i++) put_line(&all[lines[i].dancer], &poses[lines[i].dancer], &lines[i], goals[i], share, frames, &off[i]);
    for (int i = 0; i < count; i++) posed_end(&poses[i]);
    for (int i = 0; i < line_count; i++) free(goals[i]);
    free(poses);
    free(goals);
    free(mutual);
    free(looks);
}

void reach_free(struct reaching *all, int count)
{
    for (int i = 0; i < count; i++) for (int side = 0; side < SIDES; side++) free(all[i].share[side]);
}
