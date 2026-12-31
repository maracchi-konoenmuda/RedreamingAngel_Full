/* test_bearing.c: puts each fault of how she holds herself once into a made-up dance: the knee she stands on, hips that are too low, a body that is not over the feet, legs too far apart, a face
 *                 that looks another way, eyes that stay aside, and a chin that is too high.
 * In:     build/tools/check.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define FOLDER "build\\tests\\bearing"
#include "run_check.h"

static const char STANDS[] = "The knee she stands on", HEIGHT[] = "Hips higher or lower", OVER[] = "Hips and chest elsewhere over the feet", APART[] = "Legs further apart", LOOKS[] = "Faces turned", EYES[] = "Eyes that stay aside", CHIN[] = "Chins too high";
enum { FROM = 320, UNTIL = 380 };                       /* frames of the dance, in the second section */

static void begin(void)
{
    nothing_wrong();
    they_dance_the_same();
    memset(unsure, 0, sizeof unsure);
    more_text = STUDIO_LINE FLOOR_LINE READING_LINE;
}
static int look_at_it(void)
{
    write_reading();
    return look("2");
}
static int is_well(const char *check) { return says("ok ", check, ""); }

static void lifts_foot(int who, enum bone foot)    /* and its toes, which are the bone after it */
{
    aside(who, foot, FROM - 5, UNTIL + 5, 0, 0.12, 0);
    aside(who, foot + 1, FROM - 5, UNTIL + 5, 0, 0.12, 0);
}

static void standing_knee(void)
{
    begin();
    lifts_foot(LINDVERNE, L_FOOT);
    they_dance_the_same();
    aside(ELDREDA, L_CALF, FROM, UNTIL, -0.12, 0, 0);
    aside(LINDVERNE, L_CALF, FROM, UNTIL, -0.12, 0, 0);
    aside(DRACAENE, L_CALF, FROM, UNTIL, 0, 0, 0.12);
    check(look_at_it() == FAULTS && names("bent by 33, the dancer's by 0", "Eldreda's left knee, which she stands on", FROM, UNTIL, 2), "a standing knee that is bent where the dancer's is straight is named, with both");
    check(!says("which she stands on", "Lindverne's left knee", ""), "a knee whose foot is in the air is not");
    check(!says("which she stands on", "Dracaene's left knee", ""), "nor one that is bent only in depth, where the picture shows the dancer's");

    begin();
    aside(ELDREDA, L_CALF, FROM, FROM + 7, -0.12, 0, 0);    /* 0.1 s */
    aside(LINDVERNE, L_CALF, FROM, UNTIL, -0.05, 0, 0);     /* 14 degrees */
    check(look_at_it() != CANNOT && is_well(STANDS), "a moment is not enough, nor a little");
}

