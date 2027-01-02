/* made_up_faces.h: a character made up of flat faces, each with a head of its own, and one thing changed on each.
 * In:     the data folder's name, and what is to be on the faces
 * Out:    Eldreda's file with them; the colors at places on each in a picture
 *
 * All of them look at the audience, whichever way their heads are turned: so only the light tells how a head is turned. */
#pragma once
#include "made_up_look.h"

enum texture { GREY, MAP, EYE_COLORS_16, LEVEL, HIDES_BELOW, LINED, TEXTURES };
enum { TEXTURE_SIDE = 64 };
enum { GREEN_EYE = 2 * 16 + 3, CLEAR_EYE = 2 * 16 + 9, BLUE_EYE = 2 * 16 + 5 };    /* which of the eyes' colors */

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
        /* A color for each number, the first in the last row: here only three are other than black. */
        if (which == EYE_COLORS_16) { c[0] = 0; c[2] = y == 13 && x == BLUE_EYE % 16 ? 128 : 0; c[1] = y == 13 && x == GREEN_EYE % 16 ? 128 : 0; c[3] = y == 13 && x == CLEAR_EYE % 16 ? 0 : 255; }
        put(c, 4);
    }
}

enum material { FACE, LINED_FACE, EYE, BROW, BANGS, CAP, VEIL, SOLID_VEIL, MATERIALS, SHADES_FACE = -2 };    /* the last is none, but marks what throws the hair's shadow */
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
    if (which == BANGS || which == CAP) {
        set_number(LOOK, 1); set_number(FADES, which == BANGS); set_three(COLOR, 1, 0, 0); set_float(METALLIC, 0);
        set_number(NORMALS, LEVEL); set_number(MADE_OF, LEVEL); set_number(FINISH, HIDES_BELOW);
    }
    if (which == VEIL || which == SOLID_VEIL) {    /* blue, and laid over what is behind it: the first lets half of that through */
        set_number(LOOK, 0); set_number(LAID_OVER, 1); set_three(COLOR, 0, 0, 1); set_float(COLOR + 12, which == VEIL ? 0.5 : 1);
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
    put_floats(10, (double[]){ middle[0] - MADE_UP[who_is_made].mark[0], middle[1] - 1, middle[2] - MADE_UP[who_is_made].mark[1], 0, sin(half), 0, cos(half), 1, 1, 1 });
}

/* What is on a face, or before it. Every one has the same head and marks as the face, but for its first mark. */
struct square { const char *name; enum face_of face; enum material material; double left, up, before, half; uint8_t first_mark; int turned_round, pushed; };    /* m from the face's middle; left: hers. pushed: its outline goes out to all sides */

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
        double at[3] = { middle[0] - MADE_UP[who_is_made].mark[0] - s->left + (i & 1 ? s->half : -s->half), middle[1] - 1 + s->up + (i & 2 ? s->half : -s->half), middle[2] - MADE_UP[who_is_made].mark[1] + s->before };
        /* Where the light may go is, but by the map, in the place of what is seen from behind: for light from the left, and from the right. */
        put_vertex(at, (double[]){ 1 - (i & 1), i >> 1, 0.9, 0.1 }, f->turned_from_light ? away : toward, (double[]){ 1, 0, 0, 1 }, marks);
        if (!s->pushed) continue;
        file_size -= 2 * sizeof(float);       /* of the vertex the last that is written: the way its outline goes */
        put_floats(2, (double[]){ i & 1 ? 0.7 : -0.7, i & 2 ? 0.7 : -0.7 });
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
/* What only a second look at them needs: an eye behind bangs, one that is drawn over another although it lies behind it, one before hair, and one beside the face; a brow behind hair that is no bangs, one behind the bangs of another dancer; and a piece whose outline stands out round it.
 * Veils: over a face, over an eye, over bangs, and over hair that is none; one between a brow and the bangs before it, one that is seen from behind and is not there, and one beside the face. */
