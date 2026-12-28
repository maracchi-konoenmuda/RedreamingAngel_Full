/* test_finer.c: the finer surface: a made-up ball gets round and a made-up box stays, hems get round and their corners stay, a text calls places sharp or round, and nothing gapes in any pose.
 * In:     src/shared/finer*.c and edge_words.c; and the dances of the three if data/ is there, or lies where the variable DATA_FOLDER says
 * Out:    ends with 1 if anything is wrong. Without the private files it says so, and only what is made up is tested */
#include <windows.h>
#include "../../src/shared/finer.c"
#include "../../src/shared/finer_edges.c"
#include "../../src/shared/finer_layers.c"
#include "../../src/shared/finer_points.c"
#include "../../src/shared/edge_words.c"
#include "../../src/shared/bone_name.c"
#include "../../src/shared/memory.c"
#include "../../src/shared/reason.c"
#include "../../src/shared/in_memory.c"
#include "../../src/shared/bytes.c"
#include "../../src/shared/reader.c"
#include "../../src/shared/character.c"
#include "../../src/shared/outfit.c"
#include "../../src/shared/clip.c"
#include "../../src/shared/rest.c"
#include "../../src/shared/cloths.c"
#include "../../src/shared/dance_file.c"
#include "../../src/shared/pose.c"
#include <stdio.h>

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

/* ---- Somebody made up of triangles, on two bones: the second is 1 m along y from the first ---- */

enum { MOST_PARTS = 4, MOST_VERTICES = 4096 };
static struct vertex vertices[MOST_PARTS][MOST_VERTICES];
static uint32_t indices[MOST_PARTS][MOST_VERTICES];          /* each corner of each triangle has a vertex of its own, as at a seam of the texture */
static struct file_part heads[MOST_PARTS];
static struct file_joint joints[2];
static struct file_patch patches[MOST_PARTS];
static struct part parts[MOST_PARTS];
static struct file_bone bones[2];
static struct file_material material;
static struct character somebody;

static void begin(void)
{
    static const struct matrix SAME = { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 } } };
    memset(heads, 0, sizeof heads);
    memset(&material, 0, sizeof material);
    strcpy_s(material.name, sizeof material.name, "Cloth");
    material.look = LOOK_DRAWN;
    for (int i = 0; i < 2; i++) {
        bones[i] = (struct file_bone){ .parent = i - 1, .built = { { 0, (float)i, 0 }, { 0, 0, 0, 1 }, { 1, 1, 1 } } };
        strcpy_s(bones[i].name, sizeof bones[i].name, i ? "Bip001 Head" : "Bip001 Neck");
        joints[i] = (struct file_joint){ (uint32_t)i, SAME };
        joints[i].from_mesh.row[1][3] = (float)-i;
    }
    somebody = (struct character){ .bones = bones, .bone_count = 2, .materials = &material, .material_count = 1, .parts = parts };
}

static void begin_part(void)
{
    uint32_t i = somebody.part_count++;
    heads[i] = (struct file_part){ .shown = PART_SHOWN, .joints = 2, .patches = 1, .head = NO_BONE };
    parts[i] = (struct part){ &heads[i], vertices[i], joints, indices[i], &patches[i] };
}

static struct vector v3(double x, double y, double z) { return (struct vector){ (float)x, (float)y, (float)z }; }

/* The light of each corner goes the way of light; without one, that of the triangle. The second bone carries the more, the higher a corner is. */
static void triangle(struct vector a, struct vector b, struct vector c, const struct vector light[3])
{
    uint32_t i = somebody.part_count - 1;
    const struct vector at[3] = { a, b, c }, out = unit_vector(cross(way_between(a, b), way_between(a, c)));
    for (int k = 0; k < 3; k++) {
        uint32_t n = heads[i].vertices++;
        float second = fminf(fmaxf(at[k].y, 0), 1);
        vertices[i][n] = (struct vertex){ .position = at[k], .joints = { { 0, 1, 0, 0 } }, .weights = { 1 - second, second, 0, 0 }, .normal = light ? light[k] : out };
        indices[i][n] = n;
    }
    patches[i] = (struct file_patch){ 0, heads[i].indices = heads[i].vertices, 0 };
}
static const struct vector EVEN_LIGHT[3] = { { 0, 1, 0 }, { 0, 1, 0 }, { 0, 1, 0 } };    /* nowhere broken, and nothing to tell which way is out */
static void four_corners(struct vector a, struct vector b, struct vector c, struct vector d, const struct vector light[3]) { triangle(a, b, c, light); triangle(a, c, d, light); }

