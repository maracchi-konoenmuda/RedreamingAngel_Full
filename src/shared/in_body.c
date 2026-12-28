/* in_body.c: which of many places are in somebody's body as it is drawn, and where on her surface each is nearest to: asks the graphics card, or works it out on all cores.
 * In:     the triangles of her body; for each pose where their corners are, which way she looks, and the places
 * Out:    of each place the nearest triangle, if it is in her; and where on that
 * Test:   tests/shared/test_in_body.c
 *
 * src/card/in_body.cu does the same on the card. What decides stands in both_ways.h, once for both; here and there only stands which triangles are passed over. */
#include "in_body.h"
#include "card.h"
#include "memory.h"
#include <stdlib.h>
#include <string.h>

static struct vec corner_at(const struct drawn_body *b, const struct vector *at, int triangle, int corner) { return exactly(at[b->corners[triangle][corner]]); }

struct nearest in_body_nearest(const struct drawn_body *b, const struct vector *at, struct vec place, int t)
{
    struct nearest n = { .triangle = t };
    struct vec way = way_to_triangle(place, corner_at(b, at, t, 0), corner_at(b, at, t, 1), corner_at(b, at, t, 2), n.share);
    n.far = long_is(way);
    n.way = unit_vec(way);
    return n;
}

static int *room_at_least(int *had, int *room, int count)
{
    if (count <= *room) return had;
    free(had);
    *room = count + count / 4;                               /* somewhat more, so that the next pose finds enough */
    return room_for(*room, sizeof *had);
}

/* Triangles by cells: first how many lie in each, then where those of each begin, and then they are put there. */
struct cells { int count, start_room, *starts, those_room, *those; };
static void cells_clear(struct cells *c, int count)
{
    c->count = count;
    c->starts = room_at_least(c->starts, &c->start_room, count + 1);
    memset(c->starts, 0, ((size_t)count + 1) * sizeof *c->starts);
}
static void cells_share_out(struct cells *c)                 /* where each one ends; as they are put there, that goes back to where it begins */
{
    for (int i = 1; i <= c->count; i++) c->starts[i] += c->starts[i - 1];
    c->those = room_at_least(c->those, &c->those_room, c->starts[c->count]);
}
static void cells_take(struct cells *c, bool put, int cell, int triangle) { if (put) c->those[--c->starts[cell]] = triangle; else ++c->starts[cell]; }
static void cells_free(struct cells *c) { free(c->starts); free(c->those); }

struct box { struct vec low, high; };

/* ---- One pose on one core. Either grid is made only once a place needs it ---- */

struct pose_at_work {
    const struct drawn_body *b;
    const struct in_pose *pose;
    struct vec *flat, low, high;                             /* the points as she is seen from the front, and the box round them */
    struct cells ahead;                                      /* triangles over each square, as she is seen from the front */
    int wide;
    struct cells near_by;                                    /* outer triangles in each cube of the room, but for the needles */
    struct box *boxes;                                       /* round each of these */
    int near_count, *near_ones;                              /* which these are */
    struct vec corner;                                       /* of the room */
    int size[3], needle_count, *needles;
    bool has_ahead, has_near_by;
};

static void pose_begin(struct pose_at_work *k, const struct in_pose *pose)
{
    k->pose = pose;
    k->has_ahead = k->has_near_by = false;
    k->low = vec_is(INFINITY, INFINITY, INFINITY);
    k->high = times(k->low, -1);
    for (int i = 0; i < k->b->skin.count; i++) {
        k->flat[i] = seen_flat(&pose->of, exactly(pose->body[i]));
        k->low = less_of(k->low, k->flat[i]);
        k->high = more_of(k->high, k->flat[i]);
    }
}

/* ---- Straight ahead ---- */

static void fill_ahead(struct pose_at_work *k, bool put)
{
    for (int t = 0; t < k->b->count; t++) {
        const int *corner = k->b->corners[t];
        struct vec a = k->flat[corner[0]], b = k->flat[corner[1]], c = k->flat[corner[2]];
        struct square from = look_square(less_of(less_of(a, b), c), k->low), to = look_square(more_of(more_of(a, b), c), k->low);
        for (int y = from.y; y <= to.y; y++) for (int x = from.x; x <= to.x; x++) cells_take(&k->ahead, put, y * k->wide + x, t);
    }
}

