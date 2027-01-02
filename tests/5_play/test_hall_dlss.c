/* test_hall_dlss.c: has NVIDIA DLSS clean the ray-traced stage by F9, and looks at what is seen: the same hall as at rest, sharp, from a camera that stands and from one that moves; our own cleaning untouched by it; and what is said if DLSS is not there, or the card's memory is full.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Fails too if motion, or the samples' place in the pixel, is told DLSS with the wrong sign. Without NVIDIA's kit in the viewer, or where no card traces rays, a line says what was left out */
#include "hidden_viewer.h"
#include "made_up_hall.h"

#define BEGINS "0 size 960 540\n0 key H\n"
#define SEES "0 lens 0 6 20 0 6 -46 42 0\n"          /* the strip, the big screen with its four colors, and the edge of the floor */
static const double CLEAN_AFTER = 4.2;               /* s; with 1000 samples for each pixel, which is clean enough to compare with */
enum { WAYS = 3, TIMES_SEEN = 90 };                  /* TIMES_SEEN: pictures, 1.5 s, after which DLSS has long put its picture together */

static const char *const NAMES[WAYS] = { NULL, "NVIDIA DLSS Ray Reconstruction, Performance", "NVIDIA DLSS Ray Reconstruction, Quality" };

static void f9(char *script, size_t room, int times) { for (int i = 0; i < times; i++) strcat_s(script, room, "0 key F9\n"); }

struct part { int left, top, right, bottom; };       /* pixels */
static const struct part ALL = { 0, 0, 960, 540 - TIMELINE }, SCREEN = { 325, 125, 635, 330 };    /* SCREEN: only the big screen, as SEES shows it */

/* Mean levels apart. */
static double apart(const struct picture *a, const struct picture *b, struct part in)
{
    double sum = 0;
    for (int y = in.top; y < in.bottom; y++) for (int x = in.left; x < in.right; x++) for (int c = 0; c < 3; c++) sum += abs(pixel(a, x, y)[c] - pixel(b, x, y)[c]);
    return sum / (3.0 * (in.right - in.left) * (in.bottom - in.top));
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
    show("dlss-round", data, BEGINS SEES "0 key F6\n0 key F8\n0.5 write\n0.5 key F9\n0.6 write\n0.6 key F9\n0.7 write\n0.7 key F9\n0.8 write\n1 key F8\n1 key F9\n1.1 key F8\n1.1 write\n");
    for (int i = 1; i < WAYS; i++) check(ends_with(view_line(i), NAMES[i]), "each F9 goes to the next way, and a hidden run writes down which it is");
    check(!strchr(strchr(view_line(0), ',') + 1, ','), "before the first F9 our own cleaning is at work");
    char first[256];
    strcpy_s(first, sizeof first, view_line(0));
    check(!strcmp(first, view_line(WAYS)), "after the last way comes our own again");
    check(!strcmp(first, view_line(WAYS + 1)), "on the plain floor F9 changes nothing");
    check(strstr(shown, "notice Cleaned by: NVIDIA DLSS Ray Reconstruction, Performance") && strstr(shown, "notice Cleaned by: our own cleaning\n"), "and the window says it");
}

static void leaves_ours_alone(const wchar_t *data)
{
    show("dlss-ours", data, BEGINS SEES "0 key F6\n0.5 key F8\n0.7 picture ours\n");
    struct picture ours = open_picture("ours");
    show("dlss-ours-again", data, BEGINS SEES "0 key F6\n0 key F8\n0 key F9\n0.2 key F9\n0.45 key F9\n0.45 key H\n0.45 key H\n0.5 key F8\n0.5 key F8\n0.7 picture ours\n");
    struct picture again = open_picture("ours");
    check(same_picture(&ours, &again), "our own cleaning gives the same picture to the last byte, whatever DLSS did before");
}

