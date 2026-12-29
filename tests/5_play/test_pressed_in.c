/* test_pressed_in.c: plays back how a made-up dancer's chest gives way, and looks at where her skin is drawn then and which way it faces.
 * In:     src/5_play/pressed_in.c and what it needs
 * Out:    what was wrong, and how long it took for 20,000 points; ends with 1 if anything was wrong */
#include "../../src/5_play/pressed_in.c"
#include "../../src/shared/pressed_file.c"
#include "../../src/shared/pose.c"
#include "../../src/shared/clip.c"
#include "../../src/shared/bytes.c"
#include "../../src/shared/reader.c"
#include "../../src/shared/in_memory.c"
#include "../../src/shared/memory.c"
#include "../../src/shared/reason.c"
#include <stdio.h>

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

#define PLACE L"build\\tests\\pressed in"
#define PRESSED PLACE L"\\her.pressed"
#define MISSING PLACE L"\\none.pressed"

/* ---- The dancer: a sheet of skin that curves round her chest, seen in her file from another side than she stands; an arm; and a cage round the skin ---- */

enum { ROOT, SPINE, CHEST, BONES };
enum { SKIN, ARM, DRESS, PARTS };
enum { ACROSS = 150, UP = 134, ON_SKIN = ACROSS * UP, ON_DRESS = 3 };    /* 20,100 points, a good millimetre apart */
enum { WIDE = 40, HIGH = 32, DEEP = 6, NODES = WIDE * HIGH * DEEP };
enum { LEAN = 5, DENT = 10, FLAT_AND_LEANS = 20, ONE_GOES = 24, FRAMES = 60 };    /* frames in which something presses: one in which all is bent alike, one with a dent, one in which flesh is pressed nearly flat and leans, and one in which a single node goes */
static const float RATE = 60;
static const struct danced DANCE = { 5, 0 };
static const struct cage_size CAGE = { WIDE, HIGH, DEEP };
static struct file_head her_file = { .version = 1, .checksum = 99 };
static struct file_bone bones[BONES] = {
    { "Bip001", -1, { { 0, 1, 0 }, { 0, 0, 0, 1 }, { 1, 1, 1 } } },
    { "Bip001 Spine2", ROOT, { { 0, 0.3f, 0 }, { 0.6f, 0, 0, 0.8f }, { 1, 1, 1 } } },
    { "Skn_L_Chest_Cj_01", SPINE, { { 0.03f, 0.05f, 0.05f }, { 0, 0.28f, 0, 0.96f }, { 1, 1, 1 } } } };
static struct file_part heads[PARTS] = { { .name = "skin", .vertices = ON_SKIN, .joints = 2 }, { .name = "arm", .vertices = 1, .joints = 1 }, { .name = "dress", .vertices = ON_DRESS, .joints = 2 } };
static struct file_joint joints[2];
static struct vertex skin[ON_SKIN], dress[ON_DRESS], laid[ON_SKIN];
static struct part parts[PARTS] = { { .head = &heads[SKIN], .vertices = skin, .joints = joints }, { .head = &heads[ARM], .vertices = dress, .joints = joints }, { .head = &heads[DRESS], .vertices = dress, .joints = joints } };
static const struct character HER = { .file = (const uint8_t *)&her_file, .bone_count = BONES, .bones = bones, .part_count = PARTS, .parts = parts };
static struct pressed_point points[ON_SKIN + ON_DRESS];
static float built[NODES][3], goes[NODES][3];
static struct vector lies[ON_SKIN + ON_DRESS];               /* of each point, as her spine saw it as she was built */
static struct pose pose;
static char why[REASON_ROOM];

/* Round her spine, up her, and outwards; each from 0 to 1. */
static struct vector in_cage(float round, float up, float out)
{
    const float turned_by = 2 * round - 1, far_out = 0.09f + 0.06f * out + 0.02f * sinf(3 * up);
    return (struct vector){ sinf(turned_by) * far_out, 0.3f * up - 0.1f, cosf(turned_by) * far_out };
}
static struct vector vector_of(const float *k) { return (struct vector){ k[0], k[1], k[2] }; }

