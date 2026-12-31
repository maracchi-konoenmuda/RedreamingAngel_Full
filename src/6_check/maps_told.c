/* maps_told.c: holds ours against the depth and facing maps of the rehearsal video, use by use, and tells where they disagree.
 * In:     the scene, with the chosen section; the list of the maps and the reading of the hands that the dance's text names
 * Out:    use by use the places to look at, with what the body estimate says of them, and how much could not be looked at and why
 * Test:   tests/6_check/test_maps_told.c
 *
 * Ours is measured on the dancer's body, held_against.h, so that a difference in build is none here. What the maps are good for: docs/adr/0013-depth-and-facing-maps-outrank-the-body-estimate.md. */
#include "maps_told.h"
#include "differs.h"
#include "even.h"
#include "memory.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>

/* ---- How much is told. The owner has not been asked about any of these numbers. ---- */

/* A joint is known to some 4 to 9 cm, and the hips that it is held against to about 5. */
static const struct use REACH = { "Shoulders, elbows, wrists and ankles further to the front or back of the hips than the dancer's", 0.12, "cm", 100, 5, MAP_EACH,
    "most places held when looked at beside the video; less than 18 cm at an ankle cannot be judged by eye" };
/* Of 118 stands that marks in the picture tell, the maps have half within 8, 90 of 100 within 18 and 95 within 23, wherever their two answers agree. */
static const struct use FEET = { "Feet that stand and point elsewhere than the dancer's", 20, "degrees", 1, 5, MAP_EACH,
    "most places held; the maps are no better at it than the body estimate" };
/* The surface of an open hand and the hand model are 23 apart in the middle; what a person sees at once begins about here. */
static const struct use PALMS = { "Open hands whose palm looks another way than the dancer's", 30, "degrees", 1, 3, HANDS_EACH,
    "little: hands are seldom seen open and flat enough, and map and hand model are often 20 degrees apart" };
/* 90 of 100 pictures are within 9 to 14 of the body estimate at the chest and within 12 to 22 at the hips, the furthest under a loose shirt. */
static const struct use TURNED = { "Chest and hips turned another way than the dancer's, seen from above", 20, "degrees", 1, 5, MAP_EACH,
    "the chest, yes; the hips, no: a loose shirt hangs before them, and no place held" };
/* 90 of 100 pictures are within 5 to 9 of the body estimate, once what a dancer's clothes make of it is taken off. */
static const struct use TIPPED = { "Chest tipped to the front or back otherwise than the dancer's", 12, "degrees", 1, 5, MAP_EACH,
    "little: no place could be made sure of by eye" };
/* 90 of 100 pictures are within 3 of ours: how high the joints are both have from the same picture. */
static const struct use ASIDE = { "Shoulders and hips tilted aside otherwise than the dancer's", 10, "degrees", 1, 5, MAP_EACH,
    "yes, but it is hardly the maps that say it: how high a joint is, the picture shows" };

enum { ROUND_IT = 2 };                           /* pictures before and after, of which the middle one is taken with them: one alone may be off */
enum { NOT_IN_TIME = 4 };                        /* frames; so much earlier or later ours may do the same: that is not for the maps to say */

enum { PATH_LONG = 1024 };                       /* letters */

struct at_work { const struct scene *scene; const struct on_maps *on; int dancer; const struct measured *measured; };

/* ---- What is asked of joints ---- */

typedef double (*measure_of)(const struct vec joints[JOINTS], int joint);
static struct vec middle(const struct vec j[JOINTS], int joint) { return mix_vecs(j[joint_of(joint, LEFT)], j[joint_of(joint, RIGHT)], 0.5); }
static double behind_hips(const struct vec j[JOINTS], int joint) { return j[joint].z - middle(j, THIGH).z; }
static double turned_to(const struct vec j[JOINTS], int joint) { return view_faces(j[joint_of(joint, LEFT)], j[joint_of(joint, RIGHT)]); }
static double tipped_back(const struct vec j[JOINTS], int joint)    /* to where the chest itself faces */
{
    const double faces = turned_to(j, joint) / DEGREES;
    const struct vec up = minus(middle(j, UPPER_ARM), middle(j, THIGH));
    return atan2(-(up.x * sin(faces) - up.z * cos(faces)), up.y) * DEGREES;
}
static double tilted(const struct vec j[JOINTS], int joint)    /* her left side up */
{
    const struct vec by = minus(j[joint_of(joint, LEFT)], j[joint_of(joint, RIGHT)]);
    return atan2(by.y, hypot(by.x, by.z)) * DEGREES;
}

