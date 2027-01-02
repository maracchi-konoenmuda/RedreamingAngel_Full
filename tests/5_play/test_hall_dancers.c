/* test_hall_dancers.c: puts the made-up three on the ray-traced stage and compares each picture with that of the plain floor: whatever they wear and whatever moves them, they are at the same place in both.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that the pictures were left out. How they look there is looked at in test_hall_look.c */
#include "seen_dance.h"
#include "made_up_hall.h"
#include "made_up_chest.h"
#include "made_up_driving.h"
#include "made_up_further.h"

#define SIZE "0 size 960 540\n0 key H\n"

/* ---- Comparing the two stages: the made-up three are the only things of pure colors on either ---- */

/* The hall's haze lies over them there, and they are brighter: what is dark on the plain floor is a little lighter, and where one color goes over into another it does so a little further on. */
enum strictness { SURELY, ROUGHLY };
static const struct { int dark, bright; } LEVELS[] = { { 75, 180 }, { 125, 150 } };
static enum color color_of(const unsigned char *at, enum strictness how)
{
    const int darker_than = LEVELS[how].dark, brighter_than = LEVELS[how].bright;
    int blue = at[0] > brighter_than, green = at[1] > brighter_than, red = at[2] > brighter_than, dark = (at[0] < darker_than) + (at[1] < darker_than) + (at[2] < darker_than);
    if (dark + blue + green + red != 3) return NONE;
    return red && !green && !blue ? RED : !red && green && blue ? CYAN : !red && green && !blue ? GREEN : red && green && !blue ? YELLOW : NONE;
}
/* Its color, if all round it is of the same: at an edge the two stages may differ by a pixel. */
static enum color well_inside(const struct picture *p, int x, int y)
{
    const enum color c = color_of(pixel(p, x, y), SURELY);
    for (int dy = -2; dy <= 2; dy++) for (int dx = -2; dx <= 2; dx++) if (color_of(pixel(p, x + dx, y + dy), SURELY) != c) return NONE;
    return c;
}
/* A picture that moves is grainy there: a light stick makes single specks in the haze before them. One pixel in so many may be such a speck. */
enum { A_SPECK_IN = 1000 };
/* says: what it is called if it is told how they differ; NULL: it is not. */
static int compared(const struct picture *on_floor, const struct picture *in_hall, const char *says, int at_least)
{
    const struct picture a = *on_floor, b = *in_hall;
    int count = 0, off = 0, too_many = 0;
    for (int y = 2; y < a.height - 2; y++) for (int x = 2; x < a.width - 2; x++) {
        const enum color one = well_inside(&a, x, y), other = well_inside(&b, x, y);
        count += one != NONE;
        off += one != NONE && color_of(pixel(&b, x, y), ROUGHLY) != one;
        too_many += other != NONE && color_of(pixel(&a, x, y), ROUGHLY) != other;
    }
    const int same = count >= at_least && off <= count / A_SPECK_IN && too_many <= count / A_SPECK_IN;
    if (says && !same) printf("%s: %d pixels of them, %d not so on the ray-traced stage, and %d only there\n", says, count, off, too_many);
    return same;
}
static int same_dancers(const char *on_floor, const char *in_hall, int at_least)
{
    struct picture a = open_picture(on_floor), b = open_picture(in_hall);
    const int same = compared(&a, &b, in_hall, at_least);
    free(a.pixels); free(b.pixels);
    return same;
}
/* At a moment: a picture of the plain floor, called as said, and one of the ray-traced stage, with -hall behind it. */
static const char *both(const char *moment, const char *name)
{
    static char lines[8][256];
    static int turn;
    char *to = lines[turn++ % 8];
    sprintf_s(to, 256, "%s picture %s\n%s key F8\n%s picture %s-hall\n%s key F8\n", moment, name, moment, moment, name, moment);
    return to;
}

/* ---- The dance ---- */

static void in_their_dance(const wchar_t *data)
{
    static char script[4096];
    sprintf_s(script, sizeof script, SIZE "%s0 key F6\n%s%s3 drag left 200 40\n%s", both("0", "stand"), both("1.5", "early"), both("3", "late"), both("3", "turned"));
    show("hall-dance", data, script);
    check(same_dancers("stand", "stand-hall", 5000), "all three stand on the ray-traced stage where they do on the plain floor");
    check(same_dancers("early", "early-hall", 5000), "and dance there");
    check(same_dancers("late", "late-hall", 5000), "with their hair, skirts and faces as they go");
    check(same_dancers("turned", "turned-hall", 5000), "seen from another side too");
}

/* ---- What they wear ---- */

