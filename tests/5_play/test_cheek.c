/* test_cheek.c: presses a made-up fingertip into a made-up cheek, and looks at where the skin is drawn then and which way it faces.
 * In:     src/5_play/cheek.c and what it needs
 * Out:    what was wrong; ends with 1 if anything was */
#include <windows.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#include "../../src/5_play/cheek.c"
#include "../../src/shared/bone_name.c"
#include <stdio.h>
#include <stdlib.h>

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

/* ---- Her: a flat piece of skin, which her head carries and which faces +z of it; and two fingers, each with one point at its tip ---- */

enum { HEAD, LEFT_TIP, RIGHT_TIP, OTHER, BONES };
enum { FACE, GLOVE, PARTS };
enum { ACROSS = 101, ON_SKIN = ACROSS * ACROSS, CORNERS = (ACROSS - 1) * (ACROSS - 1) * 6 };    /* a millimetre apart, 5 cm to each side */
static const float TIP = 0.02f;                              /* m; so far a finger goes on beyond its last joint */
static const struct file_bone bones[BONES] = { { .name = "Bip001 Head" }, { .name = "Bip001 L Finger12" }, { .name = "Bip001 R Finger12" }, { .name = "Bip001 Neck" } };
static struct file_part heads[PARTS] = { { .name = "face", .vertices = ON_SKIN, .joints = 2, .indices = CORNERS, .patches = 1 }, { .name = "gloves", .vertices = 2, .joints = 2 } };
static struct file_joint on_head[2] = { { OTHER }, { HEAD } }, on_fingers[2] = { { LEFT_TIP }, { RIGHT_TIP } };
static struct vertex skin[ON_SKIN], tips[2], laid[ON_SKIN];
static uint32_t indices[CORNERS];
static const struct file_patch patch = { 0, CORNERS, 0 };
static struct file_material stuff = { .look = LOOK_FACE };
static struct part parts[PARTS] = { { &heads[FACE], skin, on_head, indices, &patch, true }, { &heads[GLOVE], tips, on_fingers, NULL, NULL, true } };
static const struct character HER = { .bone_count = BONES, .bones = bones, .part_count = PARTS, .parts = parts, .material_count = 1, .materials = &stuff };
static struct matrix places[BONES];

static const struct matrix AS_THE_ROOM = { { { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 0, 0, 1, 0 } } };
static void make_her(void)
{
    on_head[0].from_mesh = on_head[1].from_mesh = on_fingers[0].from_mesh = on_fingers[1].from_mesh = AS_THE_ROOM;
    for (int y = 0; y < ACROSS; y++) for (int x = 0; x < ACROSS; x++) {
        struct vertex *v = &skin[y * ACROSS + x];
        v->position = (struct vector){ (float)(x - ACROSS / 2) / 1000, (float)(y - ACROSS / 2) / 1000, 0 };
        v->normal = (struct vector){ 0, 0, 1 };
        v->joints.of[0] = 1;
        v->weights.x = 1;
    }
    uint32_t *to = indices;
    for (uint32_t y = 0; y + 1 < ACROSS; y++) for (uint32_t x = 0; x + 1 < ACROSS; x++) {
        const uint32_t a = y * ACROSS + x, two[6] = { a, a + 1, a + ACROSS, a + 1, a + ACROSS + 1, a + ACROSS };
        for (int i = 0; i < 6; i++) *to++ = two[i];
    }
    for (int side = 0; side < 2; side++) {
        tips[side].position.x = -TIP;                        /* a finger goes on against its bone's x */
        tips[side].joints.of[0] = (uint16_t)side;
        tips[side].weights.x = 1;
    }
    for (int b = 0; b < BONES; b++) places[b] = AS_THE_ROOM;
}

/* A finger that points straight at the skin, so that its tip is so deep in it, over x and y; its bone's x looks back out of the skin. */
static struct matrix finger_at(float x, float y, float deep) { return (struct matrix){ { { 0, 1, 0, x }, { 0, 0, 1, y }, { 1, 0, 0, TIP - deep } } }; }
static const float FAR_OFF = -0.1f;                          /* m before the skin */

static const struct vertex *skin_at(int x, int y) { return &laid[(y + ACROSS / 2) * ACROSS + x + ACROSS / 2]; }    /* mm from the middle */
static void lay(const struct cheek *cheek, float deep[SIDES]) { memcpy(laid, skin, sizeof laid); cheek_lay(&HER, FACE, cheek, places, laid, deep); }

