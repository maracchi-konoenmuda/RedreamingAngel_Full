/* test_start.c: starts the viewer without private files, in other sizes, and with faulty scripts.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

static int missing_count(void)
{
    int count = 0;
    for (const char *at = shown; (at = strstr(at, "missing ")) != NULL; at++) count++;
    return count;
}

static int bright_pixels(const struct picture *p)   /* in the corner where the program writes */
{
    int count = 0;
    for (int y = 0; y < 330 && y < p->height; y++)
        for (int x = 0; x < 500 && x < p->width; x++) count += pixel(p, x, y)[1] > 200;
    return count;
}

int main(void)
{
    show("start-without", L"build\\tests\\no such folder", "0 picture stage\n");
    check(missing_count() == PRIVATE_COUNT, "without private files, each is named as missing");
    for (int i = 0; i < PRIVATE_COUNT; i++) {
        char name[MAX_PATH];
        sprintf_s(name, sizeof name, "missing %ls\n", PRIVATE_FILES[i]);
        for (char *c = name; *c; c++) if (*c == '\\') *c = '/';
        check(strstr(shown, name) != NULL, name);
    }
    struct picture without = open_picture("stage");
    check(bright_pixels(&without) > 1000, "what is missing can be read in the picture");

    const wchar_t *data = made_up_data("start");
    show("start-with", data, "0 picture stage\n");
    struct picture with = open_picture("stage");
    check(missing_count() == 0, "with every file there, none is missing");
    check(bright_pixels(&with) == 0, "and nothing is written over the stage");

    wchar_t gone[MAX_PATH];
    swprintf_s(gone, MAX_PATH, L"%s\\1_source\\song.wav", data);
    DeleteFileW(gone);
    show("start-song", data, "0 write\n");
    check(missing_count() == 1 && strstr(shown, "missing 1_source/song.wav\n"), "only the song is missing");

    show("start-sizes", data, "0 size 801 603\n0 picture narrow\n0.1 size 1920 500\n0.1 picture wide\n0.2 size 0 0\n0.3 size 640 480\n0.3 picture last\n");
    struct picture narrow = open_picture("narrow"), wide = open_picture("wide"), last = open_picture("last");
    check(narrow.width == 801 && narrow.height == 603, "a narrow window is drawn in its size");
    check(wide.width == 1920 && wide.height == 500, "a wide window is drawn in its size");
    check(last.width == 640 && last.height == 480, "it draws again after a window without any size");

    check(run_viewer("start-word", data, "0 write\n0 jump 3\n") != 0 && strstr(shown, "line 2"), "an unknown word is named by its line");
    check(run_viewer("start-order", data, "1 write\n0.5 write\n") != 0 && strstr(shown, "line 2"), "moments that go back are refused");
    check(run_viewer("start-key", data, "0 press Nothing\n") != 0 && strstr(shown, "line 1"), "an unknown key is refused");
    return finish();
}