/* Each picture of a run called so against that of the same name in another run. */
static int same_in_both_runs(const char *one, const char *other, const char *const *names, int count, int at_least)
{
    int same = 0;
    for (int i = 0; i < count; i++) {
        swprintf_s(place, MAX_PATH, L"build\\tests\\%hs", one);
        struct picture a = open_picture(names[i]);
        swprintf_s(place, MAX_PATH, L"build\\tests\\%hs", other);
        struct picture b = open_picture(names[i]);
        same += compared(&a, &b, names[i], at_least);
        free(a.pixels); free(b.pixels);
    }
    return same == count;
}

/* Eldreda has a further outfit too. The keys are pressed while the stage is seen. */
static void what_they_wear(const wchar_t *data)
{
    static const char KEYS[] = "1.5 picture default\n1.5 key V\n1.5 picture moonlit\n1.5 key F2\n1.5 picture further\n1.5 key F3\n1.5 picture without-lindverne\n1.5 key F4\n1.5 picture without-dracaene\n"
                               "1.5 key V\n3 picture late-moonlit\n3 key F2\n3 picture late-further\n3 key V\n3 key V\n3 picture late-default\n";
    static const char *const NAMES[] = { "default", "moonlit", "further", "without-lindverne", "without-dracaene", "late-moonlit", "late-further", "late-default" };
    static char script[2048];
    write_further(data);
    dance_file = text_with_further(data, 0);
    sprintf_s(script, sizeof script, SIZE "0 key F6\n%s", KEYS);
    show("hall-worn-floor", data, script);
    sprintf_s(script, sizeof script, SIZE "0 key F8\n0 key F6\n%s", KEYS);
    show("hall-worn", data, script);
    struct picture a = open_picture("default"), b = open_picture("moonlit"), c = open_picture("further");
    check(!compared(&a, &b, NULL, 1) && !compared(&b, &c, NULL, 1), "V and F2 change what they wear on the ray-traced stage");
    free(a.pixels); free(b.pixels); free(c.pixels);
    check(same_in_both_runs("hall-worn-floor", "hall-worn", NAMES, _countof(NAMES), 5000), "in every outfit they look there as on the plain floor, by V and by F2 to F4");
    dance_file = NULL;
}

static void takes_off(const wchar_t *data)
{
    static const char AFTER[] = "dance " IN_HER_FOLDER "Eldreda.dance\n";
    static char text[4096], script[1024];
    static wchar_t path[MAX_PATH];
    const char *cut = strstr(DANCE_TEXT, AFTER) + sizeof AFTER - 1;
    sprintf_s(text, sizeof text, "%.*stakes-off Ha*\n%s", (int)(cut - DANCE_TEXT), DANCE_TEXT, cut);
    write_file(data, L"takes-off.txt", text, strlen(text));
    sprintf_s(script, sizeof script, SIZE "0 key F6\n%s", both("1.5", "off"));
    show("hall-all-on", data, script);
    struct picture on = open_picture("off-hall");
    swprintf_s(path, MAX_PATH, L"%s\\takes-off.txt", data);
    dance_file = path;
    show("hall-off", data, script);
    struct picture off = open_picture("off-hall");
    check(same_dancers("off", "off-hall", 5000) && !compared(&on, &off, NULL, 1), "what the dance's text takes off a dancer is off there too");
    dance_file = NULL;
    free(on.pixels); free(off.pixels);
}

/* ---- What else moves them ---- */

static void driven(const wchar_t *data)
{
    static char script[4096];
    swinging = 1;
    write_legged(data, ELDREDA, 0);
    sprintf_s(script, sizeof script, SIZE "0 key 1\n0 press S\n%s1.2 swing\n%s2 release S\n2 press D\n%s2.7 swing\n2.7 write\n4 release D\n%s", both("1.2", "starts"), both("1.5", "runs"), both("2.7", "turns"), both("4.5", "stops"));
    show("hall-driven", data, script);
    check(strstr(shown, "swing Eldreda ") && strstr(shown, "\nEldreda runs "), "the test itself: she runs, and something swings on her");
    check(same_dancers("starts", "starts-hall", 3000) && same_dancers("runs", "runs-hall", 3000) && same_dancers("turns", "turns-hall", 3000) && same_dancers("stops", "stops-hall", 3000),
          "driven, she goes the same way on both stages, and what swings on her swings alike");
    swinging = 0;
    write_character(data, ELDREDA, 1, NO_FAULT);
}