static const struct matrix BUILT[2] = { { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 } } }, { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 } } } };
static struct f3 place_of(const struct finer *f, uint32_t part, uint32_t point) { return finer_place(&f->parts[part], parts[part].vertices, BUILT, point); }
static struct f3 flat_place(const struct finer *f, uint32_t part, uint32_t point)
{
    const struct round_point *p = &f->parts[part].points[point];
    struct f3 sum = { 0, 0, 0 };
    for (int k = 0; k < 3; k++) {
        struct vector at = parts[part].vertices[f->parts[part].triangles[p->triangle].corner[k]].position;
        sum = f3_mix(sum, 1, f3_is(at.x, at.y, at.z), k == 2 ? 1 - p->share[0] - p->share[1] : p->share[k]);
    }
    return sum;
}
static float apart(struct f3 a, struct f3 b) { return f3_long(f3_mix(a, 1, b, -1)); }
static float farthest_bent(const struct finer *f)
{
    float most = 0;
    for (uint32_t i = 0; i < f->part_count; i++) for (uint32_t k = 0; k < f->parts[i].point_count; k++) most = fmaxf(most, apart(place_of(f, i, k), flat_place(f, i, k)));
    return most;
}

/* ---- What gets round and what does not ---- */

static void add_ball(void)
{
    const double g = 1.618034;
    const struct vector c[12] = { v3(-1, g, 0), v3(1, g, 0), v3(-1, -g, 0), v3(1, -g, 0), v3(0, -1, g), v3(0, 1, g), v3(0, -1, -g), v3(0, 1, -g), v3(g, 0, -1), v3(g, 0, 1), v3(-g, 0, -1), v3(-g, 0, 1) };
    static const int OF[20][3] = { { 0, 11, 5 }, { 0, 5, 1 }, { 0, 1, 7 }, { 0, 7, 10 }, { 0, 10, 11 }, { 1, 5, 9 }, { 5, 11, 4 }, { 11, 10, 2 }, { 10, 7, 6 }, { 7, 1, 8 },
                                   { 3, 9, 4 }, { 3, 4, 2 }, { 3, 2, 6 }, { 3, 6, 8 }, { 3, 8, 9 }, { 4, 9, 5 }, { 2, 4, 11 }, { 6, 2, 10 }, { 8, 6, 7 }, { 9, 8, 1 } };
    begin();
    begin_part();
    for (int i = 0; i < 20; i++) triangle(unit_vector(c[OF[i][0]]), unit_vector(c[OF[i][1]]), unit_vector(c[OF[i][2]]), EVEN_LIGHT);
}

/* Every edge between two finer triangles is one of exactly two that run along it in opposite ways: nothing gapes, as long as each spot is at one place. */
static int64_t *seen;
static int by_edge(const void *a, const void *b) { int64_t x = *(const int64_t *)a, y = *(const int64_t *)b; return x < y ? -1 : x > y; }
static bool closed(const struct finer *f)
{
    size_t count = 0, all = 0;
    for (uint32_t i = 0; i < f->part_count; i++) all += f->parts[i].corner_count;
    seen = room_for(all, sizeof *seen);
    for (uint32_t i = 0; i < f->part_count; i++)
        for (uint32_t k = 0; k < f->parts[i].corner_count; k++) {
            const struct finer_part *p = &f->parts[i];
            int64_t from = p->points[p->corners[k]].spot, to = p->points[p->corners[k % 3 == 2 ? k - 2 : k + 1]].spot;
            seen[count++] = (min(from, to) << 33) | (max(from, to) << 1) | (from < to);
        }
    qsort(seen, count, sizeof *seen, by_edge);
    bool right = count % 2 == 0;
    for (size_t i = 0; i + 1 < count && right; i += 2) right = seen[i] + 1 == seen[i + 1] && !(seen[i] & 1) && (i + 2 == count || seen[i + 2] >> 1 != seen[i] >> 1);
    free(seen);
    return right;
}

