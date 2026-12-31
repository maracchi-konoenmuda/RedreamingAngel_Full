/* turn.c: the kind of change in which she, or a part of her, is turned further: about an axis of the stage or of her own, or towards the audience.
 * In:     by how many degrees, and about which axis
 * Out:    how she goes then. A chest turns by all three bones of the spine, a head by neck and head, and a hand at its wrist
 * Test:   tests/2_change/test_change.c */
#include "kinds.h"
#include "table.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double MOST = 170;                      /* degrees; from half a round on nobody can say which way round is meant */

enum { MOST_BONES = 3 };
static const struct { int count, bones[MOST_BONES]; } TURNS[] = {    /* by which bones each part turns, evenly; the first to turn carries the others */
    [CHANGES_HIPS] = { 1, { HIPS } }, [CHANGES_CHEST] = { 3, { SPINE, SPINE1, SPINE2 } }, [CHANGES_HEAD] = { 2, { NECK, HEAD } },
    [CHANGES_LEFT_ARM] = { 1, { UPPER_ARM } }, [CHANGES_RIGHT_ARM] = { 1, { UPPER_ARM } }, [CHANGES_LEFT_LEG] = { 1, { THIGH } }, [CHANGES_RIGHT_LEG] = { 1, { THIGH } },
    [CHANGES_LEFT_HAND] = { 1, { HAND } }, [CHANGES_RIGHT_HAND] = { 1, { HAND } },
};
static int side_of(int part) { return part == CHANGES_RIGHT_ARM || part == CHANGES_RIGHT_LEG || part == CHANGES_RIGHT_HAND ? RIGHT : LEFT; }
static int bone_of(const struct skeleton *s, int part, int nth)
{
    int bone = TURNS[part].bones[nth];
    return s->is[bone < THIGH ? bone : on_side(bone, side_of(part))];
}

/* A hand has words of its own, by where it goes: back or towards the palm, to the thumb or to the little finger, and in or out as a palm turns down or up. Left and right are each other's mirror picture. */
static struct vec wrist_way(const struct skeleton *s, const struct posed *p, int part, const char *word)
{
    enum { ALONG, ACROSS, HINGE };                   /* the forearm's x; the hand's y and z: see joints.c */
    static const struct { const char *word; int about, sign; } SAID[] = { { "back", HINGE, 1 }, { "palm", HINGE, -1 }, { "little", ACROSS, 1 }, { "thumb", ACROSS, -1 }, { "in", ALONG, 1 }, { "out", ALONG, -1 } };
    const int hand = bone_of(s, part, 0);
    if (part != CHANGES_LEFT_HAND && part != CHANGES_RIGHT_HAND) return (struct vec){ 0 };
    for (int k = 0; k < _countof(SAID); k++) {
        if (strcmp(word, SAID[k].word)) continue;
        const double sign = SAID[k].sign * (side_of(part) && SAID[k].about != HINGE ? -1 : 1);
        return SAID[k].about == ALONG ? turn_vec(p->round[s->parent[hand]], (struct vec){ sign, 0, 0 }) : turn_vec(p->round[hand], SAID[k].about == ACROSS ? (struct vec){ 0, sign, 0 } : (struct vec){ 0, 0, sign });
    }
    return (struct vec){ 0 };
}

