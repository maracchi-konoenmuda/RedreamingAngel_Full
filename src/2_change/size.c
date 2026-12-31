/* size.c: the kinds of change in which a move is larger or smaller, her steps longer or shorter, or an arc wider or flatter.
 * In:     how many times as large; the pose that stays, or the straight way between two
 * Out:    how she goes then. A turn grows by the line about which it goes, and a place by how far it is from where it was in that pose
 * Test:   tests/2_change/test_change.c */
#include "kinds.h"
#include "memory.h"
#include "said_words.h"
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double LARGEST = 5;                     /* times; far beyond what a body can do */

static bool read_size(const struct change *c, const char *words, double *larger, char *why)
{
    int end = 0;
    return (sscanf(words, " %lf %n", larger, &end) == 1 && end && !words[end] && *larger >= 0 && *larger <= LARGEST) || refuse(why, "%s needs %s", c->kind->word, c->kind->needs);
}

/* ---- size: about a pose ---- */

static void grow_turns(const struct change *c, int bone, struct quat about, int begins, double larger)
{
    struct on_parent *to = other_rows(c->to, bone);  /* still as it was */
    struct quat *by = room_for(c->count, sizeof *by);
    for (int f = 0; f < c->count; f++) by[f] = both(to[f].turn, back(about));
    by[begins] = near_to(by[begins], NO_TURN);
    for (int f = begins + 1; f < c->count; f++) by[f] = near_to(by[f], by[f - 1]);
    for (int f = begins - 1; f >= 0; f--) by[f] = near_to(by[f], by[f + 1]);
    for (int f = 0; f < c->count; f++) if (!same_quat(to[f].turn, about)) to[f].turn = unit_quat(both(body_share(by[f], larger), about));
    free(by);
}

/* Legs go by their feet; and hair and clothes, which hang on her trunk and head, swing by themselves. */
static bool grows(const struct change *c, int bone)
{
    int part = c->her->part[bone];
    if (part == CHANGES_LEFT_ARM || part == CHANGES_RIGHT_ARM || part == CHANGES_LEFT_HAND || part == CHANGES_RIGHT_HAND) return true;
    return c->her->s.nth[bone] >= 0 && part != OF_NO_PART && part < CHANGES_LEFT_LEG;
}
/* The small bones of an arm go by how it is bent, not so many times as far. */
static void follow_arm(struct change *c, int side)
{
    struct posed p;
    struct quat before[LIMB_JOINTS];
    posed_begin(&p, &c->her->s);
    for (int f = 0; f < c->count; f++) {
        const struct on_parent *was = danced_at(c->was, f);
        other_pose(&p, c->to, f);
        for (int k = 0, bone; small_is_on(c->small_ones, ARMS, side, k, &bone); k++) { p.place[bone] = was[bone].place; p.turn[bone] = was[bone].turn; }
        for (int j = 0; j < LIMB_JOINTS; j++) before[j] = was[small_joint(c->small_ones, ARMS, side, j)].turn;
        small_follow(c->small_ones, ARMS, side, before, &p);
        for (int k = 0, bone; small_is_on(c->small_ones, ARMS, side, k, &bone); k++) other_store(&p, bone, c->to, f);
    }
    posed_end(&p);
}

static bool make_size(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    struct posed p;
    double larger;
    int frame;
    if (!read_size(c, words, &larger, why)) return false;
    if (c->line->about == NOT_SAID) return refuse(why, "size needs which pose stays as it is: about key, about before, or about and a frame.");
    if (!change_about(c, NO_FRAME, &frame, why)) return false;
    posed_begin(&p, s);
    change_pose_at(c, frame, &p);
    int begins = max(0, min(frame - c->when.all.first, c->count - 1));
    for (int i = 0; larger != 1 && i < s->count; i++) {
        if (!grows(c, i)) continue;
        if (c->was->turned[i]) grow_turns(c, i, p.turn[i], begins, larger);
        if (!c->was->placed[i]) continue;
        struct on_parent *to = other_rows(c->to, i);
        for (int f = 0; f < c->count; f++) if (!same_vec(to[f].place, p.place[i])) to[f].place = plus_times(p.place[i], minus(to[f].place, p.place[i]), larger);
    }
    for (int side = 0; larger != 1 && side < SIDES; side++) {
        if (change_asks(c, CHANGES_LEFT_ARM + side)) follow_arm(c, side);
        if (!change_asks(c, CHANGES_LEFT_LEG + side)) continue;
        struct vec *ankle = change_ankles(c, side), stays = p.at[s->is[on_side(FOOT, side)]];
        for (int f = 0; f < c->count; f++) ankle[f] = plus_times(stays, minus(ankle[f], stays), larger);
    }
    posed_end(&p);
    return true;
}
const struct kind KIND_SIZE = { "size", "how many times as large, up to 5, and about which pose, which stays as it is, as in: size 1.3 about before", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_size, .goes_by_a_pose = true };

/* ---- steps: over the floor alone ---- */