/* All above the knees 10 cm lower, and the knees to the front, so that the legs keep their length. */
static void crouches(int who)
{
    for (int b = PELVIS; b < BONES; b++) {
        if (b == L_CALF || b == R_CALF || b == L_FOOT || b == R_FOOT || b == L_TOE || b == R_TOE) continue;
        aside(who, b, FROM, UNTIL, 0, -0.1, 0);
    }
    aside(who, L_CALF, FROM, UNTIL, 0, -0.05, 0.196);
    aside(who, R_CALF, FROM, UNTIL, 0, -0.05, 0.196);
}
static void leans(int who, double by)    /* everything above the knees goes aside, and the knees half as far */
{
    for (int b = PELVIS; b < BONES; b++) {
        if (b == L_FOOT || b == R_FOOT || b == L_TOE || b == R_TOE) continue;
        aside(who, b, FROM, UNTIL, b == L_CALF || b == R_CALF ? by / 2 : by, 0, 0);
    }
}
static void hips_and_chest(void)
{
    begin();
    crouches(LINDVERNE);
    they_dance_the_same();
    crouches(ELDREDA);
    check(look_at_it() == FAULTS && names("lower over the lower foot than the dancer's", "Eldreda's hips", FROM, UNTIL, 2), "hips that are 10 cm too low are named");
    check(!says("over the lower foot", "Lindverne", ""), "not those of one whose dancer crouches too");
    check(is_well(OVER) && is_well(APART), "and she is over her feet all the same");

    begin();
    leans(ELDREDA, 0.15);                               /* to the audience's right, which is the left of the picture */
    leans(LINDVERNE, 0.06);
    for (int b = SPINE; b < BONES; b++) if (b < L_THIGH || (b > L_TOE && b < R_THIGH) || b > R_TOE) aside(DRACAENE, b, FROM, UNTIL, 0, 0, -0.25);
    check(look_at_it() == FAULTS && names("further to the left of the picture over the feet than the dancer's", "Eldreda's hips", FROM, UNTIL, 2), "hips that are 15 cm aside of where the dancer's are over the feet are named, with the side");
    check(names("further to the left of the picture", "Eldreda's chest", FROM, UNTIL, 2), "and the chest that goes with them");
    check(names("further to the back over the feet than the dancer's", "Dracaene's chest", FROM, UNTIL, 2) && !says("over the feet", "Dracaene's hips", ""), "and a chest that alone is too far back");
    check(!says("over the feet than", "Lindverne", ""), "but not 6 cm");
}

static void legs_apart(void)
{
    begin();
    aside(ELDREDA, L_CALF, FROM, UNTIL, -0.03, 0, 0);
    aside(ELDREDA, R_CALF, FROM, UNTIL, 0.03, 0, 0);
    aside(LINDVERNE, L_CALF, FROM, UNTIL, 0.03, 0, 0);
    aside(LINDVERNE, R_CALF, FROM, UNTIL, -0.03, 0, 0);
    for (int b = R_FOOT; b <= R_TOE; b++) aside(DRACAENE, b, FROM, UNTIL, 0.06, 0, 0);
    check(look_at_it() == FAULTS && names("% of a leg apart, the dancer's 24", "Eldreda's knees", FROM, UNTIL, 2), "knees that are 6 cm further apart than the dancer's are named");
    check(!says("of a leg apart", "Lindverne's knees", ""), "closer together is no fault");
    check(names("% of a leg apart, the dancer's 24", "Dracaene's feet", FROM, UNTIL, 2) && !says("of a leg apart", "Dracaene's knees", ""), "and feet for themselves");
}

static void their_eyes_look(int who, double degrees)    /* round y, as turn_aside turns */
{
    const double s = sin(degrees * 3.14159265358979 / 180) * 0.03, c = cos(degrees * 3.14159265358979 / 180) * 0.03;
    for (int f = FROM; f <= UNTIL; f++) {
        theirs[who][L_EYE_SEEN][f][0] = (float)-c; theirs[who][L_EYE_SEEN][f][2] = (float)(HERS[L_EYE].at[2] + s);
        theirs[who][R_EYE_SEEN][f][0] = (float)c; theirs[who][R_EYE_SEEN][f][2] = (float)(HERS[R_EYE].at[2] - s);
    }
}
static void faces(void)
{
    begin();
    turn_aside(ELDREDA, HEAD_TURNS, FROM, UNTIL, 40);
    turn_aside(ELDREDA, EYES_TURN, FROM, UNTIL, 40);
    turn_aside(LINDVERNE, HEAD_TURNS, FROM, UNTIL, -40);
    turn_aside(LINDVERNE, EYES_TURN, FROM, UNTIL, -40);
    their_eyes_look(LINDVERNE, -40);
    turn_aside(DRACAENE, HEAD_TURNS, FROM, UNTIL, 12);
    turn_aside(DRACAENE, EYES_TURN, FROM, UNTIL, 12);
    check(look_at_it() == FAULTS && names("40.0 degrees", "Eldreda, the dancer to 0, she to -40", FROM, UNTIL, 2), "a face that looks 40 degrees to the left of the picture, where the dancer looks at the camera, is named with both ways");
    check(!says("degrees", "Lindverne, the dancer to", "") && !says("degrees", "Dracaene, the dancer to", ""), "not one that looks where the dancer does, nor one that is a little off");
    check(is_well(EYES), "and eyes that go with the head are not aside in it");

    read_without_eyes = 1;
    check(look_at_it() != CANNOT && says("NOT ", LOOKS, "") && says("not looked at", "as the reading has no eyes", ""), "without eyes in the reading nobody can tell, and it says so");
    write_reading_again();
    read_without_eyes = 0;
    write_reading();
    more_text = STUDIO_LINE FLOOR_LINE JOINED_READING_LINES;
    check(look("2") != CANNOT && says("NOT ALL SEEN", LOOKS, "") + says("FAULT", LOOKS, "") && says("as the reading has no eyes", "Eldreda, both outfits, 0:06.33", ""), "and if one of two readings has none, of the frames that go by that one");
}