static void a_ball_and_a_box(void)
{
    struct finer f;
    float flat_off = 0, round_off = 0;
    add_ball();
    finer_make(&somebody, NULL, "Eldreda", &f);
    for (uint32_t k = 0; k < f.parts[0].point_count; k++) {
        flat_off = fmaxf(flat_off, fabsf(f3_long(flat_place(&f, 0, k)) - 1));
        round_off = fmaxf(round_off, fabsf(f3_long(place_of(&f, 0, k)) - 1));
    }
    printf("    a ball of 20 triangles, 1 m from its middle: %.0f mm off when flat, %.0f mm when round\n", 1000 * flat_off, 1000 * round_off);
    check(flat_off > 0.19f && round_off * 5 < flat_off, "a ball of few triangles comes at least 5 times nearer to a true ball, though each corner of each triangle is a vertex of its own");
    check(f.parts[0].corner_count == 3 * 16 * 20, "each triangle is cut into 16");
    check(f.spot_count == 162, "what lies at one place is one spot: 12 corners, 3 on each of 30 edges, 3 in each of 20 triangles");
    check(closed(&f), "the finer ball is closed");
    finer_free(&f);

    begin();
    begin_part();
    struct vector c[8];
    for (int i = 0; i < 8; i++) c[i] = v3(i & 1 ? 0.1 : -0.1, i & 2 ? 0.2 : -0.2, i & 4 ? 0.3 : -0.3);
    static const int SIDES[6][4] = { { 0, 2, 3, 1 }, { 4, 5, 7, 6 }, { 0, 1, 5, 4 }, { 2, 6, 7, 3 }, { 0, 4, 6, 2 }, { 1, 3, 7, 5 } };
    for (int i = 0; i < 6; i++) four_corners(c[SIDES[i][0]], c[SIDES[i][1]], c[SIDES[i][2]], c[SIDES[i][3]], EVEN_LIGHT);
    finer_make(&somebody, NULL, "Eldreda", &f);
    check(farthest_bent(&f) < 1e-7f, "a box stays where it is, edges and all");
    check(closed(&f), "the box is closed");
    finer_free(&f);
}

/* Two flat sides that lean against each other by so many degrees, cut into more strips than a stone has. */
static float bent_at(double degrees, bool broken, const struct edge_words *words)
{
    double a = degrees / 57.29577951;
    struct finer f;
    begin();
    begin_part();
    for (int i = 0; i < 8; i++) {
        double from = i * 0.1, to = from + 0.1;
        four_corners(v3(-0.1, 0, from), v3(-0.1, 0, to), v3(0, 0, to), v3(0, 0, from), broken ? NULL : EVEN_LIGHT);
        four_corners(v3(0, 0, from), v3(0, 0, to), v3(0.1 * cos(a), -0.1 * sin(a), to), v3(0.1 * cos(a), -0.1 * sin(a), from), broken ? NULL : EVEN_LIGHT);
    }
    finer_make(&somebody, words, "Eldreda", &f);
    float most = farthest_bent(&f);
    finer_free(&f);
    return most;
}

static void write_words(const char *said)
{
    FILE *file = _wfopen(L"build\\tests\\made_up.edges", L"wb");
    if (!file) { check(false, "a text can be written"); return; }
    fputs(said, file);
    fclose(file);
}

/* A spike of so many sides on a flat bottom, like those on belts. Its sides are 58 degrees apart if there are 5 of them. */
static float spike(int sides, const struct edge_words *words)
{
    struct finer f;
    begin();
    begin_part();
    for (int i = 0; i < sides; i++) {
        double a = i * 6.283185307 / sides, b = (i + 1) * 6.283185307 / sides;
        struct vector from = v3(0.02 * cos(a), 0, -0.02 * sin(a)), to = v3(0.02 * cos(b), 0, -0.02 * sin(b));
        triangle(from, to, v3(0, 0.03, 0), EVEN_LIGHT);
        triangle(to, from, v3(0, 0, 0), EVEN_LIGHT);
    }
    finer_make(&somebody, words, "Eldreda", &f);
    float most = farthest_bent(&f);
    finer_free(&f);
    return most;
}

