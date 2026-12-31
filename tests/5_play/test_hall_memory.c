/* test_hall_memory.c: has the graphics card run out of memory at each thing that the ray-traced stage asks it for, and looks whether the plain floor goes on.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that it was left out. While the stage is shown already: test_hall_memory_shown.c */
#include "hidden_viewer.h"
#include "made_up_hall.h"
#include "refusing_card.h"

#define SMALL "0 size 480 270\n0 key H\n"
enum { MOST_THINGS = 200 };                /* more than the made-up stage asks for until its first picture is there */
static double picture_at(int nth) { return nth / 60.0; }    /* s; the made-up clock's */

/* F8 with a card that gives nothing, then one thing, then two, and so on until the stage is there. In several runs: a single one takes too long on a busy computer. */
static int until_it_is_there(const wchar_t *data)
{
    enum { IN_A_RUN = 25 };
    int needs = 0, there = 1;
    for (int run = 0; needs == run * IN_A_RUN && needs < MOST_THINGS; run++) {
        used = 0;
        say(SMALL);
        for (int i = 0; i < IN_A_RUN; i++) say("%.6f memory %d\n%.6f key F8\n%.6f write\n%.6f key F8\n", picture_at(2 * i), needs + i, picture_at(2 * i), picture_at(2 * i + 1), picture_at(2 * i + 1));
        show("hall-memory", data, script);
        int full = 0;
        while (full < IN_A_RUN && says_it_is_full(full)) full++;
        for (int i = full; i < IN_A_RUN; i++) there = there && is_hall(i);
        needs += full;
    }
    printf("the stage asks the card for %d things until its first picture is there\n", needs);
    check(needs > 40 && needs < MOST_THINGS && there, "whatever the card refuses, F8 says that its memory is full and the plain floor goes on; and with enough the stage is shown");
    return needs;
}

static double holds(int nth)               /* MB of the card's memory */
{
    double mb = -1;
    const char *at = nth_shown("\nholds ", nth);
    if (at) sscanf(at, "\nholds %lf", &mb);
    check(mb > 0, "it is written down how much of the card's memory the viewer has");
    return mb;
}

/* What a refusal leaves behind: nothing, or it would grow from one to the next. And F8 brings the stage as if nothing had been. */
static void nothing_is_left(const wchar_t *data, int needs)
{
    enum { TIMES = 12 };
    used = 0;
    say("0 size 1280 720\n0 key H\n0 key F8\n0 picture never-refused\n0.5 key F8\n0.5 picture floor\n");
    show("hall-memory-kept", data, script);
    struct picture never = open_picture("never-refused");
    used = 0;
    say("0 size 1280 720\n0 key H\n");
    for (int i = 0; i < TIMES; i++) {
        const double at = i / 10.0;
        /* The first two before the pictures of the window's size are asked for, the others among these, which are the largest things. What the driver keeps for itself once rays were sorted, some 165 MB
         * whatever the size, is there after the first already. */
        say("%.6f memory %d\n%.6f key F8\n%.6f write\n%.6f times\n", at, i < 2 ? needs - 20 : needs - 1 - i % 6, at, at + 0.05, at + 0.05);
    }
    say("10 memory all\n10 key F8\n10 picture at-last\n10 write\n");
    show("hall-memory-kept", data, script);
    int full = 0;
    for (int i = 0; i < TIMES; i++) full += says_it_is_full(i);
    const double early = holds(1), late = holds(TIMES - 1);
    if (late - early > 4) printf("the viewer had %.1f MB of the card after 2 refusals, and %.1f after %d\n", early, late, TIMES);
    check(full == TIMES && late - early <= 4, "a stage that was refused gives back all that it had");
    struct picture at_last = open_picture("at-last");
    check(is_hall(TIMES) && same_picture(&never, &at_last), "and once the card has memory again, F8 shows the stage as if nothing had been");
}

int main(void)
{
    const wchar_t *data = made_up_data("hall-memory");
    write_hall(data);
    if (no_rays("hall-memory-able", data)) {
        printf("Left out: no graphics card here traces rays.\n");
        return finish();
    }
    const int needs = until_it_is_there(data);
    nothing_is_left(data, needs);
    return finish();
}
