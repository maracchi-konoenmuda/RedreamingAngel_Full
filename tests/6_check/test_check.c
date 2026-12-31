/* test_check.c: puts each fault once into a made-up dance in which nothing is wrong, and sees whether the check names it, its dancer and its moment.
 * In:     build/tools/check.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "run_check.h"

static void soles(void)
{
    nothing_wrong();
    aside(LINDVERNE, R_TOE, 100, 129, 0, -0.02, 0);    /* the shoe hangs on it */
    check(look("1") == FAULTS, "a sole in the floor is a fault");
    check(says("2.0 cm", "Lindverne's right shoe, default outfit", "frames 130 to 159") && says("0:02.17 to 0:02.65", "Lindverne's right shoe", ""), "and named with its moment, as the timeline counts");
    check(says("2.3 cm", "Lindverne's right shoe, Moonlit", "frames 130 to 159"), "in Moonlit it is as deep as those shoes are lower");
    check(!says("Eldreda's", "shoe", "frames") && !says("left shoe", "frames", ""), "and no other shoe is");
}

static void arms_in_clothes(void)
{
    nothing_wrong();
    aside(DRACAENE, L_HAND, 200, 219, 0.33, 0, 0);    /* 12 cm from her middle, and the skirt is 20 cm out, 24 in Moonlit */
    aside(DRACAENE, R_HAND, 230, 231, -0.33, 0, 0);
    check(look("One") == FAULTS, "a hand in the skirt is a fault");
    check(names("8.0 cm", "Dracaene's left arm, default outfit", 200, 219, 0) && names("12.0 cm", "Dracaene's left arm, Moonlit", 200, 219, 0), "and named in both outfits, each by its own skirt");
    check(says("too short to count: 8.0 cm", "Dracaene's right arm, default outfit", "frames 260 to 261"), "two frames are too short to count, but are told");
    check(says("2 FAULTS", "Arms in clothes", ""), "and do not count");
    check(says("ok", "Soles in the floor", ""), "what is well is said to be");
    more_text = "takes-off Skirt\n";
    look_again("One");
    check(!names("8.0 cm", "Dracaene's left arm, default outfit", 200, 219, 0) && names("12.0 cm", "Dracaene's left arm, Moonlit", 200, 219, 0), "a hand cannot be in a skirt that she has taken off, but in that of Moonlit");
    more_text = "";
}

static void jumps(void)
{
    nothing_wrong();
    turn_from(ELDREDA, HAIR_TURNS, 150, 60);
    turn_from(LINDVERNE, HAIR_TURNS, 50, 60);
    turn_from(LINDVERNE, HAIR_TURNS, 67, 0);    /* back again, 15 frames after the first jump is over */
    turn_from(DRACAENE, RIBBON_TURNS, 400, -55);
    turn_from(DRACAENE, SKIRT_TURNS, 100, 45);
    check(look("1") == FAULTS && names("60.0 degrees", "Eldreda, Ctr_Hair_01, both outfits", 149, 150, 0), "hair that jumps is named with its bone");
    check(names("60.0 degrees", "Lindverne, Ctr_Hair_01, both outfits", 49, 67, 0), "two jumps within a quarter of a second are told as one");
    check(!says("Dracaene, Ctr_", "frame", ""), "a skirt that turns within the limit is not; nor is what lies in another section");
    check(look("2") == FAULTS && names("55.0 degrees", "Dracaene, Ctr_Ribbon_01, Moonlit", 399, 400, 0), "what only Moonlit has is looked at too");
    nothing_wrong();
    turn_from(DRACAENE, SKIRT_TURNS, 100, 60);
    check(look("1") == FAULTS && names("60.0 degrees", "Dracaene, Ctr_Skirt_01, both outfits", 99, 100, 0), "a skirt that jumps is named");
    more_text = "takes-off Skirt\n";
    check(look_again("1") == FAULTS && names("60.0 degrees", "Dracaene, Ctr_Skirt_01, Moonlit", 99, 100, 0), "but if she has taken it off, only that of Moonlit");
    more_text = "";
    nothing_wrong();
    for (int f = 200; f < FRAMES; f += 2) turn_only(LINDVERNE, HAIR_TURNS, f, 40);
    check(look("2") == FAULTS && says("80.0 degrees", "Lindverne, Ctr_Hair_01, both outfits", ""), "hair that flips to and fro all the time jumps, though it goes equally fast");

    nothing_wrong();
    turn_from(ELDREDA, HAIR_TURNS, 150, 60);
    for (int f = 0; f < FRAMES; f++) own_hair[f][3] = 1;    /* it does not turn */
    has_own_hair = 1;
    check(look("1") == FAULTS && names("60.0 degrees", "Eldreda, Ctr_Hair_01, default outfit", 149, 150, 0) && !says("60.0 degrees", "both outfits", ""),
          "hair that jumps in the default outfit alone is not said to jump in Moonlit, which has a movement of its own for it");
    has_own_hair = 0;

    nothing_wrong();
    aside(LINDVERNE, ALL_OF_HER, 270, FRAMES - 1, 0, 0, 0.12);    /* the first frame of the second section is 240 */
    check(look("2") == FAULTS && names("12.0 cm", "Lindverne, Bip002, both outfits", 269, 270, 0), "a dancer who is suddenly elsewhere is named");
    aside(LINDVERNE, ALL_OF_HER, 240, 269, 0, 0, 0.12);
    check(look("1") == FAULTS && look("2") == FAULTS && says("12.0 cm", "Lindverne, Bip002, both outfits", "frames 269 to 270"), "and where two sections are joined, in both of them");

    nothing_wrong();
    aside(ELDREDA, ALL_OF_HER, 270, FRAMES - 1, 0.04, 0, 0);
    for (int b = L_FOOT; b <= L_TOE; b++) aside(ELDREDA, b, 270, FRAMES - 1, 0.04, 0, 0);
    check(look("2") == FAULTS && names("8.0 cm", "Eldreda's left foot, both outfits", 269, 270, 0) && says("1 FAULT ", "Jumps of feet", ""), "a foot that leaps is named, though each bone that takes it there goes only half as far");
    check(says("ok ", "bones that go faster or slower", ""), "and that is no jump of a bone");
}

