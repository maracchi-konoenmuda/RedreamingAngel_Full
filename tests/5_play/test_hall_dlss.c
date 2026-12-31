/* test_hall_dlss.c: has NVIDIA's DLSS clean the ray-traced stage by F9, and looks at what is seen: the same hall as at rest, sharp, from a camera that stands and from one that moves; our own cleaning untouched by it; and what is said if DLSS is not there.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Without NVIDIA's kit in the viewer, or where no card traces rays, a line says what was left out */
#include "hidden_viewer.h"
#include "made_up_hall.h"

#define BEGINS "0 size 960 540\n0 key H\n"
#define SEES "0 lens 0 6 20 0 6 -46 42 0\n"          /* the strip, the big screen with its four colors, and the edge of the floor */
static const double CLEAN_AFTER = 4.2;               /* s; with 1000 samples for each pixel, which is clean enough to compare with */
enum { WAYS = 5, TIMES_SEEN = 90 };                  /* TIMES_SEEN: pictures, 1.5 s, after which DLSS has long put its picture together */

static const char *const NAMES[WAYS] = { NULL, "DLSS Ray Reconstruction, Performance", "DLSS Ray Reconstruction, Performance, more samples", "DLSS Ray Reconstruction, Quality", "our own cleaning, enlarged by DLSS Super Resolution, Performance" };

static void f9(char *script, size_t room, int times) { for (int i = 0; i < times; i++) strcat_s(script, room, "0 key F9\n"); }

/* Mean levels apart, above the timeline's place. */
static double apart(const struct picture *a, const struct picture *b)
{
    double sum = 0;
    const int all = a->width * (a->height - TIMELINE) * 3;
    for (int i = 0; i < all; i++) sum += abs(a->pixels[i] - b->pixels[i]);
    return sum / all;
}

static const char *view_line(int nth)
{
    static char line[256];
    const char *at = nth_shown("\nview ", nth);
    line[0] = 0;
    if (at) sscanf(at, "\n%255[^\n]", line);
    return line;
}

static int ends_with(const char *line, const char *name)
{
    const size_t all = strlen(line), its = strlen(name);
    return all > its && !strncmp(line + all - its - 2, ", ", 2) && !strcmp(line + all - its, name);
}

static void goes_round(const wchar_t *data)
{
    show("dlss-round", data, BEGINS SEES "0 key F6\n0 key F8\n0.5 write\n0.5 key F9\n0.6 write\n0.6 key F9\n0.7 write\n0.7 key F9\n0.8 write\n0.8 key F9\n0.9 write\n0.9 key F9\n1 write\n1 key F8\n1 key F9\n1.1 key F8\n1.1 write\n");
    for (int i = 1; i < WAYS; i++) check(ends_with(view_line(i), NAMES[i]), "each F9 goes to the next way, and a hidden run writes down which it is");
    check(!strchr(strchr(view_line(0), ',') + 1, ','), "before the first F9 our own cleaning is at work");
    char first[256];
    strcpy_s(first, sizeof first, view_line(0));
    check(!strcmp(first, view_line(WAYS)), "after the last way comes our own again");
    check(!strcmp(first, view_line(WAYS + 1)), "on the plain floor F9 changes nothing");
    check(strstr(shown, "notice Cleaned by: DLSS Ray Reconstruction, Performance") && strstr(shown, "notice Cleaned by: our own cleaning\n"), "and the window says it");
}

static void leaves_ours_alone(const wchar_t *data)
{
    show("dlss-ours", data, BEGINS SEES "0 key F6\n0.5 key F8\n0.7 picture ours\n");
    struct picture ours = open_picture("ours");
    show("dlss-ours-again", data, BEGINS SEES "0 key F6\n0 key F8\n0 key F9\n0.2 key F9\n0.4 key F9\n0.42 key F9\n0.45 key F9\n0.45 key H\n0.45 key H\n0.5 key F8\n0.5 key F8\n0.7 picture ours\n");
    struct picture again = open_picture("ours");
    check(same_picture(&ours, &again), "our own cleaning gives the same picture to the last byte, whatever DLSS did before");
}

/* The camera goes along the stage, 8 m in a second, and looks at the screen. Motion told the wrong way round shows with Super Resolution; Ray Reconstruction finds its way in so plain a hall all the same. */
static void moving_camera(char *script, size_t room, double from)
{
    for (int i = 0; i <= TIMES_SEEN; i++) {
        char line[128];
        const double x = 12.0 * (i - TIMES_SEEN) / TIMES_SEEN;
        sprintf_s(line, sizeof line, "%.4f lens %g 6 20 %g 6 -46 42 0\n", from + i / 60.0, x, x);
        strcat_s(script, room, line);
    }
}

