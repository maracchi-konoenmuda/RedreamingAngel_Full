/* swing.c: works out, step by step, where that hangs which the clips leave still.
 * In:     a character, the clips she is in, and her pose as they have it; what the last step left behind
 * Out:    the same pose, with what swings where it hangs now
 * Test:   tests/5_play/test_swing.c
 *
 * A step moves every free node as if nothing held it, and then pulls it to where the settings want it, line by line and a few times over. */
#include "swing.h"
#include <stdlib.h>
#include <string.h>

static const float A_STEP = (float)SWING_STEP;
static const float GAME_STEPS = 30 * (float)SWING_STEP;    /* of the game's steps in one of ours: its settings say themselves that one is a thirtieth of a second */
static const float GRAVITY = 9.81f;          /* m/s2 */
enum { ROUNDS = 4 };                         /* so often a step goes over all that holds a line together; as in the earlier viewer, as the settings act more stiffly with more */
static const float NO_LENGTH = 1e-9f;        /* m; so short a way leads nowhere */

/* ---- Ways and turns ---- */

static struct vector sum(struct vector a, struct vector b) { return (struct vector){ a.x + b.x, a.y + b.y, a.z + b.z }; }
static struct vector scaled(struct vector v, float by) { return (struct vector){ v.x * by, v.y * by, v.z * by }; }
static struct vector direction(struct vector v, struct vector otherwise)
{
    float length = vector_length(v);
    return length > NO_LENGTH ? scaled(v, 1 / length) : otherwise;
}
static struct vector any_across(struct vector v)    /* v: 1 long */
{
    return direction(cross(v, fabsf(v.x) < 0.5f ? (struct vector){ 1, 0, 0 } : (struct vector){ 0, 1, 0 }), (struct vector){ 0, 0, 1 });
}

static struct turn share_of_turn(struct turn t, float share)    /* the short way round */
{
    if (t.w < 0) t = (struct turn){ -t.x, -t.y, -t.z, -t.w };
    struct vector axis = { t.x, t.y, t.z };
    float sine = vector_length(axis);
    return turn_about(direction(axis, (struct vector){ 0, 1, 0 }), 2 * atan2f(sine, t.w) * share);
}
static float angle_of(struct turn t) { return 2 * atan2f(vector_length((struct vector){ t.x, t.y, t.z }), fabsf(t.w)); }

static struct vector place_of_node(const struct pose *pose, const struct file_node *node) { return place_from(&pose->places[node->bone], node->end); }

/* ---- What swings ---- */

size_t swing_state_size(const struct character *her)
{
    size_t nodes = 0;
    for (uint32_t i = 0; i < her->rest.cloth_count; i++) nodes += her->rest.cloths[i].head->nodes;
    return sizeof(struct swing_state) + nodes * sizeof(struct swing_node);
}

/* Which node a line begins with, and which one a bone lies along. Where a line parts, that is the first. */
static void find_lines(const struct cloth *cloth, struct swing_node *nodes)
{
    for (uint32_t i = 0; i < cloth->head->nodes; i++) {
        int32_t parent = cloth->nodes[i].parent;
        nodes[i].along = -1;
        nodes[i].first = parent < 0 ? (int32_t)i : nodes[parent].first;
        if (parent >= 0 && nodes[parent].along < 0) nodes[parent].along = (int32_t)i;
    }
}

/* Marks each bone that a clip moves, and all that it hangs from. For what stays still, a clip has a single key. */
static void mark_keyed(const struct character *her, const struct clip *clip, bool *keyed)
{
    memset(keyed, clip == NULL, her->bone_count);
    for (uint32_t i = 0; clip && i < clip->track_count; i++) {
        const struct file_track *track = &clip->tracks[i].head;
        if (track->moves > TRACK_SCALE || track->keys == 1) continue;    /* the others move no bone */
        for (int32_t bone = (int32_t)track->target; bone >= 0 && !keyed[bone]; bone = her->bones[bone].parent) keyed[bone] = true;
    }
}

