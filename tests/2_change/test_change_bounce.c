/* test_change_bounce.c: has a dancer who bounces a little bounce further, and hop, and looks from outside whether her hips and her feet do, on the beat as before, and nothing else.
 * In:     build/tools/change.exe, and made-up dancers whose hips are made to bounce first
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_bounce"
#include "made_up_moves.h"

/* Down by 2 cm on every beat of 24 frames, lowest at 306, 330 and so on, and highest between; both feet stand from 371 to 419. */
enum { BEAT = 24, FIRST_LOW = 306, BEATS = 8, COMES = 300, WHOLE = 322, GOES = 470, GONE = 492 };
static char bounces[1200];
static struct result bouncy;                                        /* with these lines alone */
static void make_her_bounce(void)
{
    for (int k = 0; k < BEATS; k++) {
        const int low = FIRST_LOW + k * BEAT;
        sprintf_s(bounces + strlen(bounces), sizeof bounces - strlen(bounces), "change %d-%d Eldreda hips place down 0.02 comes 12 goes 12\n", low - BEAT / 2, low + BEAT / 2);
    }
    bouncy = changed(bounces, "bouncy");
}
static struct result bouncing(const char *line, const char *into)
{
    char lines[1600];
    sprintf_s(lines, sizeof lines, "%s%s\n", bounces, line);
    return changed(lines, into);
}

static double hips_at(const struct result *r, int outfit, int f) { const struct posed p = at_frame(r, ELDREDA, outfit, f); return p.at[ALL].y; }
static double up_and_down(const struct result *r, int outfit, int low) { return (hips_at(r, outfit, low - BEAT / 2) + hips_at(r, outfit, low + BEAT / 2)) / 2 - hips_at(r, outfit, low); }    /* m, of one beat */
static double floor_under(const struct result *r, int outfit, int right, int f)    /* m, how much higher the lowest point of her shoe is than before */
{
    const struct posed is = at_frame(r, ELDREDA, outfit, f), was = at_frame(&bouncy, ELDREDA, outfit, f);
    return lowest_of_sole(&is, right) - lowest_of_sole(&was, right);
}
static struct place went(const struct result *r, int outfit, int f, int bone) { const struct posed is = at_frame(r, ELDREDA, outfit, f), was = at_frame(&bouncy, ELDREDA, outfit, f); return off(is.at[bone], was.at[bone]); }

static void hips_go_further(void)
{
    struct result r = bouncing("change 300-492 Eldreda hips bounce 2 comes 22 goes 22", "hips");
    double least = 9, most = 0, feet = 0, late = 0;
    for (int outfit = 0; outfit < 2; outfit++) {
        for (int k = 2; k <= 5; k++) {
            const int low = FIRST_LOW + k * BEAT;
            const double times = up_and_down(&r, outfit, low) / up_and_down(&bouncy, outfit, low);
            least = fmin(least, times), most = fmax(most, times);
            int lowest = low - BEAT / 2;
            for (int f = lowest; f <= low + BEAT / 2; f++) if (hips_at(&r, outfit, f) < hips_at(&r, outfit, lowest)) lowest = f;
            late = fmax(late, abs(lowest - low));
        }
        for (int f = COMES; f <= GONE; f++) for (int right = 0; right < 2; right++) feet = fmax(feet, length_of(went(&r, outfit, f, FOOT + right * RIGHT)));
    }
    if (least < 1.75 || most > 2.15 || late > 1 || feet > 0.0002) printf("  %.2f to %.2f times as far, lowest up to %.0f frames off, feet go %.5f m\n", least, most, late, feet);
    check(least >= 1.75 && most <= 2.15, "her hips go up and down on the beat as many times as far as was said");
    check(late <= 1, "and are lowest when they were");
    check(feet <= 0.0002, "while her feet stay");
    nothing_else_of(&r, ELDREDA, FIRST_LOW - BEAT / 2, GONE, "she bounces, and nothing slides or jumps");
    free_result(&r);
}