/* A picture out of the running song against the same moment held still until it is clean. */
static void sees_the_same(const wchar_t *data, int way, int moves, double most, const char *what)
{
    static char script[1 << 14];
    char name[32], end[256];
    sprintf_s(name, sizeof name, "dlss-%d-%s", way, moves ? "moves" : "stands");
    strcpy_s(script, sizeof script, BEGINS SEES "0 key F6\n0 key F8\n");
    f9(script, sizeof script, way);
    strcat_s(script, sizeof script, "0.1 key H\n0.1 key H\n");
    const double at = 0.5 + TIMES_SEEN / 60.0;
    if (moves) moving_camera(script, sizeof script, 0.5);
    sprintf_s(end, sizeof end, "%.4f picture running\n%.4f key Space\n%.4f write\n%.4f picture still\n", at, at, at + 0.5, at + CLEAN_AFTER);
    strcat_s(script, sizeof script, end);
    show(name, data, script);
    struct picture running = open_picture("running"), still = open_picture("still");
    const double off = apart(&running, &still);
    printf("%s: off by %.2f levels\n", name, off);
    check(off < most, what);
}

static void rests_as_ours(const wchar_t *data)
{
    show("dlss-rest-ours", data, BEGINS SEES "0 key F6\n1 key Space\n1 key F8\n1.5 picture gathers\n5 picture still\n");
    struct picture gathers = open_picture("gathers"), still = open_picture("still");
    show("dlss-rest", data, BEGINS SEES "0 key F6\n0 key F8\n0 key F9\n0.1 key H\n0.1 key H\n1 key Space\n1 write\n1.5 picture gathers\n5 picture still\n");
    struct picture then_gathers = open_picture("gathers"), then_still = open_picture("still");
    if (apart(&still, &then_still) > 0.05) printf("%.3f levels apart at rest\n", apart(&still, &then_still));
    check(apart(&still, &then_still) <= 0.05, "at rest it is our own gathering that is seen, whoever cleaned before");
    check(apart(&then_gathers, &still) < apart(&gathers, &still) * 1.5, "and soon after the dance has stopped");
}

static void without_its_libraries(const wchar_t *data)
{
    CreateDirectoryW(L"build\\tests\\dlss-alone", NULL);
    CopyFileW(L"build\\RedreamingAngel.exe", L"build\\tests\\dlss-alone\\RedreamingAngel.exe", FALSE);
    CopyFileW(L"build\\card.dll", L"build\\tests\\dlss-alone\\card.dll", FALSE);
    viewer = L"build\\tests\\dlss-alone\\RedreamingAngel.exe";
    show("dlss-without", data, BEGINS SEES "0 key F6\n0 key F8\n0.5 key F9\n1 write\n1 key H\n1 key H\n1.2 picture seen\n");
    viewer = L"build\\RedreamingAngel.exe";
    struct picture seen = open_picture("seen");
    check(strstr(shown, "notice DLSS cannot be used, and our own cleaning goes on. nvngx_dlssd.dll is not beside the program.") != NULL, "without DLSS's library the window says so");
    check(!strncmp(view_line(0), "view ray-traced stage", 21) && !strstr(view_line(0), "DLSS"), "and our own cleaning goes on");
    show("dlss-never", data, BEGINS SEES "0 key F6\n0 key F8\n1.2 picture seen\n");
    struct picture never = open_picture("seen");
    check(same_picture(&seen, &never), "as if nobody had asked for DLSS");
}

int main(void)
{
    const wchar_t *data = made_up_data("hall-dlss");
    write_hall(data);
    write_dance_with_cover(data);
    show("dlss-able", data, "0 key F8\n0 key F9\n0 write\n0 keys\n");
    const int has_kit = strstr(shown, "key F9: ") != NULL;
    if (strstr(shown, "cannot trace rays")) {
        printf("Left out: no graphics card here traces rays, so there is no picture of the hall to look at.\n");
        return finish();
    }
    if (!has_kit) {
        check(!strstr(shown, "DLSS") && !strstr(shown, "\nnotice "), "a viewer built without NVIDIA's kit says nothing of DLSS, and F9 does nothing");
        printf("Left out: this viewer was built without NVIDIA's kit.\n");
        return finish();
    }
    goes_round(data);
    leaves_ours_alone(data);
    /* The others differ from the first only in size and samples. Our own cleaning lets beams trail a little behind a moving camera, and Super Resolution draws that out: so it may be further off. */
    sees_the_same(data, 1, 0, 2.2, "while the song goes on the hall looks as it does at rest, and is as sharp");
    sees_the_same(data, 1, 1, 3.1, "and so it does from a camera that moves: nothing trails behind");
    sees_the_same(data, WAYS - 1, 0, 2.7, "enlarged by Super Resolution it does too");
    sees_the_same(data, WAYS - 1, 1, 6.4, "and from a camera that moves nearly so");
    rests_as_ours(data);
    without_its_libraries(data);
    return finish();
}