static bool in_order(void)                                   /* no triangle of the skin is turned over */
{
    for (int i = 0; i < CORNERS; i += 3) {
        const struct vector a = laid[indices[i]].position, b = laid[indices[i + 1]].position, c = laid[indices[i + 2]].position;
        if (!((b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x) > 0)) return false;
    }
    return true;
}

static void who_has_a_cheek(void)
{
    struct cheek cheek;
    check(cheek_find(&HER, FACE, &cheek) && cheek.head == 1 && cheek.tips[LEFT] == LEFT_TIP && cheek.tips[RIGHT] == RIGHT_TIP, "her face is found, and both of her index fingers");
    check(fabsf(cheek.reach[LEFT] - TIP) < 1e-6f && fabsf(cheek.reach[RIGHT] - TIP) < 1e-6f, "and how far a finger goes on beyond its last joint");
    check(!cheek_find(&HER, GLOVE, &cheek), "a glove has no cheek");
    stuff.look = LOOK_FACE + 1;
    check(!cheek_find(&HER, FACE, &cheek), "nor has a part that is no face");
    stuff.look = LOOK_FACE;
}

static void it_gives_way(const struct cheek *cheek)
{
    static const float DEEP = 0.006f;                        /* m */
    float deep[SIDES];
    places[LEFT_TIP] = finger_at(0, 0, FAR_OFF);
    places[RIGHT_TIP] = finger_at(0, 0, FAR_OFF);
    lay(cheek, deep);
    check(!deep[LEFT] && !deep[RIGHT] && !memcmp(laid, skin, sizeof laid), "a finger that does not touch leaves the skin as it is, bit by bit");

    places[LEFT_TIP] = finger_at(0, 0, DEEP);
    lay(cheek, deep);
    check(fabsf(deep[LEFT] - DEEP) < 1e-5f && !deep[RIGHT], "it says how deep the finger is, and which");
    check(fabsf(skin_at(0, 0)->position.z + DEEP) < 0.0002f, "under the fingertip the skin lies on it");
    bool falls = true;
    for (int x = 1; x <= 15; x++) falls = falls && skin_at(x, 0)->position.z > skin_at(x - 1, 0)->position.z;
    check(falls, "beside it, it goes down less and less");
    check(skin_at(22, 0)->position.z > 0.0001f && skin_at(22, 0)->position.z < DEEP / 5, "round the finger it swells a little");
    check(!memcmp(skin_at(35, 0), &skin[(ACROSS / 2) * ACROSS + ACROSS / 2 + 35], sizeof *skin), "and further away nothing moves");
    check(fabsf(skin_at(10, 0)->position.z - skin_at(-10, 0)->position.z) < 1e-6f && fabsf(skin_at(10, 0)->position.z - skin_at(0, 10)->position.z) < 1e-6f, "it is as deep on all sides");
    const struct vector to_it = skin_at(8, 0)->normal;
    check(to_it.x < -0.1f && fabsf(dot(to_it, to_it) - 1) < 1e-4f, "the side of the dent faces its middle");
    check(in_order(), "and no skin is folded over");

    places[LEFT_TIP] = finger_at(0, 0, 0.03f);
    lay(cheek, deep);
    check(deep[LEFT] < 0.0125f && skin_at(0, 0)->position.z > -0.0125f, "a cheek is only so thick, however deep the finger is");
}

static void it_goes_with_her_head(const struct cheek *cheek)
{
    float deep[SIDES];
    places[LEFT_TIP] = finger_at(0.01f, 0, 0.005f);
    lay(cheek, deep);
    struct vertex *still = malloc(sizeof laid);
    memcpy(still, laid, sizeof laid);
    const struct matrix head = { { { 0, 0, 1, 0.3f }, { 0, 1, 0, 1.5f }, { -1, 0, 0, -0.2f } } };    /* turned by a quarter, and elsewhere */
    places[HEAD] = head;
    places[LEFT_TIP] = combine(&head, &places[LEFT_TIP]);
    lay(cheek, deep);
    float most = 0;
    for (int i = 0; i < ON_SKIN; i++) {
        const struct vector by = way_between(still[i].position, laid[i].position);
        most = fmaxf(most, sqrtf(dot(by, by)));
    }
    check(fabsf(deep[LEFT] - 0.005f) < 1e-5f && most < 1e-5f, "wherever her head goes with the finger on it, the dent stays the same");
    free(still);
}

int main(void)
{
    make_her();
    who_has_a_cheek();
    struct cheek cheek;
    cheek_find(&HER, FACE, &cheek);
    it_gives_way(&cheek);
    it_goes_with_her_head(&cheek);
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