static void eyes(void)
{
    begin();
    turn_aside(ELDREDA, EYES_TURN, FROM, UNTIL, 7);
    turn_aside(LINDVERNE, EYES_TURN, FROM, FROM + 19, 7);    /* 0.3 s */
    turn_aside(DRACAENE, EYES_TURN, FROM, UNTIL, -5);
    check(look_at_it() == FAULTS && names("7.0 degrees", "Eldreda, to her own right", FROM, UNTIL, 0), "eyes that stay aside for a second are named, with the side");
    check(!says("degrees", "Lindverne, to her own", "") && !says("degrees", "Dracaene, to her own", ""), "not a glance, nor eyes that are only a little aside");
    check(is_well(LOOKS), "and her face looks where it did");

    begin();
    without_eyes = 1;
    write_dancers();
    check(look_at_it() != CANNOT && says("NOT ", EYES, "") && says("not looked at", "she has no eyes that turn", ""), "one without eyes that turn is not looked at, and it is said");
    without_eyes = 0;
    write_dancers();
}

static void tips_back(int who, int first, int last, double degrees)
{
    for (int f = first; f <= last; f++) {
        turned[who][HEAD_TURNS][f][0] = (float)-sin(degrees * 3.14159265358979 / 360);
        turned[who][HEAD_TURNS][f][3] = (float)cos(degrees * 3.14159265358979 / 360);
    }
}
static void chins(void)
{
    begin();
    tips_back(ELDREDA, FROM, UNTIL, 38);
    tips_back(LINDVERNE, FROM, UNTIL, 31);
    tips_back(DRACAENE, FROM, FROM + 4, 50);
    tips_back(DRACAENE, FROM + 20, FROM + 25, 40);
    tips_back(DRACAENE, FROM + 40, UNTIL, -45);
    check(look_at_it() == FAULTS && names("38.0 degrees", "Eldreda, tipped back; no line moves it", FROM, UNTIL, 0), "a head that is tipped back so far that a smile looks like a sneer is named");
    check(!says("degrees", "Lindverne, tipped back", ""), "not one that is tipped back as far as in the accepted sections");
    check(names("40.0 degrees", "Dracaene, tipped back; no line moves it", FROM + 20, FROM + 25, 0) && !says("50.0 degrees", "Dracaene", "") && !says("45.0 degrees", "Dracaene", ""), "nor a jerk of a moment, nor one that looks down");
    more_text = "";
    check(look("2") == FAULTS && names("38.0 degrees", "Eldreda, tipped back; no line moves it", FROM, UNTIL, 0), "and it needs no video");
}

int main(void)
{
    make_folders();
    write_dancers();
    write_camera();
    write_outlines(0);
    begin();
    check(look_at_it() == ALL_WELL && is_well(STANDS) && is_well(HEIGHT) && is_well(OVER) && is_well(APART) && is_well(LOOKS) && is_well(EYES) && is_well(CHIN), "where they hold themselves as their dancers do, all is well");
    standing_knee();
    hips_and_chest();
    legs_apart();
    faces();
    eyes();
    chins();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
