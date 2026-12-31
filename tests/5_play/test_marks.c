/* test_marks.c: looks whether the stage tells where everything is: its numbers, its lines and the back wall, and whether H hides them.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

static double light(const struct picture *p, int x, int y) { return x < 0 || y < 0 || x >= p->width || y >= p->height ? 0 : pixel(p, x, y)[1]; }

/* A line is there if it is lighter than what lies on both its sides. along: which way it runs in the picture. */
static int line_at(const struct picture *p, const struct seen_camera *c, double x, double y, double z, int level)
{
    double right, down, best = 0;
    project(p, c, (const double[3]){ x, y, z }, &right, &down);
    int i = (int)right, j = (int)down, beside = level ? 0 : 4, below = level ? 4 : 0;
    for (int off = -1; off <= 1; off++) best = max(best, light(p, i + (level ? 0 : off), j + (level ? off : 0)));
    return best > light(p, i - beside, j - below) + 4 && best > light(p, i + beside, j + below) + 4;
}

/* Where the program says that a number is, and how high its letters are, in pixels. */
struct number { int seen; double x, y, width, height; };
static struct number number_written(const char *words, int nth)
{
    char line[64];
    struct number n = { 0 };
    sprintf_s(line, sizeof line, "number %s at ", words);
    const char *at = nth_shown(line, nth);
    n.seen = at && sscanf(at + strlen(line), "%lf %lf size %lf %lf", &n.x, &n.y, &n.width, &n.height) == 4;
    return n;
}

static int written(const struct picture *p, struct number n)    /* light letters are there, and dark between them */
{
    int bright = 0, dark = 0;
    for (int y = (int)(n.y - n.height / 2); y < n.y + n.height / 2; y++)
        for (int x = (int)(n.x - n.width / 2); x < n.x + n.width / 2; x++) { bright += light(p, x, y) > 130; dark += light(p, x, y) < 90; }
    return n.seen && bright > n.width * n.height / 40 && dark > bright;
}

static void numbers(const wchar_t *data, const char *name, int width, int height)
{
    char script[256];
    sprintf_s(script, sizeof script, "0 size %d %d\n0 write\n0 numbers\n0 picture front\n0 drag left 0 40\n0 numbers\n", width, height);
    show(name, data, script);
    struct seen_camera c = camera_written(0);
    struct picture p = open_picture("front");
    static const struct { const char *words; double x, z; } SIDEWAYS[] = {    /* the audience sees +x at its left */
        { "left 2 m", 2, 0 }, { "left 1 m", 1, 0 }, { "0", 0, 0 }, { "right 1 m", -1, 0 }, { "right 2 m", -2, 0 },
    };
    double last = 0;
    for (int i = 0; i < _countof(SIDEWAYS); i++) {
        struct number n = number_written(SIDEWAYS[i].words, 0);
        double right, down;
        check(written(&p, n) && n.height >= 13, "every number sideways can be read from the front");
        check(n.x > last, "they go from the audience's left to its right");
        last = n.x;
        project(&p, &c, (const double[3]){ SIDEWAYS[i].x, 0, 2.35 }, &right, &down);
        check(fabs(n.x - right) < 2 && fabs(n.y - down) < 2, "and stand where they say, before the front edge");
        check(n.y + n.height / 2 < p.height - TIMELINE, "above the timeline");
    }
    check(number_written("left 3 m", 0).x < p.width * 0.15 && number_written("right 3 m", 0).x > p.width * 0.85, "left and right are told at the edges");
    static const char *const BACK[] = { "front 1 m", "back 1 m", "back 2 m" };
    last = p.height;
    for (int i = 0; i < _countof(BACK); i++)
        for (int side = 0; side < 2; side++) {
            struct number n = number_written(BACK[i], side);
            check(written(&p, n) && n.height >= 13, "every number towards front and back can be read from the front, on both sides");
            check(n.y < last - (side ? 0 : n.height), "the farther back the higher, and none lies on another");
            if (side) last = n.y;
        }
    check(number_written("back 3 m", 0).seen && number_written("back 3 m", 1).seen, "from a little higher up there is room for the one farthest back too");
}

/* The dance has the right half of the window then; written down is where the number is in the window. */
static void numbers_beside_the_video(const wchar_t *data)
{
    with_video = 1;
    show("marks-video", data, "0 size 1600 900\n0 write\n0 numbers\n0 picture beside\n");
    with_video = 0;
    struct seen_camera c = camera_written(0);
    struct picture p = open_picture("beside"), half = right_half(&p);
    static const struct { const char *words; double x; } ALL[] = { { "left 2 m", 2 }, { "left 1 m", 1 }, { "0", 0 }, { "right 1 m", -1 }, { "right 2 m", -2 } };
    for (int i = 0; i < _countof(ALL); i++) {
        struct number n = number_written(ALL[i].words, 0);
        double right, down;
        project(&half, &c, (const double[3]){ ALL[i].x, 0, 2.35 }, &right, &down);
        check(written(&p, n), "beside the video a number is where it is said to be");
        check(fabs(n.x - half.width - right) < 2 && fabs(n.y - down) < 2, "and stands at its place on the stage");
    }
    free(p.pixels);
    free(half.pixels);
}