static struct pressed_point point_at(uint32_t part, uint32_t vertex, float x, float y, float z, float share, struct vector *is)    /* x, y, z: in cells */
{
    const int cx = (int)x, cy = (int)y, cz = (int)z, cell = cage_node(CAGE, cx, cy, cz);
    const struct pressed_point p = { part, vertex, (uint32_t)cell, { x - (float)cx, y - (float)cy, z - (float)cz }, share };
    struct vector rows[4];
    for (int k = 0; k < 4; k++) { const int n = cell + (k & 1) * WIDE + (k >> 1) * WIDE * HIGH; rows[k] = mix_vectors(vector_of(built[n]), vector_of(built[n + 1]), p.on[0]); }
    *is = mix_vectors(mix_vectors(rows[0], rows[1], p.on[1]), mix_vectors(rows[2], rows[3], p.on[1]), p.on[2]);
    return p;
}

static struct matrix back_from(const struct matrix *m)       /* of one that only turns and moves */
{
    struct matrix b;
    const struct vector at = bone_place(m);
    for (int i = 0; i < 3; i++) {
        for (int k = 0; k < 3; k++) b.row[i][k] = m->row[k][i];
        b.row[i][3] = -(m->row[0][i] * at.x + m->row[1][i] * at.y + m->row[2][i] * at.z);
    }
    return b;
}

static struct vector drawn(const struct matrix *places, const struct vertex *v, struct vector what, bool is_place)    /* as figure.hlsli has it */
{
    struct vector sum = { 0 }, none = { 0 };
    const float weights[2] = { v->weights.x, v->weights.y };
    for (int k = 0; k < 2; k++) {
        const struct matrix m = combine(&places[joints[k].bone], &joints[k].from_mesh);
        const struct vector at = place_from(&m, what), from = is_place ? none : place_from(&m, none);
        sum = (struct vector){ sum.x + weights[k] * (at.x - from.x), sum.y + weights[k] * (at.y - from.y), sum.z + weights[k] * (at.z - from.z) };
    }
    return sum;
}
static struct vector as_way(float4 v) { return (struct vector){ v.x, v.y, v.z }; }

static void make_her(void)
{
    static const struct placement IN_FILE = { { 0.2f, -0.1f, 0.4f }, { 0, 0.6f, 0, 0.8f }, { 1, 1, 1 } };    /* how what is in her file lies in the room as she was built */
    const struct matrix from_file = matrix_of(&IN_FILE), to_file = back_from(&from_file);
    if (!pose_create(&HER, &pose)) stop_for_memory();
    pose_take(&HER, &NOTHING_MOVES, 0, &pose);
    pose_place(&HER, (struct spot){ 0 }, &pose);
    for (int k = 0; k < 2; k++) { const struct matrix back = back_from(&pose.places[CHEST - k]); joints[k] = (struct file_joint){ (uint32_t)(CHEST - k), combine(&back, &from_file) }; }
    for (int n = 0; n < NODES; n++) {
        const struct vector at = in_cage((float)(n % WIDE) / (WIDE - 1), (float)(n / WIDE % HIGH) / (HIGH - 1), (float)(n / WIDE / HIGH) / (DEEP - 1));
        built[n][0] = at.x, built[n][1] = at.y, built[n][2] = at.z;
    }
    for (int i = 0; i < ON_SKIN; i++) {
        const float x = 0.5f + (WIDE - 2) * (float)(i % ACROSS) / ACROSS, y = 0.5f + (HIGH - 2) * (float)(i / ACROSS) / UP;
        points[i] = point_at(SKIN, (uint32_t)i, x, y, 3.4f, 1, &lies[i]);
        const struct vector room = place_from(&pose.places[SPINE], lies[i]);
        skin[i] = (struct vertex){ .position = place_from(&to_file, room), .uv = { 0.25f, 0.5f }, .weights = { 1, 0, 0, 0 }, .joints = { { 0, 1, 0, 0 } } };
    }
    for (int i = 0; i < ON_SKIN; i++) {                      /* what faces where, from the points beside it */
        const int x = i % ACROSS, y = i / ACROSS;
        const struct vector along = way_between(skin[i - (x > 0)].position, skin[i + (x < ACROSS - 1)].position), up = way_between(skin[i - (y > 0) * ACROSS].position, skin[i + (y < UP - 1) * ACROSS].position);
        const struct vector t = unit_vector(along);
        skin[i].normal = unit_vector(cross(along, up)), skin[i].tangent = (float4){ t.x, t.y, t.z, -1 };
    }
    const float shares[ON_DRESS] = { 1, 0.5f, 0 };
    for (uint32_t i = 0; i < ON_DRESS; i++) {
        points[ON_SKIN + i] = point_at(DRESS, i, 19.3f, 15.6f, 4.2f, shares[i], &lies[ON_SKIN + i]);
        dress[i] = skin[0];
        dress[i].position = place_from(&to_file, place_from(&pose.places[SPINE], lies[ON_SKIN + i]));
    }
}