static void raise(int who, int side, int first, int last)    /* the upper arm so far up that a shoulder goes up by 20 degrees with it */
{
    double x = 0.3 * sin(120 * 3.14159265358979 / 180), y = 0.15;
    enum bone upper = side ? R_UPPER_ARM : L_UPPER_ARM, fore = side ? R_FOREARM : L_FOREARM;
    for (int f = first; f <= last; f++) {
        way[who][fore][f][0] = (float)(HERS[upper].at[0] + (side ? x : -x));
        way[who][fore][f][1] = (float)(HERS[upper].at[1] + y);
    }
}
static void shoulders(void)
{
    nothing_wrong();
    for (int side = 0; side < 2; side++) raise(DRACAENE, side, 220, 259);
    double up = 6 * 3.14159265358979 / 180, lies = asin(-0.05 / hypot(0.18, 0.05)), out = hypot(0.18, 0.05);    /* the right one goes along by 6 degrees */
    for (int f = 220; f < 260; f++) for (int b = R_UPPER_ARM; b <= R_FOREARM; b++) {
        way[DRACAENE][b][f][0] += (float)(out * (cos(lies + up) - cos(lies)));
        way[DRACAENE][b][f][1] += (float)(out * (sin(lies + up) - sin(lies)));
    }
    check(look("1") == FAULTS && names("20.0 degrees", "Dracaene's left shoulder, both outfits", 220, 239, 20), "a shoulder that stays down under a raised arm is named");
    check(!says("Dracaene's right shoulder", "frames", ""), "one that goes up with it is not");

    nothing_wrong();
    raise(LINDVERNE, 0, 20, 219);
    for (int f = 20; f < 220; f++) if (f < 100 || f >= 150) for (int b = L_UPPER_ARM; b <= L_FOREARM; b++) {    /* it goes along too, but for a while in the middle */
        way[LINDVERNE][b][f][0] -= (float)(out * (cos(lies + up) - cos(lies)));
        way[LINDVERNE][b][f][1] += (float)(out * (sin(lies + up) - sin(lies)));
    }
    check(look("1") == FAULTS && names("20.0 degrees", "Lindverne's left shoulder, both outfits", 100, 149, 2), "one that sinks while the arm stays up is named for that while");
}