static void what_is_sharp(void)
{
    check(spike(5, NULL) < 1e-7f, "a spike of few triangles stays as it was cut");
    check(spike(16, NULL) > 1e-4f, "a cone gets round");

    check(bent_at(60, false, NULL) > 0.002f, "two sides that are 60 degrees apart, as those of a finger, get round");
    check(bent_at(85, false, NULL) < 1e-7f, "85 degrees stay sharp");
    check(bent_at(45, true, NULL) < 1e-7f, "45 degrees stay sharp where the light is broken too");
    check(bent_at(15, true, NULL) > 0.0005f, "15 degrees get round, even where the light is broken");

    static struct edge_words words;
    char why[REASON_ROOM] = "";
    wchar_t path[MAX_PATH];
    static const wchar_t FILE_OF_WORDS[] = L"build\\tests\\made_up.edges";
    write_words("# a remark\n\nround  Eldreda   material  Clo*\nsharp  Lindverne bone Bip001 Neck\n");
    check(edge_words_open(FILE_OF_WORDS, &words, why) && words.count == 2, "a text of two lines is read");
    check(bent_at(85, true, &words) > 0.002f, "what the text calls round gets round, by its material");
    check(spike(5, &words) > 1e-4f, "a spike too, if the text calls it round");
    write_words("round  *  material  Clo*\r\nsharp  Eld*  bone  Bip001 Neck  \r\n");
    check(edge_words_open(FILE_OF_WORDS, &words, why) && bent_at(40, false, &words) < 1e-7f, "what the text calls sharp stays, by its bone, whatever is said of its material");
    write_words("ridged Eldreda thing Bip001 Neck of Clo*\n");
    check(edge_words_open(FILE_OF_WORDS, &words, why) && bent_at(45, false, &words) < 1e-7f, "a ridge of 45 degrees stays where the text calls a thing ridged");
    check(bent_at(30, false, &words) > 0.002f, "but what turns by 30 gets round there too");
    check(bent_at(45, false, NULL) > 0.002f, "and without the text so does the ridge");
    write_words("ridged Eldreda thing Bip001 Head\nridged * thing * of Leather\nridged Lindverne thing *\n");
    check(edge_words_open(FILE_OF_WORDS, &words, why) && words.count == 3 && bent_at(45, false, &words) > 0.002f, "a thing that another bone carries, of another material or of somebody else is not meant");
    write_words("round * material Cloth\nsharp Eldreda arm L Hand\n");
    check(!edge_words_open(FILE_OF_WORDS, &words, why) && strstr(why, "line 2"), "a line that cannot be understood is told of");
    write_words("soft Eldreda bone L Hand\n");
    check(!edge_words_open(FILE_OF_WORDS, &words, why) && strstr(why, "sharp, ridged or round"), "and so is one that says none of the three");
    DeleteFileW(FILE_OF_WORDS);
    check(edge_words_open(FILE_OF_WORDS, &words, why) && !words.count, "without a text nothing is said");
    edge_words_beside(L"C:\\some.where\\dance.txt", path, MAX_PATH);
    check(!wcscmp(path, L"C:\\some.where\\dance.edges"), "the text lies beside that of the dance");
}

/* A brow is a sheet, a little bent, close before the edge between two triangles of a ball, which is somebody's face. */
static void a_brow(void)
{
    static struct file_material both[2];
    static struct file_patch two[2];
    struct finer f;
    add_ball();
    uint32_t skin = heads[0].indices;
    four_corners(v3(-0.05, 0, 0.84), v3(0, 0, 0.8515), v3(0, 0.05, 0.8515), v3(-0.05, 0.05, 0.84), EVEN_LIGHT);
    four_corners(v3(0, 0, 0.8515), v3(0.05, 0, 0.84), v3(0.05, 0.05, 0.84), v3(0, 0.05, 0.8515), EVEN_LIGHT);
    both[0] = both[1] = material;
    both[0].look = both[1].look = LOOK_FACE;
    both[1].shows_through = 1;
    two[0] = (struct file_patch){ 0, skin, 0 };
    two[1] = (struct file_patch){ skin, 12, 1 };
    heads[0].patches = 2;
    parts[0].patches = two;
    somebody.materials = both;
    somebody.material_count = 2;
    finer_make(&somebody, NULL, "Eldreda", &f);
    float close = 0, elsewhere = 0;
    for (uint32_t k = 0; k < f.parts[0].point_count; k++) {
        float bent = apart(place_of(&f, 0, k), flat_place(&f, 0, k));
        uint32_t of = f.parts[0].points[k].triangle;
        if (of >= 20 || of == 6 || of == 15)    /* the brow, and the two behind it */
            close = fmaxf(close, bent);
        else elsewhere = fmaxf(elsewhere, bent);
    }
    check(close < 1e-7f, "a brow stays where it is, and so does the skin behind it");
    check(elsewhere > 0.1f, "the rest of the face gets round");
    finer_free(&f);
}

