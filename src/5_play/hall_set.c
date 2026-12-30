/* hall_set.c: puts the game's stage together. Where a part stands by the game's own numbers it says GAME; what was fitted to them by eye says FITTED; and what is ours, OURS.
 * In:     the stage's files, and the picture on the big screen
 * Out:    lists that hall_draw.c hands to the graphics card, or in plain words why the stage cannot be shown
 * Test:   tests/5_play/test_hall_files.c
 *
 * Every place, color and brightness here is part of the design that the owner accepted on 29 December 2026. */
#include "hall_set.h"
#include "hall_lamps.h"
#include "hall_part.h"
#include "hall_people.h"
#include "hall_pictures.h"
#include "hall_reach.h"
#include "hall_rig.h"
#include "private_files.h"
#include <stdio.h>

#define V "VirtualStage_"
static const char RIG[] = "rig.json";
enum part_of_set { STAGE_FLOOR, STAGE_GROUND, LIGHTS_LOW, LIGHTS_HIGH, LIGHT_RING, MAIN_SCREEN, WINGS_NEAR, WINGS_FAR, BIG_SCREEN, STANDS, SPEAKER, PARTS };
static const struct { const char *file; int materials; } FILES[PARTS] = {
    [STAGE_FLOOR] = { V "Ground_Stage_01.obj", 3 }, [STAGE_GROUND] = { V "Ground_Stage_02.obj", 1 },
    [LIGHTS_LOW] = { V "Prop_Light_01.obj", 1 }, [LIGHTS_HIGH] = { V "Prop_Light_02.obj", 1 }, [LIGHT_RING] = { V "Prop_Light_03.obj", 1 },
    [MAIN_SCREEN] = { V "Prop_Backdrop_01.obj", 4 }, [WINGS_NEAR] = { V "Prop_Backdrop_02.obj", 4 }, [WINGS_FAR] = { V "Prop_Backdrop_03.obj", 4 },
    [BIG_SCREEN] = { V "Prop_Backdrop_04.obj", 2 }, [STANDS] = { V "Prop_Auditorium_01.obj", 2 }, [SPEAKER] = { V "Prop_Sound_01.obj", 1 },
};

/* ---- What it is made of ---- */

enum made { FLOOR, DECK, STRIP, STRIP_CYAN, RING, GROUND, TRUSS, SHELL, SEAT, LIGHT, SOUND, PATTERN_MIDDLE, PICTURE, PATTERN_WINGS, DARK, PEOPLE, STICKS, MADE = STICKS + HALL_STICKS };    /* the numbers of the materials */
static const float3 NO_LIGHT = { 0, 0, 0 }, GREY = { 0.8f, 0.8f, 0.8f };    /* grey: where a texture says the color */
static const float BY_TEXTURE = -1;

static int texture(struct hall_set *s, const wchar_t *name, bool colors)
{
    const struct hall_texture *all = s->textures.at;
    for (size_t i = 0; i < s->textures.count; i++) if (!wcscmp(all[i].name, name)) return (int)i;
    struct hall_texture t = { .colors = colors };
    wcscpy_s(t.name, _countof(t.name), name);
    hall_add(&s->textures, &t, 1, sizeof t);
    return (int)s->textures.count - 1;
}
static int texture_of(struct hall_set *s, const char *name, const char *end, bool colors)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, _countof(path), HALL_FOLDER L"/%hs%hs.png", name, end);
    return texture(s, path, colors);
}

static void add_material(struct hall_set *s, enum made which, struct hall_material m)
{
    ((struct hall_material *)s->materials.at)[which] = m;
}
static struct hall_material plain(float3 color, float rough, float3 glow, float power)
{
    return (struct hall_material){ NO_TEXTURE, NO_TEXTURE, NO_TEXTURE, NO_TEXTURE, color, rough, glow, power };
}
static struct hall_material painted(struct hall_set *s, const char *name, bool bumps, float rough, float3 glow, float power)
{
    struct hall_material m = plain(GREY, rough, glow, power);
    m.colors = texture_of(s, name, "_D", true);
    m.made_of = texture_of(s, name, "_M", false);
    if (bumps) m.normals = texture_of(s, name, "_N", false);
    return m;
}
static struct hall_material screen(int picture, float3 tint, float power)
{
    struct hall_material m = plain((float3){ 0.01f, 0.01f, 0.012f }, 0.35f, tint, power);
    m.screen = picture;
    return m;
}

