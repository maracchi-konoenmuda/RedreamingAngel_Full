/* test_hall_files.c: takes the stage's files away, damages them and leaves the graphics card out. F8 has to say why there is no ray-traced stage, and the plain floor goes on.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says what was left out */
#include "hidden_viewer.h"
#include "made_up_hall.h"

static const wchar_t *data;

/* why: words that the reason has to have in it; NULL if there is no fault. */
static void look(const char *what, const char *why)
{
    show("hall-files", data, "0 key F6\n1 picture before\n1 key F8\n1 write\n1 picture told\n7 write\n7 key F6\n8 picture after\n");
    if (!why) { check(strstr(shown, "\nview ray-traced stage") != NULL, what); return; }
    struct picture before = open_picture("before"), told = open_picture("told"), after = open_picture("after");
    const char *line = strstr(shown, "\nno ray-traced stage: "), *notice = strstr(shown, "\nnotice The ray-traced stage cannot be shown. ");
    check(line && strstr(line, why) && strstr(line, why) < strstr(line + 1, "\n"), what);
    if (!line || !strstr(line, why)) printf("asked for \"%s\", and it wrote:%.200s\n", why, line ? line : " nothing");
    check(notice && strstr(notice, why) && !same_picture(&before, &told), "the window says it too");
    check(!strstr(shown, "\nview ray-traced stage") && same_picture(&before, &after), "and the plain floor goes on as it was, to the last byte");
}

static void without(const wchar_t *file)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\" HALL L"\\%s", data, file);
    if (!DeleteFileW(path)) check(0, "a file can be taken away");
}
static void replaced(const wchar_t *file, const char *text)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, HALL L"\\%s", file);
    write_file(data, path, text, strlen(text));
}

static void without_card(void)
{
    SetEnvironmentVariableW(L"WITHOUT_CARD", L"1");
    look("with the graphics card left out it says so", "WITHOUT_CARD");
    SetEnvironmentVariableW(L"WITHOUT_CARD", NULL);
}

static void missing(void)
{
    char all[64];
    without(L"rig.json");
    look("a missing file is named", "16_stage/rig.json is missing");
    without(L"VirtualStage_Prop_Sound_01.obj");
    look("of several the first is named, and how many more there are", "VirtualStage_Prop_Sound_01.obj and 1 more of its ");
    write_part(data, 10);
    write_rig(data);
    without(COVER);
    look("the picture that the dance's text names may be missing too", "16_stage/cover.png is missing");

    for (int i = 0; i < _countof(HALL_PARTS); i++) without(HALL_PARTS[i].file);
    for (int i = 0; i < _countof(HALL_TEXTURES); i++) without(HALL_TEXTURES[i]);
    without(L"rig.json");
    sprintf_s(all, sizeof all, "and %d more of its %d files are missing", HALL_FILES, HALL_FILES + 1);
    look("without any file it says that too", all);
    write_hall(data);
    look("and with all of them back the hall is there", NULL);
}

static void damaged(void)
{
    static const wchar_t GROUND[] = L"VirtualStage_Ground_Stage_02.obj";
    replaced(GROUND, "v 0 0 0\nvn 0 1 0\nvt 0 0\ng a\nf 1/1/1 1/1/1 2/2/2\n");
    look("a triangle that asks for a place that is not there", "VirtualStage_Ground_Stage_02.obj: a triangle asks for place 2 of 1");
    replaced(GROUND, "v 0 0 0\nv 1 nothing 0\n");
    look("a line without its numbers", "VirtualStage_Ground_Stage_02.obj: line 2 cannot be understood");
    replaced(GROUND, "v 0 0 0\nvn 0 1 0\nvt 0 0\nv 1 0 0\ng a\nf 1/1/1 1/1/1 1/1/1\n");
    look("a place without a normal", "VirtualStage_Ground_Stage_02.obj: it has 2 places, 1 normals and 1 places in the textures");
    replaced(GROUND, "v 0 0 0\nvn 0 1 0\nvt 0 0\ng a\nf 1/1/1 1/1/1 1/1/1\ng b\nf 1/1/1 1/1/1 1/1/1\n");
    look("a part with more materials than it has to have", "VirtualStage_Ground_Stage_02.obj: it has triangles for 2 materials, and 1 are needed");
    replaced(GROUND, "");
    look("an empty file", "VirtualStage_Ground_Stage_02.obj: it has 0 places");
    write_part(data, 1);
    replaced(L"rig.json", "{ \"purple\": { \"lights\": [ { \"name\": \"Spot\", \"type\": 0 } ] } }");
    look("a lamp without its place", "rig.json: its lamps cannot be understood");
    replaced(L"rig.json", "{ \"purple\": { \"lights\": [] } }");
    look("a rig without speakers", "rig.json: its speakers cannot be understood");
    replaced(L"rig.json", "{ \"purple\": { \"lights\": [] }, \"speakers\": [], \"audience\": [ [[1, 0, 0, 2]] ] }");
    look("someone of the audience without a whole place", "rig.json: its audience cannot be understood");
    write_rig(data);
    replaced(L"Seq_VirtualStage_puple2.png", "no picture");
    look("a texture that is no picture", "Seq_VirtualStage_puple2.png: it cannot be read as a picture");
}

int main(void)
{
    data = made_up_data("hall-files");
    write_hall(data);
    write_dance_with_cover(data);
    without_card();
    show("hall-files", data, "0 key F8\n0 write\n");
    if (strstr(shown, "cannot trace rays")) {
        printf("Left out: no graphics card here traces rays, so the stage's files are never read.\n");
        look("on a card without rays it says so", "cannot trace rays");
        return finish();
    }
    missing();
    damaged();
    return finish();
}