/* ---- One row ---- */

struct row { double *is; enum why_not *why; };   /* what the maps have in each picture */
static struct row row_for(int count) { return (struct row){ room_for(count, sizeof(double)), room_for(count, sizeof(enum why_not)) }; }
static void row_free(struct row *r) { free(r->is); free(r->why); }

static double around(const struct row *r, int count, int i)    /* the middle one of those round it that are known */
{
    double those[2 * ROUND_IT + 1];
    int n = 0;
    for (int k = max(i - ROUND_IT, 0); k <= min(i + ROUND_IT, count - 1); k++) if (!r->why[k]) those[n++] = r->is[k];
    return middle_of(those, n);
}

/* What the clothes make of it: so far the maps are off the body estimate on the whole. That is no movement, and the estimate knows it better. */
static double clothes_make(const struct at_work *w, const struct row *r, measure_of of, int joint)
{
    enum { LEAST = 30 };                         /* pictures */
    double *off = room_for(w->on->count, sizeof *off);
    int n = 0;
    for (int i = 0; i < w->on->count; i++) {
        const struct held *h = on_maps_held(w->on, w->dancer, w->on->first + i * MAP_EACH);
        if (h && !r->why[i]) off[n++] = r->is[i] - of(h->theirs, joint);
    }
    const double make = n >= LEAST ? middle_of(off, n) : 0;
    free(off);
    return make;
}

static double from_to(double from, double to, bool goes_round) { return goes_round ? same_round((to - from) / DEGREES) * DEGREES : to - from; }
static void compare(const struct at_work *w, const struct row *r, measure_of of, int joint, bool goes_round, unsigned parts, const char *who, struct told *told)
{
    struct differs_at *row = room_for(w->on->count, sizeof *row);
    for (int i = 0; i < w->on->count; i++) {
        const int frame = w->on->first + i * MAP_EACH;
        const struct held *h = on_maps_held(w->on, w->dancer, frame);
        row[i].why = r->why[i];
        if (r->why[i] || !h) continue;
        const double maps = around(r, w->on->count, i);
        double least = INFINITY, most = -INFINITY;
        for (int k = -NOT_IN_TIME; k <= NOT_IN_TIME; k++) {
            const struct held *near_it = on_maps_held(w->on, w->dancer, frame + k);
            if (!near_it) continue;
            const double off = from_to(maps, of(near_it->worn, joint), goes_round);
            least = fmin(least, off);
            most = fmax(most, off);
        }
        row[i] = (struct differs_at){ MAPS_TELL, least > 0 ? least : most < 0 ? most : 0, maps, of(h->worn, joint), of(h->theirs, joint) };
    }
    differs_add(told, w->scene, w->dancer, parts, who, w->on->first, row, w->on->count);
    free(row);
}
static void name_part(const struct at_work *w, int side, const char *part, char who[WHO_ROOM])
{
    if (side == SOMEBODY) sprintf_s(who, WHO_ROOM, "%.80s's %s", w->scene->text->dancers[w->dancer].name, part);
    else scene_whose(w->scene, w->dancer, side, part, who);
}
static unsigned bit(int part) { return 1u << part; }

/* ---- Reach ---- */

/* How far away the hips are in each picture. Cloth hides them, above all a loose shirt that hangs forward, so three parts of the body say it: the hips themselves, and shoulders and legs, by how far these are from the hips in
 * the body estimate. The middle one counts, so that no part alone can be wrong in it. */
