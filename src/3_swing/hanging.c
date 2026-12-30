/* hanging.c: finds what hangs on a dancer in one outfit: each bone of it with its end, how it hangs as she stands, and what it keeps out of.
 * In:     her file, with the game's settings for what swings; the lines "hangs", "hangs-too" and "kept-off" of the dance's text
 * Out:    the pieces, each after the one that it hangs on; and the spots by which they are kept out of her
 * Test:   tests/3_swing/test_hang.c */
#include "hanging.h"
#include "bone_name.h"
#include "memory.h"
#include "spots.h"
#include "stage.h"
#include "tight.h"
#include "together.h"
#include <stdlib.h>
#include <string.h>

/* The ends of bones that no settings name: as those of the bones round them. All of them lie along x, away from where they hang. */
static const struct vec END_UNNAMED = { -0.05, 0, 0 };       /* m */
static const double FURTHEST_UNNAMED = 1;                    /* rad */
/* Hair that lies on her. Its ends are drawn back more softly than its roots, by how much softer the settings have them. */
static const double SOFTER_ENDS = 0.8;                       /* of 1; how much of that counts */
static const double FURTHEST_ON_HER = 1.1;                   /* rad, against the piece above */
static const double FURTHEST_KEPT = 0.9;                     /* rad; the same for what a line "kept-off" names, unless the settings let it go less far: some name no limit, and a hand turned such a lock right round */
static const double SINKS = 14;                              /* m/s2; so a lock comes down that an arm or a turn has lifted */
static const double SINKS_KEPT = 30;                          /* m/s2; more, as these locks are drawn back twice as firmly, and one over a shoulder is to lie on it */
static const double AT_ITS_END = 1e-4;                       /* m; what begins so near to where another ends goes on from it */

struct node { int bone, parent; bool is_end; struct vec end; double thick, furthest, to_pose; };    /* parent: a node, or -1 */
struct group { const struct hangs_text *how; char settings[NAME_ROOM]; int node_count; struct node *nodes; struct bodies bodies; bool done, kept; };
struct groups { int count; struct group *of; };

struct vec piece_begins(const struct piece *p, const struct vec *at, const struct quat *round) { return plus(at[p->parent], turn_vec(round[p->parent], p->place)); }

/* ---- What the settings name, and what the text adds ---- */


/* What is meant for menus has the same settings again, by another name. */
static void settings_of(char to[NAME_ROOM], const char *cloth)
{
    static const char IN_MENUS[] = "_UI";
    strcpy_s(to, NAME_ROOM, cloth);
    size_t length = strlen(to), behind = sizeof IN_MENUS - 1;
    if (length > behind && !strcmp(to + length - behind, IN_MENUS)) to[length - behind] = 0;
}

/* Arms go by too fast for a short strand, which would be thrown by them. */
static bool is_arm(const char *bone) { return strstr(bone, "UpperArm") || strstr(bone, "Forearm") || strstr(bone, "Hand"); }

static struct bodies take_bodies(struct hanging *h, const struct cloth *cloth, bool arms_too)
{
    struct bodies b = { h->body_count, 0 };
    for (uint32_t i = 0; i < cloth->head->bumps; i++) {
        const struct file_bump *bump = &cloth->bumps[i];
        if (!arms_too && is_arm(h->her->bones[bump->bone].name)) continue;
        h->body = more_room(h->body, h->body_count, sizeof *h->body);
        h->body[h->body_count++] = (struct body){ bump->bone, exactly(bump->from), exactly(bump->to), bump->from_radius, bump->to_radius };
        b.count++;
    }
    return b;
}

static const struct hangs_text *line_for(const struct dance_text *text, int dancer, const char *settings, bool alike)
{
    for (int i = 0; i < text->hangs_count; i++)
        if (text->hangs[i].dancer == dancer && (alike ? name_fits(settings, text->hangs[i].settings) : !strcmp(settings, text->hangs[i].settings))) return &text->hangs[i];
    return NULL;
}