/* A limb of 8 sides, one of them flat under a sheet that lies 1 mm over it, like a patch on a sleeve. */
static void a_sheet_over_a_limb(void)
{
    struct finer f;
    const double side = 0.1 * cos(6.283185307 / 16);    /* how far the middle of a side is from the middle of the limb */
    begin();
    begin_part();
    for (int i = 0; i < 8; i++) {
        double a = (i - 0.5) * 6.283185307 / 8, b = (i + 0.5) * 6.283185307 / 8;
        for (int k = 0; k < 2; k++) four_corners(v3(0.1 * cos(a), 0.1 * sin(a), k * 0.1), v3(0.1 * cos(b), 0.1 * sin(b), k * 0.1), v3(0.1 * cos(b), 0.1 * sin(b), k * 0.1 + 0.1), v3(0.1 * cos(a), 0.1 * sin(a), k * 0.1 + 0.1), EVEN_LIGHT);
    }
    begin_part();
    four_corners(v3(side + 0.001, -0.03, 0.05), v3(side + 0.001, 0.03, 0.05), v3(side + 0.001, 0.03, 0.15), v3(side + 0.001, -0.03, 0.15), EVEN_LIGHT);
    finer_make(&somebody, NULL, "Eldreda", &f);
    float under = 0, elsewhere = 0;
    for (uint32_t k = 0; k < f.parts[0].point_count; k++) {
        struct f3 at = place_of(&f, 0, k);
        if (at.x > 0 && fabsf(at.y) < 0.03f) under = fmaxf(under, at.x);
        else if (at.x < 0) elsewhere = fmaxf(elsewhere, apart(at, flat_place(&f, 0, k)));
    }
    check(under < side + 0.0008f, "what lies under a sheet is not bent out through it");
    check(elsewhere > 0.005f, "its other sides get round");
    finer_free(&f);
}

/* A flat round of so many pieces, 1 m from its middle: how far its open edge is off a circle at most. */
static float hem(int pieces, const struct edge_words *words)
{
    struct finer f;
    float off = 0;
    begin();
    begin_part();
    for (int i = 0; i < pieces; i++) {
        double a = 6.283185307 * i / pieces, b = 6.283185307 * (i + 1) / pieces;
        triangle(v3(0, 0, 0), v3(sin(a), 0, cos(a)), v3(sin(b), 0, cos(b)), NULL);
    }
    finer_make(&somebody, words, "Eldreda", &f);
    for (uint32_t k = 0; k < f.parts[0].point_count; k++)
        if (f.parts[0].points[k].share[0] == 0) off = fmaxf(off, fabsf(1 - f3_long(place_of(&f, 0, k))));    /* the first corner is the middle */
    finer_free(&f);
    return off;
}

static void hems(void)
{
    struct finer f;
    static struct edge_words ridged = { 1, { { EDGES_RIDGED, BY_THING, "*", "*", "*" } } };
    check(hem(10, NULL) < 0.0024f, "a hem of 10 pieces gets round along itself; flat it is 49 mm off");
    check(hem(13, &ridged) > 0.028f, "one of 13 pieces keeps its corners where the text calls a thing ridged");
    check(hem(16, &ridged) < 0.001f, "but not one of 16");

    begin();
    begin_part();
    four_corners(v3(0, 0, 0), v3(0, 0, 0.1), v3(0.1, 0, 0.1), v3(0.1, 0, 0), NULL);
    finer_make(&somebody, NULL, "Eldreda", &f);
    check(farthest_bent(&f) < 1e-7f, "the corners of a sheet stay corners");
    finer_free(&f);
}

