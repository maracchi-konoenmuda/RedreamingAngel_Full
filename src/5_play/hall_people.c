/* hall_people.c: who stands in the hall: where, how large, how they keep time, and the color of their light stick.
 * In:     the places that the game has for its audience
 * Out:    one of struct hall_person for each; and the shapes that all of them share
 * Test:   tests/5_play/test_crowd.c
 *
 * Every number here is part of the design that the owner accepted on 29 December 2026. The order in which chance is asked is so too: another one would have everyone stand elsewhere. */
#include "hall_people.h"
#include "hall_chance.h"
#include "hall_shapes.h"

static const float DEGREES = 3.14159265f / 180;
enum { CHANCE_FROM = 9 };                  /* what the design's script began with */

/* ---- How they look: dark figures that hold up a light stick in their right hand ---- */

const float3 HALL_STICK_COLORS[HALL_STICKS] = { { 1, 0.16f, 0.5f }, { 0.1f, 0.75f, 1 }, { 1, 0.45f, 0.08f }, { 0.3f, 1, 0.5f } };
static const float UP_TO[HALL_STICKS] = { 0.55f, 0.82f, 0.92f, 1 };    /* more than half of them are pink, a quarter cyan, and few orange or green */

static struct matrix shaped(float3 at, float leans, float3 size)    /* leans: radians, to their right */
{
    const struct placement p = { at, turn_about((float3){ 0, 0, 1 }, leans), size };
    return matrix_of(&p);
}

void hall_people_body(struct hall_set *s, uint material)
{
    hall_ball(s, shaped((float3){ 0, 1.58f, 0 }, 0, (float3){ 0.11f, 0.14f, 0.12f }), material);      /* the head */
    hall_ball(s, shaped((float3){ 0, 1.12f, 0 }, 0, (float3){ 0.23f, 0.36f, 0.15f }), material);
    hall_pillar(s, shaped((float3){ 0, 0.45f, 0 }, 0, (float3){ 0.15f, 0.9f, 0.12f }), material);     /* the legs */
}
void hall_people_arm(struct hall_set *s, uint material) { hall_pillar(s, shaped((float3){ -0.27f, 1.58f, -0.05f }, 0.15f, (float3){ 0.045f, 0.6f, 0.045f }), material); }
void hall_people_stick(struct hall_set *s, uint material) { hall_pillar(s, shaped((float3){ -0.33f, 2.02f, -0.06f }, 0.15f, (float3){ 0.022f, 0.34f, 0.022f }), material); }

/* ---- Where they stand ---- */

/* PCG, as in hall.hlsli. The design picked the colors by it, from the number that each stick had among all that stood in its hall. */
static int kind_of_stick(uint person)
{
    enum { STOOD_FOR_EACH = 3, FIRST_STICK = 4 };    /* body, arm and stick; before the first stick two parts of the hall, a body and an arm */
    uint v = (STOOD_FOR_EACH * person + FIRST_STICK) * 747796405u + 2891336453u;
    v = ((v >> ((v >> 28) + 4)) ^ v) * 277803737u;
    v = (v >> 22) ^ v;
    const float x = (float)(v >> 8) / 16777216;
    int which = 0;
    while (x >= UP_TO[which]) which++;
    return HALL_STICK + which;
}

static void add_person(struct hall_list *people, struct hall_chance *chance, float x, float y, float z)
{
    const float size = hall_chance_between(chance, 0.94, 1.08), aside = hall_chance_between(chance, -0.15, 0.15), leans = hall_chance_between(chance, -0.12, 0.12);
    const uint number = (uint)people->count, own = number * 2654435761u;    /* not from chance: this came later, and places stayed as they were */
    const float turn = atan2f(x, z) - aside;    /* they look at the middle of the stage, or nearly so */
    const struct placement p = { { x, y, z }, combine_turns(turn_round_up(turn), turn_about((float3){ 0, 0, 1 }, leans)), { size, size, size } };
    const struct hall_person one = {
        .stands = matrix_of(&p),
        .late = (float)((own >> 8 & 255) + (own >> 16 & 255)) / 510 * 0.3f - 0.15f,
        .keen = 0.6f + 0.4f * (float)(own >> 24) / 255,
        .aside = ((float)(own & 255) / 255 - 0.5f) * 0.3f,
        .kind = kind_of_stick(number),
    };
    hall_add(people, &one, 1, sizeof one);
}

/* OURS: who stands before the stage, in rows round it. */
static void add_rows(struct hall_list *people, struct hall_chance *chance)
{
    enum { ROWS = 9 };
    static const double FIRST = 28, APART = 1.05, BESIDE = 0.85;    /* m; from the middle of the stage, from row to row, and from one to the next */
    static const float OPENS = 130;                                  /* degrees round the stage */
    for (int row = 0; row < ROWS; row++) {
        const double away = FIRST + APART * row;
        const int count = (int)(away * (OPENS * 3.14159265358979 / 180) / BESIDE);
        for (int i = 0; i < count; i++) {
            const float a = (OPENS * ((float)i + hall_chance_between(chance, 0.2, 0.8)) / (float)count - OPENS / 2) * DEGREES, off = (float)away + hall_chance_between(chance, -0.4, 0.4);
            add_person(people, chance, -off * sinf(a), -GAME_FLOOR, off * cosf(a));
        }
    }
}

void hall_people_stand(struct hall_list *people, const struct hall_rig *rig)
{
    struct hall_chance chance;
    hall_chance_begin(&chance, CHANCE_FROM);
    const float3 *places = rig->audience.at;
    for (size_t i = 0; i < rig->audience.count; i++) add_person(people, &chance, places[i].x, places[i].y, places[i].z);    /* GAME */
    add_rows(people, &chance);
}
