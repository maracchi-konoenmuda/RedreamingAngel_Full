/* limits.h: every limit of the check, and why it is that much. README.md in this folder says which of them the owner has accepted.
 * In:     nothing
 * Out:    the limits and what belongs to them, each with a name
 * Test:   tests/6_check/test_check.c
 *
 * The tries are those at the whole dance in the earlier project; the owner has looked at all of them, and the twelfth is the rough cut. */
#pragma once
#include "agreed.h"
#include "body.h"
#include "clothes.h"
#include "found.h"

enum { JOINS_JUMPS = FRAMES_A_SECOND / 4 };    /* frames: what hangs on one bone jumps with it, and swings on for a moment */

static const struct limit ARM_IN_CLOTHES = { "Arms in clothes or body", ARM_MAY_BE_IN / 1000.0, "cm", 100, .joins = NEVER };
enum { SHORTEST_IN = FRAMES_A_SECOND / 20 };    /* frames that an arm is in clothes or in another dancer; what is shorter is hardly seen: it is told, but does not count */

/* In what is drawn once her chest has given way, where the dance's text says that it does. Then no softness makes room any more, and the arm has to go elsewhere. The owner has accepted
 * how she gives way; less than this is a crease where the skin of both meets. */
static const struct limit STILL_IN_CHEST = { "Arms deeper in a chest than it can give way: the arm has to move", 0.003, "mm", 1000, .joins = NEVER };

/* The game's own clips have the tips of the toes up to so deep in the floor. What is looked at is the whole sole: in the game's own dance one goes
 * down to 1.4 cm for a frame or two. */
static const struct limit SOLE_IN_FLOOR = { "Soles in the floor", SOLE_MAY_BE_IN / 1000.0, "cm", 100, .joins = NEVER };

/* The game's own dance has one step in which the front of the foot goes along the floor for 69 % of its way. Its heel does for 84 %, so this step is
 * named, though nothing is wrong with it. */
static const struct limit STEP_ALONG_FLOOR = { "Steps missing: feet that go along the floor instead of over it", 0.7, "% of the way", 100, .joins = NEVER };

/* In the tenth try, where the owner saw a foot slide, it went 24 cm further than the dancer's; since then none that was good went over 5. */
static const struct limit FOOT_SLIDES = { "Skating: planted feet that slide further than the dancer's", 0.1, "cm", 100, .joins = NEVER };

/* This tells the ninth try, in which the heads swayed, from all others. */
static const struct limit HEAD_SWAYS = { "Heads that sway while both feet stand, more than the dancer's, within a second", 0.015, "cm", 100, .joins = 0 };

/* All ways together: up, down, to an edge and out. The game's animators go to 41 in the two drops, and once to 55. The owner found one bent as far as no bones go at 110, and good
 * where it is 54. */
static const struct limit FOOT_BENT = { "Feet bent further on the shin than feet go", FOOT_MAY_BEND, "degrees", 1, .joins = NEVER };

/* In the tenth try, where the owner missed the shoulders, they stayed 17 to 21 degrees lower than the game's animators have them. */
static const struct limit SHOULDER_LOW = { "Shoulders that stay down under a raised arm", 16, "degrees", 1, .joins = NEVER };

/* From hips to hips. This tells the eleventh try, in which an elbow had to give way, from the twelfth. */
static const struct limit ROOM_BETWEEN = { "Room between two of them", 0.7, "cm", 100, .at_least = true, .joins = NEVER, .worse = 0.01 };    /* a tenth of it, 7 cm, would be seen */

/* Nothing of an arm may be in another dancer. In the rough cut none is; where they hold hands it is not looked at. */
static const struct limit ARM_IN_ANOTHER = { "Arms in another dancer", 0, "cm", 100, .joins = NEVER, .worse = 0.01 };    /* how thick a limb is, is known no nearer */
/* m; so thick are these round the line from joint to joint, about the least that they measure on the three */
static const double TRUNK_THICK = 0.17, LEG_THICK = 0.12, ARM_THICK = 0.06;

/* About the most that there was in what the owner had found good in the earlier project. That was of hair and cloth; here it holds
 * for every bone, and those of the body come to 31 at most in the rough cut. */
