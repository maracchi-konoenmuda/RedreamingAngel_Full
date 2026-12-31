/* sheet.c: the words of this dance's reference sheet, and what is pointed at on it.
 * In:     the words of src/shared/sheet_words.h; what each says is told by src/9_sheet/README.md
 * Out:    these calls from top to bottom; build\tools\sheet.exe draws it
 * Test:   tests/shared/test_text_code.c
 *
 * To change something, change a call or add one, and run build.cmd. A name that is not declared here is refused by the compiler: a new one gets its line among the names. */
#include "sheet_words.h"

/* The dancers, as the dance calls them. */
static const struct who ELDREDA = { "Eldreda" };
static const struct who LINDVERNE = { "Lindverne" };
static const struct who DRACAENE = { "Dracaene" };

/* Textures, as the game calls them. */
static const struct texture SUNBRINGER_BODY1_D = { "Sunbringer_Body1_D" };
static const struct texture LINDVERNE_BODY_MAP1_D = { "Lindverne_Body_Map1_D" };
static const struct texture CAMPUSLEAD_BODY_MAP2_D = { "CampusLead_Body_Map2_D" };
static const struct texture SUNBRINGER_MOONLIT_BODY_MAP1_D = { "Sunbringer_Moonlit_Body_Map1_D" };
static const struct texture SUNBRINGER_MOONLIT_BODY_MAP2_D = { "Sunbringer_Moonlit_Body_Map2_D" };
static const struct texture LINDVERNE_MOONLIT_BODY_MAP2_D = { "Lindverne_Moonlit_Body_Map2_D" };
static const struct texture LINDVERNE_MOONLIT_BODY_MAP1_D = { "Lindverne_Moonlit_Body_Map1_D" };
static const struct texture CAMPUSLEAD_MOONLIT_BODY_MAP2_D = { "CampusLead_Moonlit_Body_Map2_D" };
static const struct texture CAMPUSLEAD_MOONLIT_BODY_MAP3_D = { "CampusLead_Moonlit_Body_Map3_D" };

