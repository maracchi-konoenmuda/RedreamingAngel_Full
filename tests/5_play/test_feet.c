/* test_feet.c: drives one who is made up straight on, round corners, back and to a stop, and looks whether a foot that stands stays where it is.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"
#include "made_up_driving.h"

/* ---- What each frame of a run shows of the one who is driven, by the word feet ---- */

struct footing { char does[16]; double at[2][3], hips[3], faces; int stands[2]; };
enum { MOST_FRAMES = 2000 };
static double rate = 60;    /* pictures a second; each is one of these frames */
static struct footing footing[MOST_FRAMES];
static char lines[1 << 20];

/* Plays a script, and writes the feet down in each frame up to its end. Gives back how many frames there are. */
static int each_frame(const char *name, const wchar_t *data, const char *script, double until)
{
    size_t used = (size_t)sprintf_s(lines, sizeof lines, "0 rate %g\n", rate);
    int frame = 0;
    for (const char *line = script; *line || frame <= until * rate;) {
        double due = *line ? atof(line) : 1e9;
        double middle = (frame + 0.5) / rate;    /* on its edge, rounding would put two in one picture */
        if (due > middle && frame <= until * rate) { used += (size_t)sprintf_s(lines + used, sizeof lines - used, "%.5f feet\n", middle); frame++; continue; }
        const char *end = strchr(line, '\n');
        used += (size_t)sprintf_s(lines + used, sizeof lines - used, "%.*s\n", (int)(end - line), line);
        line = end + 1;
    }
    show(name, data, lines);
    int count = 0;
    for (const char *at = shown; (at = strstr(at, "\nfeet ")) != NULL && count < MOST_FRAMES; at++) {
        struct footing *f = &footing[count];
        char left[16], right[16];
        if (sscanf(at, "\nfeet %*s %15s left %lf %lf %lf %15s right %lf %lf %lf %15s faces %lf hips %lf %lf %lf", f->does, &f->at[0][0], &f->at[0][1], &f->at[0][2], left,
                   &f->at[1][0], &f->at[1][1], &f->at[1][2], right, &f->faces, &f->hips[0], &f->hips[1], &f->hips[2]) != 13) break;
        f->stands[0] = !strcmp(left, "planted"); f->stands[1] = !strcmp(right, "planted");
        count++;
    }
    return count;
}

static const double ON_FLOOR = 0.007;      /* m, of the ball; 2 mm more than when she stands, and the made-up feet are higher in the first frame in which they are lifted */
static const double COMES_DOWN = 0.001;    /* m from one picture to the next; a foot that does so has not landed yet, and may still go on */

/* The farthest that a foot is from where it began to stand, for as long as it does; m. */
static double slides(int count, int *steps)
{
    double most = 0, from[2][2] = { { 0 } };
    *steps = 0;
    for (int i = 0; i < count; i++)
        for (int k = 0; k < 2; k++) {
            const struct footing *f = &footing[i];
            if (!f->stands[k]) continue;
            if (!i || !footing[i - 1].stands[k]) { from[k][0] = f->at[k][0]; from[k][1] = f->at[k][2]; ++*steps; }
            most = max(most, hypot(f->at[k][0] - from[k][0], f->at[k][2] - from[k][1]));
        }
    return most;
}
/* The same by its height alone, whatever the viewer says of it: the farthest that the ball of a foot goes while it is down on the floor. */
static double skates(int count, int *at_frame)
{
    double most = 0, from[2][2] = { { 0 } };
    for (int i = 0; i < count; i++)
        for (int k = 0; k < 2; k++) {
            const double *at = footing[i].at[k];
            if (at[1] > ON_FLOOR) continue;
            if (!i || footing[i - 1].at[k][1] > ON_FLOOR || footing[i - 1].at[k][1] > at[1] + COMES_DOWN) { from[k][0] = at[0]; from[k][1] = at[2]; }
            double goes = hypot(at[0] - from[k][0], at[2] - from[k][1]);
            if (goes > most) { most = goes; *at_frame = i; }
        }
    return most;
}
/* How far her hips come from where they would be if they had gone on as in the frame before: along the floor, and up or down. */
static void hips_leap(int count, double *level, double *up, int *at_frame)
{
    *level = *up = 0;
    for (int i = 2; i < count; i++) {
        double off[3];
        for (int k = 0; k < 3; k++) off[k] = fabs(footing[i].hips[k] - 2 * footing[i - 1].hips[k] + footing[i - 2].hips[k]);
        if (hypot(off[0], off[2]) > *level) { *level = hypot(off[0], off[2]); *at_frame = i; }
        *up = max(*up, off[1]);
    }
}
static double lowest(int count, int *at_frame)    /* that the ball of a foot comes to */
{
    double low = 1;
    for (int i = 0; i < count; i++)
        for (int k = 0; k < 2; k++) if (footing[i].at[k][1] < low) { low = footing[i].at[k][1]; *at_frame = i; }
    return low;
}
static const double LEAPS_NOT = 0.025, LEAPS_NOT_UP = 0.045;    /* m in a frame. In the made-up clips it is up to 2 cm along the floor. Her legs are straight as she
                                                                  stands in them, so she goes down by up to 3.5 cm in one for a foot that is planted aside */