/* ---- How far the flesh goes, as her spine sees it ---- */

static struct vector dent_middle(void) { return in_cage(0.5f, 0.5f, 0.7f); }
static struct vector gone(int frame, struct vector at)
{
    if (frame == LEAN) return (struct vector){ 0.01f + 0.3f * at.y - 0.2f * at.z, -0.25f * at.x + 0.1f * at.y, 0.35f * at.x + 0.15f * at.y - 0.3f * at.z };
    if (frame == FLAT_AND_LEANS) return (struct vector){ 0.5f * (at.z - 0.1f), 0, 0.5f * at.x - 0.9f * (at.z - 0.1f) };    /* by this her flesh would be turned inside out: 0.1 of its volume is left, less 0.25 */
    static const float ROUND_IT = 0.03f, GOES_IN = -0.025f;       /* m; how wide the dent is, and how deep */
    const struct vector off = way_between(dent_middle(), at);
    const float away = dot(off, off) / (ROUND_IT * ROUND_IT), share = away < 6 ? expf(-away) - expf(-6) : 0;
    return (struct vector){ 0.2f * GOES_IN * share, 0, GOES_IN * share };
}

static bool write_pressed(void)
{
    struct pressed_writer *w = pressed_write(PRESSED, &HER, DANCE, RATE, FRAMES, SPINE, CAGE, (const float (*)[3])built, points, _countof(points), why);
    if (!w) return false;
    static const int PRESSED_IN[] = { LEAN, DENT, FLAT_AND_LEANS, ONE_GOES };
    for (int k = 0; k < _countof(PRESSED_IN); k++) {
        const int frame = PRESSED_IN[k];
        for (int n = 0; n < NODES; n++) { const struct vector g = frame == ONE_GOES ? (struct vector){ 0, 0, n == cage_node(CAGE, 21, 15, 4) ? -0.01f : 0 } : gone(frame, vector_of(built[n])); goes[n][0] = g.x, goes[n][1] = g.y, goes[n][2] = g.z; }
        pressed_write_frame(w, (uint32_t)frame, (const float (*)[3])goes);
    }
    return pressed_write_end(w, why);
}

/* ---- What is seen ---- */

static void stand_somewhere(void)                            /* turned, and with her chest swung aside and a little larger */
{
    pose_take(&HER, &NOTHING_MOVES, 0, &pose);
    pose.placed[SPINE].turn = combine_turns(turn_about((struct vector){ 0, 0, 1 }, 0.5f), pose.placed[SPINE].turn);
    pose.placed[CHEST].turn = combine_turns(turn_about((struct vector){ 0.6f, 0.8f, 0 }, 0.3f), pose.placed[CHEST].turn);
    pose.placed[CHEST].position.y -= 0.02f, pose.placed[CHEST].scale = (struct vector){ 1.05f, 1.05f, 1.05f };
    pose_place(&HER, (struct spot){ 0.5f, -1.2f, 2.1f }, &pose);
}
static void lay(const struct pressed_in *p) { memcpy(laid, skin, sizeof laid); pressed_in_lay(p, SKIN, pose.places, laid); }