enum { BY_HIPS, BY_SHOULDERS, BY_LEGS, VOTES };
static double vote_of(const struct at_work *w, int i, int which)    /* NAN if the maps do not tell */
{
    static const int PARTS[VOTES][2] = { { THIGH, THIGH }, { UPPER_ARM, UPPER_ARM }, { CALF, FOOT } };
    static const double SAME_HIPS = 0.08;        /* m; if the two sides are further apart, the nearer one is of an arm before them */
    const struct on_map *m = &w->on->of[w->dancer][i];
    const struct held *h = on_maps_held(w->on, w->dancer, w->on->first + i * MAP_EACH);
    double at[2 * SIDES];
    int n = 0;
    for (int k = 0; h && k < (which == BY_LEGS ? 2 : 1); k++) for (int side = 0; side < SIDES; side++) {
        const int j = joint_of(PARTS[which][k], side);
        if (!m->joint_not[j]) at[n++] = m->joints[j].z - behind_hips(h->theirs, j);
    }
    return !n ? NAN : which == BY_HIPS && n == 2 && fabs(at[0] - at[1]) > SAME_HIPS ? fmax(at[0], at[1]) : middle_of(at, n);
}
static struct row hips_away(const struct at_work *w)
{
    enum { LEAST = 30 };                         /* pictures */
    struct row r = row_for(w->on->count);
    double *cloth = room_for(w->on->count, sizeof *cloth);
    int told = 0;
    for (int i = 0; i < w->on->count; i++) {
        const double off = vote_of(w, i, BY_HIPS) - (vote_of(w, i, BY_SHOULDERS) + vote_of(w, i, BY_LEGS)) / 2;
        if (!isnan(off)) cloth[told++] = off;
    }
    const double thick = told >= LEAST ? middle_of(cloth, told) : 0;    /* so far the dancer's clothes are off what they cover, on the whole */
    for (int i = 0; i < w->on->count; i++) {
        double votes[VOTES];
        int n = 0;
        for (int k = 0; k < VOTES; k++) {
            const double is = vote_of(w, i, k) - (k == BY_HIPS ? thick : 0);
            if (!isnan(is)) votes[n++] = is;
        }
        if (n) r.is[i] = middle_of(votes, n);
        else r.why[i] = w->on->of[w->dancer][i].joint_not[joint_of(THIGH, LEFT)];
    }
    free(cloth);
    return r;
}
static struct row away_from(const struct at_work *w, const struct row *hips, int joint)
{
    struct row r = row_for(w->on->count);
    for (int i = 0; i < w->on->count; i++) {
        const struct on_map *m = &w->on->of[w->dancer][i];
        r.why[i] = m->joint_not[joint] ? m->joint_not[joint] : hips->why[i];
        if (!r.why[i]) r.is[i] = m->joints[joint].z - hips->is[i];
    }
    return r;
}
static void look_at_reach(const struct at_work *w, struct told *told)
{
    static const struct { int joint; const char *name; int part; } ASKED[] = { { UPPER_ARM, "shoulder", CHANGES_LEFT_ARM }, { FOREARM, "elbow", CHANGES_LEFT_ARM }, { HAND, "wrist", CHANGES_LEFT_ARM }, { FOOT, "ankle", CHANGES_LEFT_LEG } };
    struct row hips = hips_away(w);
    for (int k = 0; k < _countof(ASKED); k++) for (int side = 0; side < SIDES; side++) {
        char who[WHO_ROOM];
        struct row r = away_from(w, &hips, joint_of(ASKED[k].joint, side));
        name_part(w, side, ASKED[k].name, who);
        compare(w, &r, behind_hips, joint_of(ASKED[k].joint, side), false, bit(ASKED[k].part + side), who, told);
        row_free(&r);
    }
    row_free(&hips);
}
static void before_or_behind(double m, char to[32]) { sprintf_s(to, 32, "%.0f %s", fabs(m) * REACH.units, m > 0 ? "behind" : "before"); }
static const char *since_when(double off, double estimate_off, double most)    /* whose fault it may be */
{
    return fabs(estimate_off) > most && estimate_off * off > 0 ? ", off as well: it was there before" : fabs(estimate_off) < fabs(off) / 2 ? ", near to the maps: it is ours" : "";
}
static void say_reach(const struct place_told *p, char what[PLACE_ROOM])
{
    char maps[32], ours[32], estimate[32];
    before_or_behind(p->worst.maps, maps);
    before_or_behind(p->worst.ours, ours);
    before_or_behind(p->worst.estimate, estimate);
    sprintf_s(what, PLACE_ROOM, " too far to the %s: %s the hips, by the maps %s; the body estimate %s%s", p->worst.off > 0 ? "back" : "front", ours, maps, estimate, since_when(p->worst.off, p->worst.estimate - p->worst.maps, REACH.most));
}

/* ---- Chest and hips ---- */

/* From the line between two shoulders or two hips, and from that between hips and shoulders. How the surface of the clothes looks was tried for it and is of no use: a shirt follows a quarter to two thirds of a turn, the line
 * all of it. */
