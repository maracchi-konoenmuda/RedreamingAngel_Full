/* look.c: the colors of the clothes in this dance: what is never touched in their textures, and what is mended.
 * In:     the words of src/shared/look_words.h; what each says is told by src/9_clean/README.md
 * Out:    these calls from top to bottom; build\tools\clean.exe carries it out
 * Test:   tests/shared/test_text_code.c
 *
 * To change something, change a call or add one, and run build.cmd. A name that is not declared here is refused by the compiler: a new one gets its line among the names. */
#include "look_words.h"

/* Textures, as the game calls them. */
static const struct texture SUNBRINGER_BODY1_D = { "Sunbringer_Body1_D" };
static const struct texture SUNBRINGER_MOONLIT_BODY_MAP1_D = { "Sunbringer_Moonlit_Body_Map1_D" };
static const struct texture SUNBRINGER_MOONLIT_BODY_MAP2_D = { "Sunbringer_Moonlit_Body_Map2_D" };
static const struct texture LINDVERNE_BODY_MAP1_D = { "Lindverne_Body_Map1_D" };
static const struct texture LINDVERNE_MOONLIT_BODY_MAP2_D = { "Lindverne_Moonlit_Body_Map2_D" };
static const struct texture CAMPUSLEAD_BODY_MAP1_D = { "CampusLead_Body_Map1_D" };
static const struct texture CAMPUSLEAD_MOONLIT_BODY_MAP1_D = { "CampusLead_Moonlit_Body_Map1_D" };
static const struct texture SUNBRINGER_BODY2_D = { "Sunbringer_Body2_D" };
static const struct texture LINDVERNE_BODY_MAP2_D = { "Lindverne_Body_Map2_D" };
static const struct texture LINDVERNE_MOONLIT_BODY_MAP1_D = { "Lindverne_Moonlit_Body_Map1_D" };
static const struct texture CAMPUSLEAD_BODY_MAP2_D = { "CampusLead_Body_Map2_D" };
static const struct texture CAMPUSLEAD_MOONLIT_BODY_MAP3_D = { "CampusLead_Moonlit_Body_Map3_D" };

