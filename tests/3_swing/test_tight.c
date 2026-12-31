/* test_tight.c: a short tight skirt: whether it lies on made-up dancers' thighs as the game's animators had it in clips of theirs, and is lifted off where a thigh goes elsewhere.
 * In:     build/tools/swing.exe, and made-up dancers who have a clip in which they sit down and one in which the skirt alone sways, and who lift one leg or both in the dance
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "tight"
#define EVEN_MORE_BONES FLAPS, BELT = FLAPS + 4,
#define EVEN_MORE_BUILT STRIP("Ctr_F_Flap_01", 0, 0.13), STRIP("Ctr_L_Flap_01", -0.18, 0), STRIP("Ctr_B_Flap_01", 0, -0.13), STRIP("Ctr_R_Flap_01", 0.18, 0), STRIP("Ctr_Belt_01", 0, 0.14),
#include "made_up_hanging.h"

/* In the clip both thighs go up, and what lies on them with them; all of it goes up her hips and gets shorter. */
enum { CLIP_FRAMES = 121 };
static const double SITS = 80, FLAP_UP = 0.05, FLAP_SHORTER = 0.2, FLAP_LONG = 0.15, FLAP_SWAYS = 10;    /* degrees; m and of 1, once she sits; m; degrees */
static int on_thighs(int b) { return b == FLAPS || b == BELT; }
static struct turn forwards(double degrees) { return round_about((struct place){ 1, 0, 0 }, -degrees); }
static struct turn as_seen(int b, struct turn in_room)       /* a bone turned so on the stage, as its parent sees it while that is as it was built */
{
    struct turn on = built[built[b].parent].round;
    return then(undone(on), then(in_room, then(on, built[b].turn)));
}
static uint32_t clips_of_flaps(int put)
{
    static const int MOVED[] = { THIGH, THIGH + RIGHT, FLAPS, FLAPS + 1, FLAPS + 2, FLAPS + 3, BELT };
    if (!put) return 2;
    put_clip("Breeze", 5, 1, UINT32_MAX, CLIP_FRAMES, 1, 0);    /* the front flap goes to and fro, and her thighs do not */
    put_track(1, FLAPS, CLIP_FRAMES);
    for (int f = 0; f < CLIP_FRAMES; f++) { struct turn t = as_seen(FLAPS, forwards(FLAP_SWAYS * sin(2 * 3.14159265358979 * f / (CLIP_FRAMES - 1)))); put_floats(4, &t.x); }
    put_clip("Sits", 5, 0, UINT32_MAX, CLIP_FRAMES, 2 + 3 * 5, 0);
    for (int i = 0; i < _countof(MOVED); i++) {
        int b = MOVED[i], flap = b >= FLAPS;
        put_track(1, (uint32_t)b, CLIP_FRAMES);
        for (int f = 0; f < CLIP_FRAMES; f++) { struct turn t = as_seen(b, forwards(SITS * f / (CLIP_FRAMES - 1) * (!flap || on_thighs(b)))); put_floats(4, &t.x); }
        if (!flap) continue;
        put_track(0, (uint32_t)b, CLIP_FRAMES);
        for (int f = 0; f < CLIP_FRAMES; f++) { struct place p = built[b].place; p.y += FLAP_UP * f / (CLIP_FRAMES - 1); put_floats(3, &p.x); }
        put_track(2, (uint32_t)b, CLIP_FRAMES);
        for (int f = 0; f < CLIP_FRAMES; f++) put_floats(3, (double[]){ 1 - FLAP_SHORTER * f / (CLIP_FRAMES - 1), 1, 1 });
    }
    return 2;
}
static uint32_t settings_for_flaps(int who, int moonlit, int put)
{
    double large = LARGER[who];
    (void)moonlit;
    if (!put) return 1;
    put_cloth("Her_Flaps", 8, 2, 0, 0, (double[]){ 1, 0.5, 0.5, 0.5 });
    for (int i = 0; i < 4; i++) put_line_of(who, 2 * i, FLAPS + i, 1, 1, (double[]){ -FLAP_LONG, 0, 0 }, STRIP_THICK, 0.2);
    for (int side = 0; side <= RIGHT; side += RIGHT) { put_number(THIGH + side); put_floats(8, (double[]){ 0, 0, 0, THIGH_THICK * large, -0.4 * large, 0, 0, THIGH_THICK * large }); }
    return 1;
}
#define HANGS_TIGHT "hangs Her_Flaps tight 16 0.85 0.8 22 0.012\nturns-with Ctr_Belt_01 Ctr_F_Flap_01\n"

/* They sit down halfway, stand, and lift the left leg alone, as in no clip. */
enum { SAT = 270, STANDS = 340, KICKS = 420 };
static const double HALFWAY = 40, KICKED = 75;               /* degrees */
static int sits_and_kicks(int who, int moonlit, int b, int f, struct turn *own)
{
    (void)who; (void)moonlit;
    if (b != THIGH && b != THIGH + RIGHT) return 0;
    double both_of_them = HALFWAY * (from_to(f, SAT - 20, SAT) - from_to(f, STANDS - 20, STANDS));
    *own = as_seen(b, forwards(both_of_them + (b == THIGH ? KICKED * from_to(f, KICKS, KICKS + 20) : 0)));
    return MOVES;
}