static struct row trunk_by(const struct at_work *w, measure_of of, const int *needs, int count, int joint)
{
    struct row r = row_for(w->on->count);
    for (int i = 0; i < w->on->count; i++) {
        const struct on_map *m = &w->on->of[w->dancer][i];
        for (int k = 0; k < 2 * count && !r.why[i]; k++) r.why[i] = m->joint_not[joint_of(needs[k / 2], k % 2)];
        if (!r.why[i]) r.is[i] = of(m->joints, joint);
    }
    return r;
}
static void without_clothes(const struct at_work *w, struct row *r, measure_of of, int joint)
{
    const double make = clothes_make(w, r, of, joint);
    for (int i = 0; i < w->on->count; i++) r->is[i] -= make;
}
static void look_at_turned(const struct at_work *w, struct told *told)
{
    static const struct { int joint; const char *name; int part; } ASKED[] = { { UPPER_ARM, "chest", CHANGES_CHEST }, { THIGH, "hips", CHANGES_HIPS } };
    for (int t = 0; t < _countof(ASKED); t++) {
        char who[WHO_ROOM];
        struct row r = trunk_by(w, turned_to, &ASKED[t].joint, 1, ASKED[t].joint);
        without_clothes(w, &r, turned_to, ASKED[t].joint);
        name_part(w, SOMEBODY, ASKED[t].name, who);
        compare(w, &r, turned_to, ASKED[t].joint, true, bit(ASKED[t].part), who, told);
        row_free(&r);
    }
}
static void look_at_tipped(const struct at_work *w, struct told *told)
{
    static const int NEEDS[] = { UPPER_ARM, THIGH };
    char who[WHO_ROOM];
    struct row r = trunk_by(w, tipped_back, NEEDS, _countof(NEEDS), UPPER_ARM);
    without_clothes(w, &r, tipped_back, UPPER_ARM);
    name_part(w, SOMEBODY, "chest", who);
    compare(w, &r, tipped_back, UPPER_ARM, true, bit(CHANGES_CHEST), who, told);
    row_free(&r);
}
static void look_at_tilted(const struct at_work *w, struct told *told)
{
    static const struct { int joint; const char *name; int part; } ASKED[] = { { UPPER_ARM, "shoulders", CHANGES_CHEST }, { THIGH, "hips", CHANGES_HIPS } };
    for (int t = 0; t < _countof(ASKED); t++) {
        char who[WHO_ROOM];
        struct row r = trunk_by(w, tilted, &ASKED[t].joint, 1, ASKED[t].joint);
        name_part(w, SOMEBODY, ASKED[t].name, who);
        compare(w, &r, tilted, ASKED[t].joint, true, bit(ASKED[t].part), who, told);
        row_free(&r);
    }
}
static void say_angles(const struct place_told *p, const char *first, const struct use *use, char what[PLACE_ROOM])
{
    const double was = from_to(p->worst.maps, p->worst.estimate, true);
    sprintf_s(what, PLACE_ROOM, "%s: %.0f, by the maps %.0f; the body estimate %.0f%s", first, p->worst.ours, p->worst.maps, p->worst.estimate, since_when(p->worst.off, was, use->most));
}
static void say_turned(const struct place_told *p, char what[PLACE_ROOM]) { say_angles(p, p->worst.off > 0 ? " too far to the right of the picture" : " too far to the left of the picture", &TURNED, what); }
static void say_tipped(const struct place_told *p, char what[PLACE_ROOM]) { say_angles(p, p->worst.off > 0 ? " too far to the back" : " too far to the front", &TIPPED, what); }
static void say_tilted(const struct place_told *p, char what[PLACE_ROOM]) { say_angles(p, p->worst.off > 0 ? ", the left side too high" : ", the right side too high", &ASIDE, what); }

/* ---- Feet ---- */

struct mean_way { double x, y; int count; };     /* of angles, which go round */
static void add_way(struct mean_way *m, double degrees) { m->x += cos(degrees / DEGREES); m->y += sin(degrees / DEGREES); m->count++; }
static double mean_of(const struct mean_way *m) { return atan2(m->y, m->x) * DEGREES; }
static double foot_way(const struct vec j[JOINTS], int side) { const struct vec by = minus(j[joint_of(TOE, side)], j[joint_of(FOOT, side)]); return atan2(by.x, -by.z) * DEGREES; }

