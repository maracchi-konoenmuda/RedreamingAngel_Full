/* test_feet.c: drives one who is made up straight on, round corners, back and to a stop, and looks whether a foot that stands stays where it is.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"
#include "made_up_driving.h"

/* ---- What each frame of a run shows of the one who is driven, by the word feet ---- */

struct footing { char does[16]; double at[2][3], faces; int stands[2]; };
enum { MOST_FRAMES = 2000 };
static struct footing footing[MOST_FRAMES];
static char lines[1 << 20];

/* Plays a script, and writes the feet down in each frame up to its end. Gives back how many frames there are. */
static int each_frame(const char *name, const wchar_t *data, const char *script, double until)
{
    size_t used = 0;
    int frame = 0;
    for (const char *line = script; *line || frame <= until * 60;) {
        double due = *line ? atof(line) : 1e9;
        if (due > frame / 60.0 + 1e-6 && frame <= until * 60) { used += (size_t)sprintf_s(lines + used, sizeof lines - used, "%.5f feet\n", frame++ / 60.0); continue; }
        const char *end = strchr(line, '\n');
        used += (size_t)sprintf_s(lines + used, sizeof lines - used, "%.*s\n", (int)(end - line), line);
        line = end + 1;
    }
    show(name, data, lines);
    int count = 0;
    for (const char *at = shown; (at = strstr(at, "\nfeet ")) != NULL && count < MOST_FRAMES; at++) {
        struct footing *f = &footing[count];
        char left[16], right[16];
        if (sscanf(at, "\nfeet %*s %15s left %lf %lf %lf %15s right %lf %lf %lf %15s faces %lf", f->does, &f->at[0][0], &f->at[0][1], &f->at[0][2], left,
                   &f->at[1][0], &f->at[1][1], &f->at[1][2], right, &f->faces) != 10) break;
        f->stands[0] = !strcmp(left, "stands"); f->stands[1] = !strcmp(right, "stands");
        count++;
    }
    return count;
}

static const double ON_FLOOR = 0.007;      /* m, of the ball; 2 mm more than when she stands, and a foot that swings is higher in its first frame already */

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
            if (!i || footing[i - 1].at[k][1] > ON_FLOOR) { from[k][0] = at[0]; from[k][1] = at[2]; }
            double goes = hypot(at[0] - from[k][0], at[2] - from[k][1]);
            if (goes > most) { most = goes; *at_frame = i; }
        }
    return most;
}
static const double SLIDES_NOT = 0.002;    /* m; in the made-up clips a foot that stands keeps its spot to the digit */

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
        check(!strcmp(footing[count - 1].does, "stands"), "and at the end she stands");
    }
}

int main(void)
{
    const wchar_t *data = made_up_data("feet");
    write_legged(data, ELDREDA, 0);
    keeps_her_feet(data);
    return finish();
}