/* What a line "kept-off" adds, behind what the settings name. */
static bool take_kept_off(struct hanging *h, struct group *g, const struct dance_text *text, int dancer, char *why)
{
    for (int i = 0; i < text->kept_off_count; i++) {
        const struct kept_off_text *k = &text->kept_off[i];
        int bone = -1, fits = 0;
        if (k->dancer != dancer || !name_fits(g->settings, k->settings)) continue;
        for (int b = 0; b < (int)h->her->bone_count; b++) if (name_fits(h->her->bones[b].name, k->bone)) { bone = b; fits++; }
        if (fits != 1) return refuse(why, "a line \"kept-off\" names the bone \"%s\", and %d of hers are called so; it has to be one.", k->bone, fits);
        h->body = more_room(h->body, h->body_count, sizeof *h->body);
        h->body[h->body_count++] = (struct body){ bone, { k->from[0], k->from[1], k->from[2] }, { k->to[0], k->to[1], k->to[2] }, k->from_thick, k->to_thick };
        g->bodies.count++;
        g->kept = true;
    }
    return true;
}

bool hanging_names(const struct character *her, const struct dance_text *text, int dancer, const char *settings)
{
    char one[NAME_ROOM];
    for (uint32_t i = 0; i < her->rest.cloth_count; i++) {
        settings_of(one, her->rest.cloths[i].head->name);
        if (name_fits(one, settings) && line_for(text, dancer, one, true)) return true;
    }
    for (int i = 0; i < text->hangs_too_count; i++) if (text->hangs_too[i].dancer == dancer && name_fits(text->hangs_too[i].bones, settings)) return true;
    return false;
}

static bool take_cloths(struct hanging *h, struct groups *g, const struct dance_text *text, int dancer, bool on_her, char *why)
{
    const struct rest *rest = &h->her->rest;
    for (uint32_t i = 0; i < rest->cloth_count; i++) {
        const struct cloth *cloth = &rest->cloths[i];
        struct group one = { .node_count = (int)cloth->head->nodes, .nodes = NULL };
        settings_of(one.settings, cloth->head->name);
        if (!(one.how = line_for(text, dancer, one.settings, true)) || (one.how->lies == LIES_ON_HER) != on_her) continue;
        one.nodes = room_for(one.node_count, sizeof *one.nodes);
        for (int n = 0; n < one.node_count; n++) {
            const struct file_node *from = &cloth->nodes[n];
            one.nodes[n] = (struct node){ from->bone, from->parent, from->is_end != 0, exactly(from->end), from->radius, from->furthest, from->to_pose };
        }
        one.bodies = take_bodies(h, cloth, one.how->lies != LIES_STRAND);
        bool right = on_her || take_kept_off(h, &one, text, dancer, why);
        g->of = more_room(g->of, g->count, sizeof *g->of);
        g->of[g->count++] = one;
        if (!right) return false;
    }
    return true;
}

static int node_of(const struct group *g, int bone)          /* -1 if it has no node for that bone but an end */
{
    for (int i = 0; i < g->node_count; i++) if (!g->nodes[i].is_end && g->nodes[i].bone == bone) return i;
    return -1;
}

/* Bones that no settings name, though the game's animators moved them as they did those round them. Each hangs from the one it hangs on, and the last of a line has an end. */
static bool take_unnamed(struct hanging *h, struct groups *g, const struct dance_text *text, const struct hangs_too_text *too, char *why)
{
    const struct character *her = h->her;
    struct group one = { .how = line_for(text, too->dancer, too->like, false), .nodes = room_for(2 * (size_t)her->bone_count, sizeof *one.nodes) };
    strcpy_s(one.settings, sizeof one.settings, too->bones);
    for (int i = 0; i < (int)her->bone_count; i++) {
        bool named = !name_fits(her->bones[i].name, too->bones);
        for (int k = 0; k < g->count; k++) named = named || node_of(&g->of[k], i) >= 0;
        if (named) continue;
        one.nodes[one.node_count++] = (struct node){ .bone = i, .furthest = FURTHEST_UNNAMED };
    }
    int bones = one.node_count;
    for (int n = 0; n < bones; n++) one.nodes[n].parent = node_of(&one, her->bones[one.nodes[n].bone].parent);
    for (int n = 0; n < bones; n++) {
        bool goes_on = false;
        for (int k = 0; k < bones; k++) goes_on = goes_on || one.nodes[k].parent == n;
        if (!goes_on) one.nodes[one.node_count++] = (struct node){ one.nodes[n].bone, n, true, END_UNNAMED, 0, FURTHEST_UNNAMED };
    }
    one.bodies.first = h->body_count;
    for (uint32_t i = 0; i < her->rest.cloth_count && too->bodies[0]; i++) {
        char settings[NAME_ROOM];
        settings_of(settings, her->rest.cloths[i].head->name);
        if (name_fits(settings, too->bodies)) one.bodies.count += take_bodies(h, &her->rest.cloths[i], one.how->lies != LIES_STRAND).count;
    }
    if (!bones) { free(one.nodes); return true; }
    bool right = take_kept_off(h, &one, text, too->dancer, why);
    g->of = more_room(g->of, g->count, sizeof *g->of);
    g->of[g->count++] = one;
    return right;
}