static void find_loose(const struct character *her, const struct in_clip *in, int count, struct swing_state *state)
{
    bool keyed[MOST_THINGS];
    for (int k = 0; k < count; k++) {
        struct swing_node *nodes = swing_nodes(state);
        mark_keyed(her, in[k].clip, keyed);
        for (uint32_t i = 0; i < her->rest.cloth_count; nodes += her->rest.cloths[i++].head->nodes) {
            const struct cloth *cloth = &her->rest.cloths[i];
            if (!k) find_lines(cloth, nodes);
            for (uint32_t n = 0; n < cloth->head->nodes; n++) {
                float here = nodes[n].along >= 0 && !keyed[cloth->nodes[n].bone] ? 1.0f : 0.0f;
                if (!k) nodes[n].was_loose = nodes[n].loose;
                nodes[n].loose = k ? mix(nodes[n].loose, here, in[k].share) : here;
            }
        }
    }
}

/* ---- What sways by itself ---- */

static float swaying(const float between[2], float starts, float seconds, int64_t step)    /* radians; like a pendulum, and by the number of the step alone */
{
    double rounds = (double)step * SWING_STEP / seconds + starts;
    return mix(between[0], between[1], 0.5f + 0.5f * sinf((float)(rounds - floor(rounds)) * WHOLE_TURN));
}

/* Turns it in the pose, as if the clip did, and what hangs on it swings after that. */
static void sway(const struct character *her, const struct swing_state *state, struct spot spot, struct pose *pose)
{
    const struct swing_node *nodes = swing_nodes(state);
    bool any = false;
    for (uint32_t i = 0; i < her->rest.cloth_count; nodes += her->rest.cloths[i++].head->nodes) {
        const struct cloth *cloth = &her->rest.cloths[i];
        for (uint32_t k = 0; k < cloth->head->sways; k++) {
            const struct file_sway *own = &cloth->sways[k];
            const struct file_node *node = &cloth->nodes[own->node];
            const struct swing_node *now = &nodes[own->node];
            if (!(now->loose > 0)) continue;
            const struct file_node *next = &cloth->nodes[now->along];
            struct vector line = next->is_end ? next->end : her->bones[next->bone].built.position, nowhere = { 0 };
            struct turn up = turn_about(direction(cross(line, node->facing), nowhere), now->loose * swaying(own->up, own->up_starts, own->seconds, state->step));
            struct turn sideways = turn_about(direction(node->facing, nowhere), now->loose * swaying(own->sideways, own->sideways_starts, own->seconds, state->step));
            pose->placed[node->bone].turn = unit_turn(combine_turns(pose->placed[node->bone].turn, combine_turns(sideways, up)));
            any = true;
        }
    }
    if (any) pose_place(her, spot, pose);
}

/* ---- A step ---- */

static float not_felt(float moved, float most)    /* the share of a movement that is beyond what is felt */
{
    most *= GAME_STEPS;
    return moved > most ? 1 - most / moved : 0;
}

/* Has everything go along with so much of her movement as is not felt. */
static void go_along(const struct character *her, uint32_t nodes, struct spot spot, const struct pose *pose, struct swing_state *state)
{
    const struct file_swing *felt = her->rest.swing;
    if (felt->bone < 0) return;
    struct vector at = bone_place(&pose->places[felt->bone]), way = way_between(state->felt_at, at);
    struct turn turn = pose_turned_on_stage(her, spot, pose, felt->bone), by = combine_turns(turn, turn_back(state->felt_turn));
    struct vector from = state->felt_at, to = sum(from, scaled(way, not_felt(vector_length(way), felt->way)));
    by = share_of_turn(by, not_felt(angle_of(by), felt->turn));
    for (uint32_t i = 0; i < nodes; i++) {
        struct swing_node *n = &swing_nodes(state)[i];
        n->at = sum(to, turned(by, way_between(from, n->at)));
        n->posed = sum(to, turned(by, way_between(from, n->posed)));
        n->speed = turned(by, n->speed);
        n->hung = combine_turns(by, n->hung);
    }
    state->felt_at = at;
    state->felt_turn = turn;
}

