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

static int bright_pixels(const struct picture *p)   /* in the corner where the program writes, above the numbers of the back wall */
{
    int count = 0;
    for (int y = 0; y < 200 && y < p->height; y++)
        for (int x = 0; x < 500 && x < p->width; x++) count += pixel(p, x, y)[1] > 200;
    return count;
}

/* The panel under the words begins 14 pixels from the corner. Its lower and right edges have to be whole wherever they lie, on
 * an even or an odd pixel, and nothing may be drawn beyond them. */
static void edges_of_words(const wchar_t *data)
{
    show("start-edges", data, "0 picture bare\n");
    struct picture bare = open_picture("bare");
    int seen[2] = { 0 };
    for (int letters = 1; letters <= 6; letters++) {
        char text[512];
        int length = sprintf_s(text, sizeof text, "name A\nsong wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwww%.*s\nvideo b\ntempo 60\nbeats 4\nfirst-bar 0\nbegins 0\n"
                                                  "section 1-2 open S\ndancer A\nmark 0 0\nfile d\ndance e\n", letters, "iiiiii");
        write_file(L"build\\tests\\start-edges", L"dance.txt", text, (size_t)length);
        dance_file = L"build\\tests\\start-edges\\dance.txt";
        show("start-edges", L"build\\tests\\no such folder", "0 picture words\n");
        dance_file = NULL;
        struct picture words = open_picture("words");
        int right = 14, below = 14;
        while (right < words.width && memcmp(pixel(&words, right, 16), pixel(&bare, right, 16), 3)) right++;
        while (below < words.height - TIMELINE && memcmp(pixel(&words, 16, below), pixel(&bare, 16, below), 3)) below++;
        int whole = right > 28 && below > 28;
        for (int y = 0; y < words.height - TIMELINE; y++)
            for (int x = 0; x < words.width; x++) {
                int inside = x >= 14 && x < right && y >= 14 && y < below;
                if (inside != (memcmp(pixel(&words, x, y), pixel(&bare, x, y), 3) != 0)) whole = 0;
            }
        check(whole, "the panel under the words is whole up to its edges, and ends there");
        seen[right % 2] = 1;
    }
    check(seen[0] && seen[1], "both an even and an odd edge were tried");
}

/* Without --dance the viewer plays the one text in dances/, beside the folder it lies in, whatever its name. */
static void finds_its_dance(const wchar_t *data)
{
    static const wchar_t HOME[] = L"build\\tests\\start-home", DANCES[] = L"build\\tests\\start-home\\dances";
    static const char TEXT[] = "name A Polka\nsong a\nvideo b\ntempo 60\nbeats 4\nfirst-bar 0\nbegins 0\nsection 1-2 open S\ndancer A\nmark 0 0\nfile d\ndance e\n";
    CreateDirectoryW(HOME, NULL);
    CreateDirectoryW(DANCES, NULL);
    CreateDirectoryW(L"build\\tests\\start-home\\build", NULL);
    DeleteFileW(L"build\\tests\\start-home\\dances\\polka.txt");
    DeleteFileW(L"build\\tests\\start-home\\dances\\waltz.TXT");
    viewer = L"build\\tests\\start-home\\build\\viewer.exe";
    check(CopyFileW(L"build\\RedreamingAngel.exe", viewer, FALSE), "the viewer can be copied");
    write_file(DANCES, L"notes.md", TEXT, sizeof TEXT - 1);

    check(run_viewer("start-none", data, "0 write\n") != 0 && strstr(shown, "stopped: There is no dance's text file in ") && strstr(shown, "--dance <file> names one"),
          "without any dance it stops, and says how to name one");
    write_file(DANCES, L"polka.txt", TEXT, sizeof TEXT - 1);
    show("start-one", data, "0 write\n");
    check(strstr(shown, "\ntitle A Polka\n") != NULL, "it plays the only one there is");
    write_file(DANCES, L"waltz.TXT", TEXT, sizeof TEXT - 1);
    check(run_viewer("start-two", data, "0 write\n") != 0 && strstr(shown, "stopped: There are 2 dances' text files in ") && strstr(shown, "--dance <file> names the one to play"),
          "of several it chooses none by itself, and says so");
    dance_file = L"build\\tests\\start-home\\dances\\polka.txt";
    show("start-named", data, "0 write\n");
    check(strstr(shown, "\ntitle A Polka\n") != NULL, "it plays the one that is named");
    dance_file = NULL;
    viewer = L"build\\RedreamingAngel.exe";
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

    edges_of_words(data);
    finds_its_dance(L"build\\tests\\no such folder");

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