static void bent_feet(void)
{
    nothing_wrong();
    for (int f = 0; f < FRAMES; f++) turn_only(LINDVERNE, L_FOOT_TURNS, f, f < 100 ? f * 0.7 : f < 200 ? 70 : fmax(70 - (f - 200) * 0.7, 0));    /* 60 degrees at 86 and 214 */
    turn_from(DRACAENE, R_FOOT_TURNS, 0, -58);
    turn_from(ELDREDA, R_FOOT_TURNS, 0, -65);
    check(look("1") == FAULTS && names("70.0 degrees", "Lindverne's left foot, both outfits", 86, 214, 1), "a foot that is bent on its shin further than feet go is named");
    check(names("65.0 degrees", "Eldreda's right foot, both outfits", 0, FRAMES - 1, 0), "whichever way it is bent, and either foot");
    check(!says("Dracaene's right foot", "degrees", "frames") && !says("Dracaene's left foot", "degrees", "frames"), "one that is bent as far as feet go is not, nor one that is not bent");
}

static void steps(void)
{
    nothing_wrong();
    for (int f = 100; f < FRAMES; f++) {
        double along = f < 120 ? (f - 100) / 20.0 : 1, up = f < 120 ? 0.06 * sin(along * 3.14159265358979) : 0;
        way[ELDREDA][L_TOE][f][0] -= (float)(0.4 * along);
        way[ELDREDA][R_TOE][f][0] += (float)(0.4 * along);
        way[ELDREDA][R_TOE][f][1] += (float)up;
    }
    check(look("1") == FAULTS && names("100.0 % of the way", "Eldreda's left foot, both outfits", 100, 119, 4), "a foot that goes along the floor is named");
    check(!says("Eldreda's right foot", "%", ""), "one that steps is not");
}

static void two_of_them(void)
{
    nothing_wrong();
    aside(DRACAENE, ALL_OF_HER, 170, 189, 0.6, 0, -0.45);
    check(look("1") == FAULTS && names("56.6 cm", "Eldreda and Dracaene, both outfits", 170, 189, 0), "two who are too near are named");

    nothing_wrong();
    for (int b = R_HAND; b <= R_FINGER; b++) {
        aside(LINDVERNE, b, 60, 66, 0.5, 0.2, 0.85);       /* the hand 5 cm beside the other's spine, the fingers 3 */
        aside(LINDVERNE, b, 120, 126, 0.285, 0.325, 0.85);    /* to the middle of her upper arm */
    }
    check(look("1") == FAULTS && names("14.0 cm", "Lindverne's right arm and Dracaene's trunk", 60, 66, 0), "a hand in another's trunk is named");
    check(names("6.0 cm", "Lindverne's right arm and Dracaene's left arm", 120, 126, 0), "and one in another's upper arm");

    nothing_wrong();
    for (int f = 60; f < 67; f++) for (int b = R_UPPER_ARM; b <= R_FINGER; b++) {                      /* from one side of the other's chest to its other side */
        static const double ACROSS[] = { -0.4, 0.4, 0.7, 0.8 };
        way[LINDVERNE][b][f][0] = (float)(1 + ACROSS[b - R_UPPER_ARM]);
        way[LINDVERNE][b][f][1] = 1.2f;
        way[LINDVERNE][b][f][2] = 0.85f;
    }
    check(look("1") == FAULTS && names("17.0 cm", "Lindverne's right arm and Dracaene's trunk", 60, 66, 0), "an upper arm in another's trunk is named too");
}

static void hands_held(void)
{
    nothing_wrong();
    for (int b = R_HAND; b <= R_FINGER; b++) aside(LINDVERNE, b, 60, 66, 0.1, 0, 0.85);    /* where the other's left hand is */
    check(look("1") == FAULTS && names("6.0 cm", "Lindverne's right arm and Dracaene's left arm", 60, 66, 0), "a hand in another's hand is named");
    more_text = "hold-hands 85-100\n";
    look("1");
    check(says("NOT ALL SEEN", "Arms in another dancer", "") && says("not looked at", "they hold hands", "0:01.42 to 0:01.67"), "but not where they hold hands; there it says that it did not look");
    more_text = "";
}

/* ---- Each of them, one after another in one dance ---- */

static const char *const SIDE_NAMES[] = { "left", "right" };
static int first_of(int turn) { return 5 + turn * 9; }              /* the frames of each turn; all lie in the first section */
static int last_of(int turn) { return first_of(turn) + 4; }

