/* test_leaps.c: whoever is carried over goes over the floor as a body can: evenly while in the air, and without a leap where one foot takes over from the other.
 * In:     build/tools/carry.exe; made-up figures, what is read of made-up dancers, and their outlines
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#define OWN_FOLDER "leaps"
#include "run_carry.h"
#include "made_up_outlines.h"
#include "../../src/2_carry/goes_out.h"

/* cm: how much somebody's bone goes quicker or slower towards the camera from one frame to the next, at most, between two moments of the section. */
static double sharpest(const struct result *r, int bone, double from, double to)
{
    double most = 0;
    for (int who = 0; who < THREE; who++) for (int f = frame_at(from); f < frame_at(to); f++)
        most = max(most, fabs(bone_at(r, who, 0, f + 1, bone).z - 2 * bone_at(r, who, 0, f, bone).z + bone_at(r, who, 0, f - 1, bone).z));
    return most * 100;
}

/* In the air the reading has them 6 in 100 further away for a quarter of a second, as it does when it sees no shoe on the floor. They come up by 30 cm for half a second. */
static void a_leap(void)
{
    they = (struct changes){ .leaps = 0.3, .wrong_away = 0.06, .wrong_from = 2.22, .wrong_until = 2.47 };
    write_readings();
    check(carry("leap") == 0, "a section with a leap in it is carried over");
    struct result r = carried("leap");
    double most = 0, up = 0;
    for (int who = 0; who < THREE; who++) {
        struct place from = bone_at(&r, who, 0, frame_at(LEAPS_FROM), PELVIS), to = bone_at(&r, who, 0, frame_at(LEAPS_UNTIL), PELVIS);
        for (int f = frame_at(LEAPS_FROM); f <= frame_at(LEAPS_UNTIL); f++) {
            double gone = (double)(f - frame_at(LEAPS_FROM)) / (frame_at(LEAPS_UNTIL) - frame_at(LEAPS_FROM));
            most = max(most, fabs(bone_at(&r, who, 0, f, PELVIS).z - from.z - (to.z - from.z) * gone));
        }
        double high = bone_at(&r, who, STORED, frame_at((LEAPS_FROM + LEAPS_UNTIL) / 2), TOE).y - bone_at(&r, who, STORED, frame_at(LEAPS_FROM) - 3, TOE).y;
        if (who != LINDVERNE) up = up ? min(up, high) : high;    /* she comes out from behind another just before it, and how high she was there is a guess */
    }
    double leg = length_of(off(built[CALF].at, built[THIGH].at)) + length_of(off(built[FOOT].at, built[CALF].at));
    double sharp = sharpest(&r, PELVIS, LEAPS_FROM, LEAPS_UNTIL);
    free_result(&r);
    printf("  in the air the hips are at most %.1f cm off their even way over the floor, and go by %.2f cm a frame quicker or slower; the feet come up %.0f cm, of 30 for a leg of 80 cm; this one is %.0f cm\n", most * 100, sharp, up * 100, leg * 100);
    check(most < 0.02 && sharp < 0.5, "whoever leaps goes on evenly over the floor, however far away the reading has them there");
    check(up > 0.9 * 0.3 * leg / 0.8, "and comes up as high as the dancer, for the length of their legs");
    they = (struct changes){ 0 };
}

/* The left foot lifts as the right one lands 10 cm further back, which the reading has elsewhere from then on: what the one shoe says of all of the dancer is not what the other says. */
static void one_foot_takes_over(void)
{
    they = (struct changes){ .at_once = 0.15, .right_back = 0.1, .right_further = 0.2 };
    write_readings();
    write_camera_moves();                                    /* only with these are the soles looked at */
    write_outlines_of_soles();
    check(carry("takes-over") == 0 && strstr(said, "their soles where these stand"), "a change of feet goes by the soles of the shoes");
    struct result r = carried("takes-over");
    double left = sharpest(&r, TOE, 1, 2.6), right = sharpest(&r, TOE + RIGHT, 1, 2.6), hips = sharpest(&r, PELVIS, 1, 2.6);
    /* while they stand on both feet the right shoe says 20 cm less and the left one nothing, so all of the dancer comes 10 nearer as the right one lands, and stays there while the left one steps */
    double ahead = 0, sways = 0;
    for (int who = 0; who < THREE; who++) {
        double before = bone_at(&r, who, 0, frame_at(0.7), TOE + RIGHT).z - bone_at(&r, who, 0, frame_at(0.7), TOE).z, least = 1e9, most = -1e9;
        ahead = max(ahead, fabs(bone_at(&r, who, 0, frame_at(2.4), TOE + RIGHT).z - bone_at(&r, who, 0, frame_at(2.4), TOE).z - before + 0.1 * atof(STUDIO_LARGER)));
        for (int f = frame_at(1.6); f <= frame_at(2.5); f++) { double z = bone_at(&r, who, 0, f, PELVIS).z; least = min(least, z); most = max(most, z); }
        sways = max(sways, most - least);
    }
    free_result(&r);
    printf("  a shoe that is read 20 cm too far away ends %.1f cm off, and the hips go to and fro by %.1f cm meanwhile\n", ahead * 100, sways * 100);
    printf("  where one foot takes over from the other the left one goes %.2f cm a frame quicker or slower towards the camera, the right one %.2f and the hips %.2f\n", left, right, hips);
    check(left < 2 && right < 2 && hips < 0.4, "no foot leaps where one takes over from the other");
    check(ahead < 0.03, "each foot gets what its own shoe says, not the other one's");
    check(sways < 0.05, "and the body stays where it is, whichever foot stands");
    remove_outlines();
    remove_file(L"camera-moves.txt");
    they = (struct changes){ 0 };
}