/* A thin cloth: two sides on each other, bent like a roof in 4 pieces of 30 degrees, one facing up and one down. */
static void thin_cloth(void)
{
    struct finer f;
    struct vector at[5][2];
    double x = 0, y = 0, a = 0.785;
    for (int i = 0; i < 5; i++) {
        at[i][0] = v3(x, y, 0);
        at[i][1] = v3(x, y, 0.1);
        x += 0.03 * cos(a);
        y += 0.03 * sin(a);
        a -= 0.5236;
    }
    begin();
    begin_part();
    for (int i = 0; i < 4; i++) four_corners(at[i][0], at[i][1], at[i + 1][1], at[i + 1][0], NULL);
    for (int i = 0; i < 4; i++) four_corners(at[i][0], at[i + 1][0], at[i + 1][1], at[i][1], NULL);
    write_words("round * material *\n");    /* so that broken light does not count */
    static struct edge_words words;
    char why[REASON_ROOM];
    edge_words_open(L"build\\tests\\made_up.edges", &words, why);
    finer_make(&somebody, &words, "Eldreda", &f);
    const struct finer_part *p = &f.parts[0];
    float farthest = 0;
    for (uint32_t k = 0; k < p->point_count; k++) {
        if (p->points[k].triangle >= 8) continue;
        float nearest = 1;
        for (uint32_t n = 0; n < p->point_count; n++) if (p->points[n].triangle >= 8) nearest = fminf(nearest, apart(place_of(&f, 0, k), place_of(&f, 0, n)));
        farthest = fmaxf(farthest, nearest);
    }
    check(farthest_bent(&f) > 0.0005f, "a thin cloth of two sides gets round");
    check(farthest < 1e-6f, "and its two sides stay on each other");
    finer_free(&f);
}

/* ---- Gaps ---- */

/* The sides of all triangles, found from the file alone and not from what finer.c made of it. low, high: where its two ends are as she is built, one of them the lower one. */
struct file_side { struct vector low, high; uint32_t part, triangle, at; bool from_low; };
static struct file_side *sides;
static size_t side_count;
static int by_ends(const void *a, const void *b) { return memcmp(a, b, 2 * sizeof(struct vector)); }

static void take_sides(const struct character *c)
{
    size_t most = 0;
    for (uint32_t i = 0; i < c->part_count; i++) most += c->parts[i].head->indices;
    sides = room_for(most, sizeof *sides);
    side_count = 0;
    for (uint32_t i = 0; i < c->part_count; i++) {
        const struct part *p = &c->parts[i];
        if (p->head->shown != PART_SHOWN || (p->patches[0].material >= c->material_count)) continue;    /* what only throws a shadow lies on what is seen */
        for (uint32_t k = 0; k < p->head->indices; k++) {
            struct vector from = p->vertices[p->indices[k]].position, to = p->vertices[p->indices[k % 3 == 2 ? k - 2 : k + 1]].position;
            bool low = memcmp(&from, &to, sizeof from) < 0;
            sides[side_count++] = (struct file_side){ low ? from : to, low ? to : from, i, k / 3, k % 3, low };
        }
    }
    qsort(sides, side_count, sizeof *sides, by_ends);
}

/* So many quarters of the way from the low end to the high one. */
static struct f3 on_side(const struct finer *f, const struct character *c, struct matrix *const *to_stage, const struct file_side *s, int quarters)
{
    struct round_point point = { .triangle = s->triangle };
    struct finer_part one = f->parts[s->part];
    float share[3] = { 0, 0, 0 };
    share[s->at] = (float)(s->from_low ? 4 - quarters : quarters) / 4;
    share[(s->at + 1) % 3] = 1 - share[s->at];
    point.share[0] = share[0];
    point.share[1] = share[1];
    one.points = &point;
    return finer_place(&one, c->parts[s->part].vertices, to_stage[s->part], 0);
}