/* How far off the points are from where the flesh takes them, at most (m). */
static float off_place(int frame, const struct vertex *was, const struct vertex *is, int count, int first)
{
    float most = 0;
    for (int i = 0; i < count; i++) {
        const struct vector from = drawn(pose.places, &was[i], was[i].position, true), to = drawn(pose.places, &is[i], is[i].position, true), g = gone(frame, lies[first + i]), none = { 0 };
        const struct vector in_room = way_between(place_from(&pose.places[SPINE], none), place_from(&pose.places[SPINE], g)), went = way_between(from, to);
        const float share = points[first + i].share;
        most = fmaxf(most, vector_length(way_between((struct vector){ share * in_room.x, share * in_room.y, share * in_room.z }, went)));
    }
    return most;
}

static float degrees_between(struct vector a, struct vector b) { return 57.29578f * atan2f(vector_length(cross(a, b)), dot(a, b)); }

/* What she faces, against the points that are drawn beside each other: normal and tangent; and how much the normal changes from one point to the next. Not at the rim, where one is missing. */
struct faces { float normal, tangent, step; };
static struct faces look_at(const struct vertex *v)
{
    static struct vector at[ON_SKIN], normals[ON_SKIN];
    struct faces most = { 0 };
    for (int i = 0; i < ON_SKIN; i++) at[i] = drawn(pose.places, &v[i], v[i].position, true), normals[i] = drawn(pose.places, &v[i], v[i].normal, false);
    for (int y = 1; y < UP - 1; y++) for (int x = 1; x < ACROSS - 1; x++) {
        const int i = y * ACROSS + x;
        const struct vector along = way_between(at[i - 1], at[i + 1]), up = way_between(at[i - ACROSS], at[i + ACROSS]);
        most.normal = fmaxf(most.normal, degrees_between(normals[i], cross(along, up)));
        most.tangent = fmaxf(most.tangent, degrees_between(drawn(pose.places, &v[i], as_way(v[i].tangent), false), along));
        most.step = fmaxf(most.step, fmaxf(degrees_between(normals[i], normals[i - 1]), degrees_between(normals[i], normals[i - ACROSS])));
    }
    return most;
}

static void bends_alike(struct pressed_in *p)
{
    static const float SAME = 0.00001f, AS_IT_LIES = 0.3f;   /* m, two steps of the file; degrees, what is lost as neighbours are not as near as can be */
    check(pressed_in_take(p, LEAN / RATE, 1, pose.places), "in a frame in which something presses there is something to do");
    lay(p);
    const float off = off_place(LEAN, skin, laid, ON_SKIN, 0);
    const struct faces faces = look_at(laid), before = look_at(skin);
    float unit = 0;
    int others = 0;
    for (int i = 0; i < ON_SKIN; i++) {
        struct vertex same = laid[i];
        unit = fmaxf(unit, fmaxf(fabsf(vector_length(laid[i].normal) - 1), fabsf(vector_length(as_way(laid[i].tangent)) - 1)));
        same.position = skin[i].position, same.normal = skin[i].normal, same.tangent.x = skin[i].tangent.x, same.tangent.y = skin[i].tangent.y, same.tangent.z = skin[i].tangent.z;
        others += memcmp(&same, &skin[i], sizeof same) != 0;
    }
    printf("bent alike: %.4f mm off; normals %.3f and tangents %.3f degrees off (%.3f and %.3f unpressed)\n", 1000 * off, faces.normal, faces.tangent, before.normal, before.tangent);
    check(off < SAME, "her bones carry each point to where the flesh has taken it, however she stands and her chest swings");
    check(faces.normal < AS_IT_LIES, "she faces as the skin lies there");
    check(faces.tangent < AS_IT_LIES, "and what is painted on it runs along with it");
    check(unit < 1e-4f && !others, "both stay 1 long, and all else is as in her file");
}

static const float IN_A_CELL = 0.0022f;                      /* m; so far off is what goes evenly within a cell of a centimetre from a dent that is 25 mm deep over 30 mm */

