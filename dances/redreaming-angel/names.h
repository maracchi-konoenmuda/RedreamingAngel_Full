/* names.h: the names of this dance: its dancers, its sections, the moves that are written for it, and the files with its wishes.
 * In:     nothing
 * Out:    a word for each, of a type of its own, for the_dance.c and the wishes beside it
 * Test:   tests/shared/test_whole_dance.c */
#pragma once
#include "dance_names.h"

static const struct dancer ELDREDA = { "Eldreda" };
static const struct dancer LINDVERNE = { "Lindverne" };
static const struct dancer DRACAENE = { "Dracaene" };

/* A wish may be laid on a move instead of on frames; there it is as long as the text says. */
MOVE(RIGHT_KNEE_UP_OPEN_PALM_OUT, "Right knee up, open palm out");
MOVE(RIGHT_FOOT_DOWN_ARMS_LOW, "Right foot down, arms low");
MOVE(LEFT_KNEE_UP_PALM_TO_THE_OTHER_SIDE, "Left knee up, palm to the other side");
MOVE(LEFT_FOOT_DOWN, "Left foot down");
MOVE(RIGHT_KNEE_UP_AGAIN, "Right knee up again");
MOVE(RIGHT_FOOT_DOWN_AGAIN, "Right foot down again");
MOVE(WEIGHT_SHIFT_TO_ONE_SIDE_FOREARMS_BEFORE_THE_CHEST, "Weight shift to one side, forearms before the chest");
MOVE(WEIGHT_SHIFT_BACK_HANDS_BEFORE_THE_CHEST, "Weight shift back, hands before the chest");
MOVE(TURN_TO_PROFILE_LEANING_FORWARD_HANDS_LOW, "Turn to profile, leaning forward, hands low");
MOVE(ARMS_OVER_THE_HEAD_AND_ROUND_TO_THE_OTHER_PROFILE, "Arms over the head and round, to the other profile");
MOVE(ONE_ARM_HIGH_THE_OTHER_LOW, "One arm high, the other low");
MOVE(THE_ARMS_CHANGE, "The arms change");
MOVE(THE_ARMS_CHANGE_AGAIN, "The arms change again");
MOVE(LEFT_FOOT_UP_BEHIND_HER, "Left foot up behind her");
MOVE(LEFT_FOOT_DOWN_HANDS_TO_THE_CHEST, "Left foot down, hands to the chest");
MOVE(WEIGHT_SHIFT, "Weight shift");
MOVE(STEP_THE_HANDS_GO_ALONG, "Step, the hands go along");
MOVE(STEP_BEGINNING_TO_TURN_TO_THE_FRONT, "Step, beginning to turn to the front");
MOVE(TO_THE_FRONT_ON_A_WIDE_BASE_KNEES_BENT_ONE_HAND_OPEN_BESIDE_THE_HEAD, "To the front on a wide base, knees bent, one hand open beside the head");
MOVE(THE_HANDS_CHANGE_SIDES_OVER_THE_SAME_BASE, "The hands change sides over the same base");