/* Of the numbers written the last time. */
static int lie_on_each_other(void)
{
    static struct number all[64];
    int count = 0;
    for (const char *at = shown; (at = strstr(at, "number ")) != NULL && count < 64; at++) {
        const char *where = strstr(at, " at ");
        if (where && sscanf(where, " at %lf %lf size %lf %lf", &all[count].x, &all[count].y, &all[count].width, &all[count].height) == 4) count++;
    }
    int wrong = !count;
    for (int i = 0; i < count; i++)
        for (int j = 0; j < i; j++)
            wrong += fabs(all[i].x - all[j].x) < (all[i].width + all[j].width) / 2 && fabs(all[i].y - all[j].y) < (all[i].height + all[j].height) / 2;
    return wrong;
}

static int colored(const unsigned char *at) { return max(at[0], max(at[1], at[2])) > min(at[0], min(at[1], at[2])) + 60; }

/* Beside each other at the wall: a line of it, and one who is 2 m high from the floor to the top of her hair. */
static void heights(const wchar_t *data)
{
    static const char AT_WALL[] = "name Tall\nsong 1_source/song.wav\nvideo 1_source/rehearsal.mp4\ntempo 120\nbeats 4\nfirst-bar 0.5\n"
                                  "begins 0.5\nsection 1-1 open One\ndancer Eldreda\nmark 0.25 -3.5\n" HER_FILE_LINES("Eldreda");
    write_file(L"build\\tests\\marks-data", L"tall.txt", AT_WALL, sizeof AT_WALL - 1);
    dance_file = L"build\\tests\\marks-data\\tall.txt";
    show("marks-heights", data, "0 write\n0 picture tall\n0 wheel 2\n0 drag left 150 0\n0 write\n0 picture aside\n");
    dance_file = NULL;
    for (int i = 0; i < 2; i++) {
        struct seen_camera c = camera_written(i);
        struct picture p = open_picture(i ? "aside" : "tall");
        double right, down, line = 0, lightest = 0;
        project(&p, &c, (const double[3]){ 0.25, 2, -3.5 }, &right, &down);
        int top = 0;
        while (top < p.height && !colored(pixel(&p, (int)right, top))) top++;
        project(&p, &c, (const double[3]){ 0.36, 2, -3.5 }, &right, &down);
        for (int y = (int)down - 25; y < down + 25; y++) if (light(&p, (int)right, y) > lightest) { lightest = light(&p, (int)right, y); line = y; }
        check(fabs(top - line) <= 2, "the wall's line at 2 m is as high as one who is 2 m high");
    }
}

/* A pixel at her edge is hers only in part: there the floor's marks may show. */
static int wholly_hers(const struct picture *p, int x, int y)
{
    for (int i = 0; i < 9; i++) {
        int across = x + i % 3 - 1, down = y + i / 3 - 1;
        if (across >= 0 && down >= 0 && across < p->width && down < p->height && !colored(pixel(p, across, down))) return 0;
    }
    return 1;
}

/* What is colored are the dancers; every pixel that is wholly theirs has to be the same with markings and without, wherever the camera is. */
static void none_is_hidden(const wchar_t *data)
{
    static const char *const FROM[] = { "", "0 drag left 400 0\n", "0 drag left 720 0\n", "0 drag left 0 200\n", "0 drag left 0 -120\n", "0 drag left 720 -120\n" };
    for (int i = 0; i < _countof(FROM); i++) {
        char script[256];
        sprintf_s(script, sizeof script, "%s0 write\n0 picture with\n0 key H\n0 write\n0 picture without\n0 key H\n0 picture again\n", FROM[i]);
        show("marks-hidden", data, script);
        struct picture with = open_picture("with"), without = open_picture("without"), again = open_picture("again");
        int others = 0, hers = 0, marked = 0;
        for (int y = 0; y < with.height; y++)
            for (int x = 0; x < with.width; x++) {
                const unsigned char *a = pixel(&with, x, y), *b = pixel(&without, x, y);
                int in_corner = (x > with.width - 168 && y < 168) || y >= with.height - TIMELINE;
                if (colored(b)) { hers++; if (!in_corner && wholly_hers(&without, x, y)) others += memcmp(a, b, 3) != 0; }
                else if (memcmp(a, b, 3)) marked++;
            }
        check(hers > 1000 && !others, "no marking lies over a dancer, from any side, from above or from below");
        check(marked > 1000, "H hides what was there");
        check(same_picture(&with, &again), "H again brings all of it back");
        check(nth_shown("markings shown\n", 0) && nth_shown("markings hidden\n", 0), "and it is written down");
    }
}