struct carried { struct vector root, way; struct turn turn; };    /* how far a whole line goes along with what it hangs on: way beside root, and turned round it */

static struct carried carry(const struct character *her, const struct cloth *cloth, uint32_t first, struct spot spot, const struct pose *pose, struct swing_node *nodes)
{
    const struct file_cloth *head = cloth->head;
    const struct file_node *node = &cloth->nodes[first];
    struct vector way = way_between(nodes[first].posed, place_of_node(pose, node));
    struct turn hung = pose_turned_on_stage(her, spot, pose, her->bones[node->bone].parent), was = nodes[first].hung;
    nodes[first].hung = hung;
    return (struct carried){ nodes[first].posed, { way.x * head->sideways, way.y * head->up, way.z * head->sideways }, share_of_turn(combine_turns(hung, turn_back(was)), head->turning) };
}

/* Moves a line that begins with this node, as if nothing held it. */
static void set_out(const struct character *her, const struct cloth *cloth, uint32_t first, struct spot spot, const struct pose *pose, struct swing_node *nodes)
{
    struct carried along = carry(her, cloth, first, spot, pose, nodes);
    for (uint32_t i = first; i < cloth->head->nodes; i++) {
        const struct file_node *node = &cloth->nodes[i];
        struct swing_node *n = &nodes[i];
        if (n->first != (int32_t)first) continue;
        struct vector posed = place_of_node(pose, node), was = n->posed;
        if (i != first) {
            struct vector way = way_between(nodes[node->parent].posed, posed);
            n->length = vector_length(way);
            n->direction = direction(way, (struct vector){ 0, -1, 0 });
        }
        n->posed = posed;
        if (!n->is_free) {    /* let loose, it goes on as the clip had it */
            n->at = posed;
            n->speed = scaled(way_between(was, posed), 1 / A_STEP);
            continue;
        }
        struct vector goes = way_between(n->at, sum(sum(along.root, along.way), turned(along.turn, way_between(along.root, n->at))));
        n->at = n->began = sum(n->at, goes);
        struct vector with_her = scaled(way_between(sum(was, goes), posed), node->follows / A_STEP);
        n->speed = sum(with_her, scaled(way_between(with_her, turned(along.turn, n->speed)), powf(1 - node->slowing, GAME_STEPS)));
        n->speed.y -= GRAVITY * cloth->head->weight * node->drop * A_STEP;
        n->at = sum(n->at, scaled(n->speed, A_STEP));
    }
}

/* Moves the two ends of a line a share of the way to where the second is wanted, as seen from the first. The share is one of the game's: it makes a spring that would
 * go that far in one of its steps, and acts as softly in ours. */
static void pull(struct swing_node *a, struct swing_node *b, struct vector wanted, float share)
{
    float strength = share / (1 - share) * GAME_STEPS * GAME_STEPS / ROUNDS;
    struct vector by = scaled(way_between(way_between(a->at, b->at), wanted), strength / (1 + strength) / (a->lightness + b->lightness));
    a->at = sum(a->at, scaled(by, -a->lightness));
    b->at = sum(b->at, scaled(by, b->lightness));
}

