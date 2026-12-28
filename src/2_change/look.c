/* look.c: the kind of change in which she looks at somebody or something: the audience, a hand of hers, another dancer, or the floor ahead.
 * In:     whom or what she looks at
 * Out:    eyes, head and neck so, and her chest a little if it is asked for. The eyes go first and the head follows; what is only a little aside the eyes do alone. How her head
 *         leans to her side, and how it nods with the beat, stay as they were, and meanwhile her eyes stay on what she looks at, but for small jumps
 * Test:   tests/2_change/test_change_look.c */
#include "agreed.h"
#include "even.h"
#include "kinds.h"
#include "memory.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Where a face points: yaw to the audience's left as seen from above, 0 towards them; pitch upwards. Radians, but where degrees are said. */
struct aim { double yaw, pitch; };

/* What the game's animators do in the clips of the three, in 99 of 100 frames. */
static const struct aim NECK_HAS = { 0.15, 0.4 };            /* of the way of the head against the chest */
static const struct aim HEAD_GOES = { 60, 40 }, FREELY = { 45, 30 };    /* degrees against the chest: no further than the first; from the second on it falls behind, softly */
static const double UP_GOES = 65, UP_FREELY = 50;            /* the same for a look up. In the clips they seldom do that out of a bow, but anybody can: a neck bends back by so much */
static const double EYES_ASIDE = 7, EYES_UP = 3, EYES_DOWN = 10;        /* degrees in the head */
static const struct aim JUMPS = { 1.5, 0.8 };                /* degrees; so far at most the eyes of who looks at one thing for long jump off it, or she stares */
enum { RESTS = 50, RESTS_LESS = 25, JUMP_TAKES = 5 };        /* frames from one jump to the next, by how much that differs, and in how many it is done */

static const double CHEST_HAS = 0.12;                        /* of that way, by all three bones of her back, if the chest is asked for: more takes her arms along so far that hands miss what they touch */
static const double EYES_ALONE = 4;                          /* degrees; the head leaves so much of any way to the eyes, and all of a way that is much smaller. That is half of what eyes can, so that they can still go on from there */
enum { EYES_LEAD = 4, EYES_TAKE = 6 };                       /* frames; the head sets out so many after the eyes, and these are there after so many. A true eye takes 3 to 5 */
static const double SLOW = 12;                               /* frames, the sigma of a bell curve: what goes to and fro within a beat stays hers, and what goes slower is where she looks */
static const double NODS = 8;                                /* degrees; no more than that of it, for beyond that it is no nod but a turn of the head */
static const double HEAD_EVENED = 5;                         /* frames; the same for a hand or a face that she looks at: only her eyes follow each shake of it */
static const double FLOOR_AHEAD = 2.5;                       /* m; some steps ahead, and so some 30 degrees down */
static const double FAST = 650;                              /* degrees a second; so fast the heads of all three go as they turn back in a run, 380 in their dancing clip. What is faster is told */

static const int CARRY_HEAD[] = { SPINE, SPINE1, SPINE2, NECK, HEAD };    /* a parent before its child */
enum { CARRIERS = _countof(CARRY_HEAD), CHEST_BONES = 3 };

/* ---- Directions ---- */

static struct aim aim_of(struct vec way) { return (struct aim){ atan2(way.x, way.z), atan2(way.y, hypot(way.x, way.z)) }; }
static struct quat turn_of_aim(struct aim a) { return both(turn_up(a.yaw), turn_of((struct vec){ -a.pitch, 0, 0 })); }
static struct aim mix_aims(struct aim a, struct aim b, struct aim share) { return (struct aim){ a.yaw + (b.yaw - a.yaw) * share.yaw, a.pitch + (b.pitch - a.pitch) * share.pitch }; }
/* As it is up to the first, and then less and less more, never beyond the second. */
static double held_back(double x, double freely, double most)
{
    double over = fabs(x) - freely;
    return over <= 0 ? x : copysign(freely + (most - freely) * tanh(over / (most - freely)), x);
}
/* How a bone is turned in the room, seen from how she was built, where she faces the audience upright. */
static struct quat from_built(const struct posed *p, int bone) { return both(p->round[bone], back(p->s->round[bone])); }
static struct vec ahead_of(const struct posed *p, int part) { return turn_vec(from_built(p, p->s->is[part]), (struct vec){ 0, 0, 1 }); }
static struct vec eyes_at(const struct posed *p) { return mix_vecs(p->at[p->s->is[EYE]], p->at[p->s->is[on_side(EYE, RIGHT)]], 0.5); }