static void make_materials(struct hall_set *s, const wchar_t *big_screen)
{
    const float3 pink = HALL_PINK, cyan = HALL_CYAN, violet = HALL_VIOLET;
    const char middle[] = "Seq_VirtualStage_puple1", wings[] = "Seq_VirtualStage_puple2";
    hall_add(&s->materials, NULL, MADE, sizeof(struct hall_material));
    add_material(s, FLOOR, painted(s, V "Ground_Stage_01_01", false, 0.2f, cyan, 1.2f));
    add_material(s, DECK, painted(s, V "Ground_Stage_01_02", true, BY_TEXTURE, cyan, 3));
    add_material(s, STRIP, plain(GREY, 0.5f, pink, 2.6f));
    add_material(s, STRIP_CYAN, plain(GREY, 0.5f, cyan, 2));
    add_material(s, RING, plain(GREY, 0.5f, violet, 0.45f));
    add_material(s, GROUND, plain((float3){ 0.012f, 0.013f, 0.02f }, 0.3f, NO_LIGHT, 0));
    add_material(s, TRUSS, painted(s, V "Prop_Backdrop_01_01", true, BY_TEXTURE, cyan, 3));
    add_material(s, SHELL, painted(s, V "Prop_Backdrop_01_02", true, BY_TEXTURE, NO_LIGHT, 0));
    add_material(s, SEAT, painted(s, V "Prop_Auditorium_01_01", true, BY_TEXTURE, NO_LIGHT, 0));
    add_material(s, LIGHT, painted(s, V "Prop_Light_01_01", true, BY_TEXTURE, (float3){ 0.75f, 0.85f, 1 }, 4));
    add_material(s, SOUND, painted(s, V "Prop_Sound_01_01", true, BY_TEXTURE, NO_LIGHT, 0));
    add_material(s, PATTERN_MIDDLE, screen(texture_of(s, middle, "", true), (float3){ 1, 0.55f, 0.9f }, 1.1f));
    add_material(s, PICTURE, screen(big_screen ? texture(s, big_screen, true) : texture_of(s, middle, "", true), (float3){ 1, 1, 1 }, 1.25f));
    add_material(s, PATTERN_WINGS, screen(texture_of(s, wings, "", true), (float3){ 1, 0.7f, 1 }, 0.8f));
    add_material(s, DARK, plain((float3){ 0.01f, 0.01f, 0.02f }, 0.9f, NO_LIGHT, 0));
    add_material(s, PEOPLE, plain((float3){ 0.02f, 0.02f, 0.03f }, 0.8f, NO_LIGHT, 0));
    for (int i = 0; i < HALL_STICKS; i++) add_material(s, STICKS + i, plain(GREY, 0.5f, HALL_STICK_COLORS[i], 14));
}

/* ---- Pictures on screens ---- */

/* How a picture lies on a screen, flat as the audience sees it. from: this much of its height is left out at the bottom; high: it is so many times as high as the screen, and its top edge
 * the screen's; middle: which part of its width is at the screen's middle; shape: its width by its height, or 0 to pull it over the whole width; halves: once on what is left of the
 * middle, and once on what is right of it. */
struct laid { float from, high, middle, shape; bool halves; };