static const struct square MORE_ON_THEM[] = {
    { "Eye", UNDER_BANGS, EYE, -0.02, 0.04, 0.02, 0.015, BLUE_EYE },
    { "Eye", EYED, EYE, 0, 0.1, 0.005, 0.015, BLUE_EYE },
    { "Eye", OF_OTHER_STUFF, EYE, -0.05, 0.04, 0.06, 0.015, BLUE_EYE },
    { "Eye", EYED, EYE, 0.23, 0.1, 0.01, 0.02, GREEN_EYE },
    { "Eyebrows", OF_OTHER_STUFF, BROW, -0.08, 0.08, 0.01, 0.04, 0 },
    { "Cap", OF_OTHER_STUFF, CAP, -0.08, 0.08, 0.05, 0.08, 0 },
    { "Eyebrows", TURNED_AWAY, BROW, -0.12, -0.1, 0.01, 0.02, 0 },
    { "Lined", TURNED_PAST, FACE, 0.04, -0.08, 0.02, 0.03, 255, 1, 1 },
    { "Veil", EYED, VEIL, -0.15, -0.1, 0.02, 0.012, 0 },
    { "Veil", EYED, VEIL, 0.035, 0.14, 0.02, 0.012, 0 },
    { "Veil", UNDER_BANGS, VEIL, 0.08, 0.08, 0.07, 0.025, 0 },
    { "Veil", OF_OTHER_STUFF, VEIL, -0.12, 0.03, 0.07, 0.02, 0 },
    { "Veil", UNDER_BANGS, SOLID_VEIL, -0.095, 0.03, 0.03, 0.01, 0 },
    { "Veil", EYED, SOLID_VEIL, -0.15, -0.15, 0.02, 0.012, 0, 1 },
    { "Veil", EYED, SOLID_VEIL, 0.23, -0.05, 0.01, 0.015, 0 },
};
static const struct square OF_ANOTHER = { "Hair", TURNED_AWAY, BANGS, -0.12, -0.1, 0.05, 0.05, 0 };
/* Hair before the middle of a face. The shadow it throws lies a mark of 128 lower and further from the light: 0.077 m each way. */
static const struct square HAIR = { "HairShadow", AHEAD, SHADES_FACE, 0, 0.05, 0.05, 0.05, 128 };

/* ---- Her file ---- */

static void put_heads_and_paint(int parts, int without_map)
{
    begin_character();
    put_number(FIRST_HEAD + FACES); put_number(TEXTURES); put_number(MATERIALS); put_number(parts); put_number(0); put_number(1); put_number(0);
    put_bone("Bone_Root", -1, 0);
    put_bone(MADE_UP[who_is_made].hips, 0, 1);
    for (int i = 0; i < FACES; i++) put_head(i);
    for (int i = 0; i < TEXTURES; i++) put_texture(i);
    for (int i = 0; i < MATERIALS; i++) put_material(i, without_map && i == FACE);
}

enum { WITH_HAIR = 1, WITH_MORE = 2 };        /* more: all of MORE_ON_THEM, and Lindverne, of whom nothing is there but OF_ANOTHER */
enum fault { NONE, NO_MAP, NO_SUCH_HEAD };
static const wchar_t *faces(const char *name, int with, enum fault fault)
{
    const int with_hair = (with & WITH_HAIR) != 0, more = with & WITH_MORE ? _countof(MORE_ON_THEM) : 0;
    const wchar_t *folder = made_up_data(name);
    if (more) {
        who_is_made = LINDVERNE;
        put_heads_and_paint(1, 0);
        put_square(&OF_ANOTHER);
        write_still(folder);
        who_is_made = ELDREDA;
    }
    put_heads_and_paint(FACES + _countof(ON_THEM) + more + with_hair + (fault == NO_SUCH_HEAD), fault == NO_MAP);
    for (int i = 0; i < FACES; i++) put_square(&(struct square){ "Face", i, i == WITH_NOSE || i == ASIDE_WITH_NOSE ? LINED_FACE : FACE, .half = HALF_FACE });
    for (int i = 0; i < _countof(ON_THEM); i++) put_square(&ON_THEM[i]);
    for (int i = 0; i < more; i++) put_square(&MORE_ON_THEM[i]);
    if (with_hair) put_square(&HAIR);
    if (fault == NO_SUCH_HEAD) put_square(&(struct square){ "Mask", FACES, FACE, .half = HALF_FACE });
    write_still(folder);
    return folder;
}

/* ---- Looking at a picture of them ---- */

/* u and v: where on the face. */
static struct color_seen face_seen_at(const struct picture *p, const struct seen_camera *from, enum face_of face, double u, double v)
{
    double place_at[3], right, down;
    face_middle(face, place_at);
    place_at[0] -= (2 * u - 1) * HALF_FACE;
    place_at[1] += (2 * v - 1) * HALF_FACE;
    project(p, from, place_at, &right, &down);
    const unsigned char *found = pixel_at(p, right, down);
    return (struct color_seen){ found[2], found[1], found[0] };
}