static void every_dancer(void)
{
    int found = 0, turn = 0;
    char who[128];
    nothing_wrong();
    for (int d = 0; d < THREE; d++) for (int side = 0; side < 2; side++, turn++) {
        aside(d, side ? R_TOE : L_TOE, first_of(turn), last_of(turn), 0, -0.02, 0);
        aside(d, side ? R_HAND : L_HAND, first_of(turn), last_of(turn), side ? -0.33 : 0.33, 0, 0);
        raise(d, side, 60 + 30 * turn, 79 + 30 * turn);
    }
    for (int d = 0; d < THREE; d++) turn_from(d, HAIR_TURNS, 60 + 40 * d, 60);
    look("1");
    turn = 0;
    for (int d = 0; d < THREE; d++) for (int side = 0; side < 2; side++, turn++) {
        sprintf_s(who, sizeof who, "%s's %s shoe, default outfit", MADE_UP[d].name, SIDE_NAMES[side]);
        found += names("2.0 cm", who, first_of(turn), last_of(turn), 0);
        sprintf_s(who, sizeof who, "%s's %s arm, default outfit", MADE_UP[d].name, SIDE_NAMES[side]);
        found += names("8.0 cm", who, first_of(turn), last_of(turn), 0);
        sprintf_s(who, sizeof who, "%s's %s shoulder", MADE_UP[d].name, SIDE_NAMES[side]);
        found += names("20.0 degrees", who, 60 + 30 * turn, 79 + 30 * turn, 10);
    }
    for (int d = 0; d < THREE; d++) found += names("60.0 degrees", MADE_UP[d].name, 59 + 40 * d, 60 + 40 * d, 0);
    check(found == 21, "both shoes, arms and shoulders and the hair of every dancer are looked at");
}

/* Puts a hand of one to where a joint of the other is. */
static void reach(int who, int side, int other, enum bone to, int turn)
{
    enum bone hand = side ? R_HAND : L_HAND;
    for (int b = hand; b <= hand + 1; b++)
        aside(who, b, first_of(turn), last_of(turn), MADE_UP[other].mark[0] - MADE_UP[who].mark[0] + HERS[to].at[0] - HERS[hand].at[0], HERS[to].at[1] - HERS[hand].at[1],
              MADE_UP[other].mark[1] - MADE_UP[who].mark[1] + HERS[to].at[2] - HERS[hand].at[2]);
}
/* Has every arm reach for that part of every other, and counts how many are named in their own moment. to: on the left and on the right. */
static int reach_all(const char *part, const enum bone to[2], int sides, int *turns)
{
    char who[128];
    int found = 0, is_arm = !strcmp(part, "arm");
    *turns = 0;
    for (int again = 0; again < 2; again++) {
        int turn = 0;
        if (again) look("1"); else nothing_wrong();
        for (int a = 0; a < THREE; a++) for (int b = is_arm ? a + 1 : 0; b < THREE; b++) for (int side = 0; side < 2 && a != b; side++) for (int k = 0; k < sides; k++, turn++) {
            if (!again) { reach(a, side, b, to[k], turn); continue; }
            if (sides == 2) sprintf_s(who, sizeof who, "%s's %s arm and %s's %s %s", MADE_UP[a].name, SIDE_NAMES[side], MADE_UP[b].name, SIDE_NAMES[k], part);
            else sprintf_s(who, sizeof who, "%s's %s arm and %s's %s", MADE_UP[a].name, SIDE_NAMES[side], MADE_UP[b].name, part);
            found += names(" cm ", who, first_of(turn), last_of(turn), 0);
        }
        *turns = turn;
    }
    return found;
}
static void every_pair(void)
{
    int turns, found = reach_all("arm", (enum bone[]){ L_HAND, R_HAND }, 2, &turns);
    check(turns == 12 && found == 12, "every pair of arms is looked at");
    found = reach_all("trunk", (enum bone[]){ SPINE1 }, 1, &turns);
    check(turns == 12 && found == 12, "and every arm with every other's trunk");
    found = reach_all("leg", (enum bone[]){ L_CALF, R_CALF }, 2, &turns);
    check(turns == 24 && found == 24, "and with every other's legs");
}

/* ---- By the video ---- */

static const char BY_VIDEO[] = STUDIO_LINE FLOOR_LINE READING_LINE;