static void dents(struct pressed_in *p)
{
    static const float NEARLY = 9, NO_EDGE = 6;              /* degrees: a cell is a centimetre large, and within it the dent is no straight line; and from point to point, some 2 mm apart */
    pressed_in_take(p, DENT / RATE, 1, pose.places);
    lay(p);
    const float off = off_place(DENT, skin, laid, ON_SKIN, 0);
    const struct faces faces = look_at(laid);
    int same = 0, far_off = 0;
    for (int i = 0; i < ON_SKIN; i++) {
        if (vector_length(way_between(dent_middle(), lies[i])) < 0.10f) continue;
        far_off++, same += !memcmp(&laid[i], &skin[i], sizeof laid[i]);
    }
    printf("a dent: %.3f mm off; normals %.2f, tangents %.2f degrees off, and %.2f from point to point\n", 1000 * off, faces.normal, faces.tangent, faces.step);
    check(off < IN_A_CELL, "a dent lies where it is to be");
    check(faces.normal < NEARLY && faces.tangent < NEARLY, "she faces as the dent lies");
    check(faces.step < NO_EDGE, "and that goes over from cell to cell without an edge");
    check(far_off > 1000 && same == far_off, "where nothing is pressed nothing changes, to the last bit");
}

static void shares(struct pressed_in *p)
{
    struct vertex is[ON_DRESS];
    memcpy(is, dress, sizeof is);
    pressed_in_take(p, DENT / RATE, 1, pose.places);
    pressed_in_lay(p, DRESS, pose.places, is);
    check(off_place(DENT, dress, is, ON_DRESS, ON_SKIN) < IN_A_CELL, "what goes along by half goes half as far");
    check(!memcmp(&is[2], &dress[2], sizeof *is) && memcmp(&is[1], &dress[1], sizeof *is), "and what does not go along stays, to the last bit");
    check(pressed_in_moves(p, SKIN) && pressed_in_moves(p, DRESS) && !pressed_in_moves(p, ARM), "skin and dress may move, her arm does not");
    pressed_in_lay(p, ARM, pose.places, is);
}

/* A fold of her dress stands steeply out of her, and what is painted on it does not run quite square to where it faces. */
static void flat_flesh(struct pressed_in *p)
{
    static const float STEEP = 1.15f, LEANS = 0.1f;          /* radians between where the fold faces and outwards; cosine of what is painted on it with that */
    struct vertex is[ON_DRESS], was[ON_DRESS];
    const struct vector none = { 0 };
    pose_take(&HER, &NOTHING_MOVES, 0, &pose);
    pose_place(&HER, (struct spot){ 0 }, &pose);             /* as she was built: so ways in her file are those that her spine sees, but for one turn */
    const struct matrix from_file = combine(&pose.places[SPINE], &joints[1].from_mesh), to_file = back_from(&from_file);
    const struct vector faces = way_between(place_from(&pose.places[SPINE], none), place_from(&pose.places[SPINE], (struct vector){ sinf(STEEP), 0, cosf(STEEP) })), runs = way_between(place_from(&pose.places[SPINE], none), place_from(&pose.places[SPINE], (struct vector){ cosf(STEEP), 0, -sinf(STEEP) }));
    struct vertex in_her_file[ON_DRESS];
    memcpy(in_her_file, dress, sizeof dress), memcpy(was, dress, sizeof was);
    for (int i = 0; i < ON_DRESS; i++) {
        const struct vector normal = way_between(place_from(&to_file, none), place_from(&to_file, faces)), along = way_between(place_from(&to_file, none), place_from(&to_file, runs));
        const struct vector t = unit_vector((struct vector){ along.x + LEANS * normal.x, along.y + LEANS * normal.y, along.z + LEANS * normal.z });
        was[i].normal = normal, was[i].tangent = (float4){ t.x, t.y, t.z, 1 };
    }
    memcpy(dress, was, sizeof dress), memcpy(is, was, sizeof is);
    pressed_in_take(p, FLAT_AND_LEANS / RATE, 1, pose.places);
    pressed_in_lay(p, DRESS, pose.places, is);
    const float turned = degrees_between(was[0].normal, is[0].normal), leant = dot(was[0].normal, as_way(was[0].tangent)), leans = dot(is[0].normal, as_way(is[0].tangent));
    printf("pressed nearly flat: turned by %.1f degrees; what is painted leans by %.3f, before by %.3f\n", turned, leans, leant);
    check(turned > 1 && turned < 60, "a steep fold on flesh that is pressed nearly flat turns with the flesh, and does not face into her");
    check(fabsf(leans - leant) < 0.002f, "and what is painted on it stays as square to it as in her file");
    memcpy(dress, in_her_file, sizeof dress);
}