static void lay_on_side(struct hall_vertex *v, const uint *corners, uint count, struct laid how, float side)    /* side: 1 or -1; 0 for all */
{
    float left = -INFINITY, right = INFINITY, low = INFINITY, top = -INFINITY;    /* the audience has +x on its left */
    for (uint i = 0; i < count; i++) {
        const float3 a = v[corners[i]].at;
        if (side && a.x * side <= 0) continue;
        left = fmaxf(left, a.x); right = fminf(right, a.x);
        low = fminf(low, a.y); top = fmaxf(top, a.y);
    }
    const float wide = left - right, high = top - low;
    if (!(wide > 0 && high > 0)) return;
    const float of_width = how.shape > 0 ? how.high * wide / high / how.shape : 1;
    for (uint i = 0; i < count; i++) {
        struct hall_vertex *a = &v[corners[i]];
        if (side && a->at.x * side <= 0) continue;
        const float up = (a->at.y - low) / high * how.high - (how.high - 1);
        a->uv = (float2){ how.middle + ((left - a->at.x) / wide - 0.5f) * of_width, 1 - (how.from + up * (1 - how.from)) };
    }
}
static void lay(struct hall_vertex *v, const uint *corners, uint count, struct laid how)
{
    if (how.halves) { lay_on_side(v, corners, count, how, 1); lay_on_side(v, corners, count, how, -1); }
    else lay_on_side(v, corners, count, how, 0);
}

/* ---- Putting parts up ---- */

static struct matrix placed(float x, float y, float z, float degrees)    /* degrees: turned about up, seen from above against the clock */
{
    const struct placement p = { .position = { x, y, z }, .turn = turn_round_up(degrees * 3.14159265f / 180), .scale = { 1, 1, 1 } };
    return matrix_of(&p);
}
static struct matrix in_the_game(float up) { return placed(0, up - GAME_FLOOR, 0, 0); }
static struct matrix behind(float metres, float up) { return placed(0, up - GAME_FLOOR, -metres, 180); }    /* turned to the audience */

/* made: a material for each of its groups. pictures: how one lies on each group, where high is above 0; or NULL. */
static void put(struct hall_set *s, const struct hall_part *p, struct matrix at, const enum made *made, const struct laid *pictures)
{
    const uint first = (uint)s->vertices.count;
    struct matrix turns = at;
    for (int i = 0; i < 3; i++) turns.row[i][3] = 0;
    struct hall_vertex *v = hall_add(&s->vertices, p->vertices, p->vertex_count, sizeof *v);
    for (uint i = 0; i < p->vertex_count; i++) {
        v[i].at = place_from(&at, v[i].at);
        v[i].normal = unit_vector(place_from(&turns, v[i].normal));    /* no part is larger one way than another, so normals turn as places do */
    }
    for (int g = 0; g < p->groups; g++) {
        const uint *corners = p->corners + p->group[g].first, count = p->group[g].count, material = made[g];
        if (pictures && pictures[g].high > 0) lay(v, corners, count, pictures[g]);
        uint *to = hall_add(&s->corners, NULL, count, sizeof *to);
        for (uint i = 0; i < count; i++) to[i] = corners[i] + first;
        for (uint i = 0; i < count / 3; i++) hall_add(&s->materials_of, &material, 1, sizeof material);
    }
}

static void put_stands(struct hall_set *s, const struct hall_part *p)
{
    enum { STANDS_ROUND = 4 };
    static const float AWAY = 40.5f, UP = 3, FIRST = -67.5f, STEP = 45, NEAR_MIDDLE = 1;    /* FITTED: m and degrees; the game's crowd has gaps at 0 and 45 degrees */
    static const enum made MADE_OF[] = { SEAT, STRIP };
    float edge = INFINITY;    /* the one nearest to the stage, in its middle */
    for (uint i = 0; i < p->group[0].count; i++) {
        const float3 a = p->vertices[p->corners[p->group[0].first + i]].at;
        if (fabsf(a.x) < NEAR_MIDDLE) edge = fminf(edge, a.z);
    }
    if (edge == INFINITY) edge = 0;
    for (int i = 0; i < STANDS_ROUND; i++) {
        const float degrees = FIRST + STEP * i;
        const struct matrix out = placed(0, UP - GAME_FLOOR, AWAY - edge, 0);
        struct matrix at = placed(0, UP - GAME_FLOOR, 0, degrees);
        const float3 there = place_from(&at, (float3){ 0, 0, out.row[2][3] });
        for (int k = 0; k < 3; k++) at.row[k][3] = (&there.x)[k];
        put(s, p, at, MADE_OF, NULL);
    }
}