static void feet_hop_along(void)
{
    struct result r = bouncing("change 300-492 Eldreda hips,legs bounce 3.5 hop 1.2 comes 22 goes 22", "hop");
    enum { STAND = 372, STOOD = 418 };                               /* while both feet stood */
    const double WHOLE_LEG = 0.8;                                    /* m, thigh and calf together */
    double down = 0, up = 1, aside = 0, heel_first = 0, stretched = 1;
    for (int outfit = 0; outfit < 2; outfit++) for (int right = 0; right < 2; right++) {
        for (int k = 3; k <= 4; k++) {
            const int low = FIRST_LOW + k * BEAT;
            down = fmax(down, fabs(floor_under(&r, outfit, right, low)));
            const int top = k == 3 ? low + BEAT / 2 : low - BEAT / 2;
            const struct posed p = at_frame(&r, ELDREDA, outfit, top);
            up = fmin(up, floor_under(&r, outfit, right, top));
            stretched = fmin(stretched, length_of(off(p.at[THIGH + right * RIGHT], p.at[FOOT + right * RIGHT])) / WHOLE_LEG);
        }
        for (int f = STAND; f <= STOOD; f++) {
            const struct place ball = went(&r, outfit, f, TOE + right * RIGHT), ankle = went(&r, outfit, f, FOOT + right * RIGHT);
            aside = fmax(aside, hypot(ball.x, ball.z));
            if (ball.y < 0.003) heel_first = fmax(heel_first, ankle.y);
        }
    }
    if (down > 0.003 || up < 0.005 || aside > 0.0005 || heel_first < 0.005) printf("  low: %.4f m off the floor; high: %.4f; aside by %.4f; the heel goes up %.4f before the ball\n", down, up, aside, heel_first);
    check(down <= 0.003, "when her hips are low her shoes are on the floor");
    check(up >= 0.005, "and when they are high both are off it");
    if (stretched < 0.975) printf("  her leg is %.3f of its length at the top\n", stretched);
    check(stretched >= 0.975, "on legs that have pushed her off and are stretched");
    check(aside <= 0.0005, "over the spot where they stood");
    check(heel_first >= 0.005, "and the heel leaves it first");
    check(only_there(&r, ELDREDA, FIRST_LOW - BEAT / 2, GONE) && same_file(&r, &as_it_was, DRACAENE), "nobody else hops, and she only there");
    may_jerk = 0.012;                                                /* a hop of 5 cm on every beat is quicker than all else that they do */
    check(body_is_sound(&r, ELDREDA), "her knees bend one way, and nothing jumps from one frame to the next");
    may_jerk = 0.005;
    free_result(&r);
}

/* Who gets up slowly does not bounce. */
static void a_slow_way_stays(void)
{
#define SINKS "change 280-500 Eldreda hips place down 0.10 comes 90 goes 90\n"
    struct result was = changed(SINKS, "sinks"), r = changed(SINKS "change 300-492 Eldreda hips bounce 3 comes 22 goes 22\n", "sinks-further");
    double most = 0;
    for (int f = COMES; f <= GONE; f++) most = fmax(most, fabs(hips_at(&r, 0, f) - hips_at(&was, 0, f)));
    if (most > 0.025) printf("  %.4f m\n", most);
    check(most <= 0.025, "of a way of 10 cm down over a second and a half hardly anything is taken for a bounce, though bounces are to go three times as far");
    free_result(&r);
    free_result(&was);
}

static void what_cannot_be(void)
{
    check(refused("change 300-492 Eldreda hips bounce\n", "bounce needs") && refused("change 300-492 Eldreda hips bounce 0.5\n", "bounce needs") && refused("change 300-492 Eldreda hips bounce 5\n", "bounce needs"), "bounce wants to be told how much, from 1 to 4");
    check(refused("change 300-492 Eldreda hips bounce 2 hop 1\n", "bounce needs") && refused("change 300-492 Eldreda hips,legs bounce 2\n", "bounce needs"), "the legs are among the parts if she is to hop, and only then");
    check(refused("change 300-492 Eldreda legs bounce 2 hop 1\n", "bounce needs") && refused("change 300-492 Eldreda hips,legs bounce 2 hop 1.5\n", "bounce needs"), "without hips there is none, and feet go up hardly further than they do");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    make_her_bounce();
    hips_go_further();
    feet_hop_along();
    a_slow_way_stays();
    what_cannot_be();
    free_result(&bouncy);
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