static bool is_in_her(struct pose_at_work *k, struct vec place)
{
    struct vec p = seen_flat(&k->pose->of, place);
    if (!is_in_box(p, k->low, k->high)) return false;
    if (!k->has_ahead) {
        struct square last = look_square(k->high, k->low);
        k->wide = last.x + 1;
        cells_clear(&k->ahead, k->wide * (last.y + 1));
        fill_ahead(k, false);
        cells_share_out(&k->ahead);
        fill_ahead(k, true);
        k->has_ahead = true;
    }
    struct square is = look_square(p, k->low);
    int comes_out = 0;
    const int *start = &k->ahead.starts[is.y * k->wide + is.x];
    for (int i = start[0]; i < start[1]; i++) {
        const int *corner = k->b->corners[k->ahead.those[i]];
        comes_out += goes_through(minus(k->flat[corner[0]], p), minus(k->flat[corner[1]], p), minus(k->flat[corner[2]], p));
    }
    return comes_out > 0;
}

/* ---- The nearest triangle ---- */

static const double CUBE = 0.02;                             /* m; about as large as a triangle, so that few lie in one cube */
static int cube_at(double at, double from) { return (int)floor((at - from) / CUBE); }

static void fill_near_by(struct pose_at_work *k, bool put)
{
    for (int i = 0; i < k->near_count; i++) {
        const struct box *b = &k->boxes[k->near_ones[i]];
        const int to[3] = { cube_at(b->high.x, k->corner.x), cube_at(b->high.y, k->corner.y), cube_at(b->high.z, k->corner.z) };
        for (int z = cube_at(b->low.z, k->corner.z); z <= to[2]; z++) for (int y = cube_at(b->low.y, k->corner.y); y <= to[1]; y++) for (int x = cube_at(b->low.x, k->corner.x); x <= to[0]; x++)
            cells_take(&k->near_by, put, (z * k->size[1] + y) * k->size[0] + x, k->near_ones[i]);
    }
}
static void find_boxes(struct pose_at_work *k)
{
    const double furthest = long_is(minus(k->high, k->low));
    k->needle_count = k->near_count = 0;
    for (int t = 0; t < k->b->count; t++) {
        if (!k->b->outer[t]) continue;
        struct vec a = corner_at(k->b, k->pose->body, t, 0), b = corner_at(k->b, k->pose->body, t, 1), c = corner_at(k->b, k->pose->body, t, 2);
        if (is_needle(a, b, c, furthest)) { k->needles[k->needle_count++] = t; continue; }
        k->boxes[t] = (struct box){ less_of(less_of(a, b), c), more_of(more_of(a, b), c) };
        k->near_ones[k->near_count++] = t;
    }
}
static void make_near_by(struct pose_at_work *k)
{
    struct vec high = { -INFINITY, -INFINITY, -INFINITY };
    k->corner = times(high, -1);
    for (int i = 0; i < k->b->skin.count; i++) { struct vec p = exactly(k->pose->body[i]); k->corner = less_of(k->corner, p); high = more_of(high, p); }
    k->size[0] = cube_at(high.x, k->corner.x) + 1;
    k->size[1] = cube_at(high.y, k->corner.y) + 1;
    k->size[2] = cube_at(high.z, k->corner.z) + 1;
    find_boxes(k);
    cells_clear(&k->near_by, k->size[0] * k->size[1] * k->size[2]);
    fill_near_by(k, false);
    cells_share_out(&k->near_by);
    fill_near_by(k, true);
    k->has_near_by = true;
}

struct best { int triangle; double far; };
static bool is_beyond(struct vec place, const struct box *b, double far)    /* all of the box is further away than that */
{
    struct vec off = { fmax(fmax(b->low.x - place.x, place.x - b->high.x), 0), fmax(fmax(b->low.y - place.y, place.y - b->high.y), 0), fmax(fmax(b->low.z - place.z, place.z - b->high.z), 0) };
    return inner(off, off) > far * far;
}
static void look_at(const struct pose_at_work *k, struct vec place, int t, struct best *best)
{
    double share[3], far = long_is(way_to_triangle(place, corner_at(k->b, k->pose->body, t, 0), corner_at(k->b, k->pose->body, t, 1), corner_at(k->b, k->pose->body, t, 2), share));
    if (far < best->far || (far == best->far && t < best->triangle)) *best = (struct best){ t, far };
}