static void carried_by_two(struct pressed_in *p)             /* bones, as at the rim of her chest */
{
    for (int i = 0; i < ON_SKIN; i++) skin[i].weights.y = (float)(i % ACROSS) / ACROSS, skin[i].weights.x = 1 - skin[i].weights.y;
    pressed_in_take(p, LEAN / RATE, 1, pose.places);
    lay(p);
    check(off_place(LEAN, skin, laid, ON_SKIN, 0) < 0.00001f, "between two bones that go different ways it lies there too");
    pressed_in_take(p, (LEAN - 0.9999) / RATE, 1, pose.places);
    lay(p);
    float most = 0;
    for (int i = 0; i < ON_SKIN; i++) most = fmaxf(most, fmaxf(degrees_between(laid[i].normal, skin[i].normal), degrees_between(as_way(laid[i].tangent), as_way(skin[i].tangent))));
    printf("just touched: turned by %.4f degrees\n", most);
    check(most < 0.05f, "she begins to turn from how she faces in her file, without a jump");
}

static void beside_one(struct pressed_in *p)
{
    struct vertex is[ON_DRESS];
    memcpy(is, dress, sizeof is);
    pressed_in_take(p, ONE_GOES / RATE, 1, pose.places);
    pressed_in_lay(p, DRESS, pose.places, is);
    check(!memcmp(&is[0].position, &dress[0].position, sizeof is[0].position) && degrees_between(dress[0].normal, is[0].normal) > 0.5f, "where a cell only bounds on one that is pressed, nothing goes, but it turns already, or there would be an edge");
}

static void stays_still(struct pressed_in *p)
{
    check(!pressed_in_take(p, 0, 1, pose.places) && !pressed_in_take(p, 7 / RATE, 1, pose.places) && !pressed_in_take(p, 30 / RATE, 1, pose.places), "in a frame without a touch there is nothing to do");
}

static void begins(void)
{
    strcpy_s(why, sizeof why, "something");
    check(!pressed_in_begin(MISSING, &HER, DANCE, why) && !why[0], "a file that is not there is nothing to tell");
    her_file.checksum++;
    check(!pressed_in_begin(PRESSED, &HER, DANCE, why) && strstr(why, "made for another version"), "one for another version of her is told");
    her_file.checksum--;
    pressed_in_end(NULL);
}

static void take_times(struct pressed_in *p)
{
    enum { TIMES = 200 };
    LARGE_INTEGER a, b, c, each;
    double take = 0, laying = 0, longest = 0;
    QueryPerformanceFrequency(&each);
    for (int i = 0; i < TIMES; i++) {
        QueryPerformanceCounter(&a);
        pressed_in_take(p, (LEAN + 0.0001 * (i % 9)) / RATE, 1, pose.places);
        QueryPerformanceCounter(&b);
        pressed_in_lay(p, SKIN, pose.places, laid);
        QueryPerformanceCounter(&c);
        const double one = 1000.0 * (double)(b.QuadPart - a.QuadPart) / (double)each.QuadPart, two = 1000.0 * (double)(c.QuadPart - b.QuadPart) / (double)each.QuadPart;
        take += one / TIMES, laying += two / TIMES, longest = fmax(longest, one + two);
    }
    printf("%d points, all of which move, in a cage of %d nodes: %.3f ms to take a picture and %.3f to lay them, on average; both together %.3f at most\n", ON_SKIN, NODES, take, laying, longest);
}

int main(void)
{
    CreateDirectoryW(L"build", NULL), CreateDirectoryW(L"build\\tests", NULL), CreateDirectoryW(PLACE, NULL);
    make_her();
    check(write_pressed(), "a file is written");
    begins();
    struct pressed_in *p = pressed_in_begin(PRESSED, &HER, DANCE, why);
    check(p != NULL, "it can be played back");
    if (!p) { printf("%s\n", why); return 1; }
    stand_somewhere();
    bends_alike(p);
    dents(p);
    shares(p);
    beside_one(p);
    stays_still(p);
    flat_flesh(p);
    stand_somewhere();
    carried_by_two(p);
    take_times(p);
    pressed_in_end(p);
    pose_free(&pose);
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
