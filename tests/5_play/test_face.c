/* test_face.c: gives the viewer a character made up of flat faces, each with a head of its own, and changes one thing on each.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was
 *
 * All of them look at the audience, whichever way their heads are turned: so only the light tells how a head is turned. */
#include "made_up_look.h"

enum texture { GREY, MAP, EYE_COLORS_16, LEVEL, HIDES_BELOW, LINED, TEXTURES };
enum { TEXTURE_SIDE = 64 };
enum { GREEN_EYE = 2 * 16 + 3, CLEAR_EYE = 2 * 16 + 9 };    /* which of the eyes' colors */

/* The map says how far round the head the light may go before a point is in shadow: none at u = 0, the most at u = 1.
 * Below, it hands over to the way a point faces; above lies the bright spot of the nose. */
static void put_texture(enum texture which)
{
    put_words("made up", 64);
    int side = which == EYE_COLORS_16 ? 16 : TEXTURE_SIDE;
    put_number(which == GREY ? 29 : 28); put_number(side); put_number(side); put_number(1); put_number(side * side * 4);
    for (int y = 0; y < side; y++) for (int x = 0; x < side; x++) {
        uint8_t c[4] = { 170, 170, 170, 255 };
        if (which == MAP) { c[0] = (uint8_t)(255 * (x + 0.5) / TEXTURE_SIDE); c[1] = 0; c[2] = y < 3 * TEXTURE_SIDE / 4 ? 0 : 255; c[3] = y < TEXTURE_SIDE / 4 ? 0 : 255; }
        if (which == LINED) c[3] = x < TEXTURE_SIDE / 2 ? 0 : 255;                /* the nose's line is on her right half */
        if (which == LEVEL) c[0] = c[1] = c[2] = 128;                             /* no bumps, neither lighter nor darker */
        if (which == HIDES_BELOW) { c[0] = y < TEXTURE_SIDE / 2 ? 255 : 0; c[1] = c[2] = 0; }
        /* A color for each number, the first in the last row: here only two are other than black. */
        if (which == EYE_COLORS_16) { c[0] = c[2] = 0; c[1] = y == 13 && x == GREEN_EYE % 16 ? 128 : 0; c[3] = y == 13 && x == CLEAR_EYE % 16 ? 0 : 255; }
        put(c, 4);
    }
}

enum material { FACE, LINED_FACE, EYE, BROW, BANGS, MATERIALS, SHADES_FACE = -2 };    /* the last is none, but marks what throws the hair's shadow */
static void put_material(enum material which, int without_map)
{
    plain_material(GREY);
    set_number(LOOK, 2);
    set_number(FACE_MAP, without_map ? -1 : MAP);
    set_three(stuff(0, HALF_SHADOW), 0.5, 0.3, 0.3);
    set_three(stuff(1, HALF_SHADOW), 0.1, 0.1, 0.5);
    set_number(SKIN, 5);
    set_three(stuff(0, LINE_COLOR), 1, 0, 0);
    set_three(stuff(1, LINE_COLOR), 0, 0, 1);
    if (which == FACE) set_float(LINE_WIDTH, 1);
    if (which == LINED_FACE) { set_number(TEXTURE, LINED); set_float(NOSE_LINE, 1); set_float(NOSE_LINE + 4, 0.8); }    /* seen from below, and from her height */
    if (which == EYE) { set_number(LOOK, 3); set_number(EYE_COLORS, EYE_COLORS_16); set_number(LAID_OVER, 1); }
    if (which == BROW) { set_number(SHOWS_THROUGH, 1); set_three(COLOR, 0, 1, 0); }
    if (which == BANGS) {
        set_number(LOOK, 1); set_number(FADES, 1); set_three(COLOR, 1, 0, 0); set_float(METALLIC, 0);
        set_number(NORMALS, LEVEL); set_number(MADE_OF, LEVEL); set_number(FINISH, HIDES_BELOW);
    }
    put(material, sizeof material);
}

/* ---- The faces ---- */

enum { BY_MAP = 16, SECOND_STUFF = 1 };       /* what the third of a corner's marks says */
enum face_of { AHEAD, TURNED_AWAY, TURNED_PAST, OWN_NUMBERS, OWN_NUMBERS_OTHERWISE, UNDER_THE_JAW, OF_OTHER_STUFF, EYED, LOOKING_AWAY, UNDER_BANGS, ASIDE_UNDER_BANGS, WITH_NOSE, ASIDE_WITH_NOSE, FACES };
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
    [EYED] = { 0, BY_MAP },
    [LOOKING_AWAY] = { 125, 0 },
    [UNDER_BANGS] = { 0, BY_MAP },
    [ASIDE_UNDER_BANGS] = { 92, BY_MAP },
    [WITH_NOSE] = { 0, BY_MAP },
    [ASIDE_WITH_NOSE] = { 92, BY_MAP },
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

/* What is on a face, or before it. Every one has the same head and marks as the face, but for its first mark. */
struct square { const char *name; enum face_of face; enum material material; double left, up, before, half; uint8_t first_mark; int turned_round; };    /* m from the face's middle; left: hers */

