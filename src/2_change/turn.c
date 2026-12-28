/* turn.c: the kind of change in which she, or a part of her, is turned further: about an axis of the stage or of her own, or towards the audience.
 * In:     by how many degrees, and about which axis
 * Out:    how she goes then. A chest turns by all three bones of the spine, a head by neck and head
 * Test:   tests/2_change/test_change.c */
#include "kinds.h"
#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const double MOST = 170;                      /* degrees; from half a round on nobody can say which way round is meant */

enum { MOST_BONES = 3 };
static const struct { int count, bones[MOST_BONES]; } TURNS[] = {    /* by which bones each part turns, evenly; the first to turn carries the others */
    [CHANGES_HIPS] = { 1, { HIPS } }, [CHANGES_CHEST] = { 3, { SPINE, SPINE1, SPINE2 } }, [CHANGES_HEAD] = { 2, { NECK, HEAD } },
    [CHANGES_LEFT_ARM] = { 1, { UPPER_ARM } }, [CHANGES_RIGHT_ARM] = { 1, { UPPER_ARM } }, [CHANGES_LEFT_LEG] = { 1, { THIGH } }, [CHANGES_RIGHT_LEG] = { 1, { THIGH } },
};
static int bone_of(const struct skeleton *s, int part, int nth)
{
    int bone = TURNS[part].bones[nth];
    return s->is[bone < THIGH ? bone : on_side(bone, part == CHANGES_RIGHT_ARM || part == CHANGES_RIGHT_LEG)];
}

/* As a line about which it goes, in the room, for each frame. */
static bool read_turn(struct change *c, struct posed *p, const char *words, int part, struct vec *lines, char *why)
{
    char word[16] = "up";
    double far;
    int end = 0;
    if (!strcmp(words + strspn(words, " "), "audience")) {
        int bone = bone_of(&c->her->s, part, TURNS[part].count - 1), middle = (c->when.whole.first + c->when.whole.last) / 2 - c->when.all.first;
        for (int f = 0; f < c->count; f++) { posed_take(p, c->was, f); lines[f] = (struct vec){ 0, -body_faces(&c->her->s, p->round[bone], bone), 0 }; }
        for (int f = middle + 1; f < c->count; f++) lines[f].y = lines[f - 1].y + same_round(lines[f].y - lines[f - 1].y);
        for (int f = middle - 1; f >= 0; f--) lines[f].y = lines[f + 1].y + same_round(lines[f].y - lines[f + 1].y);
        return true;
    }
    bool right = sscanf(words, " %lf %n%15s %n", &far, &end, word, &end) >= 1 && end && !words[end] && fabs(far) <= MOST;
    bool by_a_pose = c->when.key != NO_FRAME;                /* otherwise what is her own goes with her while she turns round herself */
    struct vec about = { 0 };
    for (int f = 0; right && f < c->count; f++) {
        if (by_a_pose) { if (!f) change_pose_at(c, c->when.key, p); } else posed_take(p, c->was, f);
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
    bool goes_round = c->line->about != NOT_SAID, right = !goes_round || change_about(c, NO_FRAME, &about, why), whole = change_asks(c, CHANGES_HIPS);
    posed_begin(&p, s);
    if (right && goes_round) {
        if (!whole) right = refuse(why, "about says round which place on the stage her path turns; that needs the whole body.");
        change_pose_at(c, about, &p);
        pivot = p.at[hips];
    }
    for (int part = 0; right && part < (whole ? 1 : CHANGED_PARTS); part++) {    /* what hangs on the hips turns with them, and not once more */
        if (!change_asks(c, part)) continue;
        right = read_turn(c, &p, words, part, lines, why);
        for (int f = 0; right && f < c->count; f++) {
            struct quat by = turn_of(times(lines[f], 1.0 / TURNS[part].count));
            posed_take(&p, c->to, f);
            if (goes_round) { body_put_place(&p, hips, plus(pivot, turn_vec(by, minus(p.at[hips], pivot)))); posed_follow(&p); }
            bool arm = part == CHANGES_LEFT_ARM || part == CHANGES_RIGHT_ARM;
            double lifted = arm ? change_arm_lifted(&p, part - CHANGES_LEFT_ARM) : 0;
            for (int k = 0; k < TURNS[part].count; k++) { int bone = bone_of(s, part, k); body_turn(&p, bone, by); body_store(&p, bone, c->to, f); }
            if (arm) { change_lift_shoulder(&p, part - CHANGES_LEFT_ARM, lifted); change_follow_arm(c, &p, part - CHANGES_LEFT_ARM, f); }
        }
    }
    posed_end(&p);
    free(lines);
    return right;
}
const struct kind KIND_TURN = { "turn", "how many degrees, up to 170, and about which axis: up, left or front of the stage, or own-up, own-left or own-front, up if it is not said; or: turn audience",
                           AT_KEY_POSE, SOFTLY, FEET_KEEP_SPOTS, make_turn, .goes_by_a_pose = true };