/* Degrees: how far each finger is bent at its root, further out, and at its tip if that is not to go along; and how the thumb lies. src/2_change/README.md, "fingers" */
SHAPE(OPEN, "open", four_fingers(6, 10), spread(8), thumb(40, 20, 8, 8));
SHAPE(POINT, "point", index_finger(0, 2, 0), middle_finger(84, 96), ring_finger(88, 96), little_finger(90, 96), thumb(64, 0, 2, 2));
SHAPE(WING, "wing", index_finger(8, 4), middle_finger(16, 6), ring_finger(8, 4), little_finger(-10, 2), spread(14), thumb(30, 30, 5, 5));
SHAPE(FAN, "fan", index_finger(0, 2), middle_finger(-4, 0), ring_finger(2, 2), little_finger(0, 2), spread(20), thumb(55, 0, 0, 0));
SHAPE(PRESS, "press", four_fingers(5, 6), spread(4), thumb(34, 10, 5, 5));
SHAPE(FLING, "fling", index_finger(-8, 2), middle_finger(-4, 2), ring_finger(-6, 2), little_finger(-12, 2), spread(9), thumb(42, 6, 0, 0));
SHAPE(SLACK, "slack", index_finger(14, 18), middle_finger(20, 24), ring_finger(24, 26), little_finger(26, 26), spread(3), thumb(24, 20, 12, 14));
SHAPE(POINT2, "point2", index_finger(0, 4, 2), middle_finger(70, 82), ring_finger(74, 82), little_finger(72, 80), thumb(52, 8, 8, 6));
SHAPE(HALF, "half", index_finger(30, 40), middle_finger(40, 48), ring_finger(44, 50), little_finger(46, 50), spread(2), thumb(30, 24, 14, 14));
SHAPE(HORN, "horn", index_finger(-20, -2, 0), middle_finger(84, 96), ring_finger(88, 96), little_finger(90, 96), thumb(75, 50, 6, 0));
SHAPE(GATHER, "gather", index_finger(44, 48), middle_finger(72, 78), ring_finger(78, 82), little_finger(80, 84), thumb(48, 26, 14, 12));
SHAPE(ELL, "ell", index_finger(0, 2, 0), middle_finger(84, 96), ring_finger(88, 96), little_finger(90, 96), thumb(70, 0, 0, 0));
SHAPE(FLAT, "flat", four_fingers(2, 4), spread(3), thumb(30, 10, 4, 4));
SHAPE(LOOSE, "loose", index_finger(52, 66), middle_finger(58, 70), ring_finger(62, 72), little_finger(64, 72), spread(2), thumb(20, 34, 26, 30));
SHAPE(OFFER, "offer", index_finger(4, 6), middle_finger(10, 8), ring_finger(8, 8), little_finger(2, 6), spread(12), thumb(48, 8, 6, 8));
SHAPE(DOWN37, "down37", index_finger(0, 6), middle_finger(2, 8), ring_finger(0, 8), little_finger(-4, 6), spread(13), thumb(54, 4, 4, 6));
SHAPE(BLADE37, "blade37", index_finger(2, 4), middle_finger(4, 6), ring_finger(5, 6), little_finger(3, 6), spread(3), thumb(54, 4, 4, 6));
SHAPE(TRAY37, "tray37", index_finger(2, 6), middle_finger(4, 8), ring_finger(2, 8), little_finger(-4, 6), spread(14), thumb(48, 4, 4, 6));
SHAPE(FAN37, "fan37", index_finger(-2, 6), middle_finger(2, 8), ring_finger(2, 8), little_finger(-4, 6), spread(22), thumb(44, 6, 6, 8));
SHAPE(FLARE37, "flare37", index_finger(-9, 2), middle_finger(-6, 3), ring_finger(-7, 3), little_finger(-13, 2), spread(21), thumb(52, 2, 2, 4));
SHAPE(SLACK37, "slack37", index_finger(26, 24), middle_finger(36, 32), ring_finger(42, 36), little_finger(44, 36), spread(5), thumb(32, 16, 14, 14));
SHAPE(DROOP37, "droop37", index_finger(40, 40), middle_finger(52, 48), ring_finger(56, 50), little_finger(54, 48), spread(4), thumb(26, 24, 20, 20));
SHAPE(BOWL37, "bowl37", index_finger(10, 14), middle_finger(12, 14), ring_finger(12, 14), little_finger(10, 14), spread(1), thumb(44, 6, 6, 6));
SHAPE(CLASP37, "clasp37", index_finger(48, 40), middle_finger(54, 44), ring_finger(56, 44), little_finger(52, 42), spread(3), thumb(30, 32, 18, 14));
SHAPE(FIST37, "fist37", index_finger(72, 78), middle_finger(80, 84), ring_finger(82, 84), little_finger(80, 80), thumb(20, 44, 34, 40));
SHAPE(GUN37, "gun37", index_finger(0, 3, 0), middle_finger(80, 92), ring_finger(86, 92), little_finger(88, 92), thumb(66, 0, 2, 4));
SHAPE(PINCH37, "pinch37", index_finger(44, 34), middle_finger(52, 40), ring_finger(60, 48), little_finger(62, 50), spread(1), thumb(26, 42, 18, 12));
SHAPE(CHIN47, "chin47", index_finger(84, 10, 6), middle_finger(87, 12, 6), ring_finger(88, 14, 8), little_finger(88, 16, 8), spread(5), thumb(20, 14, 16, 16));
SHAPE(FOLD47, "fold47", index_finger(34, 40, 24), middle_finger(38, 44, 26), ring_finger(42, 48, 28), little_finger(46, 50, 30), spread(3), thumb(28, 26, 14, 14));
SHAPE(WRAP47, "wrap47", index_finger(50, 34), middle_finger(54, 38), ring_finger(56, 40), little_finger(54, 38), spread(2), thumb(34, 30, 14, 12));
SHAPE(HELD47, "held47", index_finger(70, 74), middle_finger(76, 80), ring_finger(78, 82), little_finger(78, 80), spread(0), thumb(24, 40, 30, 36));
SHAPE(CHIN48, "chin48", index_finger(76, 9, 5), middle_finger(79, 11, 6), ring_finger(80, 13, 7), little_finger(80, 15, 7), spread(6), thumb(22, 14, 14, 14));
SHAPE(FOLD48, "fold48", index_finger(27, 34, 20), middle_finger(31, 38, 22), ring_finger(35, 41, 24), little_finger(39, 43, 26), spread(4), thumb(24, 22, 12, 12));
SHAPE(WRAP48, "wrap48", index_finger(46, 30), middle_finger(50, 34), ring_finger(52, 36), little_finger(50, 34), spread(3), thumb(36, 26, 12, 10));
SHAPE(FLAT48, "flat48", index_finger(6, 8), middle_finger(10, 10), ring_finger(12, 12), little_finger(10, 12), spread(3), thumb(26, 14, 8, 8));
SHAPE(GIVE48, "give48", index_finger(0, 4), middle_finger(4, 6), ring_finger(6, 6), little_finger(2, 4), spread(7), thumb(48, 8, 4, 4));
SHAPE(FLAT49, "flat49", index_finger(-6, 4, 0), middle_finger(-3, 6, 0), ring_finger(-3, 6, 0), little_finger(-8, 4, 0), spread(5), thumb(30, 14, 8, 8));
SHAPE(FLOWER49, "flower49", index_finger(4, 0), middle_finger(8, 4), ring_finger(8, 6), little_finger(2, 2), spread(6), thumb(36, 14, 6, 6));
SHAPE(OFFER49, "offer49", index_finger(2, 4), middle_finger(4, 6), ring_finger(6, 6), little_finger(6, 6), spread(1), thumb(34, 8, 4, 4));
SHAPE(PRESS49, "press49", index_finger(15, 20), middle_finger(25, 28), ring_finger(31, 34), little_finger(33, 36), spread(3), thumb(26, 20, 14, 14));
SHAPE(WAVE49, "wave49", index_finger(6, 10), middle_finger(12, 14), ring_finger(14, 16), little_finger(8, 12), spread(9), thumb(32, 10, 8, 8));
SHAPE(LOOSE49, "loose49", index_finger(34, 34), middle_finger(42, 40), ring_finger(46, 42), little_finger(48, 42), spread(4), thumb(28, 22, 18, 18));
SHAPE(SOFT49, "soft49", index_finger(12, 14), middle_finger(16, 18), ring_finger(18, 20), little_finger(16, 18), spread(5), thumb(28, 14, 10, 10));
SHAPE(GLORY49, "glory49", index_finger(2, 0), middle_finger(8, 4), ring_finger(6, 4), little_finger(0, 0), spread(17), thumb(56, 0, 2, 2));
SHAPE(CURL49, "curl49", index_finger(34, 34), middle_finger(42, 40), ring_finger(48, 42), little_finger(50, 42), spread(4), thumb(30, 22, 20, 20));
SHAPE(LOW53, "low53", four_fingers(8, 8), spread(7), thumb(30, 10, 8, 8));
SHAPE(HALF53, "half53", index_finger(17, 22), middle_finger(27, 31), ring_finger(33, 37), little_finger(34, 38), spread(3), thumb(25, 21, 15, 15));
SHAPE(SOFT53, "soft53", index_finger(8, 10), middle_finger(14, 16), ring_finger(18, 20), little_finger(18, 20), spread(4), thumb(28, 14, 10, 10));
SHAPE(FOLD53, "fold53", index_finger(55, 45), middle_finger(58, 48), ring_finger(56, 46), little_finger(48, 40), spread(4), thumb(20, 25, 20, 20));
SHAPE(CHIN53, "chin53", index_finger(44, 50), middle_finger(52, 56), ring_finger(56, 60), little_finger(58, 62), spread(4), thumb(22, 25, 25, 25));
SHAPE(ROOF53, "roof53", index_finger(6, 10), middle_finger(8, 10), ring_finger(9, 12), little_finger(8, 12), spread(3), thumb(25, 15, 10, 10));
SHAPE(WAIST33, "waist33", index_finger(41, 110, 60), middle_finger(69, 87), ring_finger(85, 59), little_finger(91, 60), spread(0), thumb(20, 44, 34, 40));