struct gap { float ends, between; size_t pairs; };    /* m; between: by how much more than at the ends, where the files themselves may have them apart */
static void look_for_gaps(const struct finer *f, const struct character *c, struct matrix *const *to_stage, struct gap *gap)
{
    gap->pairs = 0;
    for (size_t i = 0, end; i < side_count; i = end) {
        for (end = i + 1; end < side_count && !by_ends(&sides[i], &sides[end]); end++) {}
        for (size_t a = i; a < end; a++) {
            float least = 1, ends = 0;    /* the one that it goes with, if there are more than two */
            for (size_t b = i; b < end; b++) {
                if (sides[a].from_low == sides[b].from_low) continue;
                float off[5], here = 0;
                for (int n = 0; n < 5; n++) off[n] = apart(on_side(f, c, to_stage, &sides[a], n), on_side(f, c, to_stage, &sides[b], n));
                for (int n = 1; n < 4; n++) here = fmaxf(here, off[n] - fmaxf(off[0], off[4]));
                if (here < least) { least = here; ends = fmaxf(off[0], off[4]); }
            }
            if (least == 1) continue;
            gap->pairs++;
            gap->between = fmaxf(gap->between, least);
            gap->ends = fmaxf(gap->ends, ends);
        }
    }
}

/* A tube of 6 sides in two parts, that is bent and turned where they meet. */
static void a_tube_that_bends(void)
{
    enum { ROUND = 6, HIGH = 8 };
    struct finer f;
    begin();
    for (int i = 0; i < HIGH; i++) {
        if (i % (HIGH / 2) == 0) begin_part();
        for (int k = 0; k < ROUND; k++) {
            struct vector at[4];
            for (int n = 0; n < 4; n++) { double a = 6.283185307 * ((k + n % 2) % ROUND) / ROUND; at[n] = v3(0.2 * sin(a), (double)(i + n / 2) / HIGH, 0.2 * cos(a)); }
            four_corners(at[0], at[1], at[3], at[2], EVEN_LIGHT);
        }
    }
    finer_make(&somebody, NULL, "Eldreda", &f);
    check(f.spot_count == 6 * 4 * (8 * 4 + 1), "two parts that touch have the spots there together");
    struct gap gap = { 0 };
    float bent = 0;
    take_sides(&somebody);
    for (int i = 0; i < 20; i++) {
        struct placement bend = { { 0, 1, 0 }, turn_about(unit_vector(v3(sin(i), 0.3 * cos(2 * i), cos(i))), 0.12f * (float)i), { 1, 1, 1 } };
        struct matrix places[2] = { BUILT[0], matrix_of(&bend) }, both[2] = { places[0], combine(&places[1], &joints[1].from_mesh) }, *of[2] = { both, both };
        look_for_gaps(&f, &somebody, of, &gap);
        bent = fmaxf(bent, apart(finer_place(&f.parts[1], vertices[1], both, 0), place_of(&f, 1, 0)));
    }
    check(gap.pairs == 2 * (6 * 2 * HIGH + 6 * (HIGH - 1)) && gap.ends + gap.between < 2e-6f && bent > 0.1f, "nothing gapes in a tube that is bent and turned, neither inside of a part nor between two");
    free(sides);
    finer_free(&f);
}

/* A flap that hangs on a ball: three triangles share that edge. */
static void a_flap(void)
{
    static struct matrix built[2], *of[1] = { built };
    struct gap gap = { 0 };
    struct finer f;
    memcpy(built, BUILT, sizeof built);
    add_ball();
    struct vector a = vertices[0][0].position, b = vertices[0][1].position;
    triangle(a, b, v3(a.x + b.x, a.y + b.y, a.z + b.z), EVEN_LIGHT);
    finer_make(&somebody, NULL, "Eldreda", &f);
    take_sides(&somebody);
    look_for_gaps(&f, &somebody, of, &gap);
    check(farthest_bent(&f) > 0.0005f && gap.pairs == 2 * 30 + 1 && gap.between < 1e-6f, "where a flap hangs on a round surface, nothing gapes either");
    free(sides);
    finer_free(&f);
}

/* ---- The three, as they dance ---- */