static const struct limit TURN_JUMPS = { "Jumps in movement, hair or cloth: bones that turn faster or slower from one frame to the next", TURN_MAY_JUMP, "degrees", 1, .joins = JOINS_JUMPS };

/* The most in the rough cut is 3.3, in a leap; all else stays below 2, the game's own dance too. */
static const struct limit PLACE_JUMPS = { "Jumps in movement, hair or cloth: bones that go faster or slower from one frame to the next", PLACE_MAY_JUMP / 1000.0, "cm", 100, .joins = JOINS_JUMPS };

/* On the stage, wherever its leg takes it. The quickest foot of the rough cut comes to 4.9, in Post-chorus 2, and of the game's own dance to 4.8. The feet of the Intro and Verse 1
 * of 28 December 2026 that were seen to leap come to 5.7, 10.4 and 10.9. */
static const struct limit FOOT_JUMPS = { "Jumps of feet on the stage: feet that go faster or slower from one frame to the next", 0.05, "cm", 100, .joins = JOINS_JUMPS };

/* ---- Against the video, by_place.c. Lengths are those of the studio. All were chosen on the Intro of 28 December 2026, whose places, facing and legs were held against
 * the video by eye and are right, but for steps about half as wide as the dancers'. The owner has not been asked about any of them. ---- */

enum { HELD_FOR = FRAMES_A_SECOND / 10 };      /* frames; the reading itself shakes for less */

/* In that Intro nobody stands further aside than 7 cm, nor further to the back than 10 beyond what is unsure, before a wish put one of them 3 cm back. So one who is 20 cm aside
 * is found. To the front or back what is unsure comes on top, 8 cm at the least: there it takes about 20 to 25. */
static const struct limit STANDS_ELSEWHERE = { "Places: standing elsewhere than the dancer", 0.1, "cm", 100, .joins = NEVER };

/* 5 degrees at most in that Intro. */
static const struct limit FACES_ELSEWHERE = { "Facing: hips that face another way than the dancer's; 0 is to the camera, 90 to the right of the picture", 15, "degrees", 1, .joins = NEVER };

/* Two who stand nearly one behind another change sides by a sway. So both the dancers and ours have to be so far on opposite sides. */
static const struct limit WRONG_SIDE = { "Sides: on the other side of another than the dancer", 0.1, "cm", 100, .joins = NEVER };

/* The same of two feet, which are closer together. The scripts that found the wrong legs of Pre-chorus 1 went by it. */
static const struct limit WRONG_LEG = { "Legs: the wrong one in front, or crossed, while the dancer's are not", 0.05, "cm", 100, .joins = NEVER };

/* Of legs as long as the dancer's. In 95 of 100 frames 11 of the 15 sections that go by the video stay below 11 cm. */
static const struct limit STANCE_OFF = { "Stance: feet that stand to each other otherwise than the dancer's", 0.15, "cm", 100, .joins = NEVER };

/* The steps of that Intro that are seen to be too short go 48 to 62 % of the way; one that is 4 cm short of 25 is good enough, and goes 84. */
static const struct limit STEP_SHORTER = { "Steps shorter than the dancer's", 0.75, "% of the way", 100, .at_least = true, .joins = NEVER };
static const double STEP_AT_LEAST = 0.15;    /* m; if the dancer's foot goes less far, what is wrong with the reading is too much of it */

/* The wrists that are seen to be a little low in that Intro are mostly 10 cm off, and the other joints less. One goes beyond, for 11 frames: the ankle of a foot that the
 * dancer lifts behind them and ours does not, 18 cm. */
static const struct limit JOINT_OFF = { "Joints far from where the picture has the dancer's, on a body like theirs", 0.15, "cm", 100, .joins = NEVER };
static const struct { int joint; const char *name; } HELD_JOINTS[] = {
    { HEAD, "head" }, { HAND, "wrist" }, { THIGH, "hip" }, { CALF, "knee" }, { FOOT, "ankle" },
};
enum { HELD_JOINT_COUNT = sizeof HELD_JOINTS / sizeof *HELD_JOINTS };