/* ---- The pieces ---- */

static bool moves(const struct character *her, const struct group *g, int bone)    /* it, or what it hangs on */
{
    for (; bone >= 0; bone = her->bones[bone].parent) if (node_of(g, bone) >= 0) return true;
    return false;
}

/* One that hangs on nothing that another one moves which is still to come; -1 if there is none. */
static int next_group(const struct character *her, const struct groups *g)
{
    for (int i = 0; i < g->count; i++) {
        bool waits = g->of[i].done;
        for (int n = 0; n < g->of[i].node_count && !waits; n++) {
            if (g->of[i].nodes[n].parent >= 0) continue;
            for (int k = 0; k < g->count && !waits; k++) waits = k != i && !g->of[k].done && moves(her, &g->of[k], her->bones[g->of[i].nodes[n].bone].parent);
        }
        if (!waits) return i;
    }
    return -1;
}

static double turns_at_most(const struct dance_text *text, int dancer, const char *bone, double by_settings)    /* rad */
{
    for (int i = 0; i < text->turns_at_most_count; i++) if (text->turns_at_most[i].dancer == dancer && name_fits(bone, text->turns_at_most[i].bones)) return fmin(by_settings, text->turns_at_most[i].most);
    return by_settings;
}

static double firmness(const struct node *end) { return -log(1 - limit(end->to_pose, 1e-3, 0.999)); }    /* a share of the way back in one of the game's steps, as how fast that is */

static int piece_of(const struct hanging *h, int bone)
{
    for (int i = 0; i < h->count; i++) if (h->pieces[i].bone == bone) return i;
    return -1;
}

static bool add_pieces(struct hanging *h, struct tracks *dance, const struct group *g, const struct standing *stands, const struct dance_text *text, int dancer, int *strips, char *why)
{
    const struct character *her = h->her;
    for (int n = 0; n < g->node_count; n++) {
        const struct node *node = &g->nodes[n];
        int next = 0, bone = node->bone, parent = her->bones[bone].parent;
        while (next < g->node_count && g->nodes[next].parent != n) next++;
        if (node->is_end || next == g->node_count || piece_of(h, bone) >= 0 || !tracks_has(dance, bone, TRACK_TURN)) continue;
        const struct node *end = &g->nodes[next];
        if (parent < 0 || (!end->is_end && her->bones[end->bone].parent != bone) || (node->parent >= 0 && g->nodes[node->parent].bone != parent))
            return refuse(why, "what hangs by the settings \"%s\" does not hang from one another as they say: see \"%s\".", g->settings, her->bones[bone].name);
        int above = piece_of(h, parent);
        bool within = node->parent >= 0 && above >= 0;
        struct piece p = {
            .bone = bone, .parent = parent, .above = above, .root = above < 0 ? h->count : h->pieces[above].root, .depth = within ? h->pieces[above].depth + 1 : 0, .down = above < 0 ? 0 : h->pieces[above].down + 1,
            .strip = within ? h->pieces[above].strip : (*strips)++, .how = g->how, .bodies = g->bodies, .place = stands->place[bone], .tip = end->is_end ? end->end : stands->place[end->bone],
            .stands = stands->turn[bone], .rest = stands->turn[bone], .leans = stands->round[parent], .thick = end->thick, .furthest = end->furthest, .back = g->how->back, .with = -1, .kept = g->kept, .shares = together_by(text, dancer, g->settings),
        };
        p.goes_on = within && long_is(minus(h->pieces[above].tip, p.place)) < AT_ITS_END;
        p.whole = p.tip;
        p.length = long_is(p.tip);
        p.at = plus(stands->at[bone], turn_vec(stands->round[bone], p.tip));
        p.round = stands->round[bone];
        if (!(p.length > 0)) return refuse(why, "\"%s\" ends where it begins, so nothing can be said of how it hangs.", her->bones[bone].name);
        if (g->how->lies == LIES_ON_HER) {
            p.firm = firmness(end);
            p.back *= pow(p.firm / (above < 0 ? p.firm : h->pieces[p.root].firm), SOFTER_ENDS);
            p.furthest = FURTHEST_ON_HER;
            p.sinks = SINKS;
        }
        if (p.kept) { p.furthest = fmin(p.furthest, FURTHEST_KEPT); p.sinks = SINKS_KEPT; }
        p.furthest = turns_at_most(text, dancer, her->bones[bone].name, p.furthest);
        h->pieces = more_room(h->pieces, h->count, sizeof *h->pieces);
        h->pieces[h->count++] = p;
        if (p.how->lies == LIES_TIGHT) tight_hinge(h, h->count - 1, stands);
    }
    return true;
}