/* A row that goes on from frame to frame without a leap of a whole round, from the middle of the change outwards; like: what it is near to there. */
static void go_on_round(struct aim *row, int count, double like)
{
    int middle = count / 2;
    row[middle].yaw = like + same_round(row[middle].yaw - like);
    for (int f = middle + 1; f < count; f++) row[f].yaw = row[f - 1].yaw + same_round(row[f].yaw - row[f - 1].yaw);
    for (int f = middle - 1; f >= 0; f--) row[f].yaw = row[f + 1].yaw + same_round(row[f].yaw - row[f + 1].yaw);
}

/* ---- What she looks at ---- */

enum looked_at { AT_AUDIENCE, AT_LEFT_HAND, AT_RIGHT_HAND, AT_FLOOR, AS_BEFORE, AT_DANCER };
struct looked { enum looked_at what; int other; struct aim off; };    /* other: which dancer; off: by how much her face points beside it while her eyes are on it */

static bool find_off(const char *words, struct aim *off)     /* left, right, up or down, as the audience sees it, and how many degrees; one of them after another, or none */
{
    static const struct { const char *word; struct aim way; } WAYS[] = { { "left", { 1, 0 } }, { "right", { -1, 0 } }, { "up", { 0, 1 } }, { "down", { 0, -1 } } };
    static const double MOST = 60;                           /* degrees; further aside eyes give up */
    char word[8];
    double much;
    for (int end = 0; words[strspn(words, " ")]; words += end, end = 0) {
        int i = 0;
        if (sscanf(words, " %7s %lf%n", word, &much, &end) != 2 || !end || !(much > 0 && much <= MOST)) return false;
        while (i < _countof(WAYS) && strcmp(word, WAYS[i].word)) i++;
        if (i == _countof(WAYS)) return false;
        off->yaw += WAYS[i].way.yaw * much / DEGREES;
        off->pitch += WAYS[i].way.pitch * much / DEGREES;
    }
    return true;
}
static bool find_looked_at(const struct change *c, const char *words, struct looked *at, char *why)
{
    static const char *const WORDS[AT_DANCER] = { "audience", "left-hand", "right-hand", "down", "read" };
    const struct dance_text *t = c->text;
    char word[TEXT_ROOM];
    int i = 0, end = 0;
    *at = (struct looked){ 0 };
    if (sscanf(words, " %63s%n", word, &end) != 1 || !end || !find_off(words + end, &at->off)) return refuse(why, "look needs %s", c->kind->needs);
    while (i < AT_DANCER && strcmp(word, WORDS[i])) i++;
    at->what = (enum looked_at)i;
    if (i < AT_DANCER) return true;
    while (at->other < t->dancer_count && strcmp(word, t->dancers[at->other].name)) at->other++;
    if (at->other == c->dancer) return refuse(why, "she cannot look at herself; left-hand and right-hand are her hands.");
    return at->other < t->dancer_count || refuse(why, "look needs %s", c->kind->needs);
}

