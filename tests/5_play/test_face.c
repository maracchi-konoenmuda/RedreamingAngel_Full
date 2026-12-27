/* test_face.c: gives the viewer a character made up of flat faces, each with a head of its own, and changes one thing on each.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was
 *
 * All of them look at the audience, whichever way their heads are turned: so only the light tells how a head is turned. */
#include "made_up_look.h"

enum texture { GREY, MAP, TEXTURES };
enum { TEXTURE_SIDE = 64 };

/* The map says how far round the head the light may go before a point is in shadow: none at u = 0, the most at u = 1.
 * Below, it hands over to the way a point faces. */
static void put_texture(enum texture which)
{
    put_words("made up", 64);
    put_number(which == GREY ? 29 : 28); put_number(TEXTURE_SIDE); put_number(TEXTURE_SIDE); put_number(1); put_number(TEXTURE_SIDE * TEXTURE_SIDE * 4);
    for (int y = 0; y < TEXTURE_SIDE; y++) for (int x = 0; x < TEXTURE_SIDE; x++) {
        uint8_t c[4] = { 170, 170, 170, 255 };
        if (which == MAP) { c[0] = (uint8_t)(255 * (x + 0.5) / TEXTURE_SIDE); c[1] = c[2] = 0; c[3] = y < TEXTURE_SIDE / 4 ? 0 : 255; }
        put(c, 4);
    }
}

enum material { FACE, MATERIALS };
static void put_material(enum material which)
{
    plain_material(GREY);
    set_number(LOOK, 2);
    set_number(FACE_MAP, MAP);
    set_three(stuff(0, HALF_SHADOW), 0.5, 0.3, 0.3);
    set_three(stuff(1, HALF_SHADOW), 0.1, 0.1, 0.5);
    set_number(SKIN, 5);
    (void)which;
    put(material, sizeof material);
}

/* ---- The faces ---- */

enum { BY_MAP = 16, SECOND_STUFF = 1 };       /* what the third of a corner's marks says */
enum face_of { AHEAD, TURNED_AWAY, TURNED_PAST, OWN_NUMBERS, OWN_NUMBERS_OTHERWISE, UNDER_THE_JAW, OF_OTHER_STUFF, FACES };
static const struct face {
    double head_turned;                       /* degrees, towards the light if more than 0 */
    uint8_t marked;
    int turned_from_light;                    /* the way it faces is then away from the light */
} ALL[FACES] = {
    /* The light comes from 32 degrees to the audience's left, which is her right. */
    [AHEAD] = { 0, BY_MAP },
    [TURNED_AWAY] = { -60, BY_MAP },
    [TURNED_PAST] = { 92, BY_MAP },
    [OWN_NUMBERS] = { -30, 0 },
    [OWN_NUMBERS_OTHERWISE] = { 94, 0 },
    [UNDER_THE_JAW] = { 0, BY_MAP, 1 },
    [OF_OTHER_STUFF] = { 0, BY_MAP | SECOND_STUFF },
};
enum { COLUMNS = 5 };
static const double APART = 0.55, HALF_FACE = 0.2;    /* m */

static void face_middle(enum face_of face, double middle[3])
{
    middle[0] = ((COLUMNS - 1) / 2.0 - face % COLUMNS) * APART;    /* +x is at the audience's left */
    middle[1] = 1 + (1.5 - face / COLUMNS) * APART;
    middle[2] = 0;
}

enum { FIRST_HEAD = 2 };                      /* before them the root and the hips, which are 1 m up on her mark */
static void put_head(enum face_of face)
{
    double middle[3], half = ALL[face].head_turned * 3.14159265358979 / 360;
    face_middle(face, middle);
    put_words("Head", 64);
    put_number(1);
    put_floats(10, (double[]){ middle[0] - 1, middle[1] - 1, middle[2] + 0.85, 0, sin(half), 0, cos(half), 1, 1, 1 });
}