/* From the cube that it is in outwards, ring by ring, until all that is further out is further away than the best so far. */
static int nearest_triangle(struct pose_at_work *k, struct vec place, double within)
{
    if (!k->has_near_by) make_near_by(k);
    struct best best = { NOT_IN_HER, within };
    const int is[3] = { cube_at(place.x, k->corner.x), cube_at(place.y, k->corner.y), cube_at(place.z, k->corner.z) };
    for (int i = 0; i < k->needle_count; i++) look_at(k, place, k->needles[i], &best);
    for (int ring = 0; (ring - 1) * CUBE <= best.far + MAY_BE_OFF; ring++) {
        for (int z = max(is[2] - ring, 0); z <= min(is[2] + ring, k->size[2] - 1); z++) for (int y = max(is[1] - ring, 0); y <= min(is[1] + ring, k->size[1] - 1); y++) {
            bool side = abs(z - is[2]) == ring || abs(y - is[1]) == ring;
            for (int x = is[0] - ring; x <= is[0] + ring; x += side || !ring ? 1 : 2 * ring) {
                if (x < 0 || x >= k->size[0]) continue;
                const int *start = &k->near_by.starts[(z * k->size[1] + y) * k->size[0] + x];
                for (int i = start[0]; i < start[1]; i++) {
                    int t = k->near_by.those[i];
                    if (!is_beyond(place, &k->boxes[t], best.far + MAY_BE_OFF)) look_at(k, place, t, &best);
                }
            }
        }
    }
    return best.triangle;
}

/* ---- All poses ---- */

static void ask_cores(const struct drawn_body *b, int places, double within, const struct in_pose *poses, int count, int *triangles)
{
    int p;
#pragma omp parallel
    {
        struct pose_at_work k = { .b = b, .flat = room_for(b->skin.count, sizeof *k.flat), .needles = room_for(b->count, sizeof *k.needles),
                                  .boxes = room_for(b->count, sizeof *k.boxes), .near_ones = room_for(b->count, sizeof *k.near_ones) };
#pragma omp for schedule(dynamic, 4)
        for (p = 0; p < count; p++) {
            pose_begin(&k, &poses[p]);
            for (int i = 0; i < places; i++) {
                struct vec place = exactly(poses[p].places[i]);
                triangles[(size_t)p * places + i] = is_in_her(&k, place) ? nearest_triangle(&k, place, within) : NOT_IN_HER;
            }
        }
        free(k.flat);
        free(k.needles);
        free(k.boxes);
        free(k.near_ones);
        cells_free(&k.ahead);
        cells_free(&k.near_by);
    }
}

/* How many poses the card is given at once: enough that it is well at work, and so few that a question takes it milliseconds, as it draws the screen too. */
enum { POSES_AT_ONCE = 256 };

static bool ask_card(const struct card_asks *asks, const struct drawn_body *b, int places, double within, const struct in_pose *poses, int count, int *triangles)
{
    struct card_body *body = asks->body_begin(b->skin.count, b->count, b->corners, b->outer, places, within);
    bool right = body != NULL;
    for (int from = 0; right && from < count; from += POSES_AT_ONCE) {
        int p, now = min(count - from, POSES_AT_ONCE);
        struct card_poses room = asks->body_room(body, now);
        right = room.body != NULL;
        if (!right) break;
#pragma omp parallel for schedule(static)
        for (p = 0; p < now; p++) {
            const struct in_pose *pose = &poses[from + p];
            memcpy(room.body[(size_t)p * b->skin.count], pose->body, b->skin.count * sizeof *pose->body);
            memcpy(room.places[(size_t)p * places], pose->places, places * sizeof *pose->places);
            room.of[p] = pose->of;
        }
        card_is_asked();
        const int *answers = asks->body_ask(body, now);
        card_has_answered();
        right = answers != NULL;
        if (right) memcpy(&triangles[(size_t)from * places], answers, (size_t)now * places * sizeof *triangles);
    }
    if (!right) card_failed();
    asks->body_end(body);
    return right;
}

void in_body_ask(const struct drawn_body *b, int places, double within, const struct in_pose *poses, int count, int *triangles)
{
    if (!count || !places) return;
    const struct card_asks *asks = card();
    if (!asks || !ask_card(asks, b, places, within, poses, count, triangles)) ask_cores(b, places, within, poses, count, triangles);
}