static void all_is_well(void)
{
    nothing_wrong();
    they_dance_the_same();
    write_reading();
    more_text = BY_VIDEO;
    check(look("2") == ALL_WELL && says("ok", "Skating", "") && says("ok", "Heads that sway", "") && says("Nothing is beyond a limit, and everything was looked at", "", ""),
          "where nothing is wrong and all is seen, all is well");
    check(look("\"Two, second half\"") == ALL_WELL && says("Two, second half", "bars 3 to 4", "frames 270 to 510"), "a section goes by its name too");
    check(look("1") == NOT_ALL_MEASURED && says("NOT ALL SEEN", "Skating", "") && says("NOT ALL SEEN", "Heads that sway", ""), "but where a dancer is hidden, it is not said to be");
    check(says("not looked at", "hidden behind another", "Lindverne, both outfits, 0:02.30 to 0:02.95") && !says("hidden", "Eldreda", ""), "it says who was hidden, and when");
}

static void sliding_feet(void)
{
    static const enum bone TOES[2] = { L_TOE, R_TOE };
    char who[128];
    int found = 0;
    nothing_wrong();
    for (int d = 0; d < THREE; d++) for (int side = 0; side < 2; side++) for (int f = 300; f < FRAMES; f++) way[d][TOES[side]][f][0] += (float)((side ? 0.3 : -0.3) * min(f - 300, 100) / 100);
    they_dance_the_same();    /* of Dracaene's dancer the left foot slides as far; all others go 12 cm to the side and 9 back, which is 15 */
    for (int d = 0; d < THREE; d++) for (int f = 300; f < FRAMES; f++) for (int i = d == DRACAENE ? R_BALL_SEEN : L_BALL_SEEN; i < SEEN; i++) {
        theirs[d][i][f][0] = (float)(way[d][SEES[i].bone][0][0] + 0.12 * min(f - 300, 100) / 100);
        theirs[d][i][f][2] -= (float)(0.09 * min(f - 300, 100) / 100);
    }
    for (int i = L_BALL_SEEN; i <= L_TIP_SEEN; i++) theirs[LINDVERNE][i][350][0] += 0.3f;    /* and a foot is misread for a moment */
    for (int d = 0; d < THREE; d++) for (int side = 0; side < 2; side++) for (int f = 0; f < 16; f++) for (int from = 270; from <= 415; from += 145)
        way[d][TOES[side]][from + f][1] += (float)(0.1 * sin((f + 0.5) * 3.14159265358979 / 16));    /* hers step before and after, as feet do that do not leap */
    write_reading();
    more_text = BY_VIDEO;
    check(look("2") == FAULTS && says("5 FAULTS", "Skating", ""), "a foot that slides while the dancer's stands is a fault");
    for (int d = 0; d < THREE; d++) for (int side = 0; side < 2; side++) {
        sprintf_s(who, sizeof who, "%s's %s foot, both outfits", MADE_UP[d].name, SIDE_NAMES[side]);
        found += names("15.0 cm", who, 300, 400, 12);
    }
    check(found == 5, "and both feet of every dancer are looked at");
    check(!says("Dracaene's left foot", "cm", "frames"), "one that slides as far as the dancer's is no fault");

    nothing_wrong();
    they_dance_the_same();
    for (int f = 360; f < FRAMES; f++) way[ELDREDA][R_TOE][f][0] += (float)(0.14 * min(f - 360, 30) / 30);
    aside(LINDVERNE, L_TOE, 220, FRAMES - 1, 0, 0.05, 0);
    write_reading();
    check(look("2") == FAULTS && names("14.0 cm", "Eldreda's right foot, both outfits", 360, 390, 5), "it is named for the moment in which it slides, not for as long as it stands");
    check(says("not looked at", "that foot is never planted there", "Lindverne's left foot, both outfits, 0:04.50 to 0:08.50") && !says("not looked at", "Lindverne's right foot", ""),
          "of a foot that is never on the floor it says so, though the other is");
}