/* The camera goes along the stage, 8 m in a second, and looks at the screen. */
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
static void sees_the_same(const wchar_t *data, const char *run, struct part in, int way, int moves, double most, const char *what)
{
    static char script[1 << 14];
    char name[32], end[256];
    sprintf_s(name, sizeof name, "dlss-%s-%d-%s", run, way, moves ? "moves" : "stands");
    strcpy_s(script, sizeof script, BEGINS SEES "0 key F6\n0 key F8\n");
    f9(script, sizeof script, way);
    strcat_s(script, sizeof script, "0.1 key H\n0.1 key H\n");
    const double at = 0.5 + TIMES_SEEN / 60.0;
    if (moves) moving_camera(script, sizeof script, 0.5);
    sprintf_s(end, sizeof end, "%.4f picture running\n%.4f key Space\n%.4f write\n%.4f picture still\n", at, at, at + 0.5, at + CLEAN_AFTER);
    strcat_s(script, sizeof script, end);
    show(name, data, script);
    struct picture running = open_picture("running"), still = open_picture("still");
    const double off = apart(&running, &still, in);
    printf("%s: off by %.2f levels\n", name, off);
    check(off < most, what);
}

static double holds(int nth)               /* MB of the card's memory */
{
    double mb = -1;
    const char *at = nth_shown("\nholds ", nth);
    if (at) sscanf(at, "\nholds %lf", &mb);
    check(mb > 0, "it is written down how much of the card's memory the viewer has");
    return mb;
}

/* The card is full at each thing that DLSS needs, one after the other: before its first picture, in it, and in those that come after. */
static void when_the_card_is_full(const wchar_t *data)
{
    enum { IN_FIRST = 9 };                 /* things that come before its first picture: the seven that it is given, the large one, and what makes it */
    static const int GIVEN[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, IN_FIRST, IN_FIRST + 1, IN_FIRST + 2, IN_FIRST, IN_FIRST };
    enum { TIMES = _countof(GIVEN) };
    static char script[1 << 14], same[1 << 14];
    char line[256];
    strcpy_s(script, sizeof script, BEGINS SEES "0 key F6\n0 key F8\n");
    strcpy_s(same, sizeof same, script);
    for (int i = 0; i < TIMES; i++) {
        const double at = 0.5 + 0.25 * i;  /* s; the song has to go on, as at rest there is no DLSS */
        sprintf_s(line, sizeof line, "%.4f memory %d 1\n%.4f key F9\n%.4f picture full-%d\n%.4f write\n%.4f times\n", at, GIVEN[i], at, at, i, at + 0.2, at + 0.2);
        strcat_s(script, sizeof script, line);
        /* Refused before its first picture, our own goes on from the one before; refused in it, our own begins anew, as F8 has it do. */
        sprintf_s(line, sizeof line, "%.4f key F8\n%.4f key F8\n", at, at);
        if (GIVEN[i] >= IN_FIRST) strcat_s(same, sizeof same, line);
        sprintf_s(line, sizeof line, "%.4f picture ours-%d\n", at, i);
        strcat_s(same, sizeof same, line);
    }
    strcat_s(script, sizeof script, "4.2 memory all\n4.2 key F9\n4.4 write\n");
    show("dlss-full", data, same);
    show("dlss-full", data, script);
    int ours = 1, said = 0, seen = 1;
    for (const char *at = shown; (at = strstr(at, "notice DLSS cannot be used, and our own cleaning goes on. The graphics card has not enough memory")) != NULL; at++) said++;
    for (int i = 0; i < TIMES; i++) {
        ours = ours && !strncmp(view_line(i), "view ray-traced stage", 21) && !strstr(view_line(i), "DLSS");
        char name[32];
        sprintf_s(name, sizeof name, "full-%d", i);
        struct picture full = open_picture(name);
        sprintf_s(name, sizeof name, "ours-%d", i);
        struct picture instead = open_picture(name);
        if (GIVEN[i] <= IN_FIRST) seen = seen && apart(&full, &instead, SCREEN) == 0;    /* beside it stand the words */
        free(full.pixels);
        free(instead.pixels);
    }
    check(ours && said == TIMES, "whatever the card refuses DLSS, our own cleaning goes on, and the window says why");
    check(seen, "already in the very picture that it was refused in");
    /* What the kit and the driver keep for themselves once DLSS was made ready, some 60 MB, is there after the second time. */
    check(holds(IN_FIRST - 1) - holds(0) <= 4 && holds(TIMES - 1) - holds(IN_FIRST + 1) <= 4, "and what DLSS had is given back");
    check(ends_with(view_line(TIMES), NAMES[1]), "once the card has memory again, F9 brings DLSS");
}