static const char *const WHO[] = { "Eldreda", "Lindverne", "Dracaene" };
enum { EVERY = 60 };                   /* of the dance's frames, up to the end of bar 8. The variable EVERY_FRAME says another number: 1 takes about 20 minutes */
static const double INTRO_ENDS = 12.42;    /* s */

static bool in_folder(wchar_t path[MAX_PATH], const char *who, const wchar_t *kind)
{
    wchar_t folder[MAX_PATH] = L"data";
    GetEnvironmentVariableW(L"DATA_FOLDER", folder, MAX_PATH);
    swprintf_s(path, MAX_PATH, L"%s\\6_characters_and_dance\\%hs%s", folder, who, kind);
    return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

static void one_who_dances(const struct character *c, const struct clip *dance, const char *who, const char *outfit)
{
    struct finer f;
    struct pose pose;
    struct gap gap = { 0 };
    const char *said = getenv("EVERY_FRAME");
    int frames = 0, every = said ? max(atoi(said), 1) : EVERY;
    if (!pose_create(c, &pose)) stop_for_memory();
    static struct edge_words words;
    char why[REASON_ROOM] = "";
    check(edge_words_open(L"dances\\redreaming-angel.edges", &words, why) && words.count, "the text of the dance says what is sharp or round");
    finer_make(c, &words, who, &f);
    take_sides(c);
    struct matrix **to_stage = room_for(c->part_count, sizeof *to_stage);
    for (uint32_t i = 0; i < c->part_count; i++) to_stage[i] = room_for(c->parts[i].head->joints, sizeof **to_stage);
    for (double at = 0; at < INTRO_ENDS; at += every / 60.0, frames++) {
        pose_take(c, dance, at, &pose);
        pose_place(c, (struct spot){ 0 }, &pose);
        for (uint32_t i = 0; i < c->part_count; i++)
            for (uint32_t k = 0; k < c->parts[i].head->joints; k++) to_stage[i][k] = combine(&pose.places[c->parts[i].joints[k].bone], &c->parts[i].joints[k].from_mesh);
        look_for_gaps(&f, c, to_stage, &gap);
    }
    printf("    %s, %s: %u triangles into %u spots; in %d poses the two sides of %zu edges are at most %.4f mm apart between their ends, and the ends themselves %.4f mm\n",
           who, outfit, (f.round_count + f.line_count + f.straight_count) / 6, f.spot_count, frames, gap.pairs / 2, 1000 * gap.between, 1000 * gap.ends);
    check(gap.pairs > 50000 && gap.between < 1e-6f, "nothing gapes in the Intro");
    for (uint32_t i = 0; i < c->part_count; i++) free(to_stage[i]);
    free(to_stage);
    free(sides);
    pose_free(&pose);
    finer_free(&f);
}

static void the_three(void)
{
    for (int i = 0; i < 3; i++) {
        static struct character her, moonlit;
        static struct dance dance, moonlit_dance;
        wchar_t path[MAX_PATH];
        char why[REASON_ROOM] = "";
        if (!in_folder(path, WHO[i], L".character")) { printf("    the private files are not here: %s is not looked at\n", WHO[i]); continue; }
        bool opened = character_open(path, &her, why) && in_folder(path, WHO[i], L".dance") && dance_file_open(path, &her, NULL, &dance, why);
        opened = opened && in_folder(path, WHO[i], L".Moonlit.outfit") && character_open_outfit(path, &her, &moonlit, why);
        opened = opened && in_folder(path, WHO[i], L".Moonlit.dance") && dance_file_open(path, &moonlit, &dance, &moonlit_dance, why);
        check(opened, "the private files can be read");
        if (!opened) { printf("%s\n", why); continue; }
        one_who_dances(&her, &dance.clip, WHO[i], "default outfit");
        one_who_dances(&moonlit, &moonlit_dance.clip, WHO[i], "Moonlit");
        dance_file_close(&moonlit_dance);
        character_close(&moonlit);
        dance_file_close(&dance);
        character_close(&her);
    }
}

int main(void)
{
    a_ball_and_a_box();
    what_is_sharp();
    a_brow();
    a_sheet_over_a_limb();
    hems();
    thin_cloth();
    a_tube_that_bends();
    a_flap();
    the_three();
    printf("    %d passed, %d failed\n", passed, failed);
    return failed != 0;
}
