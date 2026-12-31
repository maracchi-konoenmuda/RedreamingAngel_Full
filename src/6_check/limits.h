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

/* ---- How she gets there and how she holds herself, by_steadiness.c and by_bearing.c, and her eyes. Each was chosen on Pre-chorus 1 and the lunge of Verse 1 as they were before the owner named a
 * fault, and after it was mended: it names the one and not the other. What it still names in the accepted sections stands in the README. The owner has not been asked about any of them. ---- */

/* Beyond the way from where it was 0.4 s before to where it is then, and less the dancer's. The knee of a leg that closes, of which the owner sent a recording, had 13 to 20 more; a
 * raised leg at 0:39, which was to rise "not glitching", 36 to 43. */
static const struct limit TREMBLES = { "Knees, elbows and ankles that bend to and fro where the dancer's do not, within 0.4 s", 12, "degrees", 1, .joins = NEVER, .worse = 3 };    /* the weight, worked out anew beside a change, moved one from 15.1 to 16.5 */

/* A hand that crept on to the cheek after the dancer's had stopped had 7 more. In the accepted Pre-chorus 1 none has 5. */
static const struct limit TWITCHES = { "Head and hands that go to and fro where the dancer's do not, within 0.4 s", 0.05, "cm", 100, .joins = NEVER };

/* Hips on their way into the pose of frame 2270, "not smooth", braked by 35 to 51 cm/s more than the dancer's. Since then 14.7 is the most in that section. */
static const struct limit HIPS_BRAKE = { "Hips that brake and set off again where the dancer's go on, aside, within 0.4 s", 0.15, "cm/s", 100, .joins = NEVER };

/* On their heels theirs are bent by 7 degrees more on the whole, and in 95 of 100 frames of the accepted sections by less than 21. One was 33 off where the owner saw her crouch. */
static const struct limit STANDS_BENT = { "The knee she stands on, bent otherwise than the dancer's", 20, "degrees", 1, .joins = NEVER };

/* One crouched by 9 where the dancer stands tall. In 95 of 100 frames of the accepted sections it is less than 6. */
static const struct limit HIPS_ELSEWHERE = { "Hips higher or lower over the feet than the dancer's, on a body like theirs", 0.08, "cm", 100, .joins = NEVER };

/* After a landing the hips of two of them were 12 to 16 off where the dancer has them over the foot. Since then they come to 11 at most. */
static const struct limit BODY_OFF_FEET = { "Hips and chest elsewhere over the feet than the dancer's, on a body like theirs", 0.11, "cm", 100, .joins = NEVER };

/* By so little did the owner see it: knees and feet at frame 2459 were 5 further apart, knees in a lunge 5 to 7. */
static const struct limit LEGS_APART = { "Legs further apart than the dancer's, as the camera sees them", 0.04, "% of a leg", 100, .joins = NEVER };

/* A face looked 77 to the wrong side. In 95 of 100 frames of the accepted sections it is less than 20. */
static const struct limit FACE_TURNED = { "Faces turned another way than the dancer's; 0 is to the camera, 90 to the right of the picture", 20, "degrees", 1, .joins = NEVER };

/* src/2_change/look.c lets them go to 7 and no further, so whose eyes stay there would have to turn her head. The owner asked why one of them "keeps looking" at the audience: her face had turned away,
 * and her eyes had stayed behind for a second. In Drop 1 the game's animators keep them at 6.1 for 0.7 s. */
static const struct limit EYES_ASIDE = { "Eyes that stay aside in the head for longer than a glance", 6.5, "degrees", 1, .joins = NEVER };

/* ---- What the owner saw in Build 1 to Post-chorus 1 of 30 December 2026 and no check had told. Each was chosen on that dance, on the same one mended, on the accepted sections before it, and the
 * hands on the drops. The owner has not been asked about any of these numbers. ---- */

/* Where the owner missed the bounce hers kept 22 to 54 %, and once it was mended 63 and more. In the accepted sections one stretch is below, with 36. */
static const struct limit BOUNCE_KEPT = { "Hips that go up and down less on the beat than the dancer's", 0.6, "% of theirs", 100, .at_least = true, .joins = NEVER };
static const double BOUNCES_FROM = 0.02;      /* m; so far the dancer's hips are from their slow way in the mean, or it is no bounce that is seen: some 6 cm from the lowest to the highest. They have 2.5 to 4 in Chorus 1 */

/* The feet of the owner's dance went up by 28 % of the dancer's hop at most where they stood nailed to the floor, and since then by 43 and more, but for three hops that still are missing. */
static const struct limit HOP_MISSING = { "Hops that only one of both makes, she or the dancer", 0.4, "% of the higher one", 100, .at_least = true, .joins = NEVER };
static const double HOP_FROM = 0.025;         /* m; the balls of the dancers go up by 2.8 to 6 in Chorus 1 as they hop on one leg */
static const double HIPS_HOP_FROM = 0.055;    /* m; and their hips by 6 to 12. A foot that is read a little too high takes no hips along */
static const double OTHER_FOOT_UP = 0.10;     /* m above the one she stands on: then she is on one leg */
static const double LEAP_FROM = 0.07;         /* m; the same from both feet. As they bounce on both in Verse 1, second half, the reading has their shoes up by 3 to 6 on each beat; ours stand there, and the owner has accepted that */

/* The animators' quickest take 6.6 frames for 159 degrees with the arm and 6.5 for 148 without it. A sixth less is 5.5; at 6 there would be 9 more in the accepted sections beside their 6. */
static const struct limit HAND_QUICK = { "Hands that open or close quicker than the game's animators have them, and no arm carries them", 5.5, "frames", 1, .at_least = true, .joins = NEVER };
static const double HAND_CLOSES_FROM = 60;    /* degrees, a third of the way from a flat hand to a fist; with less nobody sees it close */
static const double ARM_CARRIES = 0.15;       /* m; so far a hand goes meanwhile that the arm carries. In the drops it is 20 to 46 cm or no more than 3 */

/* ---- What the owner saw in the second version of Build 1 to Post-chorus 1, by eye, and no check had told. Chosen on that dance and on the same one with its feet turned by the table, and the chin on
 * the accepted sections and Drop 1. The owner has not been asked about any of these numbers. ---- */

/* The dancers' are known to 5 to 10 degrees where marks in the picture say it. 19 of 165 stands of the owner's dance are beyond 20, up to 40; once the feet were turned by the table 5 are, all of them in
 * the last bar before Drop 1, where none was turned; before that 10 is the most. */
static const struct limit FOOT_POINTS_MARKED = { "Feet that point elsewhere than the dancer's, where marks in the picture say how; 0 is to the camera, 90 to the right of the picture", 20, "degrees", 1, .joins = NEVER };

/* By eye they are known to 15; and what two people measured of the same dance was up to 24 apart in 90 of 100 stands. 10 of 108 stands of the owner's dance are beyond 25, up to 36; since then 15 is the most. */
static const struct limit FOOT_POINTS_BY_EYE = { "Feet that point elsewhere than the dancer's, where it was told by eye; 0 is to the camera, 90 to the right of the picture", 25, "degrees", 1, .joins = NEVER };

/* The owner saw a smile that looked like a sneer where the head was tipped back by 38 and more. In the accepted sections before it is 31 at most, and in Drop 1 the game's animators go to 27; this is in the
 * middle between good and wrong. */
static const struct limit CHIN_HIGH = { "Chins too high: a head that is tipped back so far that a smile looks like a sneer", 34, "degrees", 1, .joins = NEVER };
