/* test_check_against.c: holds a made-up dance against the one before it, and sees whether the check tells what is new, and only that.
 * In:     build/tools/check.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define FOLDER "build\\tests\\check_against"
#include "run_check.h"
#include "dance_before.h"

#define AGAINST " --against " FOLDER "\\before.txt"

/* The dance as it is now becomes the one before, with the lines that a test has added to its text. */
static void is_before(void)
{
    static char text[1 << 13];
    write_dances();
    sprintf_s(text, sizeof text, "%s%s", STEPS_TEXT, more_text);
    keep_as_before(text);
}

static void the_same(void)
{
    nothing_wrong();
    aside(LINDVERNE, R_TOE, 100, 129, 0, -0.02, 0);
    aside(DRACAENE, R_HAND, 230, 231, -0.33, 0, 0);          /* too short to count */
    turn_from(ELDREDA, HAIR_TURNS, 150, 60);
    turn_aside(ELDREDA, EYES_TURN, 60, 120, 7);              /* where both dances are alike nothing is measured twice, so all that is measured has to be taken over */
    turn_aside(DRACAENE, HEAD_TURNS, 60, 120, 40);
    turn_aside(DRACAENE, EYES_TURN, 60, 120, 40);
    they_dance_the_same();
    write_reading();
    more_text = STUDIO_LINE FLOOR_LINE READING_LINE;
    is_before();
    check(look("1") == FAULTS && says("hidden behind another", "Lindverne", ""), "a dance has faults, and frames in which a dancer is hidden");
    check(look("1" AGAINST) == ALL_WELL && says("Nothing is new. 6 known from the other dance, 0 gone", "before.txt", ""), "against itself nothing of that is new, and it ends well");
    check(says("nothing new ", "Soles in the floor", "2 known, 0 gone") && says("nothing new ", "bones that turn", "1 known, 0 gone") && says("nothing new ", "Arms in clothes", "0 known, 0 gone") && says("nothing new ", "Eyes that stay aside", "1 known, 0 gone") && says("nothing new ", "Faces turned", "1 known, 0 gone"), "each check says how much is known");
    check(!says(", frame ", "", "") && !says("not looked at", "", "") && !says("too short", "", ""), "and nothing is told in full, nor what could not be looked at in either");
    more_text = "";
}

static void more_worse_and_gone(void)
{
    nothing_wrong();
    aside(LINDVERNE, R_TOE, 100, 129, 0, -0.02, 0);          /* as it was */
    aside(ELDREDA, L_TOE, 40, 59, 0, -0.015, 0);             /* gets worse */
    aside(ELDREDA, R_TOE, 60, 79, 0, -0.015, 0);             /* by next to nothing */
    aside(DRACAENE, L_TOE, 150, 169, 0, -0.02, 0);           /* goes */
    aside(DRACAENE, R_HAND, 230, 231, -0.33, 0, 0);          /* too short to count, and then not */
    is_before();
    nothing_wrong();
    aside(LINDVERNE, R_TOE, 100, 129, 0, -0.02, 0);
    aside(ELDREDA, L_TOE, 45, 64, 0, -0.025, 0);
    aside(ELDREDA, R_TOE, 60, 79, 0, -0.0155, 0);
    aside(LINDVERNE, R_TOE, 180, 199, 0, -0.018, 0);         /* the same shoe, but at another time */
    aside(DRACAENE, R_HAND, 230, 235, -0.33, 0, 0);
    check(look("1" AGAINST) == FAULTS && says("There are new faults", "5 known", "2 gone"), "if something is new it ends with that");
    check(names("1.8 cm", "Lindverne's right shoe, default outfit", 180, 199, 0) && !says("1.8 cm", "in the other dance", ""), "a fault that there was not is told in full");
    check(names("2.5 cm", "Eldreda's left shoe, default outfit", 45, 64, 0) && says("2.5 cm", "Eldreda's left shoe", "in the other dance 1.5"), "and one that is clearly worse, with what it was");
    check(!says("Eldreda's right shoe", "", "") && !says("frames 130 to 159", "", ""), "but not one that is as it was, or worse by next to nothing");
    check(says("4 NEW FAULTS", "Soles in the floor", "4 known, 2 gone (Dracaene's left shoe, default outfit, 0:03.00 to 0:03.32; Dracaene's left shoe, Moonlit"), "what is gone is counted, and named with its moment");
    check(names("8.0 cm", "Dracaene's right arm, default outfit", 230, 235, 0), "what was too short to count, and is not any more, is new");
    check(look("1") == FAULTS && says("8 FAULTS", "Soles in the floor", "") && !says(" known", "", "") && !says("in the other dance", "", "") && !says("gone", "", ""), "without the word all are told as ever");
}

