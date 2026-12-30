/* test_face.c: gives the viewer a character made up of flat faces, each with a head of its own, and looks at each.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "made_up_faces.h"

/* ---- Looking at the picture ---- */

static struct picture plain, haired;
static struct seen_camera from;

static struct color_seen at_in(const struct picture *p, enum face_of face, double u, double v) { return face_seen_at(p, &from, face, u, v); }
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
    show("face-haired", faces("face", WITH_HAIR, NONE), SCRIPT);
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
