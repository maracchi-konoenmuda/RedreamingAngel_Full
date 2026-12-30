/* test_hall.c: goes to the ray-traced stage and back by F8, and looks at what is seen there and at what goes on.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that the pictures were left out */
#include "hidden_viewer.h"
#include "made_up_hall.h"

/* A small window, so that a picture is as clean as it gets after 1024 pictures: 17.1 s of the hidden run, and about 2 s of ours. */
#define SMALL "0 size 480 270\n"
static const double CLEAN_AFTER = 17.2;    /* s */

static void color_at(const struct picture *p, const double at[3], int nth, double color[3])    /* round a place in the hall: blue, green, red */
{
    const struct seen_camera c = camera_written(nth);
    double x, y;
    project(p, &c, at, &x, &y);
    check(x >= 2 && y >= 2 && x < p->width - 2 && y < p->height - 2, "the place is in the picture");
    for (int k = 0; k < 3; k++) {
        color[k] = 0;
        for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) color[k] += pixel(p, (int)x + dx, (int)y + dy)[k] / 9.0;
    }
}

static double apart(const struct picture *a, const struct picture *b)    /* levels, in the mean; above the timeline */
{
    double sum = 0;
    const int rows = a->height - TIMELINE;
    for (int i = 0; i < a->width * rows * 3; i++) sum += abs(a->pixels[i] - b->pixels[i]);
    return sum / (a->width * rows * 3);
}

static int same_rows(const struct picture *a, const struct picture *b, int from, int to)
{
    return !memcmp(pixel(a, 0, from), pixel(b, 0, from), (size_t)a->width * (to - from) * 3);
}

/* All that is written down the nth time, without the lines that say which stage is seen. */
static const char *all_written(int nth)
{
    static char kept[4][4096];
    static int turn;
    char *to = kept[turn++ % 4];
    const char *from = nth_shown("\nmoment ", nth), *end = from ? strstr(from, "\nmarkings ") : NULL, *view = from ? strstr(from, "\nview ") : NULL;
    to[0] = 0;
    check(end && view && view < end, "it is written down, and which stage is seen");
    if (!end || !view || view > end) return to;
    const char *after = strstr(view + 1, "\n");
    strncpy_s(to, sizeof *kept, from, (size_t)(view - from));
    strncat_s(to, sizeof *kept, after, (size_t)(end - after));
    return to;
}
static int is_hall(int nth)
{
    const char *view = nth_shown("\nview ", nth);
    return view && !strncmp(view, "\nview ray-traced stage", 22);
}
static int samples_written(int nth)
{
    int n = -1;
    const char *view = nth_shown("\nview ", nth);
    if (view) sscanf(view, "\nview ray-traced stage, %d samples", &n);
    return n;
}

static void there_and_back(const wchar_t *data)
{
    show("hall", data, SMALL "0 key F6\n1.5 picture floor\n1.5 write\n1.5 key F8\n1.5 picture hall\n1.5 write\n1.5 key F8\n1.5 picture again\n1.5 write\n"
                             "1.6 key R\n1.6 key -\n1.6 drag left 60 20\n1.7 write\n1.7 key F8\n1.7 write\n2 write\n2 key Space\n2 write\n2 key F8\n2 write\n2.5 key F8\n2.5 write\n2.5 numbers\n2.5 keys\n");
    struct picture floor = open_picture("floor"), hall = open_picture("hall"), again = open_picture("again");
    check(apart(&floor, &hall) > 10, "F8 shows another stage");
    check(same_picture(&floor, &again), "and brings the plain floor back as it was, to the last byte");
    check(!is_hall(0) && is_hall(1) && !is_hall(2) && !is_hall(3) && is_hall(4), "a hidden run writes down which of the two is seen");
    check(!strcmp(all_written(0), all_written(1)) && !strcmp(all_written(0), all_written(2)), "while it plays, song, moment, dancers and camera are the same before and after");
    check(!strcmp(all_written(3), all_written(4)) && strstr(all_written(4), "speed 0.50 repeat One"), "and so are speed and the section that is repeated, and a camera that was turned");
    check(strstr(all_written(5), "time 0:01.80") != NULL, "the song goes on there at its speed");
    check(is_hall(6) && !is_hall(7) && is_hall(8) && !strcmp(all_written(6), all_written(7)), "stopped, F8 goes there and back too");
    check(strstr(all_written(8), "song paused") && strstr(all_written(8), "time 0:01.80"), "and the song stays where it is");
    check(!strstr(shown, "\nnumber "), "the plain floor's numbers are not on it");
    check(strstr(shown, "key F8: ") != NULL, "the list of keys names it");
}