static const double IN_FLOOR = -0.006;     /* m; pressed into it a centimetre, as in the clips that stop her, the ball is half a centimetre under it */
static void moves_softly(int count, const char *name)
{
    int leaps_at = 0, low_at = 0;
    double level, up, low = lowest(count, &low_at);
    hips_leap(count, &level, &up, &leaps_at);
    check(level < LEAPS_NOT && up < LEAPS_NOT_UP, "her hips do not leap");
    if (level >= LEAPS_NOT || up >= LEAPS_NOT_UP) printf("    %s: along the floor by %.4f m in frame %d, up or down by %.4f m\n", name, level, leaps_at, up);
    check(low > IN_FLOOR, "and no foot goes deeper into the floor than her clips have it");
    if (low <= IN_FLOOR) printf("    %s: a foot is at %.4f m in frame %d\n", name, low, low_at);
}
static const double SLIDES_NOT = 0.002;    /* m; in the made-up clips a foot that stands keeps its spot to the digit */

/* The most frames from when one foot lands until the next one does, once she is under way. */
static int longest_step(int count)
{
    int most = 0, last = 0;
    for (int i = 60; i < count; i++)
        for (int k = 0; k < 2; k++) {
            if (!footing[i].stands[k] || footing[i - 1].stands[k]) continue;
            if (last) most = max(most, i - last);
            last = i;
        }
    return most;
}

static void goes_on_in_step(const wchar_t *data)
{
    /* She sprints and runs by turns, each time asked for a third into a step. A step of her run takes 20 frames, one of her sprint 15. */
    int count = each_frame("drive-feet-steps", data, "0 key 1\n0 press S\n1.25 press Shift\n2.25 release Shift\n2.92 press Shift\n3.92 release Shift\n", 5);
    int most = longest_step(count);
    check(most >= 19 && most <= 22, "from running to sprinting and back she goes on in the middle of her step");
    if (most < 19 || most > 22) printf("    her longest step takes %d frames\n", most);
}

/* She turns round the foot that is planted, or that leg would be drawn aside, and pull her down. */
static void walks_in_a_circle(const wchar_t *data)
{
    int count = each_frame("drive-feet-circle", data, "0 key 1\n0 press Ctrl\n0 press S\n1 press D\n1.3 release S\n1.7 press W\n2 release D\n2.4 press A\n2.7 release W\n3.1 press S\n3.4 release A\n", 4);
    double low = 9;
    for (int i = 60; i < count; i++) low = min(low, footing[i].hips[1]);
    check(count > 230 && low > 0.998, "walking in a circle she keeps upright");
    if (low <= 0.998) printf("    her hips come down to %.4f m\n", low);
}

/* She stands there as the dance has her, and it has her face to her left. */
static void lifts_her_feet_out_of_the_dance(const wchar_t *data)
{
    static const char *const ASKED[] = { "1.6 press S\n", "1.6 press Ctrl\n1.6 press A\n", "1.6 press Ctrl\n1.6 press D\n", "1.6 press Shift\n1.6 press W\n" };
    for (int i = 0; i < _countof(ASKED); i++) {
        char script[256];
        int steps, frame = 0;
        sprintf_s(script, sizeof script, "0 key F6\n1.5 key Space\n1.6 key 2\n%s", ASKED[i]);
        int count = each_frame("drive-feet-dance", data, script, 3);
        double most = slides(count, &steps), most_down = skates(count, &frame);
        moves_softly(count, "drive-feet-dance");
        check(count > 80 && steps > 1 && most < SLIDES_NOT && most_down < SLIDES_NOT, "setting out from the middle of the dance, no foot slides");
        if (most >= SLIDES_NOT || most_down >= SLIDES_NOT) printf("    asked by %.20s: standing by %.4f m, down on the floor by %.4f m in frame %d\n", ASKED[i], most, most_down, frame);
    }
}