/* So many pictures of one stand: a single one of a shoe is too unsure. */
static struct differs_at compare_stand(const struct at_work *w, int side, int first, int after)
{
    static const double AGREE = 25;              /* degrees; between the shoe's long way and the line from ankle to ball. Where they do, 95 of 100 stands are as near as that to what marks in the picture say, else hardly half */
    struct mean_way shoe = { 0 }, line = { 0 }, ours = { 0 }, estimate = { 0 };
    for (int i = first; i < after; i++) {
        const struct on_map *m = &w->on->of[w->dancer][i];
        const int frame = w->on->first + i * MAP_EACH;
        const struct held *h = on_maps_held(w->on, w->dancer, frame);
        if (!h) continue;
        if (m->has_shoe[side]) add_way(&shoe, m->shoe[side]);
        if (!m->joint_not[joint_of(FOOT, side)] && !m->joint_not[joint_of(TOE, side)]) add_way(&line, foot_way(m->joints, side));
        add_way(&ours, w->measured->points[side][frame]);
        add_way(&estimate, foot_way(h->theirs, side));
    }
    if (shoe.count < FEET.least || line.count < FEET.least) return (struct differs_at){ IS_COVERED };
    const double apart = from_to(mean_of(&line), mean_of(&shoe), true), maps = mean_of(&line) + apart / 2;
    if (fabs(apart) > AGREE) return (struct differs_at){ NOT_AGREED };
    return (struct differs_at){ MAPS_TELL, from_to(maps, mean_of(&ours), true), from_to(0, maps, true), mean_of(&ours), mean_of(&estimate) };
}
static void look_at_feet(const struct at_work *w, struct told *told)
{
    enum { AROUND_IT = FRAMES_A_SECOND / MAP_EACH / 2 };    /* pictures before and after of the same stand: a second in all, as a foot may turn while it stands. Half of that gave twice as many places, most of them noise */
    struct differs_at *row = room_for(w->on->count, sizeof *row);
    for (int side = 0; side < SIDES; side++) {
        char who[WHO_ROOM];
        for (int i = 0, after; i < w->on->count; i = after) {
            after = i + 1;
            const struct on_map *m = w->on->of[w->dancer];
            if (!m[i].stands[side]) { row[i] = (struct differs_at){ m[i].joint_not[joint_of(FOOT, side)] <= IS_HIDDEN && m[i].joint_not[joint_of(FOOT, side)] ? m[i].joint_not[joint_of(FOOT, side)] : IN_THE_AIR }; continue; }
            while (after < w->on->count && m[after].stands[side]) after++;
            for (int k = i; k < after; k++) row[k] = compare_stand(w, side, max(i, k - AROUND_IT), min(after, k + AROUND_IT + 1));
        }
        name_part(w, side, "foot", who);
        differs_add(told, w->scene, w->dancer, bit(CHANGES_LEFT_FOOT + side), who, w->on->first, row, w->on->count);
    }
    free(row);
}
static void say_foot(const struct place_told *p, char what[PLACE_ROOM]) { say_angles(p, p->worst.off > 0 ? " points too far to the right of the picture" : " points too far to the left of the picture", &FEET, what); }

/* ---- Palms ---- */

static double apart(struct vec a, struct vec b) { return acos(limit(inner(a, b), -1, 1)) * DEGREES; }
static struct vec our_palm(const struct at_work *w, int side, int frame)    /* in the studio, which our stage is turned round to */
{
    const struct vector it = w->measured->palms[side][min(max(frame, 0), w->measured->frames - 1)];
    return vec_is(-it.x, it.y, -it.z);
}
static void look_at_palms(const struct at_work *w, const struct hands *hands, struct told *told)
{
    static const double MODEL_SAYS_SO = 15;      /* degrees; if the hand model has it nearer to ours than this, the two are only unsure between them */
    const int begins = dance_text_frame(w->scene->text->begins);
    int first = 0;
    while (first < w->on->count && (w->on->first + first * MAP_EACH + begins - hands->head->first) % HANDS_EACH) first++;
    struct differs_at *row = room_for(w->on->count, sizeof *row);
    for (int side = 0; side < SIDES; side++) {
        char who[WHO_ROOM];
        int count = 0;
        for (int i = first; i < w->on->count; i += HANDS_EACH / MAP_EACH, count++) {
            const struct on_map *m = &w->on->of[w->dancer][i];
            const int frame = w->on->first + i * MAP_EACH;
            const struct held *h = on_maps_held(w->on, w->dancer, frame);
            row[count] = (struct differs_at){ m->palm_not[side] };
            if (m->palm_not[side] || !h || !w->measured->palms[side]) { if (!m->palm_not[side]) row[count].why = NOT_BY_THE_VIDEO; continue; }
            double maps = INFINITY, model = INFINITY;
            for (int k = -NOT_IN_TIME; k <= NOT_IN_TIME; k++) {
                maps = fmin(maps, apart(our_palm(w, side, frame + k), m->palms[side]));
                model = fmin(model, apart(our_palm(w, side, frame + k), m->models_palm[side]));
            }
            row[count] = (struct differs_at){ MAPS_TELL, model < MODEL_SAYS_SO ? 0 : maps, 0, model, h->laid->palms[side] ? apart(h->laid->palms[side][h->picture], m->palms[side]) : NAN };
        }
        name_part(w, side, "palm", who);
        differs_add(told, w->scene, w->dancer, bit(CHANGES_LEFT_HAND + side), who, w->on->first + first * MAP_EACH, row, count);
    }
    free(row);
}
static void say_palm(const struct place_told *p, char what[PLACE_ROOM])
{
    char estimate[64] = "says nothing of it";
    if (!isnan(p->worst.estimate)) sprintf_s(estimate, sizeof estimate, "is %.0f off%s", p->worst.estimate, since_when(p->worst.off, p->worst.estimate, PALMS.most));
    sprintf_s(what, PLACE_ROOM, " is turned off the dancer's by the maps, by %.0f by the hand model; the body estimate %s", p->worst.ours, estimate);
}

