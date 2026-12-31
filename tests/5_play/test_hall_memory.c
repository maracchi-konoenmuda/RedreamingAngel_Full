/* test_hall_memory.c: has the graphics card run out of memory at each thing that the ray-traced stage asks it for, and looks whether the plain floor goes on.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that it was left out. What it asks for as every second thing, and what happens once it is shown: test_hall_memory_shown.c */
#include "hidden_viewer.h"
#include "made_up_hall.h"
#include "refusing_card.h"

static double holds(int nth)               /* MB of the card's memory */
{
    double mb = -1;
    const char *at = nth_shown("\nholds ", nth);
    if (at) sscanf(at, "\nholds %lf", &mb);
    check(mb > 0, "it is written down how much of the card's memory the viewer has");
    return mb;
}

/* What a refusal leaves behind: nothing, or it would grow from one to the next. And F8 brings the stage as if nothing had been. */
static void nothing_is_left(const wchar_t *data, int enough)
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
        say("%.6f memory %d\n%.6f key F8\n%.6f write\n%.6f times\n", at, i < 2 ? enough - 20 : enough - 2 - i % 6, at, at + 0.05, at + 0.05);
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
    nothing_is_left(data, until_it_is_there("hall-memory", data, 0));
    return finish();
}
