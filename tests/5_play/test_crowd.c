/* test_crowd.c: looks at the light sticks of four of the crowd: where they are held, their colors, and how they move as the song goes on.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that it was left out */
#include "hidden_viewer.h"
#include "made_up_hall.h"

/* The camera looks at the four from the stage, across the way in which they stand side by side: 1 cm is about a pixel. */
#define BEGINS "0 size 640 360\n0 key H\n0 key F8\n0 lens -5 2 -8 -13 2 -8 26 0\n"
enum { WATCHED = sizeof HALL_WATCHED / sizeof *HALL_WATCHED };

struct stick { double up, along; double color[3]; };    /* m: how high its middle is, and where along z; color: of the light round it, red first */

/* A stick itself is white, as it is brighter than a picture can show; only round it one sees its color. */
static void find_sticks(const char *name, struct stick sticks[WATCHED])
{
    const struct picture p = open_picture(name);
    const struct seen_camera c = camera_written(0);
    for (int i = 0; i < WATCHED; i++) {
        const double *at = HALL_WATCHED[i].at, half = 0.75;    /* m: half of what lies between two of them */
        double from, to, low, high, count = 0, x_sum = 0, y_sum = 0, color[3] = { 0 };
        project(&p, &c, (double[]){ at[0], 1, at[2] - half }, &from, &low);
        project(&p, &c, (double[]){ at[0], 2, at[2] + half }, &to, &high);
        check(from >= 0 && to < p.width && from < to, "each of the four is in the picture");
        for (int y = 0; y < p.height; y++) for (int x = (int)from; x < (int)to; x++) {
            const unsigned char *s = pixel(&p, x, y);
            if (s[0] > 240 && s[1] > 240 && s[2] > 240) { count++; x_sum += x + 0.5; y_sum += y + 0.5; }
            else for (int k = 0; k < 3; k++) color[k] += s[2 - k];
        }
        check(count > 20, "each holds up a light stick");
        sticks[i] = (struct stick){ 1 + (low - y_sum / fmax(count, 1)) / (low - high), at[2] + ((x_sum / fmax(count, 1) - from) / (to - from) * 2 - 1) * half, { color[0], color[1], color[2] } };
    }
}

static double furthest(const struct stick *a, const struct stick *b)    /* m, that any of them is from where it is in the other picture */
{
    double most = 0;
    for (int i = 0; i < WATCHED; i++) most = fmax(most, hypot(a[i].up - b[i].up, a[i].along - b[i].along));
    return most;
}
static const double SAME = 0.015;    /* m: a pixel and a half */

static int time_is(int nth, const char *time)
{
    const char *line = nth_shown("\nbar ", nth);
    return line && strstr(line, time) && strstr(line, time) < strstr(line + 1, "\n");
}
static int samples_written(int nth)
{
    int n = -1;
    const char *view = nth_shown("\nview ", nth);
    if (view) sscanf(view, "\nview ray-traced stage, %d samples", &n);
    return n;
}

/* The made-up dance with other words. */
static void write_words(const wchar_t *data, const char *before, const char *instead, const char *more)
{
    static char text[2 * sizeof DANCE_TEXT];
    const char *at = strstr(DANCE_TEXT, before);
    if (!at) { check(0, "the made-up dance has these words"); return; }
    sprintf_s(text, sizeof text, "%.*s%s%s%s", (int)(at - DANCE_TEXT), DANCE_TEXT, instead, at + strlen(before), more);
    write_file(data, L"dance.txt", text, strlen(text));
}
#define TEMPO "tempo 120\nbeats 4\nfirst-bar 0.5\n"    /* so bar 2 begins at 2.5 s */
#define LOUD "crowd-jumps 2-2\n"

