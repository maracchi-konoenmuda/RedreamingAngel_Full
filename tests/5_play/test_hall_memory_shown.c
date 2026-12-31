/* test_hall_memory_shown.c: has the graphics card run out of memory while the ray-traced stage is shown and the window grows, and looks whether the plain floor goes on; and does for every second thing that the stage asks for what test_hall_memory.c does for the others.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that it was left out */
#include "hidden_viewer.h"
#include "made_up_hall.h"
#include "refusing_card.h"

/* The stage is shown, and then the window grows, or CUDA has its turn, while the card is full. */
static void while_it_is_shown(const wchar_t *data)
{
    enum { TIMES = 30 };                   /* more than all pictures of the two stages that go by the window's size, and CUDA's turns */
    show("hall-memory-floor", data, "0 size 960 540\n0 key H\n0 picture floor\n");
    struct picture floor = open_picture("floor");
    used = 0;
    say("0 key H\n");
    for (int i = 0; i < TIMES; i++) {
        const double at = 10 * i;          /* s; what was said before is gone by then */
        say("%.6f size 480 270\n%.6f memory all\n%.6f key F8\n%.6f write\n%.6f size 960 540\n%.6f memory %d\n%.6f picture grown-%d\n%.6f memory 0\n%.6f write\n", at, at, at, at + 0.1, at + 0.1, at + 0.1, i, at + 0.1, i, at + 0.1, at + 0.2);
    }
    show("hall-memory-grown", data, script);
    int before = 1, after = 1, same = 0;
    for (int i = 0; i < TIMES; i++) {
        before = before && is_hall(2 * i);
        after = after && says_it_is_full(2 * i + 1);
        char name[32];
        sprintf_s(name, sizeof name, "grown-%d", i);
        struct picture grown = open_picture(name);
        same += same_picture(&grown, &floor);
        free(grown.pixels);
    }
    /* The window's own pictures come first, and for them the stage has to make way; nothing is asked of itself then. */
    const char *first = nth_shown("\nno ray-traced stage: ", 0);
    check(first && strstr(first, "in a window of this size") && strstr(first, "in a window of this size") < strchr(first + 1, '\n'), "a stage makes way for the pictures that the window itself needs");
    printf("%d of %d windows that grew showed the plain floor at once\n", same, TIMES);
    check(before && after, "if the card is full while the stage is shown, the plain floor goes on and it is said why, and F8 brings the stage back each time");
    check(same > 20 && same < TIMES, "the very picture that it was refused in is one of the plain floor, whole and right; and with enough memory the stage stays");
}

int main(void)
{
    const wchar_t *data = made_up_data("hall-memory-shown");
    write_hall(data);
    if (no_rays("hall-memory-shown-able", data)) {
        printf("Left out: no graphics card here traces rays.\n");
        return finish();
    }
    until_it_is_there("hall-memory-odd", data, 1);
    while_it_is_shown(data);
    return finish();
}