static struct vec along_floor(struct vec at, struct vec from, double larger) { return (struct vec){ from.x + (at.x - from.x) * larger, at.y, from.z + (at.z - from.z) * larger }; }

static bool make_steps(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    struct posed p;
    double larger;
    int frame, hips = s->is[HIPS];
    if (!read_size(c, words, &larger, why) || !change_about(c, c->when.all.first, &frame, why)) return false;
    if (!change_asks(c, CHANGES_HIPS) || !change_asks(c, CHANGES_LEFT_LEG) || !change_asks(c, CHANGES_RIGHT_LEG)) return refuse(why, "steps are made with the whole body: say body, or hips,legs.");
    posed_begin(&p, s);
    change_pose_at(c, frame, &p);
    struct vec from = p.at[hips];
    for (int f = 0; larger != 1 && c->was->placed[hips] && f < c->count; f++) {
        posed_of(&p, c->was, f);
        body_put_place(&p, hips, along_floor(p.at[hips], from, larger));
        other_rows(c->to, hips)[f].place = p.place[hips];
    }
    for (int side = 0; larger != 1 && side < SIDES; side++) { struct vec *ankle = change_ankles(c, side); for (int f = 0; f < c->count; f++) ankle[f] = along_floor(ankle[f], from, larger); }
    posed_end(&p);
    return true;
}
const struct kind KIND_STEPS = { "steps", "how many times as long, up to 5, as in: steps 1.2; about names the frame whose place on the stage stays, else it is the first", AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_steps, .goes_by_a_pose = true };

/* ---- arc: between two key poses ---- */

/* So many times as far from the straight way between both ends as it was. Where on that way it belongs, how far it has come tells, and not the time. */
static void widen(struct vec *row, int count, double wider)
{
    double all = 0, come = 0;
    struct vec from = row[0], to = row[count - 1], last = from;
    for (int f = 1; f < count; f++) all += long_is(minus(row[f], row[f - 1]));
    for (int f = 0; f < count && all > 0; f++) {
        struct vec now = row[f];
        come += long_is(minus(now, last));
        last = now;
        struct vec straight = mix_vecs(from, to, come / all);
        row[f] = plus_times(straight, minus(now, straight), wider);
    }
}

static void widen_arm(struct change *c, struct posed *p, int side, double wider)    /* as the chest sees it: that goes its own way */
{
    static const double TOLD = 0.02;                 /* m */
    const struct skeleton *s = &c->her->s;
    struct limb arm = limb_of(s, UPPER_ARM, side);
    struct vec *way = room_for(c->count, sizeof *way);
    int chest = s->is[SPINE2];
    double lacks = 0;
    for (int f = 0; f < c->count; f++) way[f] = turn_vec(back(danced_round(c->was, f, chest)), minus(danced_is_at(c->was, f, arm.end), danced_is_at(c->was, f, chest)));
    widen(way, c->count, wider);
    for (int f = 0; f < c->count; f++) {
        posed_of(p, c->was, f);
        struct vec to = plus(p->at[chest], turn_vec(p->round[chest], way[f]));
        if (long_is(minus(to, p->at[arm.end])) < 1e-9) continue;
        lacks = fmax(lacks, change_reach(p, side, to));
        change_follow_arm(c, p, side, f);
    }
    if (lacks > TOLD) change_tell(c, "HER %s HAND " SAYS_TOO_SHORT " by up to %.0f cm of so wide an arc, as her arm is too short; ", side ? "RIGHT" : "LEFT", lacks * 100);
    free(way);
}

static bool make_arc(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    struct posed p;
    double wider;
    int hips = s->is[HIPS];
    bool carried = change_asks(c, CHANGES_HIPS);
    if (!read_size(c, words, &wider, why)) return false;
    if (!carried && (change_asks(c, CHANGES_CHEST) || change_asks(c, CHANGES_HEAD))) return refuse(why, "a chest or a head has no arc of its own, as what is below carries it: widen that of the hips, or make the turn larger by size.");
    posed_begin(&p, s);
    if (carried && c->was->placed[hips]) {
        struct vec *way = room_for(c->count, sizeof *way);
        for (int f = 0; f < c->count; f++) way[f] = danced_at(c->was, f)[hips].place;
        widen(way, c->count, wider);
        for (int f = 0; f < c->count; f++) other_rows(c->to, hips)[f].place = way[f];
        free(way);
    }
    for (int side = 0; side < SIDES; side++) {
        if (change_asks(c, CHANGES_LEFT_LEG + side)) widen(change_ankles(c, side), c->count, wider);
        if (change_asks(c, CHANGES_LEFT_ARM + side)) widen_arm(c, &p, side, wider);
    }
    posed_end(&p);
    return true;
}
const struct kind KIND_ARC = { "arc", "how many times as wide, up to 5: 1 is as it was, and 0 goes straight, as in: arc 1.4", ON_THE_WAY, SOFTLY, FEET_KEEP_SPOTS, make_arc, .moves_ends = true };