static int bone_called(const struct character *her, const char *name)    /* -1 if there is none */
{
    int i = (int)her->bone_count;
    while (--i >= 0 && strcmp(her->bones[i].name, name)) {}
    return i;
}

/* What lies on another: it is pushed off her only as that is. In an outfit whose dance does not move them there is nothing to do. */
static bool add_turning_with(struct hanging *h, struct tracks *dance, const struct turns_with_text *t, const struct standing *stands, char *why)
{
    int bone = bone_called(h->her, t->bone), other = bone_called(h->her, t->with), with = piece_of(h, other);
    if (bone < 0 || !tracks_has(dance, bone, TRACK_TURN) || piece_of(h, bone) >= 0) return true;
    if (with < 0 || h->pieces[with].above >= 0) return refuse(why, "\"%s\" is to turn with \"%s\", which is no strip that hangs.", t->bone, t->with);
    struct piece p = h->pieces[with];
    p.bone = bone;
    p.parent = h->her->bones[bone].parent;
    p.root = h->count;
    p.strip = -1;
    p.with = with;
    p.place = stands->place[bone];
    p.stands = p.rest = stands->turn[bone];
    p.tip = p.whole = END_UNNAMED;
    p.length = long_is(p.tip);
    p.bodies.count = 0;
    h->pieces = more_room(h->pieces, h->count, sizeof *h->pieces);
    h->pieces[h->count++] = p;
    return true;
}

bool hanging_begin(struct hanging *h, const struct character *her, struct tracks *dance, const struct dance_text *text, int dancer, bool on_her, bool *used, char why[REASON_ROOM])
{
    struct groups g = { 0 };
    struct standing stands;
    int strips = 0;
    bool right = true;
    *h = (struct hanging){ .her = her };
    right = take_cloths(h, &g, text, dancer, on_her, why);
    for (int i = 0; i < text->hangs_too_count && !on_her && right; i++) if (text->hangs_too[i].dancer == dancer) right = take_unnamed(h, &g, text, &text->hangs_too[i], why);
    standing_begin(&stands, her);
    for (int left = g.count; right && left; left--) {
        int next = next_group(her, &g);
        if (next < 0) { right = refuse(why, "what hangs on her hangs on itself."); break; }
        g.of[next].done = true;
        used[g.of[next].how - text->hangs] = true;
        right = add_pieces(h, dance, &g.of[next], &stands, text, dancer, &strips, why);
    }
    for (int i = 0; i < text->turns_with_count && right && !on_her; i++) if (text->turns_with[i].dancer == dancer) right = add_turning_with(h, dance, &text->turns_with[i], &stands, why);
    if (right) spots_find(h, &stands);
    if (right) together_find(h);
    standing_end(&stands);
    for (int i = 0; i < g.count; i++) free(g.of[i].nodes);
    free(g.of);
    return right;
}

void hanging_end(struct hanging *h)
{
    for (int i = 0; i < h->spot_count; i++) free(h->spots[i].deep);
    free(h->pieces);
    free(h->body);
    free(h->spots);
    free(h->ties);
    free(h->pairs);
    *h = (struct hanging){ 0 };
}