static const struct a_section INTRO = { "Intro" };
static const struct a_section VERSE_1 = { "Verse 1" };
static const struct a_section VERSE_1_SECOND_HALF = { "Verse 1, second half" };
static const struct a_section PRE_CHORUS_1 = { "Pre-chorus 1" };
static const struct a_section BUILD_1 = { "Build 1" };
static const struct a_section CHORUS_1 = { "Chorus 1" };
static const struct a_section POST_CHORUS_1 = { "Post-chorus 1" };
static const struct a_section DROP_1 = { "Drop 1" };
static const struct a_section VERSE_2 = { "Verse 2" };
static const struct a_section VERSE_2_SECOND_HALF = { "Verse 2, second half" };
static const struct a_section PRE_CHORUS_2 = { "Pre-chorus 2" };
static const struct a_section BUILD_2 = { "Build 2" };
static const struct a_section BREAK = { "Break" };
static const struct a_section CHORUS_2 = { "Chorus 2" };
static const struct a_section POST_CHORUS_2 = { "Post-chorus 2" };
static const struct a_section DROP_2 = { "Drop 2" };
static const struct a_section ENDING = { "Ending" };


void wishes_of_intro_and_verse_1(struct dance_asks *asks);
void wishes_of_pre_chorus_1(struct dance_asks *asks);
void wishes_of_build_1(struct dance_asks *asks);
void wishes_of_chorus_1(struct dance_asks *asks);
void wishes_of_post_chorus_1(struct dance_asks *asks);
void wishes_of_bars_29_to_56(struct dance_asks *asks);
void wishes_of_chorus_1_once_more(struct dance_asks *asks);
void wishes_of_chorus_2(struct dance_asks *asks);
void wishes_of_no_knee_snaps(struct dance_asks *asks);
void wishes_of_lindverne_on_cue(struct dance_asks *asks);