/* A square with u growing to her left and v upwards. */
static void put_square(const char *name, enum face_of face, enum material of)
{
    const struct face *f = &ALL[face];
    const uint8_t marks[4] = { 0, 128, f->marked, 0 };
    const double toward[3] = { 0, 0, 1 }, away[3] = { -0.72, -0.62, 0.31 };
    double middle[3];
    face_middle(face, middle);
    put_part_head(name, 1, 4, 6, FIRST_HEAD + face);
    for (int i = 0; i < 4; i++) {
        double at[3] = { middle[0] - 1 + (i & 1 ? HALF_FACE : -HALF_FACE), middle[1] - 1 + (i & 2 ? HALF_FACE : -HALF_FACE), middle[2] + 0.85 };
        /* Where the light may go is, but by the map, in the place of what is seen from behind: for light from the left, and from the right. */
        put_vertex(at, (double[]){ 1 - (i & 1), i >> 1, 0.9, 0.1 }, f->turned_from_light ? away : toward, (double[]){ 1, 0, 0, 1 }, marks);
    }
    put_joint(1);
    put((uint32_t[]){ 0, 1, 2, 1, 3, 2 }, 6 * sizeof(uint32_t));
    put_number(0); put_number(6); put_number(of);
}

static const wchar_t *faces(const char *name)
{
    const wchar_t *folder = made_up_data(name);
    begin_character();
    put_number(FIRST_HEAD + FACES); put_number(TEXTURES); put_number(MATERIALS); put_number(FACES); put_number(0); put_number(2); put_number(0);
    put_bone("Bone_Root", -1, 0);
    put_bone(MADE_UP[ELDREDA].hips, 0, 1);
    for (int i = 0; i < FACES; i++) put_head(i);
    for (int i = 0; i < TEXTURES; i++) put_texture(i);
    for (int i = 0; i < MATERIALS; i++) put_material(i);
    for (int i = 0; i < FACES; i++) put_square("Face", i, FACE);
    write_still(folder);
    return folder;
}

/* ---- Looking at the picture ---- */

static struct picture seen;
static struct seen_camera from;

/* u and v: where on the face. */
static struct color_seen at(enum face_of face, double u, double v)
{
    double place_at[3], right, down;
    face_middle(face, place_at);
    place_at[0] -= (2 * u - 1) * HALF_FACE;
    place_at[1] += (2 * v - 1) * HALF_FACE;
    project(&seen, &from, place_at, &right, &down);
    const unsigned char *found = pixel_at(&seen, right, down);
    return (struct color_seen){ found[2], found[1], found[0] };
}
static double brightness(enum face_of face, double u, double v) { return sum(at(face, u, v)); }

static void shadow_follows_the_light(void)
{
    double lit = brightness(AHEAD, 0.1, 0.7);
    check(lit > 450, "a face is lit where the light falls");
    /* Shadow begins where the map has so many of 216 degrees as the light is round the head: 32, 92, and 60 from the other side. */
    check(brightness(AHEAD, 0.92, 0.7) < lit - 100 && brightness(AHEAD, 0.78, 0.7) > lit - 5, "looking almost into the light, only little of the face is in shadow");
    check(brightness(TURNED_AWAY, 0.64, 0.7) < lit - 100 && brightness(TURNED_AWAY, 0.5, 0.7) > lit - 5, "as the head turns from the light, the shadow goes over it");
    check(brightness(TURNED_PAST, 0.35, 0.7) > lit - 5 && brightness(TURNED_PAST, 0.2, 0.7) < lit - 100, "from the other side, the light falls the other way round");
    check(brightness(OWN_NUMBERS, 0.5, 0.7) < lit - 100 && brightness(OWN_NUMBERS_OTHERWISE, 0.5, 0.7) > lit - 5,
          "where the map is not asked, each corner says how far the light may go, one number for each side");
    check(brightness(UNDER_THE_JAW, 0.1, 0.7) > lit - 5 && brightness(UNDER_THE_JAW, 0.1, 0.1) < lit - 100, "under the jaw it is the way a point faces that counts");
    struct color_seen skin = at(AHEAD, 0.92, 0.7), other = at(OF_OTHER_STUFF, 0.92, 0.7);
    check(skin.red > skin.blue + 20 && other.blue > other.red + 60, "each stuff has a shadow of its own hue");
}

int main(void)
{
    show("face", faces("face"), "0 size 1600 1200\n0 write\n0 picture faces\n");
    seen = open_picture("faces");
    from = camera_written(0);
    shadow_follows_the_light();
    return finish();
}