THE_SHEET
{
    /*   title     at the top of each sheet
     *   outfit    DEFAULT or MOONLIT: begins a sheet of its own; the calls below it are for this one
     *   about     below the title
     *   dancer    the first stands at the left. The calls below are for her
     *   height    up to where her height is measured; the number itself is measured from the drawing
     *   color     a color sample: a pixel of that texture, and what has this color
     *   point     a mark on her from the front, in metres to the reader's right of her middle, and above the floor
     * Only what can be seen on them is said here. */

    title("The three Sunbringers");

    outfit(DEFAULT);
    about("Default outfit; color samples are as painted, without light");

    dancer(ELDREDA);
    height("to the tips of her horns");
    color(SUNBRINGER_BODY1_D, 649, 986, "suit, blue half");
    color(SUNBRINGER_BODY1_D, 248, 1336, "suit, black half");
    color(SUNBRINGER_BODY1_D, 1347, 1391, "gloves");
    color(SUNBRINGER_BODY1_D, 1743, 887, "metal on the gloves");
    color(SUNBRINGER_BODY1_D, 304, 88, "gold");
    color(SUNBRINGER_BODY1_D, 923, 1606, "star badge");
    point(0.03, 1.78, "horns");
    point(0.03, 1.47, "collar with jewels");
    point(0.15, 0.96, "star badge");
    point(-0.07, 0.89, "strap on the bare leg");
    point(0.09, 0.62, "gold line");

    dancer(LINDVERNE);
    height("to the tips of her horns");
    color(LINDVERNE_BODY_MAP1_D, 259, 194, "blue cloth");
    color(LINDVERNE_BODY_MAP1_D, 1698, 487, "skirt");
    color(LINDVERNE_BODY_MAP1_D, 386, 1736, "hip plates");
    color(LINDVERNE_BODY_MAP1_D, 849, 1097, "flowers");
    color(LINDVERNE_BODY_MAP1_D, 180, 1582, "ribbons");
    point(0.04, 1.56, "horns");
    point(0.07, 1.14, "star badge");
    point(-0.04, 0.98, "flowers at the belt");
    point(0.07, 0.71, "strap on one leg");
    point(-0.14, 0.19, "leaves on the boots");

    dancer(DRACAENE);
    height("to the top of her hair");
    color(CAMPUSLEAD_BODY_MAP2_D, 249, 137, "flowers");
    color(CAMPUSLEAD_BODY_MAP2_D, 1367, 1462, "dress, blue");
    color(CAMPUSLEAD_BODY_MAP2_D, 129, 945, "dress, black");
    color(CAMPUSLEAD_BODY_MAP2_D, 1000, 1394, "clovers");
    color(CAMPUSLEAD_BODY_MAP2_D, 1551, 196, "collar");
    point(0.03, 1.25, "hair over one eye");
    point(0, 1.1, "clover on the collar");
    point(-0.15, 0.73, "blue flowers");
    point(0.19, 0.78, "flower cuffs");
    point(0.05, 0.63, "charm on a strap");
    point(-0.07, 0.26, "clovers on the boots");

    outfit(MOONLIT);
    about("Moonlit outfit; color samples are as painted, without light");

    dancer(ELDREDA);
    height("to the tips of her horns");
    color(SUNBRINGER_MOONLIT_BODY_MAP1_D, 923, 1227, "knit top");
    color(SUNBRINGER_MOONLIT_BODY_MAP1_D, 1531, 1594, "short top");
    color(SUNBRINGER_MOONLIT_BODY_MAP2_D, 846, 1585, "denim");
    color(SUNBRINGER_MOONLIT_BODY_MAP2_D, 246, 405, "skirt");
    color(SUNBRINGER_MOONLIT_BODY_MAP2_D, 366, 68, "belt");
    color(SUNBRINGER_MOONLIT_BODY_MAP2_D, 1173, 966, "boots");
    point(0.03, 1.78, "horns");
    point(-0.13, 1.23, "torn knit top");
    point(0.01, 1.31, "emblem");
    point(0.21, 1.02, "jacket at the waist");
    point(-0.13, 1.05, "fur edge");
    point(0.09, 0.36, "boots in two colors");

    dancer(LINDVERNE);
    height("to the tips of her horns");
    color(LINDVERNE_MOONLIT_BODY_MAP2_D, 1454, 1281, "stripes");
    color(LINDVERNE_MOONLIT_BODY_MAP2_D, 505, 500, "fur cuffs");
    color(LINDVERNE_MOONLIT_BODY_MAP1_D, 533, 1677, "lace");
    color(LINDVERNE_MOONLIT_BODY_MAP1_D, 1132, 1566, "metal");
    color(LINDVERNE_MOONLIT_BODY_MAP2_D, 1635, 1042, "boots");
    point(0.04, 1.56, "horns");
    point(-0.06, 1.31, "earrings");
    point(0.01, 1.24, "star on the collar");
    point(0.1, 1.16, "open shoulders");
    point(-0.23, 0.91, "fur cuffs");
    point(0.07, 0.7, "strap on one leg");
    point(0.27, 0.52, "two tails");
    point(-0.08, 0.36, "torn stockings");

    dancer(DRACAENE);
    height("to the top of her beret");
    color(CAMPUSLEAD_MOONLIT_BODY_MAP2_D, 738, 2244, "jacket");
    color(CAMPUSLEAD_MOONLIT_BODY_MAP2_D, 2247, 1255, "dress");
    color(CAMPUSLEAD_MOONLIT_BODY_MAP3_D, 3064, 3117, "fur");
    color(CAMPUSLEAD_MOONLIT_BODY_MAP3_D, 724, 729, "beret");
    color(CAMPUSLEAD_MOONLIT_BODY_MAP3_D, 2689, 371, "stockings");
    color(CAMPUSLEAD_MOONLIT_BODY_MAP3_D, 751, 2321, "boots");
    point(0.03, 1.39, "beret");
    point(-0.06, 1.12, "lace collar");
    point(-0.21, 0.81, "fur cuffs");
    point(0.09, 0.74, "small chicks");
    point(0.07, 0.43, "drawings on the stockings");
    point(-0.07, 0.2, "boots");
}