/* All of it with feet that stand where they are: she sets out, turns, changes her pace, stops, is asked anew in the middle of stopping, and turns on the spot. */
static void keeps_her_feet(const wchar_t *data)
{
    static const struct { const char *name, *script, *what; double until; } WAYS[] = {
        { "drive-feet-straight", "0 key 1\n0 press Ctrl\n0 press S\n2.2 release S\n", "walking straight on and stopping, no foot slides", 4 },
        { "drive-feet-turning", "0 key 1\n0 press S\n1 press D\n1.6 release S\n2.2 press W\n2.5 release D\n3 release W\n", "running and turning, no foot slides", 5 },
        { "drive-feet-walk-turns", "0 key 1\n0 press Ctrl\n0 press S\n1.5 press A\n2 release S\n3 press W\n3.5 release A\n5 release W\n", "walking and turning, no foot slides", 7 },
        { "drive-feet-back", "0 key 1\n0 press S\n1.2 release S\n1.2 press W\n2.8 release W\n", "turning back in the middle of a run, no foot slides", 5 },
        { "drive-feet-spot", "0 key 1\n0 press Ctrl\n0 press D\n3 release D\n4.5 press W\n6 release W\n", "turning on the spot, no foot slides", 8 },
        { "drive-feet-anew", "0 key 1\n0 press S\n0.8 release S\n1.1 press S\n1.2 release S\n1.6 press D\n1.9 press Shift\n2.9 release D\n3.2 press Ctrl\n3.2 press A\n4 release A\n",
          "asked for something else at any moment, no foot slides", 6 },
    };
    for (int i = 0; i < _countof(WAYS); i++) {
        int steps, frame = 0, count = each_frame(WAYS[i].name, data, WAYS[i].script, WAYS[i].until);
        double most = slides(count, &steps);
        check(count >= (int)(WAYS[i].until * 60) - 1, "her feet are written down in each frame from when she is asked");
        check(steps > 4 && most < SLIDES_NOT, WAYS[i].what);
        if (most >= SLIDES_NOT || steps <= 4) printf("    in %d steps the most is %.4f m\n", steps, most);
        double most_down = skates(count, &frame);
        check(most_down < SLIDES_NOT, "nor does one that is down on the floor while she goes over from one clip into the next");
        if (most_down >= SLIDES_NOT) printf("    %s: in frame %d by %.4f m\n", WAYS[i].name, frame, most_down);
        moves_softly(count, WAYS[i].name);
        check(!strcmp(footing[count - 1].does, "stands"), "and at the end she stands");
    }
}

/* The fastest that a foot goes from one picture to the next, m/s. */
static double fastest_foot(int count)
{
    double most = 0;
    for (int i = 1; i < count; i++)
        for (int k = 0; k < 2; k++) {
            const double *a = footing[i - 1].at[k], *b = footing[i].at[k];
            most = max(most, sqrt((b[0] - a[0]) * (b[0] - a[0]) + (b[1] - a[1]) * (b[1] - a[1]) + (b[2] - a[2]) * (b[2] - a[2])) * rate);
        }
    return most;
}
static const double FASTEST = 8;    /* m/s; sprinting, a made-up foot goes half a loop's way and more in 25 frames, 6.5 m/s */

/* What is seen lies between two of the steps in which she is driven: a foot that lands between them must not be seen planted where it does not stay. */
static void lands_where_it_stays(const wchar_t *data)
{
    static const double RATES[] = { 30, 60, 144 };
    static const char *const STOPS[] = { "0 key 1\n0 press S\n1 release S\n", "0 key 1\n0 press S\n1.3 release S\n", "0 key 1\n0 press S\n0 press Shift\n1.4 release S\n", "0 key 1\n0 press S\n0 press Shift\n1.7 release S\n" };
    for (int i = 0; i < _countof(RATES) * _countof(STOPS); i++) {
        int steps;
        rate = RATES[i / _countof(STOPS)];
        int count = each_frame("drive-feet-lands", data, STOPS[i % _countof(STOPS)], 3);
        double most = slides(count, &steps);
        check(steps > 4 && most < SLIDES_NOT, "a foot that still moves as it lands stays where it is first seen planted, at any picture rate");
        double fastest = fastest_foot(count);
        check(fastest < FASTEST, "and no foot leaps, from the first picture on");
        if (fastest >= FASTEST) printf("    at %.0f pictures a second, stop %d: %.1f m/s\n", rate, i % (int)_countof(STOPS), fastest);
        if (steps <= 4 || most >= SLIDES_NOT) printf("    at %.0f pictures a second, stop %d: in %d steps the most is %.4f m\n", rate, i % (int)_countof(STOPS), steps, most);
    }
    rate = 60;
}

int main(void)
{
    const wchar_t *data = made_up_data("feet");
    write_legged(data, ELDREDA, 0);
    write_legged(data, LINDVERNE, 1);
    keeps_her_feet(data);
    lands_where_it_stays(data);
    goes_on_in_step(data);
    walks_in_a_circle(data);
    lifts_her_feet_out_of_the_dance(data);
    return finish();
}