static void hidden_timeline(const wchar_t *data)
{
    show("marks-mouse", data, "0 key H\n0 write\n0 mouse down 640 700\n0 mouse to 740 700\n0 mouse up 740 700\n0 write\n0 mouse to 200 685\n0 picture note\n");
    struct seen_camera before = camera_written(0), after = camera_written(1);
    check(fabs(before.eye[0] - after.eye[0]) > 0.5, "while the timeline is hidden, a drag over its place turns the camera");
    const char *first = nth_shown("\nsong ", 0), *second = nth_shown("\nsong ", 1);
    check(first && second && !strncmp(first, second, strcspn(first + 1, "\n") + 1), "and does not choose a moment");

    show("marks-list", data, "0 key F1\n0 picture list\n0 key H\n0 picture bare\n0 key F1\n0 write\n0 picture back\n");
    struct picture list = open_picture("list"), bare = open_picture("bare"), back = open_picture("back");
    check(!same_picture(&list, &bare) && !nth_shown("keys hidden", 0), "H hides the list of keys too");
    check(same_picture(&list, &back), "and F1 brings it back with all the others, for one who does not remember H");

    show("marks-faults", L"build\\tests\\no such folder", "0 key H\n0 picture bare\n");
    struct picture faults = open_picture("bare");
    int light_ones = 0;
    for (int y = 0; y < faults.height; y++) for (int x = 0; x < faults.width; x++) light_ones += light(&faults, x, y) > 170;
    check(!light_ones, "H hides what is said of the private files too");
}

int main(void)
{
    const wchar_t *data = made_up_data("marks");
    numbers(data, "marks-small", 1280, 720);
    numbers(data, "marks-large", 1920, 1080);
    numbers_beside_the_video(data);

    show("marks-lines", data, "0 write\n0 picture front\n0 drag left 0 200\n0 wheel -2\n0 write\n0 picture above\n");
    struct seen_camera front = camera_written(0), above = camera_written(1);
    struct picture p = open_picture("front"), q = open_picture("above");
    check(line_at(&q, &above, 0, 0, 0.8, 0) && line_at(&q, &above, 0, 0, -1.2, 0), "the center line runs from front to back");
    check(line_at(&q, &above, 1.2, 0, 2, 1) && line_at(&q, &above, -2.3, 0, 2, 1), "the front edge runs from left to right, 2 m before the center");
    int right = 0, wrong = 0;
    for (int half = 1; half <= 5; half++) right += line_at(&p, &front, 0.25, half / 2.0, -3.5, 1);
    for (int half = 1; half <= 4; half++) wrong += line_at(&p, &front, 0.25, half / 2.0 + 0.25, -3.5, 1);
    check(right == 5 && !wrong, "the back wall has a line every 0.5 m of height, and none between");
    right = wrong = 0;
    for (int half = -6; half <= 6; half++) right += line_at(&p, &front, half / 2.0, 1.25, -3.5, 0);
    for (int half = -6; half < 6; half++) wrong += line_at(&p, &front, half / 2.0 + 0.25, 1.25, -3.5, 0);
    check(right == 13 && !wrong, "and one every 0.5 m sideways");

    static const char *const FROM[] = { "0 numbers\n", "0 drag left 400 0\n0 numbers\n", "0 drag left 800 0\n0 numbers\n", "0 wheel -30\n0 numbers\n" };
    for (int i = 0; i < _countof(FROM); i++) {
        show("marks-apart", data, FROM[i]);
        check(!lie_on_each_other(), "no number lies on another, from the front, from aside, from behind and from far away");
    }

    show("marks-bare", data, "0 key H\n0 picture bare\n");
    p = open_picture("bare");
    int lightest = 0, colors = 0;
    for (int y = 0; y < p.height; y++)
        for (int x = 0; x < p.width; x++) { const unsigned char *at = pixel(&p, x, y); lightest = max(lightest, at[1]); colors += at[0] != at[1] || at[1] != at[2]; }
    check(lightest > 100 && lightest < 170 && !colors, "without markings only the floor and its dots are there, and nothing as light as letters");

    for (int who = 0; who < THREE; who++) write_character(data, who, 1, NO_FAULT);
    heights(data);
    none_is_hidden(data);
    hidden_timeline(data);
    return finish();
}