/* u grows to her left and v upwards. */
static void put_square(const struct square *s)
{
    const struct face *f = &ALL[s->face % FACES];
    const uint8_t marks[4] = { s->first_mark, 128, f->marked, 0 };
    const double toward[3] = { 0, 0, 1 }, away[3] = { -0.72, -0.62, 0.31 };
    double middle[3];
    face_middle(s->face, middle);
    put_part_head(s->name, 1, 4, 6, FIRST_HEAD + s->face);
    for (int i = 0; i < 4; i++) {
        double at[3] = { middle[0] - 1 - s->left + (i & 1 ? s->half : -s->half), middle[1] - 1 + s->up + (i & 2 ? s->half : -s->half), middle[2] + 0.85 + s->before };
        /* Where the light may go is, but by the map, in the place of what is seen from behind: for light from the left, and from the right. */
        put_vertex(at, (double[]){ 1 - (i & 1), i >> 1, 0.9, 0.1 }, f->turned_from_light ? away : toward, (double[]){ 1, 0, 0, 1 }, marks);
    }
    put_joint(1);
    put(s->turned_round ? (uint32_t[]){ 0, 2, 1, 1, 2, 3 } : (uint32_t[]){ 0, 1, 2, 1, 3, 2 }, 6 * sizeof(uint32_t));
    put_number(0); put_number(6); put_number(s->material);
}

/* The eye pieces lie so that the face's shadow, which is mirrored here, goes through them. */
static const struct square ON_THEM[] = {
    { "Eye", EYED, EYE, 0, 0.1, 0.01, 0.08, GREEN_EYE },
    { "Eye", EYED, EYE, 0, -0.1, 0.01, 0.08, CLEAR_EYE },
    /* Seen from behind, a face is its own outline. These lie beside theirs. */
    { "Face", AHEAD, FACE, 0.275, 0, 0, 0.04, 255, 1 },
    { "Face", OF_OTHER_STUFF, FACE, 0.275, 0, 0, 0.04, 255, 1 },
    /* The bangs reach further than the brow, and hide it below its middle. */
    { "Eyebrows", UNDER_BANGS, BROW, -0.05, 0, 0.01, 0.06, 0 },
    { "Hair", UNDER_BANGS, BANGS, 0, 0, 0.05, 0.13, 0 },
    { "Eyebrows", ASIDE_UNDER_BANGS, BROW, -0.05, 0, 0.01, 0.06, 0 },
    { "Hair", ASIDE_UNDER_BANGS, BANGS, 0, 0, 0.05, 0.13, 0 },
};
/* Hair before the middle of a face. The shadow it throws lies a mark of 128 lower and further from the light: 0.077 m each way. */
static const struct square HAIR = { "HairShadow", AHEAD, SHADES_FACE, 0, 0.05, 0.05, 0.05, 128 };

enum fault { NONE, NO_MAP, NO_SUCH_HEAD };
static const wchar_t *faces(const char *name, int with_hair, enum fault fault)
{
    enum { MORE = sizeof ON_THEM / sizeof *ON_THEM };
    const wchar_t *folder = made_up_data(name);
    begin_character();
    put_number(FIRST_HEAD + FACES); put_number(TEXTURES); put_number(MATERIALS); put_number(FACES + MORE + with_hair + (fault == NO_SUCH_HEAD)); put_number(0); put_number(1); put_number(0);
    put_bone("Bone_Root", -1, 0);
    put_bone(MADE_UP[ELDREDA].hips, 0, 1);
    for (int i = 0; i < FACES; i++) put_head(i);
    for (int i = 0; i < TEXTURES; i++) put_texture(i);
    for (int i = 0; i < MATERIALS; i++) put_material(i, fault == NO_MAP && i == FACE);
    for (int i = 0; i < FACES; i++) put_square(&(struct square){ "Face", i, i == WITH_NOSE || i == ASIDE_WITH_NOSE ? LINED_FACE : FACE, .half = HALF_FACE });
    for (int i = 0; i < MORE; i++) put_square(&ON_THEM[i]);
    if (with_hair) put_square(&HAIR);
    if (fault == NO_SUCH_HEAD) put_square(&(struct square){ "Mask", FACES, FACE, .half = HALF_FACE });
    write_still(folder);
    return folder;
}

/* ---- Looking at the picture ---- */

static struct picture plain, haired;
static struct seen_camera from;

/* u and v: where on the face. */
static struct color_seen at_in(const struct picture *p, enum face_of face, double u, double v)
{
    double place_at[3], right, down;
    face_middle(face, place_at);
    place_at[0] -= (2 * u - 1) * HALF_FACE;
    place_at[1] += (2 * v - 1) * HALF_FACE;
    project(p, &from, place_at, &right, &down);
    const unsigned char *found = pixel_at(p, right, down);
    return (struct color_seen){ found[2], found[1], found[0] };
}
static struct color_seen at(enum face_of face, double u, double v) { return at_in(&plain, face, u, v); }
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