static void where_it_would_hide(void)
{
    nothing_wrong();
    turn_from(DRACAENE, HAIR_TURNS, 150, 60);
    turn_from(ELDREDA, HAIR_TURNS, 50, 60);
    has_own_hair = 1;                                        /* it stands still in Moonlit */
    for (int f = 0; f < FRAMES; f++) own_hair[f][3] = 1;
    is_before();
    turn_from(DRACAENE, SKIRT_TURNS, 150, 55);
    has_own_hair = 0;
    turn_from(DRACAENE, HAIR_TURNS, 0, 0);
    turn_from(DRACAENE, HAIR_TURNS, 150, 60);
    check(look("1" AGAINST) == FAULTS && names("55.0 degrees", "Dracaene, Ctr_Skirt_01, default outfit", 149, 150, 0), "a bone that jumps along with one that did before is new, though both are told as one fault");
    check(names("60.0 degrees", "Eldreda, Ctr_Hair_01, Moonlit", 49, 50, 0) && !says("Eldreda, Ctr_Hair_01, both", "", "") && !says("Eldreda, Ctr_Hair_01, default", "", ""), "and so is what was wrong in the other outfit alone, for this one");

    nothing_wrong();
    aside(DRACAENE, ALL_OF_HER, 170, 189, 0.6, 0, -0.45);
    aside(DRACAENE, ALL_OF_HER, 60, 79, 0.6, 0, -0.45);
    is_before();
    aside(DRACAENE, ALL_OF_HER, 170, 189, 0.05, 0, 0);
    aside(DRACAENE, ALL_OF_HER, 60, 79, 0.005, 0, 0);
    check(look("1" AGAINST) == FAULTS && names("53.2 cm", "Eldreda and Dracaene, both outfits", 170, 189, 0) && says("53.2 cm", "in the other dance 56.6", "") && says("1 NEW FAULT ", "Room between", "1 known, 0 gone"), "of what there has to be enough of, less is worse");
}

static void not_looked_at(void)
{
    nothing_wrong();
    for (int b = R_HAND; b <= R_FINGER; b++) aside(LINDVERNE, b, 60, 66, 0.1, 0, 0.85);    /* where the other's left hand is */
    is_before();
    more_text = "hold-hands 85-100\n";
    check(look("1" AGAINST) == NOT_ALL_MEASURED && says("NOT ALL SEEN", "Arms in another dancer", "0 gone, 1 not to be looked at any more") && says("not looked at", "they hold hands", "0:01.42 to 0:01.67"),
          "what could be looked at in the other dance alone is told, and a fault there is not said to be gone");
    is_before();
    check(look("1" AGAINST) == ALL_WELL && !says("they hold hands", "", ""), "if neither could be looked at it is not");
    more_text = "hold-hands 85-110\n";
    check(look("1" AGAINST) == NOT_ALL_MEASURED && says("not looked at", "they hold hands", "0:01.68 to 0:01.83"), "and of more frames only those are told that are new");

    nothing_wrong();
    they_dance_the_same();
    write_reading();
    for (int f = 100; f < 160; f++) aside(LINDVERNE, R_HAND, f, f, 0.04 * sin((f - 100) * 0.5), 0, 0);    /* to and fro in 13 frames */
    more_text = STUDIO_LINE FLOOR_LINE READING_LINE;
    is_before();
    nothing_wrong();
    unsure[DRACAENE][R_WRIST_SEEN] = 1;
    write_reading_again();
    unsure[DRACAENE][R_WRIST_SEEN] = 0;
    more_text = STUDIO_LINE FLOOR_LINE "reading 30-510 " READING_BEGINS " again outlines.npz\n";
    check(look("1" AGAINST) == NOT_ALL_MEASURED && says("Head and hands that go to and fro", "0 known, 1 gone (Lindverne's right wrist", "") && !says("Head and hands that go", "not to be looked at any more", ""), "what is gone of one of them is gone, also if another cannot be looked at any more");
    more_text = "";
}

static void what_it_is_held_against(void)
{
    nothing_wrong();
    aside(LINDVERNE, R_TOE, 100, 129, 0, -0.02, 0);
    aside(ELDREDA, R_TOE, 300, 329, 0, -0.02, 0);
    is_before();
    check(look("all" AGAINST) == ALL_WELL && says("Nothing is new. 4 known", "", ""), "all sections can be held against the other dance");
    check(look("1 --against build\\tests\\check_against\\nothing.txt") == CANNOT && says("to hold it against", "nothing.txt", ""), "without the other dance it says so");
    left_out = "section 3-4 okayish Two, second half\n";
    look("1");
    char path[] = FOLDER "\\dance.txt", other[] = FOLDER "\\before.txt";
    CopyFileA(path, other, FALSE);
    left_out = "";
    check(look("2" AGAINST) == CANNOT && says("no section \"Two, second half\"", "before.txt", ""), "nor can a section be that the other dance has not");
    check(look("1" AGAINST) == ALL_WELL, "but one that it has can");
    is_before();
    DeleteFileW(L"" FOLDER "\\before\\Lindverne.dance");
    check(look("1" AGAINST) == FAULTS && says("in the other dance Lindverne cannot be shown", "Lindverne.dance", ""), "if somebody is missing in the other dance it says why all that is wrong with her is new");
}

int main(void)
{
    make_folders();
    write_dancers();
    write_camera();
    write_outlines(0);
    the_same();
    more_worse_and_gone();
    where_it_would_hide();
    not_looked_at();
    what_it_is_held_against();
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
