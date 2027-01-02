/* test_chests.c: has the viewer work out how a made-up dancer's chest gives way to an arm that lies on it, and looks in which outfit, how deep and for how long it does, and how it comes.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. How the points of a chest are laid is looked at in test_dent.c, and how it is worked out in test_soft_chest.c */
#include "seen_dance.h"
#include "made_up_driving.h"
#include "made_up_further.h"

/* ---- How far before her hips her chest ends, at the height of the arm. She stands with her side to the audience ---- */

static const double SEEN_TO = 0.005;                         /* m; a pixel is 2.7 mm wide there */
#define LARGE " size 3840 2160\n"                               /* while pictures are saved; in between they are small, to leave the computer to the other tests */
#define SMALL " size 640 360\n"
enum { MOST_SEEN = 8 };
struct seen { double front[MOST_SEEN]; };                    /* m, in each picture */
static struct seen look(const char *name, const wchar_t *data, const char *script, int count)    /* its pictures are called 0, 1 and so on, and each is followed by a write */
{
    struct seen s = { 0 };
    show(name, data, script);
    const struct seen_camera c = camera_written(0);
    for (int i = 0; i < count; i++) {
        char picture[8];
        sprintf_s(picture, sizeof picture, "%d", i);
        struct picture p = open_picture(picture);
        const struct moment m = moment_written(i);
        const double *hips = m.her[ELDREDA].hips;
        double x = 0.3;
        while (x > -0.3 && color_at(&p, &c, hips[0] - x, hips[1] + ON_SPINE[SPINE].at[1] + ARM_UP, hips[2]) == NONE) x -= 0.0005;
        s.front[i] = x;
        free(p.pixels);
    }
    return s;
}
static int goes_in(const struct seen *with, const struct seen *without, int i, double by)
{
    const double is = without->front[i] - with->front[i];
    if (!near_to(is, by, SEEN_TO)) printf("picture %d: %.4f m in, and not %.4f\n", i, is, by);
    return near_to(is, by, SEEN_TO);
}

/* The dance's text, with a further outfit; and with the line by which her chest gives way, or without it. */
static void her_chest_gives(const wchar_t *data, int gives)
{
    static wchar_t path[MAX_PATH];
    char text[4096], with[4096];
    FILE *file = _wfopen(text_with_further(data, 0), L"rb");
    text[file ? fread(text, 1, sizeof text - 1, file) : 0] = 0;
    if (file) fclose(file);
    const char *at = strstr(text, "further-outfit");
    if (!at) { printf("the made-up text has no further outfit\n"); exit(1); }
    sprintf_s(with, sizeof with, "%.*s%s%s", (int)(at - text), text, gives ? "chest-gives 0.05\n" : "", at);
    write_file(data, L"chests.txt", with, strlen(with));
    swprintf_s(path, MAX_PATH, L"%s\\chests.txt", data);
    dance_file = path;
}
static double said_to_give(int nth)                          /* of 1; -1 if it is not written down so many times */
{
    double gives = -1;
    const char *said = nth_shown("chest Eldreda gives ", nth);
    if (said) sscanf(said, "chest Eldreda gives %lf", &gives);
    return gives;
}

/* ---- What is looked at ---- */

static void in_each_outfit(const wchar_t *data)
{
    enum { WORN = 3, SEEN };                                 /* the first picture is taken before the arm lies on her */
    static const char DANCES[] = "0" SMALL "0 key F6\n0.7" LARGE "0.7 picture 0\n0.7 write\n0.7" SMALL "1.5" LARGE "1.5 picture 1\n1.5 write\n1.5 key F2\n1.5 picture 2\n1.5 write\n1.5 chests\n1.5 key F2\n1.5 picture 3\n1.5 write\n";
    static const char *const SAYS[WORN] = { "her chest gives way in her default outfit, as deep as the arm lies in it", "in Moonlit", "and in her further outfit" }, *const PICTURES[SEEN] = { "0", "1", "2", "3" };
    her_chest_gives(data, 0);
    const struct seen without = look("chests-without", data, DANCES, SEEN);
    int as_built = 0;
    for (int i = 0; i < SEEN; i++) {
        const int is = near_to(without.front[i], chest_front(), SEEN_TO);
        if (!is) printf("picture %d: her chest ends %.4f m before her, and not %.4f\n", i, without.front[i], chest_front());
        as_built += is;
    }
    check(as_built == SEEN, "without the line chest-gives it does not give way in any outfit, though the arm lies in it");
    check(!strstr(shown, "chest Eldreda"), "and nothing is said of it");

    her_chest_gives(data, 1);
    const struct seen with = look("chests-with", data, DANCES, SEEN);
    for (int i = 0; i < WORN; i++) check(goes_in(&with, &without, 1 + i, PRESSES), SAYS[i]);
    check(goes_in(&with, &without, 0, 0), "but not while the arm is held off her");
    check(said_to_give(0) == 1 && !strstr(shown, "chest Lindverne"), "a hidden run waits until it is there in whole, and nobody else's gives way");

    struct picture first[SEEN];
    for (int i = 0; i < SEEN; i++) first[i] = open_picture(PICTURES[i]);
    show("chests-again", data, DANCES);
    int same = 0;
    for (int i = 0; i < SEEN; i++) {
        struct picture again = open_picture(PICTURES[i]);
        same += same_picture(&first[i], &again);
        free(first[i].pixels), free(again.pixels);
    }
    check(same == SEEN, "and a second run shows the same pictures, to the last pixel");
}