/* As a line about which it goes, in the room, for each frame. */
static bool read_turn(struct change *c, struct posed *p, const char *words, int part, struct vec *lines, char *why)
{
    char word[16] = "up";
    double far;
    int end = 0;
    if (!strcmp(words + strspn(words, " "), "audience")) {
        int bone = bone_of(&c->her->s, part, TURNS[part].count - 1), middle = (c->when.whole.first + c->when.whole.last) / 2 - c->when.all.first;
        for (int f = 0; f < c->count; f++) { change_was_at(c, f, p); lines[f] = (struct vec){ 0, -body_faces(&c->her->s, p->round[bone], bone), 0 }; }
        for (int f = middle + 1; f < c->count; f++) lines[f].y = lines[f - 1].y + same_round(lines[f].y - lines[f - 1].y);
        for (int f = middle - 1; f >= 0; f--) lines[f].y = lines[f + 1].y + same_round(lines[f].y - lines[f + 1].y);
        return true;
    }
    if (!strncmp(words + strspn(words, " "), "tilts ", 6)) {     /* a table with a row for each frame: the degrees about the way to the audience */
        int rows;
        double *table = table_open(c, words + strspn(words, " ") + 6, 1, &rows, why);
        if (!table) return false;
        for (int i = 0; i < rows; i++) {
            const int f = (int)table[2 * i] - c->when.all.first;
            if (f >= 0 && f < c->count) lines[f] = (struct vec){ 0, 0, table[2 * i + 1] / DEGREES };
        }
        free(table);
        return true;
    }
    bool right = sscanf(words, " %lf %n%15s %n", &far, &end, word, &end) >= 1 && end && !words[end] && fabs(far) <= MOST;
    bool by_a_pose = c->when.key != NO_FRAME;                /* otherwise what is her own goes with her while she turns round herself */
    struct vec about = { 0 };
    for (int f = 0; right && f < c->count; f++) {
        about = (struct vec){ 0 };
        if (part >= CHANGES_LEFT_HAND) { change_was_at(c, f, p); about = wrist_way(&c->her->s, p, part, word); }
        if (long_is(about) > 0) { lines[f] = times(about, far / DEGREES); continue; }
        if (by_a_pose) { if (!f || part >= CHANGES_LEFT_HAND) change_pose_at(c, c->when.key, p); } else change_was_at(c, f, p);
        about = change_way(c, p, word);
        lines[f] = times(about, far / DEGREES);
    }
    return long_is(about) > 0 || refuse(why, "turn needs %s", c->kind->needs);
}

static bool make_turn(struct change *c, const char *words, char *why)
{
    const struct skeleton *s = &c->her->s;
    struct vec *lines = room_for(c->count, sizeof *lines), pivot = { 0 };
    struct posed p;
    int about = 0, hips = s->is[HIPS];
    bool is_as_it_was = true, goes_round = c->line->about != NOT_SAID, right = !goes_round || change_about(c, NO_FRAME, &about, why), whole = change_asks(c, CHANGES_HIPS);
    posed_begin(&p, s);
    if (right && goes_round) {
        if (!whole) right = refuse(why, "about says round which place on the stage her path turns; that needs the whole body.");
        change_pose_at(c, about, &p);
        pivot = p.at[hips];
    }
    for (int part = 0; right && part < (whole ? 1 : CHANGES_LEFT_FOOT); part++) {    /* what hangs on the hips turns with them, and not once more */
        if (!change_asks(c, part) || (part >= CHANGES_LEFT_HAND && change_asks(c, CHANGES_LEFT_ARM + side_of(part)))) continue;
        right = read_turn(c, &p, words, part, lines, why);
        for (int f = 0; right && f < c->count; f++) {
            struct quat by = turn_of(times(lines[f], 1.0 / TURNS[part].count));
            if (is_as_it_was) change_was_at(c, f, &p); else posed_take(&p, c->to, f);
            if (goes_round) { body_put_place(&p, hips, plus(pivot, turn_vec(by, minus(p.at[hips], pivot)))); posed_follow(&p); }
            bool arm = part == CHANGES_LEFT_ARM || part == CHANGES_RIGHT_ARM;
            double lifted = arm ? change_arm_lifted(&p, part - CHANGES_LEFT_ARM) : 0;
            for (int k = 0; k < TURNS[part].count; k++) { int bone = bone_of(s, part, k); body_turn(&p, bone, by); body_store(&p, bone, c->to, f); }
            if (arm) { change_lift_shoulder(&p, part - CHANGES_LEFT_ARM, lifted); change_follow_arm(c, &p, part - CHANGES_LEFT_ARM, f); }
        }
        is_as_it_was = false;                        /* the next part goes on from this one */
    }
    posed_end(&p);
    free(lines);
    return right;
}
const struct kind KIND_TURN = { "turn", "how many degrees, up to 170, and about which axis: up, left or front of the stage, or own-up, own-left or own-front, up if it is not said; for a hand alone also back, palm, thumb, little, in or out; or: turn audience",
                           AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_turn, .goes_by_a_pose = true, .takes_block = true };