/* The window grows while DLSS is at work, and the card refuses one thing: of the window's or the stage's own, then the plain floor goes on, or of DLSS's. */
static void when_it_is_full_and_the_window_grows(const wchar_t *data)
{
    enum { TIMES = 32 };                   /* more than all that is asked for then */
    int floors = 0, ours = 0, right = 1;
    for (int i = 0; i < TIMES; i += 2) {    /* every other one, as each is a run of its own */
        char script[512];
        sprintf_s(script, sizeof script, "0 size 480 270\n0 key H\n0 key F8\n0 key F9\n0.1 write\n0.2 size 960 540\n0.2 memory %d 1\n0.4 write\n0.4 memory all\n0.4 key F8\n0.4 key F8\n0.6 write\n", i);
        show("dlss-grown", data, script);
        const int floor = !strcmp(view_line(1), "view plain floor") && strstr(shown, "\nnotice The ray-traced stage cannot be shown. The graphics card has not enough memory") != NULL;
        const int our = !strncmp(view_line(1), "view ray-traced stage", 21) && !strstr(view_line(1), "DLSS") && strstr(shown, "\nnotice DLSS cannot be used, and our own cleaning goes on. The graphics card has not enough memory") != NULL;
        floors += floor;
        ours += our;
        right = right && floor + our == 1 && ends_with(view_line(0), NAMES[1]) && (floor || !strncmp(view_line(2), "view ray-traced stage", 21));
    }
    printf("while the window grew, a refusal led %d times to the plain floor and %d times to our own cleaning\n", floors, ours);
    check(right && floors >= 5 && ours >= 4, "if the card is full when the window grows, the plain floor goes on, or our own cleaning, and the window says why");
}

/* Thin lines on the big screen, white on black, about as wide as a pixel of the small picture and with no order. In a plain hall Ray Reconstruction finds its way even if motion is told the wrong way round; here the lines break into pieces. */
static void write_lines(const wchar_t *data)
{
    enum { WIDE = 120, HIGH = 80, ONE_IN = 5 };
    static uint8_t pixels[WIDE * HIGH][4];
    static uint8_t across[WIDE], down[HIGH];
    uint32_t chance = 1;
    for (int i = 0; i < WIDE + HIGH; i++) {
        chance = chance * 1664525 + 1013904223;
        *(i < WIDE ? &across[i] : &down[i - WIDE]) = (chance >> 16) % ONE_IN == 0;
    }
    for (int i = 0; i < WIDE * HIGH; i++) {
        memset(pixels[i], across[i % WIDE] || down[i / WIDE] ? 255 : 0, 3);
        pixels[i][3] = 255;
    }
    hall_picture_of(data, COVER, WIDE, HIGH, pixels);
}

static void rests_as_ours(const wchar_t *data)
{
    show("dlss-rest-ours", data, BEGINS SEES "0 key F6\n1 key Space\n1 key F8\n1.5 picture gathers\n5 picture still\n");
    struct picture gathers = open_picture("gathers"), still = open_picture("still");
    show("dlss-rest", data, BEGINS SEES "0 key F6\n0 key F8\n0 key F9\n0.1 key H\n0.1 key H\n1 key Space\n1 write\n1.5 picture gathers\n5 picture still\n");
    struct picture then_gathers = open_picture("gathers"), then_still = open_picture("still");
    if (apart(&still, &then_still, ALL) > 0.05) printf("%.3f levels apart at rest\n", apart(&still, &then_still, ALL));
    check(apart(&still, &then_still, ALL) <= 0.05, "at rest it is our own gathering that is seen, whoever cleaned before");
    check(apart(&then_gathers, &still, ALL) < apart(&gathers, &still, ALL) * 1.5, "and soon after the dance has stopped");
}

static void without_its_library(const wchar_t *data)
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
    sees_the_same(data, "hall", ALL, 1, 0, 2.2, "while the song goes on the hall looks as it does at rest, and is as sharp");
    sees_the_same(data, "hall", ALL, 1, 1, 3.1, "and so it does from a camera that moves: nothing trails behind");
    sees_the_same(data, "hall", ALL, 2, 0, 2.2, "with Quality it does too");
    sees_the_same(data, "hall", ALL, 2, 1, 3.1, "and from a camera that moves");
    rests_as_ours(data);
    without_its_library(data);
    when_the_card_is_full(data);
    when_it_is_full_and_the_window_grows(data);
    write_lines(data);
    for (int way = 1; way < WAYS; way++) sees_the_same(data, "lines", SCREEN, way, 1, 6.3, "thin lines stay whole while the camera moves");
    return finish();
}