/* The dance's text with the line by which her chest gives way, or without it. */
static const wchar_t *chest_gives(const wchar_t *data, int gives)
{
    static const char AFTER[] = "dance " IN_HER_FOLDER "Eldreda.dance\n";
    static wchar_t path[MAX_PATH];
    static char text[4096];
    const char *cut = strstr(DANCE_TEXT, AFTER) + sizeof AFTER - 1;
    sprintf_s(text, sizeof text, "%.*s%s%s", (int)(cut - DANCE_TEXT), DANCE_TEXT, gives ? "chest-gives 0.05\n" : "", cut);
    write_file(data, L"chest.txt", text, strlen(text));
    swprintf_s(path, MAX_PATH, L"%s\\chest.txt", data);
    return path;
}
static void with_an_arm_on_her_chest(const wchar_t *data)
{
    static char script[1024];
    soft = 1;
    write_legged(data, ELDREDA, 1);
    dance_file = chest_gives(data, 0);
    sprintf_s(script, sizeof script, "0 size 1920 1080\n0 key H\n0 key F6\n0 lens 0 1.4 5 0 1.4 0 20 0\n%s", both("1.5", "pressed"));    /* without her feet: their soles go a little into the floor, which hides them on this stage alone */
    show("hall-chest-stiff", data, script);
    struct picture stiff = open_picture("pressed-hall");
    dance_file = chest_gives(data, 1);
    show("hall-chest", data, script);
    struct picture gives = open_picture("pressed-hall");
    check(same_dancers("pressed", "pressed-hall", 5000) && !compared(&stiff, &gives, NULL, 1), "her chest gives way to her arm there as on the plain floor");
    free(stiff.pixels); free(gives.pixels);
    dance_file = NULL;
    soft = 0;
    write_character(data, ELDREDA, 1, NO_FAULT);
}

/* ---- In the hall's light ---- */

/* She stands under the hall's only spotlight, or away from it. */
static double light_below(const wchar_t *data, const char *name, double beside)
{
    static char text[4096];
    static wchar_t path[MAX_PATH];
    static const char MARK[] = "mark 1 -0.85\n";
    const char *cut = strstr(DANCE_TEXT, MARK);
    sprintf_s(text, sizeof text, "%.*smark %.3f %.3f\n%s", (int)(cut - DANCE_TEXT), DANCE_TEXT, SPOT_AT[0] + beside, SPOT_AT[2], cut + strlen(MARK));
    write_file(data, L"under-the-spot.txt", text, strlen(text));
    swprintf_s(path, MAX_PATH, L"%s\\under-the-spot.txt", data);
    dance_file = path;
    show(name, data, SIZE "0 key F8\n0 lens 14 1.5 6 14 0.5 0 30 0\n0.5 picture below\n0.5 write\n");
    dance_file = NULL;
    struct picture p = open_picture("below");
    const struct seen_camera c = camera_written(0);
    double x, y, sum = 0;
    project(&p, &c, (double[]){ SPOT_AT[0], 0, SPOT_AT[2] }, &x, &y);
    for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) sum += pixel(&p, (int)x + dx, (int)y + dy)[1] / 9.0;
    free(p.pixels);
    return sum;
}
static void throws_a_shadow(const wchar_t *data)
{
    const double in_it = light_below(data, "hall-shadow", 0), beside = light_below(data, "hall-no-shadow", 2);
    if (in_it > beside - 40) printf("%.0f under her, and %.0f without her\n", in_it, beside);
    check(in_it < beside - 40, "she throws a shadow on the hall's floor");
}

/* ---- More than it holds ---- */

static void a_fourth(const wchar_t *data)
{
    static char text[4096];
    static wchar_t path[MAX_PATH];
    sprintf_s(text, sizeof text, "%sdancer Fourth\nmark 2 0\n" HER_FILE_LINES("Dracaene"), DANCE_TEXT);
    write_file(data, L"four.txt", text, strlen(text));
    swprintf_s(path, MAX_PATH, L"%s\\four.txt", data);
    dance_file = path;
    show("hall-four", data, SIZE "0 key F6\n1.5 picture before\n1.5 key F8\n1.5 write\n8 write\n8 key F6\n9.5 picture after\n9.5 key F8\n9.5 write\n");
    dance_file = NULL;
    check(strstr(shown, "\nno ray-traced stage: It holds 3 dancers, and this dance has 4.") != NULL, "with a fourth dancer F8 says why the ray-traced stage cannot be shown");
    check(strstr(shown, "\nview plain floor\n") && !strstr(shown, "view ray-traced stage"), "and the plain floor goes on");
    struct picture before = open_picture("before"), after = open_picture("after");
    check(compared(&before, &after, "four", 5000), "with all four of them");
    free(before.pixels); free(after.pixels);
}

int main(void)
{
    const wchar_t *data = made_up_data("hall-dancers");
    write_hall(data);
    for (int who = 0; who < THREE; who++) write_character(data, who, 1, NO_FAULT);
    show("hall-dancers-able", data, "0 key F8\n0 write\n");
    if (strstr(shown, "cannot trace rays")) {
        printf("Left out: no graphics card here traces rays, so there is no picture of the hall to look at.\n");
        return finish();
    }
    in_their_dance(data);
    what_they_wear(data);
    takes_off(data);
    driven(data);
    with_an_arm_on_her_chest(data);
    throws_a_shadow(data);
    a_fourth(data);
    return finish();
}