/* From between her eyes to what she looks at, in each frame. */
static void find_ways(const struct change *c, enum looked_at what, int other, struct vec *ways)
{
    const struct vec audience = { 0, LOOKED_AT_UP + AUDIENCE_DISTANCE * sin(AUDIENCE_TILT), AUDIENCE_DISTANCE * cos(AUDIENCE_TILT) };
    const struct dance_text *t = c->text;
    struct vec mark = { t->dancers[c->dancer].mark_x, 0, t->dancers[c->dancer].mark_z };
    struct posed p, there = { 0 };
    struct moves goes = { 0 };
    const struct body *seen = what == AS_BEFORE ? c->sources[c->dancer].bodies[c->outfit] : what == AT_DANCER ? c->sources[other].bodies[OUTFIT_DEFAULT] : NULL;
    posed_begin(&p, &c->her->s);
    if (seen) {
        body_take(seen, c->when.all.first - c->sources[c->dancer].begins, c->count, &goes);
        posed_begin(&there, &seen->s);
    }
    for (int f = 0; f < c->count; f++) {
        posed_take(&p, c->was, f);
        if (seen) posed_take(&there, &goes, f);
        struct vec eyes = eyes_at(&p), chest = ahead_of(&p, SPINE2);
        if (what == AT_AUDIENCE) ways[f] = minus(minus(audience, mark), eyes);
        else if (what == AT_FLOOR) ways[f] = plus_times((struct vec){ 0, -eyes.y, 0 }, unit_vec((struct vec){ chest.x, 0, chest.z }), FLOOR_AHEAD);
        else if (what == AS_BEFORE) ways[f] = ahead_of(&there, HEAD);
        else if (what == AT_DANCER) ways[f] = minus(plus(eyes_at(&there), (struct vec){ t->dancers[other].mark_x - mark.x, 0, t->dancers[other].mark_z - mark.z }), eyes);
        else ways[f] = minus(p.at[c->her->s.is[on_side(KNUCKLE, what == AT_LEFT_HAND ? LEFT : RIGHT)]], eyes);
    }
    if (seen) { posed_end(&there); moves_free(&goes); }
    posed_end(&p);
}

/* ---- How her head gets there ---- */

/* goal: at first where she would look exactly; then where her face points if the change is wholly there. Gives back by how many degrees it falls short at most, as her chest faces too far away from there.
 * nods: where it pointed before any change. What goes to and fro in that is taken over; by it, and not by was, as a line above may have her look elsewhere until just now. */
static double find_goal(const struct change *c, const struct aim *nods, const struct aim *was, const struct aim *chest, struct aim *goal)
{
    struct aim *slow = room_for(c->count, sizeof *slow), *even = room_for(c->count, sizeof *even), *own = room_for(c->count, sizeof *own);
    double lacks = 0;
    for (int f = 0; f < c->count; f++) {
        struct aim off = { (goal[f].yaw - chest[f].yaw) * DEGREES, (goal[f].pitch - chest[f].pitch) * DEGREES };
        struct aim can = { held_back(off.yaw, FREELY.yaw, HEAD_GOES.yaw), off.pitch > 0 ? held_back(off.pitch, UP_FREELY, UP_GOES) : held_back(off.pitch, FREELY.pitch, HEAD_GOES.pitch) };
        if (f + c->when.all.first >= c->when.whole.first && f + c->when.all.first <= c->when.whole.last) lacks = fmax(lacks, hypot(off.yaw - can.yaw, off.pitch - can.pitch));
        goal[f] = (struct aim){ chest[f].yaw + can.yaw / DEGREES, chest[f].pitch + can.pitch / DEGREES };
    }
    even_columns(&was->yaw, c->count, 2, SLOW, true, &slow->yaw);
    even_columns(&nods->yaw, c->count, 2, SLOW, true, &own->yaw);
    even_columns(&goal->yaw, c->count, 2, HEAD_EVENED, true, &even->yaw);
    for (int f = 0; f < c->count; f++) {
        struct aim goes = { even[f].yaw - slow[f].yaw, even[f].pitch - slow[f].pitch };
        double aside = hypot(goes.yaw, goes.pitch) * DEGREES, head = aside > 0 ? 1 - EYES_ALONE * tanh(aside / EYES_ALONE) / aside : 0;
        goal[f].yaw = slow[f].yaw + goes.yaw * head + held_back((nods[f].yaw - own[f].yaw) * DEGREES, 0, NODS) / DEGREES;
        goal[f].pitch = slow[f].pitch + goes.pitch * head + held_back((nods[f].pitch - own[f].pitch) * DEGREES, 0, NODS) / DEGREES;
    }
    free(slow);
    free(even);
    free(own);
    return lacks;
}