/* Pulls the line that leads to a node to where it wants to be, and makes it as long as it is. */
static void hold(const struct cloth *cloth, uint32_t number, const struct pose *pose, struct swing_node *nodes)
{
    const struct file_node *node = &cloth->nodes[number], *before = &cloth->nodes[node->parent];
    struct swing_node *a = &nodes[node->parent], *b = &nodes[number];
    pull(a, b, scaled(b->direction, b->length), node->to_pose);

    struct vector straight = b->direction;
    if (a->is_free) straight = turned(turn_between(a->direction, direction(way_between(nodes[before->parent].at, a->at), a->direction)), straight);
    pull(a, b, scaled(straight, b->length), node->straight);

    struct vector apart = way_between(a->at, b->at), facing = way_between(bone_place(&pose->places[before->bone]), place_from(&pose->places[before->bone], before->facing));
    struct vector side = direction(cross(b->direction, facing), (struct vector){ 0 });
    pull(a, b, sum(apart, scaled(side, -dot(apart, side))), node->flat);

    struct vector now = direction(way_between(a->at, b->at), b->direction);
    float ahead = dot(now, b->direction);
    if (ahead < cosf(node->furthest)) {
        struct vector off = direction(sum(now, scaled(b->direction, -ahead)), any_across(b->direction));
        pull(a, b, scaled(sum(scaled(b->direction, cosf(node->furthest)), scaled(off, sinf(node->furthest))), b->length), node->turns_back);
    }

    apart = way_between(a->at, b->at);
    float missing = (b->length - vector_length(apart)) / (a->lightness + b->lightness);
    apart = direction(apart, b->direction);
    a->at = sum(a->at, scaled(apart, -a->lightness * missing));
    b->at = sum(b->at, scaled(apart, b->lightness * missing));
}

/* Two nodes stay as far apart as the clips have them, whichever way that is. */
static void tie(const struct file_link *link, struct swing_node *nodes)
{
    struct swing_node *a = &nodes[link->nodes[0]], *b = &nodes[link->nodes[1]];
    if (!a->is_free && !b->is_free) return;
    struct vector posed = way_between(a->posed, b->posed), apart = way_between(a->at, b->at);
    float length = vector_length(posed);
    pull(a, b, scaled(direction(apart, direction(posed, (struct vector){ 1, 0, 0 })), length), vector_length(apart) > length ? link->stretched : link->squeezed);
}

static void keep_out(const struct file_bump *bump, const struct pose *pose, float radius, struct vector *at)
{
    struct vector from = place_from(&pose->places[bump->bone], bump->from), axis = way_between(from, place_from(&pose->places[bump->bone], bump->to));
    float square = dot(axis, axis), share = square > 0 ? fminf(fmaxf(dot(way_between(from, *at), axis) / square, 0), 1) : 0;
    struct vector off = way_between(sum(from, scaled(axis, share)), *at);
    float missing = radius + mix(bump->from_radius, bump->to_radius, share) - vector_length(off);
    if (missing > 0) *at = sum(*at, scaled(direction(off, (struct vector){ 0, 0, 1 }), missing));
}

/* Nothing stretches: whatever has pulled at it, a line ends as long as it is. As clips come in that key its bone, it goes over to where they have it. */
static void settle(const struct cloth *cloth, uint32_t number, struct swing_node *nodes)
{
    int32_t parent = cloth->nodes[number].parent;
    struct swing_node *n = &nodes[number];
    struct vector from = nodes[parent].at, line = direction(way_between(from, n->at), n->direction);
    float was = nodes[parent].was_loose, is = nodes[parent].loose;
    if (is < was) line = turned(share_of_turn(turn_between(n->direction, line), is / was), n->direction);
    n->at = sum(from, scaled(line, n->length));
    n->speed = scaled(way_between(n->began, n->at), 1 / A_STEP);
}

/* Turns each loose bone so that it lies along its line. */
static void lay_on(const struct character *her, const struct cloth *cloth, struct spot spot, struct pose *pose, struct swing_node *nodes)
{
    bool moved[MOST_THINGS] = { 0 };
    uint32_t first = her->bone_count, count = cloth->head->nodes;
    struct turn posed[MOST_THINGS];
    for (uint32_t i = 0; i < count; i++) if (nodes[i].loose > 0) posed[i] = pose_turned_on_stage(her, spot, pose, cloth->nodes[i].bone);
    for (uint32_t i = 0; i < count; i++) {
        if (!(nodes[i].loose > 0)) continue;
        uint32_t bone = (uint32_t)cloth->nodes[i].bone;
        const struct swing_node *next = &nodes[nodes[i].along];
        struct turn onto = turn_between(next->direction, direction(way_between(nodes[i].at, next->at), next->direction)), on = pose_turned_on_stage(her, spot, pose, her->bones[bone].parent);
        pose->placed[bone].turn = unit_turn(combine_turns(turn_back(on), combine_turns(onto, posed[i])));
        moved[bone] = true;
        first = min(first, bone);
    }
    pose_place_moved(her, spot, first, moved, pose);
}