static void put_all(struct hall_set *s, const struct hall_part *p, const struct hall_rig *rig, float picture_shape)
{
    const struct matrix here = in_the_game(0);
    put(s, &p[STAGE_FLOOR], here, (enum made[]){ FLOOR, STRIP, DECK }, NULL);
    put(s, &p[STAGE_GROUND], here, (enum made[]){ GROUND }, NULL);
    put(s, &p[LIGHTS_LOW], in_the_game(34), (enum made[]){ LIGHT }, NULL);     /* GAME: its spots hang at 34.1 */
    put(s, &p[LIGHTS_HIGH], in_the_game(36), (enum made[]){ LIGHT }, NULL);    /* GAME */
    put(s, &p[LIGHT_RING], here, (enum made[]){ RING }, NULL);
    /* FITTED: the backdrops, to the lamps that the game has behind them. Their patterns are empty in the lower half. The picture on the big screen keeps its proportions, and lies a
     * little higher and to the right, as the screen has a narrow foot that would cut its lower edge. */
    const struct laid none = { 0 }, whole = { 0.58f, 1, 0.5f, 0, false }, twice = { 0.58f, 1, 0.5f, 0, true }, picture = { 0, 1.14f, 0.57f, picture_shape, false };
    put(s, &p[MAIN_SCREEN], behind(52, -5), (enum made[]){ SHELL, TRUSS, PATTERN_MIDDLE, STRIP }, (struct laid[]){ none, none, whole, none });
    put(s, &p[WINGS_NEAR], behind(40, -3), (enum made[]){ TRUSS, SHELL, PATTERN_WINGS, STRIP_CYAN }, (struct laid[]){ none, none, twice, none });
    put(s, &p[WINGS_FAR], behind(47, -4), (enum made[]){ TRUSS, SHELL, PATTERN_WINGS, STRIP }, (struct laid[]){ none, none, twice, none });
    put(s, &p[BIG_SCREEN], behind(46, -5), (enum made[]){ PICTURE, TRUSS }, (struct laid[]){ picture, none });
    put_stands(s, &p[STANDS]);
    for (int i = 0; i < rig->speaker_count; i++) put(s, &p[SPEAKER], rig->speakers[i], (enum made[]){ SOUND }, NULL);    /* GAME */
}

static void begin(struct hall_set *s, int kind) { s->first_triangles[kind] = (uint)s->materials_of.count; }
static void end(struct hall_set *s, int kind) { s->triangles[kind] = (uint)s->materials_of.count - s->first_triangles[kind]; }

/* OURS: a dark drum round everything. */
static void put_dark(struct hall_set *s)
{
    enum { SIDES = 96, PLACES = 2 * SIDES + 2 };
    static const float RADIUS = 95, LOW = -7, HIGH = 83;    /* m; round all that the game has */
    struct hall_vertex v[PLACES] = { 0 };
    const uint first = (uint)s->vertices.count, material = DARK;
    for (int i = 0; i < SIDES; i++) {
        const float a = 2 * 3.14159265f * i / SIDES, x = sinf(a), z = cosf(a);
        v[2 * i] = (struct hall_vertex){ { x * RADIUS, LOW, z * RADIUS }, { -x, 0, -z } };
        v[2 * i + 1] = (struct hall_vertex){ { x * RADIUS, HIGH, z * RADIUS }, { -x, 0, -z } };
    }
    v[2 * SIDES] = (struct hall_vertex){ { 0, LOW, 0 }, { 0, 1, 0 } };
    v[2 * SIDES + 1] = (struct hall_vertex){ { 0, HIGH, 0 }, { 0, -1, 0 } };
    hall_add(&s->vertices, v, PLACES, sizeof *v);
    for (uint i = 0; i < SIDES; i++) {
        const uint low = 2 * i, high = low + 1, next_low = 2 * ((i + 1) % SIDES), next_high = next_low + 1;
        uint c[12] = { low, high, next_low, next_low, high, next_high, low, next_low, 2 * SIDES, high, 2 * SIDES + 1, next_high };
        for (int k = 0; k < _countof(c); k++) c[k] += first;
        hall_add(&s->corners, c, _countof(c), sizeof *c);
        for (int k = 0; k < _countof(c) / 3; k++) hall_add(&s->materials_of, &material, 1, sizeof material);
    }
}