/* m: how high the left foot comes as it steps back, from 2.7 to 3.1 s. */
static double steps_back(const char *into)
{
    check(carry(into) == 0, "a section with steps in it is carried over");
    struct result r = carried(into);
    double high = 0;
    for (int f = frame_at(2.7); f <= frame_at(3.1); f++) high = max(high, bone_at(&r, DRACAENE, STORED, f, TOE).y - bone_at(&r, DRACAENE, STORED, frame_at(2.4), TOE).y);
    free_result(&r);
    return high;
}
/* A foot counts as standing until it is well off the floor, and is held down until then. That must not lower all of the step that follows. */
static void a_step_as_high_as_it_was(void)
{
    write_readings();
    double as_read = steps_back("steps");
    of_her[DRACAENE] = "foot 400-438 left stands\n";        /* it lifts at 432, and is half up at 438 */
    double held = steps_back("steps-late");
    of_her[DRACAENE] = "";
    printf("  a step that comes up %.1f cm comes up %.1f cm if the foot is held down until it is half up\n", as_read * 100, held * 100);
    check(as_read > 0.07 && held > 0.85 * as_read, "a step is as high as the dancer's, however long the foot is held to the floor before");
}

/* They go up onto their toes and leap, and there a foot points down steeply, more so than the floor lets it. The floor lets go of it as it lifts, but not all at once. */
static void a_foot_is_let_go(void)
{
    double sharp = 0, before = 0;
    they = (struct changes){ .leaps = 0.4, .on_tip = 95, .on_both = 1, .tips_sooner = 0.2 };
    write_readings();
    check(carry("kick") == 0, "a leap off the toes is carried over");
    struct result r = carried("kick");
    for (int f = frame_at(1.95); f < frame_at(2.35); f++) {
        struct posed p = pose(&r, DRACAENE, STORED, f), q = pose(&r, DRACAENE, STORED, f + 1);
        struct turn by_now = then(q.round[FOOT + RIGHT], undone(p.round[FOOT + RIGHT]));    /* the right one: the left one has hardly come down */
        double goes_round = 2 * atan2(sqrt(by_now.x * by_now.x + by_now.y * by_now.y + by_now.z * by_now.z), fabs(by_now.w)) * 180 / 3.14159265358979;
        if (f > frame_at(1.95)) sharp = max(sharp, fabs(goes_round - before));
        before = goes_round;
    }
    printf("  a foot that is lifted fast turns by at most %.1f degrees a frame quicker or slower\n", sharp);
    check(sharp < 3.4, "a foot does not snap round as the floor lets go of it");
    free_result(&r);
    they = (struct changes){ 0 };
    write_readings();
}

/* A hand is asked for what goes away from its shoulder, all as fast, until the arm is far too short. */
static void an_arm_runs_out(void)
{
    static const double PART = 0.2, GOES = 0.015, STRAIGHT = 4;    /* m that the upper arm and the forearm are long, each; m a frame; degrees that an elbow stays bent */
    static const double DEGREES_OF_ONE = 57.29577951308232;
    double most = 2 * PART * cos(STRAIGHT / 2 / DEGREES_OF_ONE), bent[3] = { 0 }, sharp = 0;
    for (int f = 0; f < 20; f++) {
        bent[0] = bent[1], bent[1] = bent[2];
        bent[2] = 2 * acos(goes_out(0.25 + f * GOES, most) / (2 * PART)) * DEGREES_OF_ONE;
        if (f > 1) sharp = max(sharp, fabs(bent[2] - 2 * bent[1] + bent[0]));
    }
    printf("  as an arm runs out its elbow opens by at most %.1f degrees a frame quicker or slower\n", sharp);
    check(sharp < 8 && bent[2] < 20, "a forearm does not snap as the arm runs out");
}

int main(void)
{
    make_all();
    remove_outlines();
    remove_file(L"camera-moves.txt");
    a_leap();
    one_foot_takes_over();
    a_step_as_high_as_it_was();
    a_foot_is_let_go();
    an_arm_runs_out();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