static void eyes_lie_on_the_face(void)
{
    /* Within an eye that reaches from 0.3 to 0.7 of the face, the shadow begins at 0.85 of the eye. */
    struct color_seen lit = at(EYED, 0.4, 0.75), shadowed = at(EYED, 0.68, 0.75);
    check(lit.green > 120 && lit.red < 40 && lit.blue < 40, "each piece of the eyes has the color of its number");
    check(shadowed.green < lit.green - 30, "the light on the eyes goes as on the face");
    check(alike(at(EYED, 0.5, 0.25), at(AHEAD, 0.5, 0.25), 1), "what is clear is not seen");
}

static struct color_seen shaded_at(enum face_of face, double u, double v) { return at_in(&haired, face, u, v); }
static int as_without_hair(enum face_of face, double u, double v) { return alike(at(face, u, v), shaded_at(face, u, v), 1); }

static void hair_throws_its_shadow(void)
{
    /* The hair reaches from 0.375 to 0.625 across the face and from 0.5 to 0.75 upwards; its shadow lies 0.19 further left and lower.
     * On all these heads it is seen, as they are all hers; but each has its own light. */
    check(sum(shaded_at(AHEAD, 0.69, 0.43)) < brightness(AHEAD, 0.69, 0.43) - 100, "hair throws its shadow on the face, away from the light");
    check(as_without_hair(AHEAD, 0.45, 0.68), "right behind the hair, towards the light, there is none, nor is the hair seen by what throws it");
    check(as_without_hair(AHEAD, 0.69, 0.62) && as_without_hair(AHEAD, 0.5, 0.43), "it ends where the hair does");
    check(!as_without_hair(AHEAD, 0.585, 0.53), "it falls shorter when the light comes from the side");
    check(sum(at(LOOKING_AWAY, 0.17, 0.43)) > 450 && as_without_hair(LOOKING_AWAY, 0.17, 0.43), "looking away from the light, hair throws none");
    check(as_without_hair(OF_OTHER_STUFF, 0.69, 0.43), "it falls on skin alone");
}

static void brows_show_through_bangs(void)
{
    struct color_seen brow = at(UNDER_BANGS, 0.375, 0.58), bangs = at(UNDER_BANGS, 0.72, 0.58);
    check(brow.green > 120 && brow.red < 60, "brows show through the bangs");
    check(bangs.red > 120 && bangs.green < 40 && bangs.blue < 40, "the skin beside them does not");
    check(alike(at(UNDER_BANGS, 0.375, 0.42), at(UNDER_BANGS, 0.72, 0.42), 1), "nor do brows where the bangs are painted to hide them");
    check(alike(at(ASIDE_UNDER_BANGS, 0.375, 0.58), at(ASIDE_UNDER_BANGS, 0.72, 0.58), 1), "nor when the head looks aside");
}

static void faces_have_outlines(void)
{
    struct color_seen skin = at(AHEAD, 1.19, 0.5), other = at(OF_OTHER_STUFF, 1.19, 0.5);
    check(skin.red > 60 && skin.blue < 20 && other.blue > 60 && other.red < 20, "a face has an outline, in the color of its stuff");
}

static void noses_are_seen(void)
{
    check(brightness(WITH_NOSE, 0.3, 0.6) < brightness(WITH_NOSE, 0.6, 0.6) - 100, "the line of the nose is seen by who looks at it squarely");
    check(alike(at(ASIDE_WITH_NOSE, 0.45, 0.6), at(ASIDE_WITH_NOSE, 0.6, 0.6), 1), "and not from its side");
    check(brightness(AHEAD, 0.3, 0.85) > brightness(AHEAD, 0.3, 0.7) + 15, "there is a bright spot on the nose");
    check(alike(at(TURNED_PAST, 0.6, 0.85), at(TURNED_PAST, 0.6, 0.7), 1), "but not when the light comes from the side");
}

static void damaged(void)
{
    show("face-damaged", faces("face-damaged", 0, NO_MAP), "0 write\n");
    check(strstr(shown, "damaged 6_characters_and_dance/Eldreda.character: material 0 has a texture that is not there") != NULL, "a face without its map is refused");
    show("face-damaged", faces("face-damaged", 0, NO_SUCH_HEAD), "0 write\n");
    check(strstr(shown, "damaged 6_characters_and_dance/Eldreda.character: part Mask belongs to a head that is not there") != NULL, "a part of a head that is not there is refused");
}

int main(void)
{
    static const char SCRIPT[] = "0 size 1600 1200\n0 write\n0 picture faces\n";
    show("face", faces("face", 0, NONE), SCRIPT);
    plain = open_picture("faces");
    from = camera_written(0);
    show("face-haired", faces("face", 1, NONE), SCRIPT);
    haired = open_picture("faces");
    shadow_follows_the_light();
    eyes_lie_on_the_face();
    hair_throws_its_shadow();
    brows_show_through_bangs();
    faces_have_outlines();
    noses_are_seen();
    damaged();
    return finish();
}