static void where_things_are(const wchar_t *data)
{
    show("hall-places", data, SMALL "0 key H\n0 key F8\n0 lens 0 6 20 0 6 -46 42 0\n0.5 picture from-audience\n0.5 write\n0.5 lens 0 30 0.01 0 0 0 70 0\n0.5 write\n2.5 picture above\n");
    struct picture front = open_picture("from-audience"), above = open_picture("above");
    double c[3], other[3];
    color_at(&front, STRIP_AT, 0, c);
    check(c[0] > 230 && c[1] > 230 && c[2] > 230, "the strip shines where it stands: to the audience's left, and in front");
    color_at(&front, (double[]){ -STRIP_AT[0], STRIP_AT[1], STRIP_AT[2] }, 0, other);
    check(other[1] < 200, "and not on the other side");

    /* The picture's lower part is cut off, and its middle lies a little to the left of the screen's: these places are well inside its quarters. */
    static const double PLACES[4][2] = { { 10, 17 }, { -10, 17 }, { 10, 3 }, { -10, 3 } };    /* x: + is the audience's left */
    for (int i = 0; i < 4; i++) {
        color_at(&front, (double[]){ PLACES[i][0], PLACES[i][1], -SCREEN_BACK }, 0, c);
        int right = 1;
        for (int k = 0; k < 3; k++) right = right && (COVER_COLORS[i][2 - k] ? c[k] > 200 : c[k] < 140);
        check(right, "the big screen shows the picture that the dance's text names, upright and not mirrored");
    }

    color_at(&above, (double[]){ SPOT_AT[0], 0, SPOT_AT[2] }, 1, c);
    color_at(&above, (double[]){ -SPOT_AT[0], 0, SPOT_AT[2] }, 1, other);
    check(c[1] > other[1] + 40, "the game's spotlight lights the floor below it, and not the other side");
}

/* The game's spotlight opens by 20 degrees, and so lights a round pool on the floor. Lamps are only asked where they can reach, by cells of 2 m: a cell that forgot one would cut a corner out of the pool. */
static void round_pool(const wchar_t *data)
{
    char script[512];
    sprintf_s(script, sizeof script, SMALL "0 key H\n0 key F8\n0 lens %g 9 0.01 %g 0 0 40 0\n0 key F6\n4 picture pool\n4 write\n", SPOT_AT[0], SPOT_AT[0]);
    show("hall-pool", data, script);
    struct picture p = open_picture("pool");
    const double edge = SPOT_AT[1] * tan(10 * 3.14159265 / 180);    /* m */
    enum { ROUND = 24 };
    for (int far_out = 0; far_out < 2; far_out++) {
        double least = 255, most = 0;
        for (int i = 0; i < ROUND; i++) {
            const double a = 2 * 3.14159265 * i / ROUND, r = edge * (far_out ? 0.85 : 0.5);
            double c[3];
            color_at(&p, (double[]){ SPOT_AT[0] + r * cos(a), 0, SPOT_AT[2] + r * sin(a) }, 0, c);
            least = fmin(least, c[1]); most = fmax(most, c[1]);
        }
        if (most - least > 25 || most < 30) printf("the pool of light: from %.0f to %.0f, %s\n", least, most, far_out ? "near its edge" : "half-way out");
        check(most >= 30 && most - least <= 25, "a spotlight's pool on the floor is round, and as bright on all sides");
    }
}

/* The two strong lamps from behind stand at 9 m to each side, 11 m up and 13 m back. A smooth floor would show them where a mirror does. */
static void no_white_blobs(const wchar_t *data)
{
    show("hall-mirrored", data, SMALL "0 key H\n0 key F8\n0 lens 0 1.7 8 0 0 5 70 0\n2 picture smooth\n2 write\n");
    struct picture p = open_picture("smooth");
    const struct seen_camera c = camera_written(0);
    for (int side = -1; side <= 1; side += 2) {
        const double lamp[3] = { side * 9.0, 11, -13 }, way = lamp[1] / (lamp[1] + c.eye[1]);
        double color[3];
        color_at(&p, (double[]){ lamp[0] + way * (c.eye[0] - lamp[0]), 0, lamp[2] + way * (c.eye[2] - lamp[2]) }, 0, color);
        check(color[0] < 200 || color[1] < 200 || color[2] < 200, "the lamps from behind are not seen as white blobs in the floor");
    }
}