static void swaying_heads(void)    /* it is looked for second by second, so its moment is told no nearer than that */
{
    for (int with = 0; with < THREE; with++) {                 /* whose dancer sways as well */
        int found = 0;
        char who[128];
        nothing_wrong();
        for (int f = 300; f < 360; f++) for (int d = 0; d < THREE; d++) way[d][HEAD][f][0] += (float)(0.04 * sin((f - 300) * 2 * 3.14159265358979 / 30));
        they_dance_the_same();
        for (int f = 300; f < 360; f++) for (int d = 0; d < THREE; d++) if (d != with) theirs[d][HEAD_SEEN][f][0] = way[d][HEAD][0][0];
        write_reading();
        more_text = BY_VIDEO;
        check(look("2") == FAULTS && says("2 FAULTS", "Heads that sway", ""), "a head that sways more than the dancer's is named, once");
        for (int d = 0; d < THREE; d++) {
            sprintf_s(who, sizeof who, "%s, both outfits", MADE_UP[d].name);
            found += names(" cm  ", who, 300, 359, 45) == (d != with);
        }
        check(found == THREE, "one that sways with the dancer's is not");
    }
}

static void drawn_in(void)
{
    nothing_wrong();
    for (int f = 300; f < FRAMES; f++) for (int who = 0; who < THREE; who++) way[who][R_TOE][f][0] += (float)(0.4 * min(f - 300, 20) / 20);
    they_dance_the_same();
    for (int f = 300; f < 320; f++) theirs[DRACAENE][R_FOOT_SEEN][f][1] += (float)(0.08 * sin((f - 300) * 3.14159265358979 / 20));
    write_reading();
    more_text = BY_VIDEO;
    check(look("2") == FAULTS && names("100.0 % of the way", "Dracaene's right foot, both outfits", 300, 319, 4), "a foot along the floor is named where the dancer lifts theirs");
    check(!says("Eldreda's right foot", "%", ""), "but not where the dancer draws theirs in along the floor as well");
}

/* ---- What it cannot look at ---- */

static void not_looked_at(void)
{
    nothing_wrong();
    they_dance_the_same();
    write_reading();
    more_text = BY_VIDEO;
    write_dances();
    check(look_without(MADE_UP[LINDVERNE].moonlit_dance, "2") == NOT_ALL_MEASURED && says("NOT ALL SEEN", "Arms in clothes", "") && says("not looked at", "Lindverne, Moonlit", "0:04.50 to 0:08.50"),
          "without her dance in Moonlit it says that she was not looked at in it");
    check(!says("ok ", "", ""), "and says of nothing that it is ok");
    check(look_without(L"reading\\Lindverne-joints.npz", "2") == NOT_ALL_MEASURED && says("ok ", "Arms in clothes", "") && says("NOT ALL SEEN", "Skating", "")
              && says("NOT ALL SEEN", "Heads that sway", "") && says("not looked at", "Lindverne-joints.npz", "Lindverne, both outfits"), "nor held against her dancer without a reading of theirs");
    check(!says("not looked at", "Eldreda, both", ""), "the others are");
    check(look_without(L"camera.json", "2") == NOT_ALL_MEASURED && says("NOT MEASURED", "Skating", "") && says("not looked at", "camera.json", "Eldreda"), "nor is anyone without the camera");
    write_outlines(1);
    check(look_again("2") == NOT_ALL_MEASURED && says("NOT MEASURED", "Heads that sway", "") && says("not looked at", "outlines.npz", "damaged"), "nor with damaged outlines");
    write_outlines(0);
    more_text = STUDIO_LINE FLOOR_LINE "reading 30-510 1.3 reading outlines.npz\n";
    check(look_again("1") == NOT_ALL_MEASURED && says("not looked at", "the reading has no pictures of it", "Eldreda, both outfits, 0:00.50 to 0:01.28"), "nor where the reading has not begun");
    more_text = STUDIO_LINE FLOOR_LINE "reading 30-510 " READING_BEGINS " reading dancers.outlines\n";
    check(look_again("2") == NOT_ALL_MEASURED && says("not looked at", "Eldreda.reading", "Eldreda, both outfits"), "nor without the .reading of hers that a newer reading has");
    more_text = STUDIO_LINE FLOOR_LINE "reading 270-400 " READING_BEGINS " reading outlines.npz\n";
    check(look_again("2") == NOT_ALL_MEASURED && says("not looked at", "does not go by the video", "Dracaene, both outfits, 0:06.68 to 0:08.50"), "nor where there is none");
    more_text = FLOOR_LINE READING_LINE;
    check(look_again("2") == NOT_ALL_MEASURED && says("NOT MEASURED", "Skating", "") && says("not looked at", "no line \"studio\"", ""), "nor if the dance's text does not say where the camera is");
    more_text = "";
    check(look_again("2") == NOT_ALL_MEASURED && says("NOT MEASURED", "Skating", "") && says("NOT MEASURED", "Heads that sway", ""), "or names no reading at all");
    more_text = BY_VIDEO;
    aside(DRACAENE, ALL_OF_HER, 0, FRAMES - 1, 0, 0.5, 0);
    check(look("2") == NOT_ALL_MEASURED && says("not looked at", "never planted there", "Dracaene's left foot, both outfits") && says("not looked at", "both feet are never planted", "Dracaene, both outfits"),
          "of a dancer who is in the air it says that no foot was planted");
    nothing_wrong();

    ends_after[ELDREDA] = 400;
    more_text = BY_VIDEO;
    check(look("2") == NOT_ALL_MEASURED && says("not looked at", "her dance is over before", "Eldreda, both outfits, 0:07.17 to 0:08.50"), "a dancer whose dance is over sooner is not looked at from there on");
    ends_after[ELDREDA] = FRAMES;

    left_out = "outfit 6_characters_and_dance/Lindverne.Moonlit.outfit\noutfit-dance 6_characters_and_dance/Lindverne.Moonlit.dance\n";
    check(look("2") == NOT_ALL_MEASURED && says("not looked at", "names no other outfit of hers", "Lindverne, Moonlit") && !says("ok ", "", ""), "and one who has no other outfit is not looked at in one");
    left_out = "outline 3\n";
    check(look("2") == NOT_ALL_MEASURED && says("not looked at", "no line \"outline\" for her", "Eldreda, both outfits"), "nor held against her dancer if the dance's text does not say which outline is hers");
    left_out = "";

    check(run_check("all --dance build\\tests\\check\\dance.txt --data build\\tests\\check\\reading") == NOT_ALL_MEASURED && !says("ok ", "", "") && !says("NOT ALL SEEN", "", "")
              && says("NOT MEASURED", "Room between two", "") && says("not looked at", "Dracaene.character", "Dracaene, both outfits"), "with no dancer at all, nothing is measured, and nothing is ok");
}