static void swing_cloth(const struct character *her, const struct cloth *cloth, struct spot spot, struct pose *pose, struct swing_node *nodes)
{
    const uint32_t count = cloth->head->nodes;
    bool any = false;
    for (uint32_t i = 0; i < count; i++) {
        const struct file_node *node = &cloth->nodes[i];
        any |= nodes[i].is_free = node->parent >= 0 && nodes[node->parent].loose > 0;
        nodes[i].lightness = nodes[i].is_free ? 1 / node->mass : 0;
    }
    for (uint32_t i = 0; i < count; i++) if (cloth->nodes[i].parent < 0) set_out(her, cloth, i, spot, pose, nodes);
    for (int round = 0; any && round < ROUNDS; round++) {
        for (uint32_t i = 0; i < cloth->head->links; i++) tie(&cloth->links[i], nodes);
        for (uint32_t i = 0; i < count; i++) {
            if (!nodes[i].is_free) continue;
            hold(cloth, i, pose, nodes);
            for (uint32_t k = 0; k < cloth->head->bumps; k++) keep_out(&cloth->bumps[k], pose, cloth->nodes[i].radius, &nodes[i].at);
        }
    }
    for (uint32_t i = 0; i < count; i++) if (nodes[i].is_free) settle(cloth, i, nodes);
    if (any) lay_on(her, cloth, spot, pose, nodes);
    for (uint32_t i = 0; i < count; i++) { nodes[i].before = nodes[i].now; nodes[i].now = pose->placed[cloth->nodes[i].bone].turn; }
}

void swing_step(const struct character *her, const struct in_clip *in, int count, struct spot spot, struct pose *pose, struct swing_state *state)
{
    uint32_t nodes = 0;
    for (uint32_t i = 0; i < her->rest.cloth_count; i++) nodes += her->rest.cloths[i].head->nodes;
    state->step++;
    find_loose(her, in, count, state);
    sway(her, state, spot, pose);
    go_along(her, nodes, spot, pose, state);
    struct swing_node *of_cloth = swing_nodes(state);
    for (uint32_t i = 0; i < her->rest.cloth_count; of_cloth += her->rest.cloths[i++].head->nodes) swing_cloth(her, &her->rest.cloths[i], spot, pose, of_cloth);
}

void swing_begin(const struct character *her, struct spot spot, const struct pose *pose, int64_t step, struct swing_state *state)
{
    const int32_t felt = her->rest.swing->bone;
    *state = (struct swing_state){ .step = step, .felt_at = felt < 0 ? (struct vector){ 0 } : bone_place(&pose->places[felt]), .felt_turn = pose_turned_on_stage(her, spot, pose, felt) };
    struct swing_node *n = swing_nodes(state);
    for (uint32_t i = 0; i < her->rest.cloth_count; i++)
        for (uint32_t k = 0; k < her->rest.cloths[i].head->nodes; k++, n++) {
            const struct file_node *node = &her->rest.cloths[i].nodes[k];
            struct turn now = pose->placed[node->bone].turn;
            struct vector at = place_of_node(pose, node);
            *n = (struct swing_node){ .at = at, .posed = at, .hung = pose_turned_on_stage(her, spot, pose, her->bones[node->bone].parent), .before = now, .now = now };
        }
}

void swing_show(const struct character *her, const struct swing_state *state, float share, struct spot spot, struct pose *pose)
{
    const struct swing_node *n = swing_nodes(state);
    for (uint32_t i = 0; i < her->rest.cloth_count; i++)
        for (uint32_t k = 0; k < her->rest.cloths[i].head->nodes; k++, n++)
            if (n->loose > 0 || n->was_loose > 0) pose->placed[her->rest.cloths[i].nodes[k].bone].turn = mix_turns(n->before, n->now, share);
    pose_place(her, spot, pose);
}