static void who_stands_there(const wchar_t *data)
{
    /* Red, green and blue, brightest first, of pink, cyan, green and orange. */
    static const int ORDER[WATCHED][3] = { { 0, 2, 1 }, { 2, 1, 0 }, { 1, 2, 0 }, { 0, 1, 2 } };
    struct stick s[WATCHED];
    show("crowd-places", data, BEGINS "0 key F6\n0.5 picture there\n0.5 write\n");
    find_sticks("there", s);
    int right = 1, colored = 1;
    for (int i = 0; i < WATCHED; i++) {
        /* As bar 1 begins the arms are half way between one side and the other. They look at the middle of the stage, so their right hand is on the side of smaller z. */
        const double beside = s[i].along - HALL_WATCHED[i].at[2];
        right = right && s[i].up > 1.75 && s[i].up < 2.25 && beside > -0.75 && beside < 0.05;
        colored = colored && s[i].color[ORDER[i][0]] > 1.03 * s[i].color[ORDER[i][1]] && s[i].color[ORDER[i][1]] > 1.03 * s[i].color[ORDER[i][2]];
    }
    check(right, "they stand where the stage's file has the audience, look at the stage and hold up a light stick in their right hand");
    check(colored, "and each has the color of the accepted design");
    if (!right || !colored) for (int i = 0; i < WATCHED; i++) printf("%d: %.2f m up, %.2f m beside, %.0f %.0f %.0f\n", i, s[i].up, s[i].along - HALL_WATCHED[i].at[2], s[i].color[0], s[i].color[1], s[i].color[2]);
}

static void the_moment_alone(const wchar_t *data)
{
    struct stick straight[WATCHED], later[WATCHED], back[WATCHED], other[WATCHED];
    write_words(data, TEMPO, TEMPO, LOUD);
    show("crowd-moment", data, BEGINS "0 key F6\n1.25 picture straight\n1.25 write\n1.5 picture later\n1.5 key Space\n1.5 key ,\n1.5 key ,\n1.5 key ,\n1.5 key ,\n1.5 key ,\n1.5 key ,\n1.5 key ,\n1.5 key ,\n"
                                      "1.5 key ,\n1.5 key ,\n1.5 key ,\n1.5 key ,\n1.5 key ,\n1.5 key ,\n1.5 key ,\n1.5 picture back\n1.5 write\n1.7 write\n");
    find_sticks("straight", straight);
    find_sticks("later", later);
    find_sticks("back", back);
    check(time_is(0, "time 0:01.25") && time_is(1, "time 0:01.25"), "it is the same moment again");
    check(furthest(straight, later) > 0.05, "the crowd moves as the song goes on");
    check(furthest(straight, back) < SAME, "and after a step back it is as it was");
    check(samples_written(0) == samples_written(1) && samples_written(2) > 10 * samples_written(1), "while the song goes on each picture has only samples of its own, and while it stands still the picture becomes clean");

    show("crowd-slow", data, BEGINS "0 key F6\n1 key -\n1.5 picture slow\n1.5 write\n");
    find_sticks("slow", other);
    check(time_is(0, "time 0:01.25") && furthest(straight, other) < SAME, "in slow motion the same moment looks the same");

    show("crowd-again", data, BEGINS "0 key F6\n0.6 key R\n3.25 picture again\n3.25 write\n");
    find_sticks("again", other);
    check(time_is(0, "time 0:01.25") && furthest(straight, other) < SAME, "and so it does in a section that is repeated");

    write_words(data, TEMPO, "tempo 60\nbeats 4\nfirst-bar 1\n", LOUD);
    show("crowd-tempo", data, BEGINS "0 key F6\n2.5 picture slower\n2.5 write\n");
    find_sticks("slower", other);
    check(furthest(straight, other) < SAME, "tempo and first bar are those of the dance's text: after so many beats of another tempo it looks the same");
}

static void loud_and_calm(const wchar_t *data)
{
    struct stick calm[WATCHED], loud[WATCHED], none[WATCHED];
    static const char SCRIPT[] = BEGINS "0 key F6\n1.75 picture calm\n1.75 write\n3.75 picture loud\n";    /* two beats and a half into a bar, when they are highest */
    write_words(data, TEMPO, TEMPO, LOUD);
    show("crowd-loud", data, SCRIPT);
    find_sticks("calm", calm);
    find_sticks("loud", loud);
    int higher = 1;
    for (int i = 0; i < WATCHED; i++) higher = higher && loud[i].up > calm[i].up + 0.05;
    check(higher, "in a bar that the dance's text calls loud everyone is higher than in a calm one");

    write_words(data, TEMPO, TEMPO, "");
    show("crowd-calm", data, SCRIPT);
    find_sticks("loud", none);
    check(furthest(calm, none) < SAME, "without that word the crowd is calm in the same bar");
}

int main(void)
{
    const wchar_t *data = made_up_data("crowd");
    write_hall(data);
    show("crowd-able", data, "0 key F8\n0 write\n");
    if (strstr(shown, "cannot trace rays")) {
        printf("Left out: no graphics card here traces rays, so there is no crowd to look at.\n");
        return finish();
    }
    who_stands_there(data);
    the_moment_alone(data);
    loud_and_calm(data);
    return finish();
}