/* The dance ends while the arm presses. */
static void as_the_dance_ends(const wchar_t *data)
{
    static const char ENDS[] = "0" SMALL "0 key F6\n4.4" LARGE "4.4 picture 0\n4.4 write\n4.4 chests\n4.575 picture 1\n4.575 write\n4.575 chests\n4.675 picture 2\n4.675 write\n4.675 chests\n"
                                     "4.775 picture 3\n4.775 write\n4.775 chests\n4.9 picture 4\n4.9 write\n4.9 chests\n";
    static const double UNTIL = 0.35, AFTER[] = { 0, 0.075, 0.175, 0.275, 0.4 };    /* s; so long she takes to come to stand; the pictures after the end of the dance, at 4.5 s */
    her_chest_gives(data, 0);
    const struct seen without = look("chests-end-without", data, ENDS, _countof(AFTER));
    her_chest_gives(data, 1);
    const struct seen with = look("chests-end", data, ENDS, _countof(AFTER));
    for (int i = 0; i < _countof(AFTER); i++) {
        const double done = fmin(AFTER[i] / UNTIL, 1), left = 1 - done * done * (3 - 2 * done), gives = said_to_give(i);
        if (!near_to(gives, left, 0.06)) printf("%.3f s after the end it gives %.3f, and not %.3f\n", AFTER[i], gives, left);
        check(near_to(gives, left, 0.06), "as the dance ends her chest comes back as softly as she comes to stand");
    }
    /* She turns to the audience meanwhile, so in between it is seen aslant. */
    const double now = without.front[0] - with.front[0], soon = without.front[1] - with.front[1], later = without.front[2] - with.front[2];
    if (!(now > soon && soon > later && later > 0)) printf("%.4f, %.4f and %.4f m in\n", now, soon, later);
    check(goes_in(&with, &without, 0, PRESSES) && now > soon && soon > later && later > 0 && goes_in(&with, &without, _countof(AFTER) - 1, 0), "and so it is seen");
}
/* She is driven out of a dance that is stopped, the way she faces. */
static void as_she_is_driven_away(const wchar_t *data)
{
    static const char DRIVEN[] = "0" SMALL "0 key F6\n2" LARGE "2 key Space\n2 key 1\n2 picture 0\n2 write\n2 press D\n2.0333 picture 1\n2.0333 write\n2.1667 picture 2\n2.1667 write\n2.6 picture 3\n2.6 write\n";
    her_chest_gives(data, 0);
    const struct seen without = look("chests-driven-without", data, DRIVEN, 4);
    her_chest_gives(data, 1);
    const struct seen with = look("chests-driven", data, DRIVEN, 4);
    const struct moment last = moment_written(3);
    check(!strcmp(last.her[ELDREDA].does, "runs"), "the test itself: she runs");
    check(goes_in(&with, &without, 0, PRESSES), "while the dance is stopped her chest stays as it is");
    const double soon = without.front[1] - with.front[1], later = without.front[2] - with.front[2];
    const int softly = soon > 0.7 * PRESSES && later > 0.1 * PRESSES && later < soon - 0.2 * PRESSES;
    if (!softly) printf("%.4f and %.4f m in\n", soon, later);
    check(softly, "as she sets out it comes back softly");
    check(goes_in(&with, &without, 3, 0), "until nothing of it is left");
}

/* In a run that keeps real time the picture does not wait, as for whoever looks at the window. The song stands still in the dance meanwhile: it is gone to
 * frame by frame before the first picture, as a real song would be over before a busy computer has drawn some. */