static void what_is_asked(void)
{
    more_text = "";
    nothing_wrong();
    aside(ELDREDA, L_TOE, 100, 129, 0, -0.0102, 0);
    check(look("one") == FAULTS && says("1.02 cm", "Eldreda's left shoe, default outfit", ""), "a fault never reads as if it were just the limit");
    check(look("all") == FAULTS && says("One, bars 1 to 2", "", "") && says("Two, second half, bars 3 to 4", "", ""), "all sections are looked over one after another");
    check(look("3") == CANNOT && look("Three") == CANNOT && look("") == CANNOT && says("   1  One", "", "") && says("   2  Two, second half", "", ""), "a section that is not there is not looked over; it lists those that are");
    check(look("1 2") == CANNOT && look("1 --quick") == CANNOT && says("--quick", "", ""), "it says what it does not know");
    check(run_check("1 --dance build\\tests\\check\\nothing.txt") == CANNOT && says("nothing.txt", "", ""), "and that there is no dance");
    static const char *const WRONG[][2] = {
        { "studio camera.json\nstudio camera.json\n", "studio" }, { "reading 30-510 0.3 reading\n", "reading needs its frames" }, { "reading 40-30 0 a b\n", "ends before it begins" },
        { "reading 30-50 0 a b\nreading 50-60 0 a b\n", "before the one above it ends" }, { "hold-hands 85\n", "hold-hands needs" }, { "hold-hands 90-85\n", "hold-hands" },
        { "outline 2\n", "has an outline already" }, { "dancer Other\noutline 0\n", "outline needs" },
    };
    int found = 0;
    for (int i = 0; i < _countof(WRONG); i++) {
        more_text = WRONG[i][0];
        found += look_again("1") == CANNOT && says("text file: line ", WRONG[i][1], "dance.txt");
    }
    check(found == _countof(WRONG), "and which line of the dance's text it cannot read");
}

int main(void)
{
    make_folders();
    write_dancers();
    write_camera();
    write_outlines(0);
    soles();
    arms_in_clothes();
    jumps();
    shoulders();
    bent_feet();
    steps();
    two_of_them();
    hands_held();
    every_dancer();
    every_pair();
    all_is_well();
    sliding_feet();
    swaying_heads();
    drawn_in();
    not_looked_at();
    what_is_asked();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
