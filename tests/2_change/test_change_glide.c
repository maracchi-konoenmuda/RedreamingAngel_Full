/* test_change_glide.c: has a dancer bounce on every beat, and looks from outside whether glide lets her head go less far up and down than her hips, and does nothing else.
 * In:     build/tools/change.exe, and made-up dancers whose hips are made to bounce first
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_glide"
#include "made_up_moves.h"

/* Down by 1.6 cm on every beat of 24 frames, as her made-up back is short, lowest at 306, 330 and so on. */
enum { BEAT = 24, FIRST_LOW = 306, BEATS = 8, COMES = 300, WHOLE = 322, GOES = 470, GONE = 492 };
static char bounces[1000];
static struct result bouncing;                                      /* with these lines alone */
static void make_her_bounce(void)
{
    for (int k = 0; k < BEATS; k++) {
        const int low = FIRST_LOW + k * BEAT;
        sprintf_s(bounces + strlen(bounces), sizeof bounces - strlen(bounces), "change %d-%d Eldreda hips place down 0.016 comes 12 goes 12\n", low - BEAT / 2, low + BEAT / 2);
    }
    bouncing = changed(bounces, "bouncing");
}
static struct result gliding(const char *line, const char *into)
{
    char lines[1400];
    sprintf_s(lines, sizeof lines, "%s%s\n", bounces, line);
    return changed(lines, into);
}

static double up_and_down(const struct result *r, int outfit, int bone)    /* m: on the whole, from where she is highest in a beat to where she is lowest */
{
    double sum = 0;
    int beats = 0;
    for (int from = WHOLE; from + BEAT <= GOES; from += BEAT, beats++) {
        double low = 99, high = -99;
        for (int f = from; f < from + BEAT; f++) { const struct posed p = at_frame(r, ELDREDA, outfit, f); const double y = p.at[bone].y; low = fmin(low, y); high = fmax(high, y); }
        sum += high - low;
    }
    return sum / beats;
}
static double turned_by_degrees(const struct posed *is, const struct posed *was, int bone)
{
    const struct turn t = then(is->round[bone], undone(was->round[bone]));
    return 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / PI;
}

static void the_head_glides(void)
{
    enum { MOST = 15 };                                              /* degrees */
    static const int STAY_TURNED[] = { HEAD, UPPER_ARM, FOREARM, HAND, UPPER_ARM + RIGHT, FOREARM + RIGHT, HAND + RIGHT }, STAY[] = { ALL, CALF, FOOT, TOE, CALF + RIGHT, FOOT + RIGHT, TOE + RIGHT };
    struct result r = gliding("change 300-492 Eldreda chest,head,arms glide 0.5 15 comes 22 goes 22", "glides");
    double turned = 0, goes = 0, aside = 0, up = 0, tips = 0;
    for (int outfit = 0; outfit < 2; outfit++) {
        const double hips = up_and_down(&bouncing, outfit, ALL), was = up_and_down(&bouncing, outfit, HEAD), is = up_and_down(&r, outfit, HEAD);
        if (was < 0.9 * hips || is > 0.7 * was || is < 0.45 * was) printf("  her hips go %.4f m up and down, her head %.4f and now %.4f\n", hips, was, is);
        check(was >= 0.9 * hips, "her head went up and down with her hips");
        check(is <= 0.7 * was && is >= 0.45 * was, "and now goes clearly less far, by half at most as was said");
        for (int f = COMES; f <= GONE; f++) {
            const struct posed now = at_frame(&r, ELDREDA, outfit, f), before = at_frame(&bouncing, ELDREDA, outfit, f);
            const struct place head = off(now.at[HEAD], before.at[HEAD]);
            for (int i = 0; i < _countof(STAY_TURNED); i++) turned = fmax(turned, turned_by_degrees(&now, &before, STAY_TURNED[i]));
            for (int i = 0; i < _countof(STAY); i++) goes = fmax(goes, length_of(off(now.at[STAY[i]], before.at[STAY[i]])));
            aside = fmax(aside, hypot(head.x, head.z)), up = fmax(up, head.y), tips = fmax(tips, turned_by_degrees(&now, &before, SPINE2));
        }
    }
    if (turned > 0.05 || aside > 0.006 || up > 0.0005) printf("  head, arms or hands turn by %.3f degrees; the head goes %.4f m aside and %.4f up\n", turned, aside, up);
    check(turned <= 0.05, "head, arms and hands stay turned as they were");
    check(aside <= 0.006 && up <= 0.0005, "the head comes straight down, and is nowhere higher than it was");
    if (tips > MOST + 0.1 || tips < 5) printf("  her chest tips by %.2f degrees\n", tips);
    check(tips <= MOST + 0.1 && tips >= 5, "her chest tips for it, and no further than was said");
    if (goes > 0.00001) printf("  hips, legs or feet go %.6f m\n", goes);
    check(goes <= 0.00001, "hips, legs and feet go as they did");
    check(only_there(&r, ELDREDA, FIRST_LOW - BEAT / 2, GONE) && same_file(&r, &as_it_was, DRACAENE) && same_file(&r, &as_it_was, LINDVERNE), "and nobody else, and nothing outside, is changed");
    may_jerk = 0.006;                                                /* the bounce alone changes the way of her hips faster than the dance does */
    check(body_is_sound(&r, ELDREDA), "her bones are as long as they were, and nothing jumps");
    may_jerk = 0.005;
    free_result(&r);
}

static void what_cannot_be(void)
{
    check(refused("change 300-492 Eldreda chest,head,arms glide 0.5\n", "glide needs") && refused("change 300-492 Eldreda chest,head,arms glide 1.2 15\n", "glide needs") && refused("change 300-492 Eldreda chest,head,arms glide 0.5 30\n", "glide needs"), "glide wants to be told a share up to 1, and degrees up to 20");
    check(refused("change 300-492 Eldreda chest glide 0.5 15\n", "glide needs") && refused("change 300-492 Eldreda chest,head glide 0.5 15\n", "glide needs"), "and it is for chest, head and arms together");
}

int main(void)
{
    setvbuf(stdout, NULL, _IONBF, 0);
    make_them_move();
    make_her_bounce();
    the_head_glides();
    what_cannot_be();
    free_result(&bouncing);
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