static double turned_forwards(const struct result *r, int who, int f, int bone)    /* degrees, for what was turned so on the stage */
{
    struct posed p = pose(r, who, 0, f);
    struct turn t = then(p.round[bone], undone(built[bone].round));
    return -2 * atan2(t.x, t.w) * 180 / 3.14159265358979;
}
static double in_thigh(const struct result *r, int who, int f)    /* m; the front flap, and halfway to the left one */
{
    struct posed p = pose(r, who, 0, f);
    struct place hip = p.at[THIGH], along = one_long(off(p.at[CALF], hip));
    double most = -1;
    for (int k = 10; k <= 20; k++) for (int over = 0; over <= 2; over++) {
        struct place ends[2];
        for (int i = 0; i < 2; i++) { const float *size = track_at(&r->dances[who][0], 2, FLAPS + i, f); ends[i] = ends_at(&p, FLAPS + i, (struct place){ -FLAP_LONG * size[0] * k / 20, 0, 0 }); }
        struct place at = off(sum(by(ends[0], 1 - over / 4.0), by(ends[1], over / 4.0)), hip);
        most = max(most, (THIGH_THICK + STRIP_THICK) * p.larger - length_of(off(at, by(along, min(max(times_each(at, along), 0), 0.4 * p.larger)))));
    }
    return most;
}

int main(void)
{
    settings_of = settings_for_flaps;
    more_clips = clips_of_flaps;
    first_sized = FLAPS;
    danced = sits_and_kicks;
    make_all();
    as_it_was = read_result("movement", "6_characters_and_dance");
    for (int who = 0; who < THREE; who++) of_her[who] = HANGS_TIGHT;
    write_text();
    check(run_on("dance.txt", "", "Two", "sits") == 0 && strstr(said, "5 bones swing"), "a tight skirt is worked out, with the belt on it");
    struct result r = carried("sits");

    /* Of 40 degrees: her thighs, as thick as they are, push out what hangs between the raised strip and those that stay down. */
    double off_turn = 0, off_size = 0, off_place = 0, half = HALFWAY / SITS;
    for (int i = 0; i <= 4; i++) for (int f = STANDS - 30; f <= STANDS + 60; f += 90) {    /* once she has sat a while, and once she has stood */
        double sits = f < STANDS ? half : 0;
        off_turn = max(off_turn, fabs(turned_forwards(&r, ELDREDA, f, FLAPS + i) - SITS * on_thighs(FLAPS + i) * sits));
        off_size = max(off_size, fabs(track_at(&r.dances[ELDREDA][0], 2, FLAPS + i, f)[0] - (1 - FLAP_SHORTER * sits)));
        off_place = max(off_place, fabs(track_at(&r.dances[ELDREDA][0], 0, FLAPS + i, f)[1] - (built[FLAPS + i].place.y + FLAP_UP * sits)));
    }
    if (off_turn > 8 || off_size > 0.02 || off_place > 0.006) printf("  %.2f degrees, %.4f of its size and %.4f m off\n", off_turn, off_size, off_place);
    check(off_turn <= 8, "where her thighs are as in a clip of hers each strip is turned as there");
    check(off_size <= 0.02 && off_place <= 0.006, "and as far up her hips, and as short");

    double deep = in_thigh(&r, ELDREDA, LAST), stood = in_thigh(&r, ELDREDA, STANDS + 60), was = in_thigh(&as_it_was, ELDREDA, LAST);
    if (deep > max(stood, 0) + 0.01) printf("  %.4f m in the thigh, %.4f as she stands\n", deep, stood);
    check(was > 0.04, "the test itself: the leg goes through the skirt as it was");
    check(deep <= max(stood, 0) + 0.01, "a leg that goes as in no clip lifts the skirt off");
    double lifted = turned_forwards(&r, ELDREDA, LAST, FLAPS), belt = turned_forwards(&r, ELDREDA, LAST, BELT);
    if (fabs(lifted - belt) > 3) printf("  %.1f and %.1f degrees\n", lifted, belt);
    check(lifted > 20 && fabs(lifted - belt) <= 3, "and the belt goes with the strip that it lies on");
    check(track_at(&r.dances[ELDREDA][0], 0, FLAPS, LAST)[2] > built[FLAPS].place.z + 0.002, "which comes away from her at the waist");
    check(else_as_it_was(&r, ELDREDA, FIRST, LAST), "nothing changes but what hangs, and that only in the section");

    check(run_on("dance.txt", "", "--frames 270-349 Two", "first") == 0 && run_on("out\\first\\dance.txt", "", "--frames 350-509 Two", "second") == 0 && run_on("dance.txt", "", "--frames 270-509 Two", "at-once") == 0, "one section after the other, and both at once");
    struct result parts = carried("second"), whole = carried("at-once");
    double apart = 0;
    for (int b = FLAPS; b <= BELT; b++) for (int f = FIRST; f <= LAST; f++) {
        apart = max(apart, turned_apart(&parts, &whole, ELDREDA, 0, f, b));
        for (uint32_t moves = 0; moves <= 2; moves += 2) for (int k = 0; k < 3; k++) apart = max(apart, 100 * fabs(track_at(&parts.dances[ELDREDA][0], moves, b, f)[k] - track_at(&whole.dances[ELDREDA][0], moves, b, f)[k]));
    }
    if (apart > 0.5) printf("  %.3f degrees or cm apart\n", apart);
    check(apart <= 0.5, "come to the same");

    for (int who = 0; who < THREE; who++) of_her[who] = HANGS_TIGHT "sways Breeze 0 0-700 by 1 comes 0 goes 0\n";
    write_text();
    check(run_on("dance.txt", "", "Two", "sways") == 0, "a line that has her clothes sway as in a clip is read");
    struct result sways = carried("sways");
    check(same_dances(&sways, &r), "and what her thighs carry stays with them, bit by bit");

    for (int who = 0; who < THREE; who++) of_her[who] = "hangs Her_Flaps tight 16 0.85 0.8 22 0.012\nturns-with Ctr_Belt_01 Ctr_F_Flab_01\n";
    write_text();
    check(run_on("dance.txt", "", "Two", "refused") && strstr(said, "Ctr_F_Flab_01"), "what is to turn with a bone that does not hang is told");
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
