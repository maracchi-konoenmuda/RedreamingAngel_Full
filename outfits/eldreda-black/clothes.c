/* clothes.c: what an outfit is made of that somebody made as a mod of the game.
 * In:     the words of src/shared/clothes_words.h; what each says is told by src/0_dress/README.md
 * Out:    these calls from top to bottom; build\tools\dress.exe makes the outfit's file of it
 * Test:   tests/shared/test_text_code.c
 *
 * To change something, change a call or add one, and run build.cmd. */
#include "clothes_words.h"

THE_CLOTHES
{
    /* Eldreda's black clothes: a fitted tunic with straps, trousers, belts and pouches. build\tools\dress.exe makes an outfit's file of them.
     * They are the mod "Sunbringer" by rean.cg, https://gamebanana.com/mods/745890, for private use: its files are never passed on.
     *   outfit      what the outfit is called; the review room writes it down so
     *   character   her file with her default outfit, as seen from the data folder
     *   folder      where the files of the clothes lie, as seen from there too
     *   into        the file that comes out; the dance's text names it by further-outfit
     *   instead_of  the part of hers whose place the clothes take, by its name in her file: they hang on its joints, and are drawn by its material
     *   leaves_off  a part of hers that this outfit has not; a call for each
     *   places      in the folder: where each corner is, which way it faces, and its tangent
     *   weights     which four joints carry it, and how much each
     *   uvs         where it lies on the textures from the front and from behind, how its outline is drawn, and what marks it; 20 bytes for each corner, as a body has them
     *   triangles   three corners for each triangle
     *   colors, normals, made_of, finish   the four textures; what each says: src/shared/form.h. All but the normals are .dds files, the normals a picture
     *   piece       of the numbers in the file of triangles, from which on, how many, and what it is. Only what is named here is taken */
    outfit("Black");
    character("6_characters_and_dance/Eldreda.character");
    folder("13_black_clothes/Sunbringer_1.0");
    into("13_black_clothes/Eldreda.Black.outfit");

    instead_of("Sunbringer_Body_1");
    /* Her cape: it does not fit when she dances with it. */
    leaves_off("Sunbringer_Body_2");

    places("new_SunbodyPosition.buf");
    weights("new_SunbodyBlend.buf");
    uvs("new_SunbodyTexcoord.buf");
    triangles("new_SunbodyA.ib");
    colors("new_SunbodyADiffuse.dds");
    normals("new_SunbodyANormalMap.jpg");
    made_of("new_SunbodyALightMap.dds");
    finish("new_SunbodyAMaterialMap.dds");

    /* Which piece is which stands in the mod's new_Sun.ini. Not taken: its coat (62583, 10230) and its second trousers (77655, 4842), which
     * are meant instead of what is taken here. */
    piece(0, 43230, "the body");
    piece(43230, 1356, "belt 1");
    piece(44586, 1056, "belt 2");
    piece(45642, 2217, "belt 3");
    piece(47859, 2538, "belt 4");
    piece(50397, 12186, "the body without the coat");
    piece(72813, 4842, "trousers");
}