static void put_people(struct hall_set *s, const struct hall_rig *rig)
{
    begin(s, HALL_BODY);
    hall_people_body(s, PEOPLE);
    end(s, HALL_BODY);
    begin(s, HALL_ARM);
    hall_people_arm(s, PEOPLE);
    end(s, HALL_ARM);
    for (int i = 0; i < HALL_STICKS; i++) {
        begin(s, HALL_STICK + i);
        hall_people_stick(s, STICKS + (uint)i);
        end(s, HALL_STICK + i);
    }
    hall_people_stand(&s->people, rig);
}

/* ---- All together ---- */

static bool find_all(const struct hall_set *s, const wchar_t *data, char why[REASON_ROOM])
{
    const int fixed = PARTS + 1, all = fixed + (int)s->textures.count;
    const struct hall_texture *textures = s->textures.at;
    wchar_t first[MAX_PATH] = L"", path[2 * MAX_PATH], name[MAX_PATH];
    int missing = 0;
    for (int i = 0; i < all; i++) {
        if (i < fixed) swprintf_s(name, _countof(name), HALL_FOLDER L"/%hs", i < PARTS ? FILES[i].file : RIG);
        else wcscpy_s(name, _countof(name), textures[i - fixed].name);
        if (private_files_find(data, name, path)) continue;
        if (!missing++) wcscpy_s(first, _countof(first), name);
    }
    if (!missing) return true;
    if (missing == 1) return refuse(why, "%ls is missing.", first);
    return refuse(why, "%ls and %d more of its %d files are missing.", first, missing - 1, all);
}

static bool read_and_put(struct hall_set *s, const wchar_t *folder, char why[REASON_ROOM])
{
    struct hall_part parts[PARTS] = { 0 };
    struct hall_rig *rig = room_for(1, sizeof *rig);
    bool right = hall_rig_read(folder, RIG, rig, why);
    for (int i = 0; right && i < PARTS; i++) right = hall_part_read(folder, FILES[i].file, FILES[i].materials, &parts[i], why);
    if (right) {
        const struct hall_material *materials = s->materials.at;
        const struct hall_texture *picture = (struct hall_texture *)s->textures.at + materials[PICTURE].screen;
        begin(s, HALL_SET);
        put_all(s, parts, rig, (float)picture->wide / (float)picture->high);
        end(s, HALL_SET);
        begin(s, HALL_DARK);
        put_dark(s);
        end(s, HALL_DARK);
        put_people(s, rig);
        hall_lamps_put(&s->lamps, rig);
        hall_reach_find(&s->reach, &s->lamps);
    }
    for (int i = 0; i < PARTS; i++) hall_part_free(&parts[i]);
    hall_rig_free(rig);
    free(rig);
    return right;
}

bool hall_set_read(struct hall_set *s, const wchar_t *data, const wchar_t *big_screen, char why[REASON_ROOM])
{
    wchar_t folder[2 * MAX_PATH];
    *s = (struct hall_set){ 0 };
    if (_snwprintf_s(folder, _countof(folder), _TRUNCATE, L"%s/" HALL_FOLDER, data) < 0) return refuse(why, "The path of the stage's files is too long.");
    make_materials(s, big_screen);
    if (find_all(s, data, why) && hall_pictures_read(s->textures.at, (int)s->textures.count, data, why) && read_and_put(s, folder, why)) return true;
    hall_set_free(s);
    return false;
}

void hall_set_free(struct hall_set *s)
{
    struct hall_texture *textures = s->textures.at;
    for (size_t i = 0; i < s->textures.count; i++) free(textures[i].pixels);
    hall_list_free(&s->textures);
    hall_list_free(&s->vertices);
    hall_list_free(&s->corners);
    hall_list_free(&s->materials_of);
    hall_list_free(&s->materials);
    hall_list_free(&s->lamps);
    hall_list_free(&s->reach);
    hall_list_free(&s->people);
}
