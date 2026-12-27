/* cloths.c: checks the settings by which something swings on her, so that swing.c can go by them as they are.
 * In:     her bones, and the cloths of her file
 * Out:    yes, or in plain words what is wrong
 * Test:   tests/5_play/test_swing.c */
#include "character_inside.h"

static const float FURTHEST = 1000;          /* m, and also the most that a number without a unit may be: far beyond what any cloth has */
static const float LIGHTEST = 0.001f;        /* mass; it is divided by */
static const float MOST_TURN = 4;            /* radians; more than half a turn says nothing */
static const float SHORTEST_SWAY = 0.001f;   /* s; it is divided by */

static bool within(const float *numbers, int count, float most)
{
    for (int i = 0; i < count; i++) if (!(fabsf(numbers[i]) <= most)) return false;
    return true;
}
static bool within_space(struct vector v) { return within((float[]){ v.x, v.y, v.z }, 3, FURTHEST); }
static bool are_shares(const float *numbers, int count)
{
    for (int i = 0; i < count; i++) if (!(numbers[i] >= 0 && numbers[i] < 1)) return false;
    return true;
}
static bool is_length(float m) { return m >= 0 && m <= FURTHEST; }
static bool is_bone(const struct character *c, int32_t bone) { return bone >= 0 && (uint32_t)bone < c->bone_count; }
static bool is_node(const struct cloth *cloth, int32_t node) { return node >= 0 && (uint32_t)node < cloth->head->nodes; }

static bool hangs_below(const struct character *c, int32_t bone, int32_t above)
{
    while ((bone = c->bones[bone].parent) > above) {}    /* a parent comes before its children */
    return bone == above;
}

static bool hangs_right(const struct character *c, const struct cloth *cloth, int32_t number)
{
    const struct file_node *node = &cloth->nodes[number];
    if (!is_bone(c, node->bone) || node->parent < -1 || node->parent >= number || node->is_end > 1) return false;
    if (node->parent < 0) return !node->is_end;
    const struct file_node *before = &cloth->nodes[node->parent];
    return !before->is_end && (node->is_end ? node->bone == before->bone : hangs_below(c, node->bone, before->bone));
}

static bool makes_sense(const struct file_node *n)
{
    return within_space(n->end) && within_space(n->facing) && is_length(n->radius) && n->mass >= LIGHTEST && n->mass <= FURTHEST && within(&n->drop, 1, FURTHEST)
        && within(&n->follows, 1, 1) && are_shares((float[]){ n->slowing, n->to_pose, n->straight, n->flat, n->turns_back }, 5) && n->furthest > 0 && n->furthest <= MOST_TURN;
}

static bool check_cloth(const struct character *c, const struct cloth *cloth, char *why)
{
    const struct file_cloth *head = cloth->head;
    if (!ends(head->name, NAME_ROOM)) return refuse(why, "a piece of what swings has no proper name.");
    if (head->nodes > MOST_THINGS || !within((float[]){ head->weight, head->sideways, head->up, head->turning }, 4, FURTHEST)) return refuse(why, "what swings as %s makes no sense.", head->name);
    for (uint32_t i = 0; i < head->nodes; i++)
        if (!hangs_right(c, cloth, (int32_t)i) || !makes_sense(&cloth->nodes[i])) return refuse(why, "node %u of %s cannot swing as it says.", i, head->name);
    for (uint32_t i = 0; i < head->bumps; i++) {
        const struct file_bump *b = &cloth->bumps[i];
        if (!is_bone(c, b->bone) || !within_space(b->from) || !within_space(b->to) || !is_length(b->from_radius) || !is_length(b->to_radius))
            return refuse(why, "%s is kept out of what is not there.", head->name);
    }
    for (uint32_t i = 0; i < head->links; i++) {
        const struct file_link *l = &cloth->links[i];
        if (!is_node(cloth, l->nodes[0]) || !is_node(cloth, l->nodes[1]) || l->nodes[0] == l->nodes[1] || !are_shares((float[]){ l->stretched, l->squeezed }, 2))
            return refuse(why, "%s ties together what is not there.", head->name);
    }
    for (uint32_t i = 0; i < head->sways; i++) {
        const struct file_sway *s = &cloth->sways[i];
        if (!is_node(cloth, s->node) || cloth->nodes[s->node].is_end || !(s->seconds >= SHORTEST_SWAY && s->seconds <= FURTHEST)
            || !within((float[]){ s->up[0], s->up[1], s->sideways[0], s->sideways[1], s->up_starts, s->sideways_starts }, 6, MOST_TURN))
            return refuse(why, "%s sways in a way that makes no sense.", head->name);
    }
    return true;
}

bool cloths_check(const struct character *c, char *why)
{
    const struct file_swing *felt = c->rest.swing;
    if (felt->bone != -1 && (!is_bone(c, felt->bone) || !is_length(felt->way) || !is_length(felt->turn))) return refuse(why, "how much of her movement reaches what swings makes no sense.");
    for (uint32_t i = 0; i < c->rest.cloth_count; i++) if (!check_cloth(c, &c->rest.cloths[i], why)) return false;
    return true;
}
