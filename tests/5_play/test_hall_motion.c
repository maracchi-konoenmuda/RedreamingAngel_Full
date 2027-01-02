/* test_hall_motion.c: looks at pictures out of the running dance on the ray-traced stage: they are nearly as clean as the same moment held still, nothing trails behind what moves, and nothing is left of what was seen before a jump.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that the pictures were left out */
#include "hidden_viewer.h"
#include "made_up_hall.h"

#define BEGINS "0 size 480 270\n0 key H\n0 key F8\n"
#define THE_THREE "0 lens 0 1.2 5 0 0.9 0 42 0\n"
#define THE_FOUR "0 lens -5 2 -8 -13 2 -8 26 0\n"    /* of the crowd, from the stage */
static const double CLEAN_AFTER = 17.2;              /* s; as in test_hall.c: with 4096 samples for each pixel */

static const double EARLIER = 5 / 60.0;             /* s */

struct moment { struct picture earlier, running, still; };

/* The same moment as it is seen while the dance runs, a little after another, and held still until it is clean. */
static struct moment moment_of(const wchar_t *data, const char *name, const char *lens, double at)
{
    char script[512];
    sprintf_s(script, sizeof script, BEGINS "%s0 key F6\n%.4f picture earlier\n%.4f picture running\n%.4f key Space\n%.4f picture still\n", lens, at - EARLIER, at, at, at + CLEAN_AFTER);
    show(name, data, script);
    const struct moment m = { open_picture("earlier"), open_picture("running"), open_picture("still") };
    return m;
}
static void free_moment(struct moment *m) { free(m->earlier.pixels); free(m->running.pixels); free(m->still.pixels); }

static int light_apart(const unsigned char *a, const unsigned char *b) { return (abs(a[0] - b[0]) + abs(a[1] - b[1]) + abs(a[2] - b[2])) / 3; }

struct off { double all, specks, where_it_moved; int moved; };    /* levels, in the mean; specks: in a thousand, of pixels that are far off; where_it_moved: at so many pixels that looked otherwise a little earlier */
enum { FAR_OFF = 40 };                               /* levels */
static struct off off_by(const struct moment *m)
{
    struct off o = { 0 };
    const int count = m->still.width * m->still.height;
    for (int i = 0; i < count; i++) {
        const unsigned char *is = m->still.pixels + 3 * i;
        const int by = light_apart(m->running.pixels + 3 * i, is);
        o.all += (double)by / count;
        o.specks += (by > FAR_OFF) * 1000.0 / count;
        if (light_apart(m->earlier.pixels + 3 * i, is) > FAR_OFF) { o.moved++; o.where_it_moved += by; }
    }
    o.where_it_moved /= max(o.moved, 1);
    return o;
}

static struct moment held_against_itself(const wchar_t *data, const char *name, const char *lens, double at, struct off most, int moves, const char *clean, const char *no_trail)
{
    const struct moment m = moment_of(data, name, lens, at);
    const struct off o = off_by(&m);
    printf("%s: off by %.2f levels, %.2f in a thousand far off; by %.2f at the %d pixels where something moved\n", name, o.all, o.specks, o.where_it_moved, o.moved);
    check(o.moved > moves, "the test itself: something moves there");
    check(o.all < most.all && o.specks < most.specks, clean);
    check(o.where_it_moved < most.where_it_moved, no_trail);
    return m;
}

/* A picture that stands still for long is the mean of its own samples, whatever was seen before it. */
static void nothing_left_at_rest(const wchar_t *data, const struct moment *came_there)    /* of THE_THREE at 2 s */
{
    char script[512];
    sprintf_s(script, sizeof script, "0 size 480 270\n0 key H\n" THE_THREE "0 key F6\n2 key Space\n2 key F8\n%.4f picture still\n", 2 + CLEAN_AFTER);
    show("hall-only-there", data, script);
    struct picture only_there = open_picture("still");
    double apart = 0;
    const int count = only_there.width * only_there.height;
    for (int i = 0; i < count; i++) apart += (double)light_apart(came_there->still.pixels + 3 * i, only_there.pixels + 3 * i) / count;
    if (apart > 0.05) printf("%.3f levels apart\n", apart);
    check(apart <= 0.05, "a picture that stands still becomes the same, whatever was seen before");
    free(only_there.pixels);
}

/* What is pressed at 1.5 s, with the ray-traced stage seen since the beginning, against the same with F8 only then. Before the first picture there is nothing that could be left. */
static void begins_anew(const wchar_t *data, const char *name, const char *before, const char *pressed, const char *says)
{
    char script[512];
    sprintf_s(script, sizeof script, "0 size 480 270\n0 key H\n" THE_THREE "0 key F8\n0 key F6\n%s%s1.5 picture there\n1.5 write\n", before, pressed);
    show(name, data, script);
    struct picture there = open_picture("there");
    check(strstr(shown, "view ray-traced stage") != NULL, "the test itself: the ray-traced stage is seen");
    sprintf_s(script, sizeof script, "0 size 480 270\n0 key H\n" THE_THREE "0 key F6\n%s1.5 key F8\n1.5 picture there\n", pressed);
    show("hall-anew", data, script);
    struct picture fresh = open_picture("there");
    check(same_picture(&there, &fresh), says);
    free(there.pixels); free(fresh.pixels);
}

int main(void)
{
    const wchar_t *data = made_up_data("hall-motion");
    write_hall(data);
    for (int who = 0; who < THREE; who++) write_character(data, who, 1, NO_FAULT);
    show("hall-motion-able", data, "0 key F8\n0 write\n");
    if (strstr(shown, "cannot trace rays")) {
        printf("Left out: no graphics card here traces rays, so there is no picture of the hall to look at.\n");
        return finish();
    }
    show("hall-parts", data, "0 size 480 270\n0 key F8\n0 key F6\n0.2 times\n0.5 times\n");
    check(strstr(shown, "part dancers ") && strstr(shown, "part rays ") && strstr(shown, "part grain ") && strstr(shown, "part glow "), "the times say how long the card takes for each part");
    struct moment three = held_against_itself(data, "hall-running", THE_THREE, 2, (struct off){ 1.1, 0.4, 4 }, 500,
        "while they dance the picture is nearly as clean as when they stand still", "and nothing is left where a dancer has just been");
    struct moment four = held_against_itself(data, "hall-running-crowd", THE_FOUR, 1.25, (struct off){ 3, 0.6, 6 }, 100,
        "the crowd too is nearly as clean while it moves", "and nothing is left where a light stick has just been");
    nothing_left_at_rest(data, &three);
    free_moment(&three);
    free_moment(&four);
    begins_anew(data, "hall-jump", "", "1.5 key F7\n", "after a jump in the song nothing of the picture before is left");
    begins_anew(data, "hall-dressed", "", "1.5 key V\n", "nor after a change of outfit");
    begins_anew(data, "hall-back", "1.4 key F8\n1.5 key F8\n", "", "nor after F8 to the plain floor and back");
    begins_anew(data, "hall-sized", "", "1.5 size 640 300\n", "nor in a window of another size");
    begins_anew(data, "hall-cut", "", "1.5 lens 3 2 5 0 1 0 42 0\n", "nor when the camera is somewhere else at once");
    return finish();
}