static void comes_beside_the_picture(const wchar_t *data)
{
    enum { SAID = 170, TO_FRAME = 90 };                      /* times, a tenth of a second apart: a busy computer takes some seconds to work it out; and where the song stands, a second after her dance began */
    static const double AT_ONCE = 0.45;                      /* of 1, in a tenth of a second; it takes 0.4 s, and goes fastest in the middle */
    static char script[1 << 13];
    int used = sprintf_s(script, sizeof script, "0" SMALL "0 card real\n0 key F6\n0 key Space\n");
    for (int i = 0; i < TO_FRAME; i++) used += sprintf_s(script + used, sizeof script - used, "0 key .\n");
    for (int i = 0; i < SAID; i++) used += sprintf_s(script + used, sizeof script - used, "%.1f chests\n", 0.1 * i);
    sprintf_s(script + used, sizeof script - used, "%.1f" LARGE "%.1f picture 0\n%.1f write\n", 0.1 * SAID, 0.1 * SAID, 0.1 * SAID);
    her_chest_gives(data, 1);
    const struct seen beside = look("chests-beside", data, script, 1);
    double before = 0, most = 0;
    int between = 0, back = 0;
    for (int i = 0; i < SAID; i++) {
        const double gives = said_to_give(i);
        most = fmax(most, gives - before), back += gives < before, between += gives > 0.05 && gives < 0.95;
        before = gives;
    }
    const int softly = most > 0 && most < AT_ONCE && between >= 2 && !back;
    if (!softly) printf("at most %.3f more at once, %d times in between, %d times less\n", most, between, back);
    check(softly, "once it is worked out her chest begins to give way softly, without a leap");
    if (!near_to(beside.front[0], chest_front() - PRESSES, SEEN_TO)) printf("it ends %.4f m before her at last\n", beside.front[0]);
    check(before == 1 && near_to(beside.front[0], chest_front() - PRESSES, SEEN_TO), "until it is as deep as the arm lies in it");
}

/* ---- In dances that take long to be worked out. Nothing moves in them, so their files are small ---- */

static int done_as_number(int nth)                           /* 0 if it is not there yet */
{
    int number = 0;
    const char *said = nth_shown("chest Eldreda gives ", nth);
    if (said) sscanf(said, "chest Eldreda gives %*f done as number %d", &number);
    return number;
}
static void with_a_dance_of(const wchar_t *data, uint32_t frames)
{
    still_for = frames;
    write_legged(data, ELDREDA, 1);
    her_chest_gives(data, 1);
}
/* She has three outfits. The thread may already be at the first as the keys are pressed. */
static void what_she_wears_comes_first(const wchar_t *data)
{
    with_a_dance_of(data, 20000);
    show("chests-changed", data, "0" SMALL "0 key F6\n0 key F2\n0 key F2\n0 chests\n");
    const int number = done_as_number(0);
    if (number != 1 && number != 2) printf("it was done as number %d\n", number);
    check(number == 1 || number == 2, "the outfit that she has changed into is worked out before the one that she passed over");
}
/* More frames than any computer has memory for. */
static void without_memory(const wchar_t *data)
{
    with_a_dance_of(data, 2000000000);
    show("chests-no-memory", data, "0" SMALL "0 key F6\n1" LARGE "1 picture 0\n1 write\n1 chests\n");
    const struct seen_camera c = camera_written(0);
    const struct moment m = moment_written(0);
    struct picture p = open_picture("0");
    const double *hips = m.her[ELDREDA].hips;
    const enum color before = color_at(&p, &c, hips[0] - chest_front() + PRESSES / 2, hips[1] + ON_SPINE[SPINE].at[1] + ARM_UP, hips[2]);
    check(strstr(shown, "no memory for how a chest gives way: ") && said_to_give(0) == 0, "if there is no memory for it the viewer says so");
    check(before != NONE, "and goes on, and draws her as without");
    free(p.pixels);
}

/* The viewer is left while it is still being worked out. */
static void left_early(const wchar_t *data)
{
    static const DWORD SOON = 30000;                         /* ms; far more than the viewer takes to start on a busy computer, and far less than a run that hangs */
    /* The card is at it from 0.3 s to more than 30 s; 5 s lie well between, also on a busy computer. */
    with_a_dance_of(data, 400000);
    const DWORD began = GetTickCount();
    show("chests-left", data, "0" SMALL "0 card real\n5 chests\n");
    check(said_to_give(0) == 0, "the test itself: it is not there yet");
    check(strstr(shown, "left while a chest was still being worked out") != NULL, "and what it still looks at is left alone, as the program ends without it");
    check(GetTickCount() - began < SOON, "who leaves the viewer meanwhile does not wait for it");
}

int main(void)
{
    const wchar_t *data = made_up_data("chests");
    soft = 1;
    write_legged(data, ELDREDA, 1);
    write_further(data);
    in_each_outfit(data);
    as_the_dance_ends(data);
    as_she_is_driven_away(data);
    comes_beside_the_picture(data);
    what_she_wears_comes_first(data);
    left_early(data);
    without_memory(data);
    return finish();
}