/* Where the head is taken from one direction to another, each bone below it does its share. */
static void turn_carriers(const struct change *c, struct posed *p, struct aim was, struct aim to)
{
    struct quat round[CARRIERS], from = back(turn_of_aim(was));
    const bool chest = change_asks(c, CHANGES_CHEST);
    const double back_has = chest ? CHEST_HAS : 0, rest = 1 - back_has;
    for (int k = 0; k < CARRIERS; k++) round[k] = p->round[p->s->is[CARRY_HEAD[k]]];
    for (int k = chest ? 0 : CHEST_BONES; k < CARRIERS; k++) {
        int bone = p->s->is[CARRY_HEAD[k]];
        double below = back_has * min(k + 1, CHEST_BONES) / CHEST_BONES;
        struct aim share = CARRY_HEAD[k] == HEAD ? (struct aim){ 1, 1 } : CARRY_HEAD[k] == NECK ? (struct aim){ below + rest * NECK_HAS.yaw, below + rest * NECK_HAS.pitch } : (struct aim){ below, below };
        struct quat by = both(turn_of_aim(mix_aims(was, to, share)), from);
        body_turn(p, bone, both(both(by, round[k]), back(p->round[bone])));
    }
}

/* ---- Her eyes ---- */

/* Of 1: how much they are there. They are there before the head has set out, and go first again. Also where the head goes only half of the way, they go as far as they can. */
static double eyes_there(const struct change *c, int frame)
{
    double comes = when_from_the_start(&c->when) ? 1 : eased((double)(frame - c->when.all.first) / EYES_TAKE), goes = 1 - eased((double)(frame - c->when.whole.last) / EYES_TAKE);
    return comes * goes;
}

/* From -1 to 1, as if by chance, but the same each time. */
static double by_chance(uint32_t nth, uint32_t what)
{
    uint32_t x = nth * 2654435761u ^ what * 2246822519u;    /* two large odd numbers without a pattern, as such mixing needs */
    x = (x ^ x >> 15) * 3266489917u;
    x ^= x >> 13;
    return x / 2147483647.5 - 1;
}
/* How far her eyes have jumped off what she looks at, in degrees. By the frame of the timeline, so that a line goes on where another ends; and not all of the dancers jump at once. */
static struct aim jumped_off(int dancer, int frame)
{
    enum { IN_TURN, UP_AND_DOWN, WHEN, OF_ONE };
    int nth = frame / RESTS;
    double after = frame - (nth * RESTS + (by_chance(nth, dancer * OF_ONE + WHEN) + 1) / 2 * RESTS_LESS);
    struct aim is[2];                                        /* before this jump, and after it */
    for (int k = 0; k < 2; k++) is[k] = (struct aim){ JUMPS.yaw * by_chance(nth - 1 + k, dancer * OF_ONE + IN_TURN), JUMPS.pitch * by_chance(nth - 1 + k, dancer * OF_ONE + UP_AND_DOWN) };
    double done = eased(after / JUMP_TAKES);
    return mix_aims(is[0], is[1], (struct aim){ done, done });
}

/* Each eye looks from its head towards that way, as far as it can. Behind her there is nothing that eyes could turn to. */
static void turn_eyes(struct posed *p, struct vec way, struct aim off, double share)
{
    static const double ASIDE = 60, BEHIND = 120;            /* degrees off where the face points: from the first on they give up, by the second they look ahead */
    const struct skeleton *s = p->s;
    struct quat head = from_built(p, s->is[HEAD]);
    struct aim to = aim_of(turn_vec(back(head), way));
    double yaw = to.yaw * DEGREES, pitch = to.pitch * DEGREES, gives_up = fades(fabs(yaw), ASIDE, BEHIND);
    struct aim can = { held_back(yaw * gives_up + off.yaw, 0, EYES_ASIDE) / DEGREES, held_back(pitch * gives_up + off.pitch, 0, pitch > 0 ? EYES_UP : EYES_DOWN) / DEGREES };
    for (int side = 0; side < SIDES; side++) {
        int eye = s->is[on_side(EYE, side)];
        struct quat round = both(both(head, turn_of_aim(can)), s->round[eye]);
        p->turn[eye] = mix_quats(p->turn[eye], unit_quat(both(back(p->round[s->parent[eye]]), round)), share);
    }
}

/* ---- The change ---- */