/* ---- All of it ---- */

static const char *open_all(const struct scene *s, struct maps *maps, struct hands *hands, bool *has_hands, char *why)    /* NULL if the maps are there */
{
    static char says[2 * REASON_ROOM];
    char no_hands[REASON_ROOM] = "";
    wchar_t path[PATH_LONG];
    if (!s->text->maps[0]) return "as the dance's text has no line \"maps\"";
    _snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s", s->data, s->text->maps);
    if (!maps_open(path, maps, why)) { sprintf_s(says, sizeof says, "as they cannot be used: %s", why); return says; }
    _snwprintf_s(path, _countof(path), _TRUNCATE, L"%s/%s", s->data, s->text->hands_read);
    *has_hands = s->text->hands_read[0] && hands_open(path, hands, no_hands);
    if (!s->text->hands_read[0]) strcpy_s(why, REASON_ROOM, "the dance's text has no line \"hands-read\"");
    else if (!*has_hands) _snprintf_s(why, REASON_ROOM, _TRUNCATE, "%ls: %s", s->text->hands_read, no_hands);
    return NULL;
}

void maps_told_say(const struct scene *s)
{
    struct maps maps = { 0 };
    struct hands hands = { 0 };
    struct on_maps on;
    struct told told[] = { { &REACH }, { &FEET }, { &PALMS }, { &TURNED }, { &TIPPED }, { &ASIDE } };
    static const says_place SAYS[] = { say_reach, say_foot, say_palm, say_turned, say_tipped, say_tilted };
    const struct measured *measured[MOST_DANCERS] = { NULL };
    char no_hands[REASON_ROOM] = "", why[REASON_ROOM];
    bool has_hands = false;
    printf("No faults, but places to see: what the depth and facing maps of the video say\n");
    const char *not_there = open_all(s, &maps, &hands, &has_hands, no_hands);
    for (int who = 0; who < s->text->dancer_count; who++) if (s->bodies[who][OUTFIT_DEFAULT].is_there) measured[who] = &s->measured[who][OUTFIT_DEFAULT];
    if (not_there) printf("  the maps were NOT LOOKED AT, %s\n", not_there);
    else if (!on_maps_take(s, &maps, has_hands ? &hands : NULL, measured, &on, why)) printf("  the maps were NOT LOOKED AT, as one of them cannot be used: %s\n", why);
    else {
        for (int who = 0; who < s->text->dancer_count; who++) {
            const struct at_work w = { s, &on, who, measured[who] };
            if (!measured[who]) { printf("  %s was not looked at, %s\n", s->text->dancers[who].name, s->bodies[who][OUTFIT_DEFAULT].why); continue; }
            look_at_reach(&w, &told[0]);
            look_at_feet(&w, &told[1]);
            if (has_hands) look_at_palms(&w, &hands, &told[2]);
            look_at_turned(&w, &told[3]);
            look_at_tipped(&w, &told[4]);
            look_at_tilted(&w, &told[5]);
        }
        for (int k = 0; k < _countof(told); k++) {
            if (told[k].use == &PALMS && !has_hands) printf("  %s: NOT LOOKED AT, as there is no reading of the hands that tells palm from back: %s\n", PALMS.what, no_hands);
            else differs_say(&told[k], s->text, SAYS[k]);
        }
        on_maps_free(&on);
    }
    for (int k = 0; k < _countof(told); k++) told_free(&told[k]);
    if (has_hands) hands_close(&hands);
    maps_close(&maps);
    printf("\n");
}