THE_LOOK
{
    /* The colors of the three's clothes.
     *
     * TO SEE WHAT THERE IS TO MEND:   build\tools\clean.exe --survey      It writes build\survey\survey.html, the worst first, with close-ups.
     * TO MEND A PLACE, add one call below its texture, run build.cmd, and then:   build\tools\clean.exe --into data\11_clean_colors
     *
     *   texture  whose calls follow
     *   leave    is never touched: ALL, a rectangle, or the piece in which one pixel lies; and why
     *   mend     ALONG: takes the stairs out of slanted edges; EVEN: takes out bands and the noise of packed blocks. Then ALL or a rectangle, and what lies there
     *   painted  a rectangle, the folder in data\ with a picture that a model painted for it, and what lies there
     *
     * A rectangle, area(), is its left and upper edge, its width and its height, in pixels of the texture. Skin, hair, faces and eyes need no call: the characters' files say
     * themselves where they are, and they are never touched. Round a mended place the change fades within 3 pixels, and stops at lines and hard edges. */

    /* ---- What is worn on the hips and below, and Dracaene's texture of hair and skin: left as they are ---- */

    texture(SUNBRINGER_BODY1_D);
    leave(piece(1268, 751), "worn round the hips");
    texture(SUNBRINGER_MOONLIT_BODY_MAP1_D);
    leave(piece(1079, 820), "worn round the hips");
    texture(SUNBRINGER_MOONLIT_BODY_MAP2_D);
    leave(piece(1990, 1747), "worn round the hips");
    leave(piece(56, 1221), "worn round the hips");
    texture(LINDVERNE_BODY_MAP1_D);
    leave(piece(1255, 1439), "worn round the hips");
    texture(LINDVERNE_MOONLIT_BODY_MAP2_D);
    leave(piece(1077, 1959), "worn round the hips");
    texture(CAMPUSLEAD_BODY_MAP1_D);
    leave(ALL, "hair, skin and what is worn below");
    texture(CAMPUSLEAD_MOONLIT_BODY_MAP1_D);
    leave(ALL, "hair, skin and what is worn below");

    /* ---- What is mended: the stairs that the survey found, in both outfits. The owner looked at old and new on 28 December 2026 and chose the new ---- */

    texture(SUNBRINGER_BODY1_D);
    mend(ALONG, area(160, 1792, 192, 192), "stairs along an edge");
    mend(ALONG, area(64, 736, 192, 192), "stairs along an edge");
    mend(ALONG, area(480, 1600, 192, 192), "stairs along an edge");
    mend(ALONG, area(1440, 128, 192, 192), "stairs along an edge");
    mend(ALONG, area(64, 992, 192, 192), "stairs along an edge");
    mend(ALONG, area(288, 1632, 192, 192), "stairs along an edge");
    texture(SUNBRINGER_BODY2_D);
    mend(ALONG, area(1376, 0, 192, 192), "stairs along an edge");
    mend(ALONG, area(1216, 1152, 192, 192), "stairs along an edge");
    texture(SUNBRINGER_MOONLIT_BODY_MAP1_D);
    mend(ALONG, area(1408, 1600, 192, 192), "stairs along an edge");
    texture(SUNBRINGER_MOONLIT_BODY_MAP2_D);
    mend(ALONG, area(1568, 1216, 192, 192), "stairs along an edge");
    mend(ALONG, area(1856, 1248, 192, 192), "stairs along an edge");
    mend(ALONG, area(1408, 1088, 192, 192), "stairs along an edge");
    mend(ALONG, area(1536, 640, 192, 192), "stairs along an edge");
    mend(ALONG, area(1024, 992, 192, 192), "stairs along an edge");
    mend(ALONG, area(832, 672, 192, 192), "stairs along an edge");
    mend(ALONG, area(1088, 672, 192, 192), "stairs along an edge");
    mend(ALONG, area(1472, 832, 192, 192), "stairs along an edge");
    mend(ALONG, area(576, 1632, 192, 192), "stairs along an edge");
    mend(ALONG, area(928, 1568, 192, 192), "stairs along an edge");
    texture(LINDVERNE_BODY_MAP1_D);
    mend(ALONG, area(1664, 1376, 192, 192), "stairs along an edge");
    mend(ALONG, area(1696, 1728, 192, 192), "stairs along an edge");
    mend(ALONG, area(64, 1120, 192, 192), "stairs along an edge");
    mend(ALONG, area(1504, 1312, 192, 192), "stairs along an edge");
    mend(ALONG, area(96, 1728, 192, 192), "stairs along an edge");
    mend(ALONG, area(1792, 1568, 192, 192), "stairs along an edge");
    mend(ALONG, area(1600, 1824, 192, 192), "stairs along an edge");
    texture(LINDVERNE_BODY_MAP2_D);
    mend(ALONG, area(1760, 1536, 192, 192), "stairs along an edge");
    mend(ALONG, area(1248, 1856, 192, 192), "stairs along an edge");
    texture(LINDVERNE_MOONLIT_BODY_MAP1_D);
    mend(ALONG, area(576, 1856, 192, 192), "stairs along an edge");
    mend(ALONG, area(768, 1856, 192, 192), "stairs along an edge");
    mend(ALONG, area(352, 1856, 192, 192), "stairs along an edge");
    mend(ALONG, area(128, 1856, 192, 192), "stairs along an edge");
    texture(LINDVERNE_MOONLIT_BODY_MAP2_D);
    mend(ALONG, area(1120, 1408, 192, 192), "stairs along an edge");
    texture(CAMPUSLEAD_BODY_MAP2_D);
    mend(ALONG, area(256, 1664, 192, 192), "stairs along an edge");
    mend(ALONG, area(608, 832, 192, 192), "stairs along an edge");
    mend(ALONG, area(992, 736, 192, 192), "stairs along an edge");
    mend(ALONG, area(288, 1472, 192, 192), "stairs along an edge");
    mend(ALONG, area(1856, 1792, 192, 192), "stairs along an edge");
    mend(ALONG, area(1696, 1056, 192, 192), "stairs along an edge");
    texture(CAMPUSLEAD_MOONLIT_BODY_MAP3_D);
    mend(ALONG, area(0, 3104, 192, 192), "stairs along an edge");
    mend(ALONG, area(0, 3328, 192, 192), "stairs along an edge");
}