static void becomes_clean(const wchar_t *data)
{
    char script[1024];
    sprintf_s(script, sizeof script, SMALL "0 key H\n0 key F8\n0 picture first\n0.5 write\n0.5 picture later\n%.4f picture clean\n%.4f write\n%.4f picture rests\n"
              "%.4f drag left 40 0\n%.4f drag left -40 0\n%.4f picture moved\n%.4f drag left 1 0\n%.4f picture turned\n%.4f write\n",
              CLEAN_AFTER, CLEAN_AFTER, CLEAN_AFTER + 0.1, CLEAN_AFTER + 0.1, CLEAN_AFTER + 0.2, CLEAN_AFTER + 0.3, CLEAN_AFTER + 0.3, CLEAN_AFTER + 0.3, CLEAN_AFTER + 0.3);
    show("hall-clean", data, script);
    struct picture first = open_picture("first"), later = open_picture("later"), clean = open_picture("clean"), rests = open_picture("rests"), moved = open_picture("moved"), turned = open_picture("turned");
    const double at_first = apart(&first, &clean), after_half_a_second = apart(&later, &clean), after_moving = apart(&moved, &clean);
    if (at_first < 0.5 || after_half_a_second > at_first * 0.75 || after_moving > at_first) printf("off by %.3f levels at first, %.3f after half a second, %.3f after moving\n", at_first, after_half_a_second, after_moving);
    check(at_first > 0.5 && after_half_a_second < at_first * 0.75, "while nothing changes the picture becomes clean by itself");
    check(same_picture(&clean, &rests), "and once it is, it stays");
    check(after_moving > 0 && after_moving < at_first, "a camera that went away and came back leaves nothing of what it saw");
    check(samples_written(1) > 100 * samples_written(2) && samples_written(2) > 0, "the smallest turn begins to gather samples anew");
    check(!same_picture(&turned, &moved), "which is seen at once");
}

static int light_at_the_edge(const struct picture *p)    /* letters and lines in the timeline */
{
    int count = 0;
    for (int y = p->height - TIMELINE + 4; y < p->height; y++) for (int x = 0; x < p->width; x++) count += pixel(p, x, y)[1] > 150;
    return count;
}

/* The video and the timeline lie over it as over the plain floor; what is only for the plain floor does not. */
static void what_lies_over_it(const wchar_t *data)
{
    char script[1024];
    const double later = CLEAN_AFTER + 1;
    sprintf_s(script, sizeof script, "0 size 960 540\n0 picture floor\n0 key F8\n0 picture both\n0 key F5\n0 size 480 270\n%.4f picture marked\n%.4f write\n%.4f key F12\n%.4f picture says\n%.4f key H\n%.4f picture bare\n",
              later, later, later, later, later + 6, later + 6.1);
    with_video = 1;
    show("hall-over", data, script);
    with_video = 0;
    struct picture floor = open_picture("floor"), both = open_picture("both"), marked = open_picture("marked"), says = open_picture("says"), bare = open_picture("bare");
    int video = 1, right = 0;
    for (int y = 0; y < both.height - TIMELINE; y++) {
        video = video && !memcmp(pixel(&floor, 0, y), pixel(&both, 0, y), (size_t)both.width / 2 * 3);
        right += memcmp(pixel(&floor, both.width / 2, y), pixel(&both, both.width / 2, y), (size_t)both.width / 2 * 3) != 0;
    }
    check(video && right > (both.height - TIMELINE) / 2, "the rehearsal video stays beside it, and only the dance's half changes");
    check(same_rows(&floor, &both, both.height - TIMELINE + 2, both.height) && light_at_the_edge(&both) > 200, "the timeline stays below it");
    check(!same_picture(&marked, &bare) && same_rows(&marked, &bare, 0, bare.height - TIMELINE - 2), "H hides the timeline and brings no more of the hall to light: neither lines nor the ball with the axes were there");
    check(strstr(shown, "video hidden") != NULL, "F5 hides the video");
    check(strstr(shown, "notice Saved: ") && !same_rows(&says, &marked, 0, bare.height / 2), "F12 saves a screenshot, and says so there too");
}

static void own_pattern(const wchar_t *data)    /* in a dance whose text names no picture */
{
    write_dance(data);
    show("hall-pattern", data, SMALL "0 key H\n0 key F8\n0 lens 0 6 20 0 6 -46 42 0\n0.5 picture seen\n0.5 write\n");
    struct picture seen = open_picture("seen");
    double left[3], right[3];
    color_at(&seen, (double[]){ 10, 15, -SCREEN_BACK }, 0, left);
    color_at(&seen, (double[]){ -10, 15, -SCREEN_BACK }, 0, right);
    int grey = is_hall(0);
    for (int k = 0; k < 3; k++) grey = grey && left[k] > 100 && fabs(left[k] - right[k]) < 30;
    check(grey, "without a picture in the dance's text the screen shows the stage's own pattern");
    write_dance_with_cover(data);
}

static int no_rays(const wchar_t *data)
{
    show("hall-able", data, "0 key F8\n0 write\n");
    return strstr(shown, "cannot trace rays") != NULL;
}

int main(void)
{
    const wchar_t *data = made_up_data("hall");
    write_hall(data);
    write_dance_with_cover(data);
    if (no_rays(data)) {
        printf("Left out: no graphics card here traces rays, so there is no picture of the hall to look at.\n");
        return finish();
    }
    there_and_back(data);
    where_things_are(data);
    round_pool(data);
    no_white_blobs(data);
    becomes_clean(data);
    what_lies_over_it(data);
    own_pattern(data);
    return finish();
}