static bool make_look(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    struct looked at;
    int n = c->count, fast_at = 0, lowest = change_asks(c, CHANGES_CHEST) ? 0 : CHEST_BONES;
    if (!change_asks(c, CHANGES_HEAD) || (c->line->parts & ~(1u << CHANGES_HEAD | 1u << CHANGES_CHEST))) return refuse(why, "look is for head, or for chest,head if her chest is to help.");
    if (!find_looked_at(c, words, &at, why)) return false;
    struct vec *ways = room_for(n, sizeof *ways);
    struct aim *was = room_for(n, sizeof *was), *chest = room_for(n, sizeof *chest), *goal = room_for(n, sizeof *goal), *nods = room_for(n, sizeof *nods), before = { 0 };
    double *share = room_for(n, sizeof *share), fastest = 0;
    struct moves untouched;
    struct posed p;
    posed_begin(&p, s);
    find_ways(c, at.what, at.other, ways);
    body_take(c->sources[c->dancer].bodies[c->outfit], c->when.all.first - c->sources[c->dancer].begins, n, &untouched);
    for (int f = 0; f < n; f++) {
        posed_take(&p, c->was, f);
        was[f] = aim_of(ahead_of(&p, HEAD));
        chest[f] = aim_of(ahead_of(&p, SPINE2));
        goal[f] = aim_of(ways[f]);
        goal[f].yaw += at.off.yaw;
        goal[f].pitch += at.off.pitch;
        posed_take(&p, &untouched, f);
        nods[f] = aim_of(ahead_of(&p, HEAD));
    }
    go_on_round(was, n, 0);
    go_on_round(nods, n, was[n / 2].yaw);
    go_on_round(chest, n, was[n / 2].yaw);
    go_on_round(goal, n, chest[n / 2].yaw);
    double lacks = find_goal(c, nods, was, chest, goal);
    int longer = max(c->when.whole.first - c->when.all.first, c->when.all.last - c->when.whole.last);
    when_share(&c->when, c->line->by, (double)EYES_LEAD / max(longer, 2 * EYES_LEAD), share);
    for (int f = 0; f < n; f++) {
        int frame = f + c->when.all.first;
        double eyes = eyes_there(c, frame);
        struct aim to = mix_aims(was[f], goal[f], (struct aim){ share[f], share[f] });
        double fast = f ? hypot(to.yaw - before.yaw, to.pitch - before.pitch) * DEGREES * FRAMES_A_SECOND : 0;
        if (fast > fastest) { fastest = fast; fast_at = frame; }
        before = to;
        if (share[f] == 0 && eyes == 0) continue;
        posed_take(&p, c->was, f);
        if (share[f] != 0) turn_carriers(c, &p, was[f], to);
        turn_eyes(&p, ways[f], jumped_off(c->dancer, frame), eyes);
        for (int k = lowest; share[f] != 0 && k < CARRIERS; k++) body_store(&p, s->is[CARRY_HEAD[k]], c->to, f);
        for (int side = 0; side < SIDES; side++) body_store(&p, s->is[on_side(EYE, side)], c->to, f);
    }
    bool right = fastest <= TURN_MAY_JUMP * FRAMES_A_SECOND || refuse(why, "her head would jump at frame %d; take more frames, or longer to come and to go.", fast_at);
    if (lacks > 1) change_tell(c, "her face falls short of it by up to %.0f degrees, as her chest faces too far away from there; ", lacks);
    if (fastest > FAST) change_tell(c, "her head goes by %.0f degrees a second at frame %d, faster than as she turns back in a run; ", fastest, fast_at);
    posed_end(&p);
    free(ways);
    free(was);
    free(chest);
    free(goal);
    free(nods);
    moves_free(&untouched);
    free(share);
    return right;
}
const struct kind KIND_LOOK = { "look", "whom or what she looks at: audience, left-hand, right-hand, down, another dancer's name, or read for where she looked before any change; and by how many degrees her face points left, right, up or down of it while her eyes are on it, if it does; for head, or chest,head, as in: head look audience, or: head look audience left 20 up 5",
                                AT_KEY_POSE, PART_BY_PART, FEET_KEEP_SPOTS, make_look };
