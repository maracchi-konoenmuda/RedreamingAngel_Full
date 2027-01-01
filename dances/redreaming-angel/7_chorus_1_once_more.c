/* 7_chorus_1_once_more.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the dancers, moves and shapes of hands by name, names.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance, in the place where the_dance.c has wishes(chorus_1_once_more)
 * Test:   tests/shared/test_whole_dance.c */
#include "names.h"

WISHES(chorus_1_once_more)
{
    /* ---- Chorus 1, the mix (#28): the dancers' hips, legs and feet by the maps, and above the hips Kei's motion as it is baked in the earlier viewer ---- */
    /* Kei's part comes in before these lines, by build\tools\bring.exe with --leave for hips and legs and --chest-in-the-room (src/2_bring/README.md), in frames 2961 to 4436, over 30 frames at each end. */
    /* So a wish stands here only if it is for hips, legs and feet; if the owner asked for a hand, an arm or a gaze; or if it mends what does not fit between the two. Wishes that took an arm, the chest or the head */
    /* to where the video has it are gone, as Kei's is there now. Where an arm of Kei's is moved it is turned at the shoulder: pulled by the hand its elbow stands stiff and lets go within 3 frames. */
    /* ---- Chorus 1, bars 33 to 36 once more, by the depth and facing maps (#28), with the nod before them, frames 2896 to 3349 ---- */
    /* After the owner's looks, 31 December 2026: before the chorus they nod in full, on one beat: down at 2915, up past the center at 2928, settled at 2938. */
    /* Lindverne's tilt keeps her horn clear of her raised wrist, and Eldreda's chest goes along so that her horns stay below hers. */
    /* When the arms do what, before all other wishes on them: these name the frames in which it is seen. Hips, legs, chest, head and faces keep their time. */
    /* Kei's arms are 6 to 7 frames before the dancers' legs, and come down from the pointing 10 before the dancers' arms do. So, as the owner agreed after both videos were compared, 31 December 2026: the hands are ready by 3041, in bar 33 beat 4; */
    /* they circle through beats 1 to 3 of bar 34, ever a little slower than Kei's; beat 4 throws the arm up, so that it points as she lands in the wide lean on bar 35 beat 1 (3145). It stays up to 3158 and comes down over the head and past the face */
    /* into the cross, in Kei's time again from 3192 on. The same a second time in bars 41 to 43, 738 frames later. */
    take(ALL, ARMS, frames(3024, 3178), done_in(frames(3024, 3169)), ease(12, 10));
    take(ALL, ARMS, frames(3762, 3916), done_in(frames(3762, 3907)), ease(12, 10));
    take(ALL, ARMS, frames(3156, 3196), done_in(frames(3148, 3196)), ease(12, 6));
    take(ALL, ARMS, frames(3894, 3934), done_in(frames(3886, 3934)), ease(12, 6));
    /* How the arms are spaced, before any wish on an arm, so that all of those below keep the last word. The owner, 31 December 2026: "particularly knees and elbow joint's movements, felt arcs are linear and straight. */
    /* Mostly at the initial 25% of the chorus. Use my tame and tsume terms in glossary carefully. Let the matrix work its way out." By ways.exe 17 of 100 ways of a wrist in the first quarter went at all but one speed, and in Drop 1 it is 4; */
    /* the fastest speed was 1.46 times the mean one there and is 1.56 in Drop 1, and 8 of 100 ways of an elbow had a tame, where Drop 1 has 27. So each way that is slower at its fastest than 1.45 times its mean speed gets a tsume of */
    /* that, on the same path and between the same two frames; and where an arm freezes before a way she creeps into it instead: only the left arms do, before 3751, as the other ways go over into one another. */
    /* Both from 3040 on: the L until 3036, and the arms' way into it, are as the owner had them tuned. */
    tame(ALL, ARMS, frames(3040, 4437), 0.4, 0.05);
    /* Where the new spacing sent hair astray the arms keep the spacing they had: fresh reviewers, going through every frame of the films on 31 December 2026, found a lock over Lindverne's right eye at 3153 to 3164, */
    /* one hooked on Eldreda's left elbow at 3984 to 4002 and ragged ends at her right wrist at 4086 to 4091, none of them in the dance without the tsume. A way that reaches into the frames left out stays as it is. */
    tsume(DRACAENE, ARMS, frames(3040, 4437), 1.45);
    tsume(LINDVERNE, ARMS, frames(3040, 3125), 1.45);
    tsume(LINDVERNE, ARMS, frames(3185, 4437), 1.45);
    tsume(ELDREDA, ARMS, frames(3040, 3950), 1.45);
    tsume(ELDREDA, ARMS, frames(4015, 4065), 1.45);
    tsume(ELDREDA, ARMS, frames(4105, 4437), 1.45);
    turn(DRACAENE, HEAD, frames(2896, 2913), about(LEFT, -4), ease(6, 11));
    turn(DRACAENE, HEAD, frames(2905, 2928), about(LEFT, 32), ease(10, 10));
    turn(DRACAENE, HEAD, frames(2914, 2940), about(FRONT, -7), ease(14, 12));
    turn(DRACAENE, HEAD, frames(2915, 2939), about(LEFT, -9), ease(9, 12));
    turn(ELDREDA, HEAD, frames(2896, 2910), about(LEFT, 5), ease(6, 7));
    turn(ELDREDA, CHEST, frames(2903, 2933), about(LEFT, 9), ease(12, 16));
    turn(ELDREDA, HEAD, frames(2906, 2928), about(LEFT, 16), ease(9, 11));
    turn(ELDREDA, HEAD, frames(2914, 2938), about(LEFT, -10), ease(14, 10));
    turn(LINDVERNE, HEAD, frames(2896, 2912), about(LEFT, -5), ease(9, 7));
    turn(LINDVERNE, HEAD, frames(2900, 2930), about(FRONT, -9), ease(8, 17));
    turn(LINDVERNE, HEAD, frames(2905, 2927), about(LEFT, 35), ease(11, 9));
    turn(LINDVERNE, HEAD, frames(2914, 2938), about(LEFT, -14), ease(10, 11));
    /* Dracaene looks at the audience past her L, as her dancer does, and does not turn away. */
    look(DRACAENE, HEAD, frames(2936, 3046), AUDIENCE, face_beside(UP, 3), ease(14, 16));
    turn(DRACAENE, HEAD, frames(2942, 2976), about(UP, 16), ease(15, 16));
    fingers(ALL, RIGHT_HAND, frames(2940, 3034), ELL, ease(10, 12));
    /* Places and stance. */
    place(ELDREDA, BODY, frames(3124, 3290), to(FRONT, 0.08), ease(20, 30));
    place(LINDVERNE, RIGHT_LEG, frames(3128, 3226), to(LEFT, 0.12), ease(15, 14));
    place(LINDVERNE, HIPS, frames(3130, 3226), to(LEFT, 0.05), ease(16, 14));
    /* The L goes straight at the audience at once. The owner, 31 December 2026: "Look how nicely Dracaena was able to position her right arm directly towards the camera/viewer, while Lindy and Eldreda takes time to shift from a wrong angle to the correct one", */
    /* and: "Lindy's right arm should be similar to Eldreda, before the left leg even begins to hop, her right arm should be already raised down". Dracaene's arm is there at 2957: 7 degrees to the right of the picture and 6 up, and ends 5 to the right. */
    /* Eldreda's was 20 degrees to the left at 2963 and there at 2987; Lindverne's 11 to the left, hung 20 degrees up from 2957 to 2969, and sank only while she hopped (off the floor from 2967). */
    /* Now Lindverne's is there at 2957 and Eldreda's at 2963, within 5 degrees of Dracaene's from then on. Turned at the shoulder, so the elbow stays as it is. The numbers were fitted to Dracaene's arm, frame by frame. */
    turn(LINDVERNE, RIGHT_ARM, frames(2928, 2961), about(UP, -19), ease(20, 11));
    turn(LINDVERNE, RIGHT_ARM, frames(2945, 2988), about(LEFT, 18), ease(18, 24));
    /* Eldreda holds the raised arm up to 2942, as she did, and only then lowers it. */
    turn(ELDREDA, RIGHT_ARM, frames(2937, 2989), about(UP, -28), ease(25, 24));
    turn(ELDREDA, RIGHT_ARM, frames(2934, 2985), about(LEFT, 20), ease(28, 23));
    /* The palm of the L looks at the audience, and Dracaene stands tall in it. Dracaene's palm is tipped 31 to 48 degrees down by the facing maps (2964 to 3012), and by the hand model 50; it looked 10 degrees up. */
    palm(DRACAENE, RIGHT_HAND, frames(2961, 3030), looks(FRONT, DOWN), point(FRONT, UP), by(0.9), ease(12, 12));
    palm(LINDVERNE, RIGHT_HAND, frames(2961, 3030), looks(FRONT), point(UP), by(0.7), ease(12, 12));
    place(DRACAENE, HIPS, frames(2961, 3044), to(UP, 0.04), ease(16, 14));
    /* The wrists cross as in the earlier viewer (3196 to 3213): that is Kei's own arms. Lindverne's right wrist comes down over her left one and presses it low (3203 to 3206), as the owner asked. */
    turn(LINDVERNE, LEFT_ARM, frames(3186, 3228), about(LEFT, 10), ease(16, 14));
    /* The owner, 1 January 2027, of 3215 to 3225: "My instinct was saying that her right arm is… late to react". It was, by 7 frames: the table is as old as the dancers' arms, which set off later, and led hers up to 3248 */
    /* while the other two had Kei's. So it leads her only through the press, and she goes up and folds the arm behind her head by Kei's, in the same frames as the other two. */
    through(LINDVERNE, RIGHT_ARM, frames(3184, 3220), table("20_chorus_1/tables/crossing-Lindverne-right.txt"), ease(10, 12));
    /* The table goes, stalls and goes again three times from 3201 to 3216: 14 degrees a frame, 6, 16, 5, 14. The wrist comes down over the left one all the same (#124). */
    steady(LINDVERNE, RIGHT_ARM, frames(3190, 3220), within(0, 8), ease(8, 8));
    /* What is left of the table comes 3 frames sooner, so that she sets out with the others, at 3204. */
    time(LINDVERNE, RIGHT_ARM, frames(3188, 3222), seen_in(frames(3209, 3209)), comes_in(frames(3206, 3206)));
    /* Kei turns hips and chest together there, by up to 45 degrees; the dancers' hips stay to the front and stand under a chest that leans otherwise. With Kei's chest as it is, Eldreda's back bends by up to 33 degrees, her weight goes up to 9 cm behind the dancer's, */
    /* her head sways, and her long hair is thrown out level by it. So her chest goes some two thirds of the way to how the dancer's faces and leans over these hips: it turns less to the one side and back to the other, leans less aside, and less far back. Her face is turned back by most of that. */
    turn(ELDREDA, CHEST, frames(3160, 3208), about(UP, -30), ease(14, 20));
    turn(ELDREDA, HEAD, frames(3160, 3208), about(UP, 20), ease(14, 20));
    turn(ELDREDA, CHEST, frames(3190, 3226), about(UP, 18), ease(13, 14));
    turn(ELDREDA, HEAD, frames(3190, 3226), about(UP, -14), ease(13, 14));
    turn(ELDREDA, CHEST, frames(3174, 3216), about(FRONT, 12), ease(12, 16));
    turn(ELDREDA, HEAD, frames(3174, 3216), about(FRONT, -8), ease(12, 16));
    turn(ELDREDA, CHEST, frames(3210, 3252), about(FRONT, -7), ease(14, 16));
    turn(ELDREDA, HEAD, frames(3210, 3252), about(FRONT, 5), ease(14, 16));
    turn(ELDREDA, CHEST, frames(3194, 3248), about(LEFT, 9), ease(14, 16));
    turn(ELDREDA, HEAD, frames(3194, 3248), about(LEFT, -7), ease(14, 16));
    /* The arm that goes over the head passed through crown, horns and hair ornaments at 3216 to 3239, by up to 3 cm: it goes over them, a little further out and, for Eldreda and Lindverne, a little further back. At 3162 to 3166 Dracaene's and Lindverne's hands pass before hair ornament and horn. */
    turn(ELDREDA, RIGHT_ARM, frames(3204, 3248), about(FRONT, -9), ease(14, 14));
    turn(ELDREDA, RIGHT_ARM, frames(3208, 3246), about(LEFT, -8), ease(14, 14));
    turn(DRACAENE, RIGHT_ARM, frames(3200, 3246), about(FRONT, -13), ease(14, 14));
    turn(LINDVERNE, RIGHT_ARM, frames(3200, 3252), about(FRONT, -22), ease(16, 16));
    turn(LINDVERNE, RIGHT_ARM, frames(3200, 3252), about(LEFT, -15), ease(16, 16));
    place(dancers(DRACAENE, LINDVERNE), RIGHT_ARM, frames(3154, 3176), to(FRONT, 0.04), ease(7, 8));
    /* Eldreda's left upper arm lay up to 49 mm deeper in her chest than it gives way (3171 to 3212), and the right one of her and of Lindverne up to 18 mm (3286 to 3296). */
    /* Only once the fist has left her waist, or the arm sweeps through the hair behind her back. */
    place(ELDREDA, LEFT_ARM, frames(3170, 3216), to(FRONT, 0.06), ease(14, 12));
    place(dancers(ELDREDA, LINDVERNE), RIGHT_ARM, frames(3278, 3304), to(FRONT, 0.04), ease(8, 9));
    /* Fists that are shut. */
    fingers(dancers(ELDREDA, DRACAENE), HANDS, frames(3285, 3318), FIST37, ease(12, 13));
    /* Dracaene's hop is one. */
    place(DRACAENE, BODY, frames(3304, 3334), to(UP, 0.06), ease(12, 12));
    /* ---- Chorus 1 with the depth and facing maps trusted fully (#28), frames 2961 to 4437: hips, legs, feet and chest ---- */
    /* Who wins: what the owner asked for, then the maps, then the eye, last the body estimate. Before and behind are measured from the hips: before is to the audience, behind to the back wall. */
    /* Lindverne's ankles lie further behind her hips by the maps than ours did: 10 to 18 cm at 2984 to 3018, 3034 to 3132, 3184 to 3230 and 3282 to 3352. So her hips go to the front over feet that stay; the lifted */
    /* right foot goes along, and her knees stay as close together as her dancer's. */
    place(LINDVERNE, HIPS, frames(2970, 3334), to(FRONT, 0.06), ease(24, 14));
    turn(LINDVERNE, LEFT_LEG, frames(3150, 3252), about(UP, 4), comes(24));
    turn(LINDVERNE, RIGHT_LEG, frames(3150, 3252), about(UP, -10), comes(24));
    place(LINDVERNE, RIGHT_LEG, frames(3030, 3136), to(FRONT, 0.05), ease(14, 14));
    place(LINDVERNE, RIGHT_LEG, frames(3064, 3136), to(LEFT, 0.03), ease(14, 14));
    steady(LINDVERNE, RIGHT_LEG, frames(3032, 3074), within(0, 4), ease(6, 6));
    place(LINDVERNE, HIPS, frames(3322, 3360), to(FRONT, 0.06), ease(12, 12));
    /* At 3418 to 3444 it is the other way: her right ankle is 6 cm before the hips by the maps, and was 10 behind. */
    place(LINDVERNE, HIPS, frames(3394, 3454), to(BACK, 0.06), ease(14, 14));
    /* Her hips again further to the front: by the maps her ankles are 10 to 19 cm further behind at 3496 to 3542 (the right one 14 behind, was 5 before), 3604 to 3632, 3716 to 3874 and 3890 to 3958. */
    place(LINDVERNE, HIPS, frames(3492, 3692), to(FRONT, 0.06), ease(16, 30));
    place(LINDVERNE, RIGHT_LEG, frames(3508, 3554), to(BACK, 0.05), ease(12, 12));
    place(LINDVERNE, HIPS, frames(3740, 3992), to(FRONT, 0.07), ease(44, 28));
    place(LINDVERNE, RIGHT_LEG, frames(3764, 3816), to(FRONT, 0.06, LEFT, 0.045), ease(12, 14));
    steady(LINDVERNE, LEFT_LEG, frames(3960, 3995), within(0, 4), ease(6, 6));
    /* The same at 4016 to 4046 (10 to 14 cm), 4256 to 4274 (12 cm) and 4348 to 4436 (13 to 18 cm). */
    place(LINDVERNE, HIPS, frames(4004, 4064), to(FRONT, 0.08), ease(14, 14));
    place(LINDVERNE, HIPS, frames(4238, 4290), to(FRONT, 0.035), ease(18, 16));
    place(LINDVERNE, HIPS, frames(4336, 4437), to(FRONT, 0.07), ease(16, 12));
    /* Lindverne's hips look 18 degrees to the left of the picture by the maps at 4106 to 4116, and looked 5 to the right. At 4146 to 4166 her ankles are 9 to 11 cm nearer to the front, at 4304 to 4312 the left one 14. */
    turn(LINDVERNE, parts(HIPS, LEGS), frames(4086, 4132), about(UP, 13), ease(18, 14));
    /* Her chest does not go along: it looks where Kei's does. */
    turn(LINDVERNE, CHEST, frames(4086, 4132), about(UP, -6.5), ease(18, 14));
    place(LINDVERNE, HIPS, frames(4108, 4188), to(BACK, 0.04), ease(16, 16));
    place(LINDVERNE, LEFT_LEG, frames(4290, 4316), to(FRONT, 0.09), ease(10, 8));
    /* Dracaene's hips over her feet: her ankles are 7 to 14 cm nearer to the front by the maps at 3340 to 3400. */
    place(DRACAENE, HIPS, frames(3326, 3416), to(BACK, 0.075), ease(16, 16));
    /* Eldreda's feet: the right ankle 9 cm before her hips at 3092 and not 25, 10 before at 3320 and not 8 behind (two thirds of the way: with all of it, and gone within the hop at 3344, her knees jerked), 0 at 3536 and not 13 behind, 10 before at 3750 and not 30, 8 before at 4168 and not 7 behind. */
    /* At 4312 to 4328 the left one is 4 before and not 9 behind. */
    place(ELDREDA, HIPS, frames(3046, 3142), to(FRONT, 0.07), ease(16, 16));
    turn(ELDREDA, RIGHT_LEG, frames(3104, 3142), about(UP, 14), ease(10, 10));
    place(ELDREDA, BODY, frames(3098, 3142), to(RIGHT, 0.04), ease(14, 14));
    place(ELDREDA, RIGHT_LEG, frames(3290, 3360), to(FRONT, 0.08), ease(16, 18));
    place(ELDREDA, RIGHT_LEG, frames(3514, 3554), to(FRONT, 0.1), ease(12, 12));
    place(ELDREDA, RIGHT_LEG, frames(3718, 3780), to(BACK, 0.15), ease(20, 20));
    place(ELDREDA, RIGHT_LEG, frames(4146, 4182), to(FRONT, 0.1), ease(12, 12));
    place(ELDREDA, HIPS, frames(4300, 4336), to(BACK, 0.06), ease(12, 12));
    /* Where a shoe points. Dracaene's left one at 3598 to 3662: 66 to 90 degrees to the right of the picture by the maps; ours had 42, and the marks on the floor say 44. */
    turn(DRACAENE, LEFT_LEG, frames(3582, 3680), about(UP, -13), ease(18, 26));
    roll(DRACAENE, LEFT_FOOT, frames(3582, 3694), over(TOES_OUT, 28), ease(18, 34));
    /* Dracaene's left shoe at 3396 to 3406: 29 degrees to the left by the maps, 4 in ours, 11 by eye. At 4088 to 4098: 33 to the left, 12 in ours, 14 by the marks. */
    roll(DRACAENE, LEFT_FOOT, frames(3384, 3416), over(TOES_IN, 25), ease(10, 9));
    roll(DRACAENE, LEFT_FOOT, frames(4072, 4114), over(TOES_IN, 21), ease(11, 11));
    /* Eldreda's right shoe at 3613 to 3657: 34 degrees to the right by the maps, 9 in ours, 25 by eye. Her left one at 4136 to 4146: 24 to the left, 2 in ours, 1 by the marks. */
    roll(ELDREDA, RIGHT_FOOT, frames(3601, 3668), over(TOES_IN, 25), ease(12, 10));
    turn(ELDREDA, LEFT_LEG, frames(4122, 4160), about(UP, 10), ease(13, 12));
    roll(ELDREDA, LEFT_FOOT, frames(4122, 4160), over(TOES_IN, 12), ease(13, 12));
    /* Dracaene's right shoe at 4366 to 4376: 39 to 33 degrees to the right by the maps, 16 in ours, 10 by the marks. */
    roll(DRACAENE, RIGHT_FOOT, frames(4348, 4410), over(TOES_IN, 20), ease(16, 24));
    /* The right leg kicks as Dracaene's. The owner, 31 December 2026: "I feel like Lindy's right leg ain't extending properly. Pay attention, learn from Dracaena's right leg kicks, it's complete with good extension and recovery. */
    /* Lindy's movement is like incomplete; same for Eldreda." Dracaene's knee opens to 165, 168, 162 and 170 degrees (3052, 3074, 3097, 3120) and folds to 87, 86 and 85 in between. Lindverne's opened to 162, 137, 143 and 121 and folded to 103, 100 and 111; */
    /* Eldreda's to 159, 151, 149 and 140, and 92, 96 and 107. So from the top of the first kick on both take Dracaene's leg, and as their hips lie otherwise over the foot the foot goes further out, or the knee would stay bent. */
    /* Now Lindverne's opens to 163, 155 and 167 and folds to 69, 84 and 73, Eldreda's to 161, 170 and 167, and 78, 83 and 75. */
    take(dancers(ELDREDA, LINDVERNE), RIGHT_LEG, frames(3044, 3146), done_by(DRACAENE), ease(16, 14));
    place(ELDREDA, RIGHT_LEG, frames(3048, 3148), to(RIGHT, 0.08, FRONT, 0.08, DOWN, 0.01), ease(18, 18));
    place(ELDREDA, RIGHT_LEG, frames(3086, 3134), to(RIGHT, 0.07), ease(18, 18));
    place(LINDVERNE, RIGHT_LEG, frames(3052, 3144), to(RIGHT, 0.02, DOWN, 0.04), ease(14, 16));
    place(LINDVERNE, RIGHT_LEG, frames(3062, 3106), to(RIGHT, 0.03), ease(10, 10));
    /* The owner, 31 December 2026, on 3647 to 3673: "Eldreda's right leg should be completely raised by this point, like everyone else." At 3672 the knees of the other two were folded to 52 degrees, hers to 71, with the foot 12 cm lower than Dracaene's, */
    /* and it got there only at 3682. So her own way up is done 12 frames earlier, and she holds it up until she lowers it as before: 47 degrees at 3672. */
    time(ELDREDA, RIGHT_LEG, frames(3620, 3706), seen_in(frames(3681, 3691)), comes_in(frames(3669, 3689)));
    /* The knees stay soft where hips or legs were moved. */
    /* The owner, 31 December 2026: "particularly knees and elbow joint's movements, felt arcs are linear and straight". By ways.exe 39 of 100 ways of a knee went round the hip by the shortest turn that there is, */
    /* and they bowed by 0.083 of their length above it; in Drop 1 it is 28 of 100, and 0.105. So each way of a knee that is flatter swings out and back about a foot that stays, but only where that bows it, and no further than the bow needs. */
    /* By 0.05 the knees bow by 0.088 above the shortest turn. When a knee was still swung as far as the leg goes it was 0.102, and at 0.1 more than Drop 1's do. */
    round_knees(ALL, LEGS, frames(2961, 4437), 0.05);
    /* Dracaene's left ankle ticks by 6 to 8 degrees for a frame each time the sole leaves the floor or lands (3674, 3699, 3711, 3725, 3736, 3761): the body estimate has it so (#124). */
    steady(DRACAENE, LEFT_LEG, frames(3660, 3780), within(0, 5), ease(8, 8));
    soft_knees(ALL, LEGS, frames(2961, 4437), 4.5, goes(12));
    /* The left fist rests on the side of the waist, the elbow out and back, as in the earlier viewer: in the L, and while the right arm points up. The arm is Kei's own there; the tables lead to it from before the section. */
    /* Here stood the shapes WAIST33: they are in names.h. */
    through(DRACAENE, LEFT_ARM, frames(2922, 2992), table("20_chorus_1/tables/waist-Dracaene-1.txt"), ease(4, 30));
    through(ELDREDA, LEFT_ARM, frames(2922, 2992), table("20_chorus_1/tables/waist-Eldreda-1.txt"), ease(4, 30));
    through(LINDVERNE, LEFT_ARM, frames(2918, 2992), table("20_chorus_1/tables/waist-Lindverne-1.txt"), ease(4, 30));
    fingers(ALL, LEFT_HAND, frames(2926, 3040), WAIST33, ease(26, 22));
    fingers(ALL, LEFT_HAND, frames(3115, 3172), WAIST33, ease(28, 20));
    /* ---- end of bars 33 to 36 once more ---- */
    /* ---- Chorus 1, bars 37 to 40 once more (#28), frames 3330 to 3698 ---- */
    /* Dracaene's finger gun: beside the temple with the finger out to the side (3661, the owner). Kei's arm goes there by itself, a little too low. */
    palm(DRACAENE, RIGHT_HAND, frames(3650, 3684), looks(UP, UP, UP, RIGHT), point(LEFT, LEFT, LEFT, UP), by(0.93), ease(11, 11));
    turn(DRACAENE, RIGHT_ARM, frames(3636, 3692), about(LEFT, -10), ease(15, 18));
    fingers(DRACAENE, RIGHT_HAND, frames(3616, 3698), GUN37, ease(17, 14));
    /* ---- end of bars 37 to 40 once more ---- */

    /* ---- Chorus 1, bars 41 to 44 once more (#28), frames 3699 to 4067: the L, as in bar 33 ---- */
    /* All three arms go straight at the audience in the L, and the left one is at the waist, as in bar 33 and in the earlier viewer (3721): Kei's own. Only the fist is shut. */
    fingers(ALL, LEFT_HAND, frames(3668, 3774), WAIST33, ease(24, 22));
    /* The wrists cross again: the same as at 3160 to 3296, 738 frames later. The hand goes over the crown and the horns (3953 to 3974), and before Dracaene's hair ornament (3900 to 3904). */
    /* Her hips swing 15 cm to the left of the picture until 3886 and 14 back again by 3910, and throw the hair up in two tails at 3898 to 3908. So they sway 4.5 cm less far, go 4 cm back while she points, as in bar 35, and bounce by 5 cm and not by 9. */
    place(ELDREDA, HIPS, frames(3875, 3903), to(UP, 0.045), ease(14, 14));
    place(ELDREDA, HIPS, frames(3864, 3908), to(RIGHT, 0.045), ease(20, 20));
    place(ELDREDA, HIPS, frames(3878, 3914), to(BACK, 0.04), ease(20, 14));
    place(ELDREDA, HIPS, frames(3887, 3911), to(DOWN, 0.025), ease(12, 12));
    turn(ELDREDA, CHEST, frames(3898, 3946), about(UP, -30), ease(14, 20));
    turn(ELDREDA, HEAD, frames(3898, 3946), about(UP, 20), ease(14, 20));
    turn(ELDREDA, CHEST, frames(3928, 3964), about(UP, 18), ease(13, 14));
    turn(ELDREDA, HEAD, frames(3928, 3964), about(UP, -14), ease(13, 14));
    turn(ELDREDA, CHEST, frames(3912, 3954), about(FRONT, 12), ease(12, 16));
    turn(ELDREDA, HEAD, frames(3912, 3954), about(FRONT, -8), ease(12, 16));
    turn(ELDREDA, CHEST, frames(3948, 3990), about(FRONT, -7), ease(14, 16));
    turn(ELDREDA, HEAD, frames(3948, 3990), about(FRONT, 5), ease(14, 16));
    turn(ELDREDA, CHEST, frames(3932, 3986), about(LEFT, 9), ease(14, 16));
    turn(ELDREDA, HEAD, frames(3932, 3986), about(LEFT, -7), ease(14, 16));
    turn(ELDREDA, RIGHT_ARM, frames(3942, 3986), about(FRONT, -9), ease(14, 14));
    turn(ELDREDA, RIGHT_ARM, frames(3946, 3984), about(LEFT, -8), ease(14, 14));
    turn(LINDVERNE, RIGHT_ARM, frames(3938, 3990), about(FRONT, -22), ease(16, 16));
    turn(LINDVERNE, RIGHT_ARM, frames(3938, 3990), about(LEFT, -15), ease(16, 16));
    turn(DRACAENE, RIGHT_ARM, frames(3938, 3984), about(FRONT, -12), ease(14, 14));
    /* Kei's lean on top of the dancer's sway of the hips had Lindverne's head go 14 cm to and fro over feet that stand, and the dancer's goes 7 (3880 to 3974): her chest leans against it. */
    turn(LINDVERNE, CHEST, frames(3892, 3916), about(FRONT, -5), ease(10, 10));
    turn(LINDVERNE, CHEST, frames(3912, 3950), about(FRONT, 7), ease(12, 13));
    turn(LINDVERNE, CHEST, frames(3944, 3978), about(FRONT, -6), ease(13, 14));
    place(dancers(DRACAENE, LINDVERNE), RIGHT_ARM, frames(3892, 3914), to(FRONT, 0.04), ease(7, 8));
    place(ELDREDA, LEFT_ARM, frames(3908, 3954), to(FRONT, 0.06), ease(14, 12));
    place(dancers(ELDREDA, LINDVERNE), RIGHT_ARM, frames(4016, 4042), to(FRONT, 0.04), ease(8, 9));
    /* The raised fists passed through the hair ornaments for a frame at 3441 and at 4179. */
    place(LINDVERNE, LEFT_ARM, frames(3432, 3451), to(RIGHT, 0.05), ease(8, 8));
    place(DRACAENE, RIGHT_ARM, frames(3432, 3451), to(LEFT, 0.05), ease(8, 8));
    place(LINDVERNE, LEFT_ARM, frames(4170, 4189), to(RIGHT, 0.05), ease(8, 8));
    place(DRACAENE, RIGHT_ARM, frames(4170, 4189), to(LEFT, 0.05), ease(8, 8));
    /* Hands that are on time again still touched a horn or a hair ornament for 2 to 4 frames as they came over the head, Eldreda's at 3219 and 3957, Lindverne's at 3217 and 3955 (and at 3906, above), Dracaene's left at 3440 and 4178: they go by 3 to 4 cm further off (#28). */
    place(ELDREDA, RIGHT_ARM, frames(3209, 3230), to(UP, 0.03), ease(9, 9));
    place(ELDREDA, RIGHT_ARM, frames(3947, 3968), to(UP, 0.03), ease(9, 9));
    place(LINDVERNE, RIGHT_ARM, frames(3206, 3227), to(LEFT, 0.04), ease(9, 9));
    place(LINDVERNE, RIGHT_ARM, frames(3944, 3965), to(LEFT, 0.04), ease(9, 9));
    place(DRACAENE, LEFT_ARM, frames(3430, 3451), to(RIGHT, 0.04), ease(8, 9));
    place(DRACAENE, LEFT_ARM, frames(4168, 4189), to(RIGHT, 0.04), ease(8, 9));
    /* As the hands gather from the spread arms to the chest they went up before the face, and hid Eldreda's and Dracaene's for a quarter of a second (3502 to 3518, 4240 to 4256): they gather below the chin. Turned at the shoulder and not placed, as a stretched elbow leaps where a hand is placed (#28). */
    turn(ALL, ARMS, frames(3492, 3528), about(LEFT, 9), ease(13, 13));
    turn(ALL, ARMS, frames(4230, 4266), about(LEFT, 9), ease(13, 13));
    /* Kei leans back where Dracaene's hips are taken back over her feet, and she would fall: her chest comes a little to the front. */
    turn(DRACAENE, CHEST, frames(3376, 3424), about(LEFT, 6), ease(16, 16));
    turn(DRACAENE, HEAD, frames(3376, 3424), about(LEFT, -5), ease(16, 16));
    /* ---- end of bars 41 to 44 once more ---- */
    /* The same of the elbows, and most of all in the first quarter, as the owner said: "felt arcs are linear and straight. Mostly at the initial 25% of the chorus." By ways.exe 81 of 100 ways of an elbow went */
    /* round the shoulder by the shortest turn, 83 in the first quarter, and they bowed by 0.017 above it; in Drop 1 it is 47 of 100, and 0.089. Each of them is bowed towards that about a hand that stays, */
    /* but an elbow is moved by no more than 1.5 times what the bow needs and 6 cm, never nearer to her spine or further behind her, and not at all where that would hardly bow its way: elbows that were swung as far as the arm goes flapped, */
    /* and went into hair and under the face. So only one way of ten is bowed now, by up to 3 cm, and the elbows bow by 0.020 above the shortest turn. */
    round_elbows(ALL, ARMS, frames(2961, 4437), 0.09);
    /* In Kei's arms a frame is missing at 3505 and 4243: an elbow goes 3 degrees, 14, and 3 again (#124). */
    steady(ALL, ARMS, frames(3492, 3522), within(0, 5), ease(6, 8));
    steady(ALL, ARMS, frames(4230, 4260), within(0, 5), ease(6, 8));
    /* With both arms spread, palms up, Kei's hands are twisted on their forearms by 116 to 130 degrees, and a wrist goes to some 90; in Drop 1 none goes past that (#124). So they are held there, and the palms look up and a little to the audience. */
    bend(ALL, HANDS, frames(3446, 3538), wrist(OUT, 90), ease(12, 14));
    bend(ALL, HANDS, frames(4184, 4276), wrist(OUT, 90), ease(12, 14));
    /* Kei's elbows leap through straight, by 13 degrees in a frame between two of 4 (3505, 3160, 3898), and stop within a frame where the arms have shot out (4416): there they take their time, as in Drop 1 (#28). */
    soft_elbows(ALL, ARMS, frames(3154, 3170), 16, ease(4, 4));
    soft_elbows(ALL, ARMS, frames(3492, 3518), 16, ease(4, 4));
    soft_elbows(dancers(ELDREDA, LINDVERNE), ARMS, frames(3626, 3652), 16, ease(4, 4));    /* not Dracaene's: her weight would shift, and her standing foot leave the floor by 1.5 cm */
    soft_elbows(ALL, ARMS, frames(3892, 3908), 16, ease(4, 4));
    soft_elbows(ALL, ARMS, frames(4230, 4256), 16, ease(4, 4));
    soft_elbows(ALL, ARMS, frames(4404, 4430), 16, ease(4, 4));
    /* No wrist flops over and no finger snaps (#124). The owner, 31 December 2026, on the bare bones: "Already I observed unstable bones." Kei's wrists go round by 130 degrees in 8 frames, by up to 29 in one (left at 3159 to 3166, */
    /* right at 3204 to 3213, both again 738 frames later), and hands go from fist to open in 3 to 4; in Drop 1 no wrist turns by more than 11 a frame, and a hand takes 8 to 10 frames. So what is faster takes longer, as much before as behind: */
    /* on no beat is a hand more than 15 degrees from where Kei's is, and both hands, and all three dancers, stay together (#28). */
    soft_hands(ALL, HANDS, frames(2961, 4437), 11, ease(8, 8));
    /* The feet, frame by frame (#28). The owner, 1 January 2027: "Hand works are great. But footwork needs more attention frame by frame." Hands and arms stay as they are to the eye: only the legs change, and where a leg is too short for the floor the hips go down with all above them. */
    /* These wishes were laid on the finished dance, after everything below, and not in the run of the seven steps. Whether they come out the same in such a run is not tried. */
    /* The second kicks, 3775 to 3870, were smaller than the first ones, 738 frames before, and the knee stayed bent. So each foot goes out as far and as high as in the first. The dancers' fourth kick is missing here as in the video. */
    place(ELDREDA, RIGHT_LEG, frames(3775, 3799), to(RIGHT, 0.04, UP, 0.06, FRONT, 0.06), ease(11, 11));
    place(ELDREDA, RIGHT_LEG, frames(3800, 3824), to(RIGHT, 0.18, UP, 0.16, FRONT, 0.14), ease(11, 11));
    place(ELDREDA, RIGHT_LEG, frames(3812, 3836), to(RIGHT, 0.02, UP, 0.06), ease(11, 11));
    place(ELDREDA, RIGHT_LEG, frames(3826, 3850), to(RIGHT, 0.14, UP, 0.16, FRONT, 0.19), ease(11, 11));
    place(ELDREDA, RIGHT_LEG, frames(3836, 3860), to(LEFT, 0.03, UP, 0.11, FRONT, 0.01), ease(11, 11));
    place(ELDREDA, RIGHT_LEG, frames(3846, 3870), to(RIGHT, 0.19, UP, 0.14, FRONT, 0.20), ease(11, 11));
    place(LINDVERNE, RIGHT_LEG, frames(3774, 3798), to(RIGHT, 0.05, UP, 0.07, FRONT, 0.06), ease(11, 11));
    place(LINDVERNE, RIGHT_LEG, frames(3788, 3812), to(LEFT, 0.02, UP, 0.06, BACK, 0.04), ease(11, 11));
    place(LINDVERNE, RIGHT_LEG, frames(3800, 3824), to(RIGHT, 0.09, UP, 0.11, FRONT, 0.15), ease(11, 11));
    place(LINDVERNE, RIGHT_LEG, frames(3813, 3837), to(LEFT, 0.02, UP, 0.12, FRONT, 0.05), ease(11, 11));
    place(LINDVERNE, RIGHT_LEG, frames(3825, 3849), to(RIGHT, 0.08, UP, 0.10, FRONT, 0.17), ease(11, 11));
    place(DRACAENE, RIGHT_LEG, frames(3777, 3801), to(RIGHT, 0.07, UP, 0.08, FRONT, 0.07), ease(11, 11));
    place(DRACAENE, RIGHT_LEG, frames(3798, 3822), to(UP, 0.02, FRONT, 0.04), ease(11, 11));
    place(DRACAENE, RIGHT_LEG, frames(3821, 3845), to(RIGHT, 0.01, UP, 0.04, FRONT, 0.07), ease(11, 11));
    place(DRACAENE, RIGHT_LEG, frames(3842, 3866), to(RIGHT, 0.04, UP, 0.12, FRONT, 0.15), ease(11, 11));
    /* Lindverne and Eldreda lifted their feet lower than Dracaene in the running steps: 11 to 24 cm where hers go up 28 to 35. So they lift them further, on the same frames. */
    place(LINDVERNE, RIGHT_LEG, frames(3342, 3370), to(UP, 0.11), ease(9, 9));
    place(LINDVERNE, LEFT_LEG, frames(3362, 3394), to(UP, 0.12), ease(10, 10));
    place(LINDVERNE, RIGHT_LEG, frames(3387, 3418), to(UP, 0.10), ease(10, 10));
    place(LINDVERNE, LEFT_LEG, frames(3409, 3441), to(UP, 0.10), ease(10, 10));
    place(LINDVERNE, RIGHT_LEG, frames(3437, 3465), to(UP, 0.10), ease(9, 9));
    place(LINDVERNE, RIGHT_LEG, frames(4077, 4106), to(UP, 0.11), ease(9, 9));
    place(LINDVERNE, LEFT_LEG, frames(4099, 4130), to(UP, 0.16), ease(10, 10));
    place(LINDVERNE, RIGHT_LEG, frames(4124, 4153), to(UP, 0.14), ease(9, 9));
    place(LINDVERNE, LEFT_LEG, frames(4147, 4178), to(UP, 0.10), ease(10, 10));
    place(LINDVERNE, RIGHT_LEG, frames(4174, 4202), to(UP, 0.08), ease(9, 9));
    place(ELDREDA, RIGHT_LEG, frames(4079, 4108), to(UP, 0.06), ease(9, 9));
    place(ELDREDA, RIGHT_LEG, frames(4125, 4153), to(UP, 0.10), ease(9, 9));
    /* Feet of all three that go up together are at the top together, and land on the beat. */
    time(ELDREDA, RIGHT_LEG, frames(3434, 3472), seen_in(frames(3455, 3455)), comes_in(frames(3451, 3451)));
    time(DRACAENE, RIGHT_LEG, frames(3432, 3462), seen_in(frames(3445, 3445)), comes_in(frames(3447, 3447)));
    time(DRACAENE, RIGHT_LEG, frames(4175, 4200), seen_in(frames(4184, 4184)), comes_in(frames(4187, 4187)));
    time(ELDREDA, RIGHT_LEG, frames(3654, 3706), seen_in(frames(3685, 3685)), comes_in(frames(3681, 3681)));
    time(DRACAENE, RIGHT_LEG, frames(4190, 4216), seen_in(frames(4202, 4202)), comes_in(frames(4206, 4206)));
    time(DRACAENE, LEFT_LEG, frames(4214, 4238), seen_in(frames(4225, 4225)), comes_in(frames(4228, 4228)));
    time(DRACAENE, LEFT_LEG, frames(4278, 4300), seen_in(frames(4286, 4286)), comes_in(frames(4288, 4288)));
    /* No shoe stands in the other. Dracaene's right foot landed at 3617 with its toes in her left heel, and crept further in at 3633 to 3637, 3.8 cm deep. Now it lands beside the heel, 2 to 5 cm further left, and stays there until it lifts at 3646. */
    place(DRACAENE, RIGHT_LEG, frames(3604, 3658), to(LEFT, 0.027, BACK, 0.005), ease(13, 9));
    place(DRACAENE, RIGHT_LEG, frames(3624, 3658), to(LEFT, 0.026, BACK, 0.008), ease(18, 9));
    /* Her right foot slid 4 cm aside at 3218 to 3222. It makes a small step of it, 2 cm high. */
    place(DRACAENE, RIGHT_LEG, frames(3212, 3229), to(UP, 0.0225), ease(8, 8));
    /* Eldreda's toe caps met for one frame as her feet change in the air, at 3413, 4082 and 4151. */
    place(ELDREDA, RIGHT_LEG, frames(3402, 3422), to(LEFT, 0.027, FRONT, 0.005), ease(10, 9));
    place(ELDREDA, RIGHT_LEG, frames(4071, 4093), to(LEFT, 0.02), ease(10, 10));
    place(ELDREDA, RIGHT_LEG, frames(4140, 4162), to(LEFT, 0.02), ease(10, 10));
    /* The running steps, 3314 to 3443 and 4050 to 4181. The owner, 1 January 2027: "Pay close attention to how they land their feets in this session, sometimes they were mid-air prior to next leg movement." */
    /* Each next foot left the floor 9 to 14 frames before the other one was down, and up to 14 cm high. In the video Dracaene's dancer springs for about 4 frames, Eldreda's for 1 to 4, Lindverne's for 0 to 4. So each foot lifts later and lands sooner, */
    /* in the frames in which the dancer's does, to a frame or two; a knee is at its highest, on the beat, as before. The legs did not reach the floor from the hips at the top of each step, so the hips come down there, by up to 9 cm, and all above them with them. */
    time(ELDREDA, LEFT_LEG, frames(4046, 4069), seen_in(frames(4055, 4055)), comes_in(frames(4057, 4057)));
    time(ELDREDA, LEFT_LEG, frames(4069, 4098), seen_in(frames(4089, 4089)), comes_in(frames(4085, 4085)));
    time(ELDREDA, LEFT_LEG, frames(4089, 4116), seen_in(frames(4098, 4098)), comes_in(frames(4104, 4104)));
    time(ELDREDA, LEFT_LEG, frames(4116, 4145), seen_in(frames(4136, 4136)), comes_in(frames(4130, 4130)));
    time(ELDREDA, LEFT_LEG, frames(4136, 4163), seen_in(frames(4145, 4145)), comes_in(frames(4151, 4151)));
    time(ELDREDA, LEFT_LEG, frames(4163, 4191), seen_in(frames(4182, 4182)), comes_in(frames(4177, 4177)));
    time(ELDREDA, LEFT_LEG, frames(3309, 3332), seen_in(frames(3318, 3318)), comes_in(frames(3319, 3319)));
    time(ELDREDA, LEFT_LEG, frames(3351, 3377), seen_in(frames(3360, 3360)), comes_in(frames(3366, 3366)));
    time(ELDREDA, LEFT_LEG, frames(3377, 3405), seen_in(frames(3396, 3396)), comes_in(frames(3392, 3392)));
    time(ELDREDA, LEFT_LEG, frames(3399, 3425), seen_in(frames(3408, 3408)), comes_in(frames(3413, 3413)));
    time(ELDREDA, LEFT_LEG, frames(3425, 3451), seen_in(frames(3442, 3442)), comes_in(frames(3439, 3439)));
    time(ELDREDA, RIGHT_LEG, frames(4067, 4095), seen_in(frames(4076, 4076)), comes_in(frames(4082, 4082)));
    time(ELDREDA, RIGHT_LEG, frames(4095, 4121), seen_in(frames(4112, 4112)), comes_in(frames(4107, 4107)));
    time(ELDREDA, RIGHT_LEG, frames(4113, 4139), seen_in(frames(4122, 4122)), comes_in(frames(4128, 4128)));
    time(ELDREDA, RIGHT_LEG, frames(4139, 4167), seen_in(frames(4158, 4158)), comes_in(frames(4153, 4153)));
    time(ELDREDA, RIGHT_LEG, frames(4160, 4189), seen_in(frames(4169, 4169)), comes_in(frames(4175, 4175)));
    time(ELDREDA, RIGHT_LEG, frames(3317, 3335), seen_in(frames(3326, 3326)), comes_in(frames(3322, 3322)));
    time(ELDREDA, RIGHT_LEG, frames(3332, 3356), seen_in(frames(3341, 3341)), comes_in(frames(3344, 3344)));
    time(ELDREDA, RIGHT_LEG, frames(3356, 3381), seen_in(frames(3372, 3372)), comes_in(frames(3369, 3369)));
    time(ELDREDA, RIGHT_LEG, frames(3375, 3402), seen_in(frames(3384, 3384)), comes_in(frames(3390, 3390)));
    time(ELDREDA, RIGHT_LEG, frames(3402, 3428), seen_in(frames(3419, 3419)), comes_in(frames(3415, 3415)));
    time(ELDREDA, RIGHT_LEG, frames(3424, 3450), seen_in(frames(3433, 3433)), comes_in(frames(3437, 3437)));
    time(LINDVERNE, LEFT_LEG, frames(3306, 3328), seen_in(frames(3315, 3315)), comes_in(frames(3317, 3317)));
    time(LINDVERNE, LEFT_LEG, frames(4065, 4094), seen_in(frames(4085, 4085)), comes_in(frames(4082, 4082)));
    time(LINDVERNE, LEFT_LEG, frames(4088, 4116), seen_in(frames(4097, 4097)), comes_in(frames(4104, 4104)));
    time(LINDVERNE, LEFT_LEG, frames(4116, 4141), seen_in(frames(4132, 4132)), comes_in(frames(4129, 4129)));
    time(LINDVERNE, LEFT_LEG, frames(4136, 4162), seen_in(frames(4145, 4145)), comes_in(frames(4151, 4151)));
    time(LINDVERNE, LEFT_LEG, frames(4162, 4188), seen_in(frames(4179, 4179)), comes_in(frames(4176, 4176)));
    time(LINDVERNE, LEFT_LEG, frames(3352, 3379), seen_in(frames(3361, 3361)), comes_in(frames(3366, 3366)));
    time(LINDVERNE, LEFT_LEG, frames(3379, 3404), seen_in(frames(3395, 3395)), comes_in(frames(3391, 3391)));
    time(LINDVERNE, LEFT_LEG, frames(3399, 3425), seen_in(frames(3408, 3408)), comes_in(frames(3413, 3413)));
    time(LINDVERNE, LEFT_LEG, frames(3425, 3453), seen_in(frames(3444, 3444)), comes_in(frames(3439, 3439)));
    time(LINDVERNE, RIGHT_LEG, frames(3311, 3330), seen_in(frames(3321, 3321)), comes_in(frames(3320, 3320)));
    time(LINDVERNE, RIGHT_LEG, frames(4046, 4066), seen_in(frames(4056, 4056)), comes_in(frames(4057, 4057)));
    time(LINDVERNE, RIGHT_LEG, frames(4067, 4093), seen_in(frames(4076, 4076)), comes_in(frames(4081, 4081)));
    time(LINDVERNE, RIGHT_LEG, frames(4093, 4118), seen_in(frames(4109, 4109)), comes_in(frames(4105, 4105)));
    time(LINDVERNE, RIGHT_LEG, frames(4112, 4139), seen_in(frames(4121, 4121)), comes_in(frames(4129, 4129)));
    time(LINDVERNE, RIGHT_LEG, frames(4139, 4164), seen_in(frames(4155, 4155)), comes_in(frames(4153, 4153)));
    time(LINDVERNE, RIGHT_LEG, frames(4162, 4189), seen_in(frames(4171, 4171)), comes_in(frames(4177, 4177)));
    time(LINDVERNE, RIGHT_LEG, frames(3333, 3356), seen_in(frames(3342, 3342)), comes_in(frames(3343, 3343)));
    time(LINDVERNE, RIGHT_LEG, frames(3356, 3381), seen_in(frames(3372, 3372)), comes_in(frames(3368, 3368)));
    time(LINDVERNE, RIGHT_LEG, frames(3375, 3403), seen_in(frames(3384, 3384)), comes_in(frames(3391, 3391)));
    time(LINDVERNE, RIGHT_LEG, frames(3403, 3429), seen_in(frames(3420, 3420)), comes_in(frames(3415, 3415)));
    time(LINDVERNE, RIGHT_LEG, frames(3425, 3451), seen_in(frames(3434, 3434)), comes_in(frames(3439, 3439)));
    time(DRACAENE, LEFT_LEG, frames(3305, 3329), seen_in(frames(3314, 3314)), comes_in(frames(3316, 3316)));
    time(DRACAENE, LEFT_LEG, frames(4041, 4066), seen_in(frames(4050, 4050)), comes_in(frames(4053, 4053)));
    time(DRACAENE, LEFT_LEG, frames(4066, 4096), seen_in(frames(4087, 4087)), comes_in(frames(4083, 4083)));
    time(DRACAENE, LEFT_LEG, frames(4088, 4115), seen_in(frames(4097, 4097)), comes_in(frames(4103, 4103)));
    time(DRACAENE, LEFT_LEG, frames(4115, 4143), seen_in(frames(4134, 4134)), comes_in(frames(4131, 4131)));
    time(DRACAENE, LEFT_LEG, frames(4136, 4161), seen_in(frames(4145, 4145)), comes_in(frames(4150, 4150)));
    time(DRACAENE, LEFT_LEG, frames(4161, 4189), seen_in(frames(4180, 4180)), comes_in(frames(4177, 4177)));
    time(DRACAENE, LEFT_LEG, frames(3329, 3358), seen_in(frames(3349, 3349)), comes_in(frames(3345, 3345)));
    time(DRACAENE, LEFT_LEG, frames(3351, 3377), seen_in(frames(3360, 3360)), comes_in(frames(3365, 3365)));
    time(DRACAENE, LEFT_LEG, frames(3377, 3405), seen_in(frames(3396, 3396)), comes_in(frames(3393, 3393)));
    time(DRACAENE, LEFT_LEG, frames(3397, 3424), seen_in(frames(3406, 3406)), comes_in(frames(3412, 3412)));
    time(DRACAENE, LEFT_LEG, frames(3424, 3450), seen_in(frames(3441, 3441)), comes_in(frames(3439, 3439)));
    time(DRACAENE, RIGHT_LEG, frames(4051, 4068), seen_in(frames(4059, 4059)), comes_in(frames(4057, 4057)));
    time(DRACAENE, RIGHT_LEG, frames(4065, 4090), seen_in(frames(4074, 4074)), comes_in(frames(4079, 4079)));
    time(DRACAENE, RIGHT_LEG, frames(4090, 4120), seen_in(frames(4111, 4111)), comes_in(frames(4107, 4107)));
    time(DRACAENE, RIGHT_LEG, frames(4112, 4138), seen_in(frames(4121, 4121)), comes_in(frames(4127, 4127)));
    time(DRACAENE, RIGHT_LEG, frames(4138, 4166), seen_in(frames(4157, 4157)), comes_in(frames(4153, 4153)));
    time(DRACAENE, RIGHT_LEG, frames(4160, 4187), seen_in(frames(4169, 4169)), comes_in(frames(4174, 4174)));
    time(DRACAENE, RIGHT_LEG, frames(3314, 3331), seen_in(frames(3322, 3322)), comes_in(frames(3319, 3319)));
    time(DRACAENE, RIGHT_LEG, frames(3330, 3354), seen_in(frames(3339, 3339)), comes_in(frames(3341, 3341)));
    time(DRACAENE, RIGHT_LEG, frames(3354, 3382), seen_in(frames(3373, 3373)), comes_in(frames(3369, 3369)));
    time(DRACAENE, RIGHT_LEG, frames(3375, 3400), seen_in(frames(3384, 3384)), comes_in(frames(3389, 3389)));
    time(DRACAENE, RIGHT_LEG, frames(3400, 3427), seen_in(frames(3418, 3418)), comes_in(frames(3415, 3415)));
    time(DRACAENE, RIGHT_LEG, frames(3422, 3447), seen_in(frames(3431, 3431)), comes_in(frames(3436, 3436)));
    /* A foot that is drawn in to the other one touches the floor there, as the dancers' do, and does not turn back in the air: the right one at 3298 and 4033, the left one at 3253 and 3991. */
    place(ELDREDA, RIGHT_LEG, frames(4020, 4056), to(DOWN, 0.065), ease(14, 14));
    place(LINDVERNE, RIGHT_LEG, frames(4022, 4056), to(DOWN, 0.06), ease(13, 13));
    /* A foot came down where the other one still stood. So they stand beside each other, 1 to 4 cm further apart each. */
    place(ELDREDA, RIGHT_LEG, frames(4046, 4094), to(LEFT, 0.036), ease(12, 11));
    place(ELDREDA, LEFT_LEG, frames(4070, 4116), to(RIGHT, 0.038), ease(13, 11));
    place(ELDREDA, LEFT_LEG, frames(4117, 4163), to(RIGHT, 0.036), ease(11, 11));
    place(ELDREDA, RIGHT_LEG, frames(4140, 4187), to(LEFT, 0.036), ease(11, 11));
    place(ELDREDA, LEFT_LEG, frames(3378, 3425), to(RIGHT, 0.022), ease(12, 11));
    place(ELDREDA, RIGHT_LEG, frames(3403, 3450), to(LEFT, 0.022), ease(11, 11));
    place(DRACAENE, RIGHT_LEG, frames(4045, 4090), to(LEFT, 0.036), ease(11, 11));
    place(DRACAENE, LEFT_LEG, frames(4067, 4113), to(RIGHT, 0.038), ease(14, 10));
    place(DRACAENE, RIGHT_LEG, frames(4092, 4136), to(LEFT, 0.01), ease(12, 10));
    place(DRACAENE, LEFT_LEG, frames(3376, 3424), to(RIGHT, 0.011), ease(14, 11));
    place(DRACAENE, RIGHT_LEG, frames(3400, 3447), to(LEFT, 0.011), ease(13, 11));
    /* A leg that was stretched to the end as it left the floor turned its foot by a start, for one frame. */
    place(DRACAENE, HIPS, frames(4138, 4160), to(DOWN, 0.008), ease(10, 10));
    place(ELDREDA, HIPS, frames(3354, 3376), to(DOWN, 0.008), ease(10, 10));
    /* And the left one: */
    place(ELDREDA, LEFT_LEG, frames(3979, 4008), to(DOWN, 0.09), ease(12, 11));
    place(LINDVERNE, LEFT_LEG, frames(3984, 4009), to(DOWN, 0.075), ease(8, 11));
    place(ELDREDA, LEFT_LEG, frames(3240, 3271), to(DOWN, 0.16), ease(13, 12));
    place(LINDVERNE, LEFT_LEG, frames(3246, 3271), to(DOWN, 0.08), ease(8, 11));
    place(LINDVERNE, RIGHT_LEG, frames(3288, 3318), to(DOWN, 0.08), ease(12, 12));
    /* Then every foot either stands, on one spot with its sole flat on the floor, or is in the air and goes there in one even arc. Standing feet crept by up to 1.1 cm, hovered in 145 frames and were in the floor in 74. */
    /* Where a leg is too short to stand flat the heel comes up, by 12 degrees at most, and the hips stay. */
    sure_feet(ALL, LEGS, frames(2961, 4437), 0.015, ease(12, 20));
    soft_knees(ALL, LEGS, frames(2961, 4437), 4.5, goes(12));
    /* "all three's heads were not stable" (the owner on 4059 to 4188; the same steps come at 3321 to 3450). Each head went up and down as far as the hips, five turns a second, and rolled -6, +10 and -5 degrees over a chest that did not. */
    /* Now it tilts once as the arms rise, the chest first and the head some frames behind, and comes back by a little while the arms are up. Lindverne goes furthest, Eldreda least. */
    /* And back and neck take up a part of the bounce. Half of it was asked for; an upright back gives a quarter to two fifths before the chest pumps. Eldreda's begins ten frames later, or her hanging arms would go deeper into her chest. */
    steady(ALL, HEAD, frames(4050, 4188), within(0, 10), ease(14, 14));
    turn(ALL, HEAD, frames(4050, 4112), about(FRONT, 5), ease(14, 42));
    turn(ELDREDA, CHEST, frames(4062, 4180), about(FRONT, -2.5), ease(42, 56));
    turn(ELDREDA, HEAD, frames(4074, 4196), about(FRONT, -1.5), ease(46, 36));
    turn(ELDREDA, HEAD, frames(4112, 4190), about(FRONT, 1.5), ease(24, 40));
    turn(DRACAENE, CHEST, frames(4062, 4180), about(FRONT, -3), ease(42, 56));
    turn(DRACAENE, HEAD, frames(4074, 4196), about(FRONT, -3), ease(46, 36));
    turn(DRACAENE, HEAD, frames(4112, 4190), about(FRONT, 2), ease(24, 40));
    turn(LINDVERNE, CHEST, frames(4062, 4180), about(FRONT, -4), ease(42, 56));
    turn(LINDVERNE, HEAD, frames(4074, 4196), about(FRONT, -5), ease(46, 36));
    turn(LINDVERNE, HEAD, frames(4112, 4190), about(FRONT, 3), ease(24, 40));
    glide(ELDREDA, parts(CHEST, HEAD, ARMS), frames(4058, 4196), 0.5, 15, ease(18, 16));
    glide(dancers(DRACAENE, LINDVERNE), parts(CHEST, HEAD, ARMS), frames(4048, 4196), 0.5, 18, ease(18, 16));
    /* The same, 738 frames earlier: */
    turn(ELDREDA, CHEST, frames(3324, 3442), about(FRONT, -2.5), ease(42, 56));
    turn(ELDREDA, HEAD, frames(3336, 3458), about(FRONT, -3), ease(46, 36));
    turn(ELDREDA, HEAD, frames(3374, 3452), about(FRONT, 1), ease(24, 40));
    turn(DRACAENE, CHEST, frames(3324, 3442), about(FRONT, -3), ease(42, 56));
    turn(DRACAENE, HEAD, frames(3336, 3458), about(FRONT, -4), ease(46, 36));
    turn(DRACAENE, HEAD, frames(3374, 3452), about(FRONT, 1.5), ease(24, 40));
    turn(LINDVERNE, CHEST, frames(3324, 3442), about(FRONT, -4), ease(42, 56));
    turn(LINDVERNE, HEAD, frames(3336, 3458), about(FRONT, -5), ease(46, 36));
    turn(LINDVERNE, HEAD, frames(3374, 3452), about(FRONT, 2), ease(24, 40));
    glide(ELDREDA, parts(CHEST, HEAD, ARMS), frames(3320, 3458), 0.5, 15, ease(18, 16));
    glide(dancers(DRACAENE, LINDVERNE), parts(CHEST, HEAD, ARMS), frames(3310, 3458), 0.5, 18, ease(18, 16));
    /* After these wishes, but for the heads, only skirts, bows and stars were swung anew, 2961 to 4437. Then Lindverne's back left lock (Ctr_Wis_BL_Hair_*), 2832 to 3340 and 3790 to 4437, against the thick round arms and with the 52 degrees that 3_build_1.c tells of: */
    /* it lay in her left arm at 2922 to 2960, and again at 3145 and 3882. In between it stays as it was: with 52 degrees the hook at 3672 to 3710 comes back. */
    /* Lindverne's right arm at the crossing came last (#28): out of a run of steps 2 to 7 only that arm was laid on the finished dance, 3184 to 3276, and then those locks swung anew, 3186 to 3330, that the arm moves. */
    /* So this version is made, from the main folder of the repo, or with --data from a worktree; <try> is a short folder in build\try, and <earlier> the folder of the earlier project:
     *   1. build\tools\bring.exe --dance dances\redreaming-angel --into <try>\c1 --clip Together_ReDreamingAngel --begins 1944 --frames 2961-4436 --chest-in-the-room
     *          --leave "Bip00?,Bip*Pelvis,Bip*Thigh,Bip*Calf,Bip*Foot,Bip*Toe0,Skn*Thigh*,Skn*Calf*,Skn*Knee*,Skn*Foot*,Skn*RouTui,Skn_Star*,Skn*Pelvis*,*_Chest,*_Chest_*,*_Mouth"
     *          --of Eldreda <characters>\Sunbringer.character <characters>\Sunbringer.Moonlit.outfit <trio>\R.motion
     *          --of Lindverne <characters>\Sunbringer.Lindverne.form <characters>\Sunbringer.Lindverne.Moonlit.outfit <trio>\L.motion
     *          --of Dracaene <characters>\Sunbringer.Campus-Lead.form <characters>\Sunbringer.Campus-Lead.Moonlit.outfit <trio>\C.motion "Chorus 1"
     *      <characters> is <earlier>\assets\characters, and <trio> is <earlier>\.claude\worktrees\trio-dances-the-whole-song\build\hand-in-hand\trio
     *   2. build\tools\change.exe --dance <try>\c1\redreaming-angel.made --into <try>\c2 --frames 2896-4437 "Chorus 1"
     *   3. build\tools\weigh.exe --dance <try>\c2\redreaming-angel.made --into <try>\c3 --frames 2961-4437 "Chorus 1"
     *   4. build\tools\clear.exe --chest --dance <try>\c3\redreaming-angel.made --into <try>\c4 --frames 2961-4437 "Chorus 1"
     *   5. build\tools\swing.exe --dance <try>\c4\redreaming-angel.made --into <try>\c5 --frames 2896-4437 "Chorus 1"
     *   6. build\tools\clear.exe --dance <try>\c5\redreaming-angel.made --into <try>\c6 --frames 2896-4437 "Chorus 1"
     *   7. build\tools\join.exe --inside --dance <try>\c6\redreaming-angel.made --into <try>\c7 --frames 2896-4437 "Chorus 1"
     * The calm heads (#28) came after all this, laid on the finished dance: change.exe with these last wishes alone, and then swing.exe, clear.exe and join.exe --inside for 3302-3474 and for 4040-4212. Hips, legs and feet are to the bit as they were.
     * It begins with data\19_build_1_by_the_dancers, where the_dance.c has the three from. Weighed, and cleared of the chest, are only the frames that bring.exe brings, with the one behind them.
     * Not by build\tools\make.exe: it does not know of bring.exe, and leaves clear --chest out where the bodies stay. */
}
