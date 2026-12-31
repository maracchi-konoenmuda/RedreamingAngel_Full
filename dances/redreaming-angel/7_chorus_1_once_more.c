/* 7_chorus_1_once_more.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the dancers, moves and shapes of hands by name, names.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance, in the place where the_dance.c has wishes(chorus_1_once_more)
 * Test:   tests/shared/test_whole_dance.c */
#include "names.h"

WISHES(chorus_1_once_more)
{
    /* ---- Chorus 1, bars 33 to 36 once more, by the depth and facing maps (#28), with the nod before them, frames 2896 to 3349 ---- */
    /* After the owner's looks, 31 December 2026: before the chorus they nod in full, on one beat: down at 2915, up past the center at 2928, settled at 2938. */
    /* Lindverne's tilt keeps her horn clear of her raised wrist, and Eldreda's chest goes along so that her horns stay below hers. */
    turn      (DRACAENE,  HEAD,       frames(2896, 2913), about(LEFT, -4), ease(6, 11));
    turn      (DRACAENE,  HEAD,       frames(2905, 2928), about(LEFT, 32), ease(10, 10));
    turn      (DRACAENE,  HEAD,       frames(2914, 2940), about(FRONT, -7), ease(14, 12));
    turn      (DRACAENE,  HEAD,       frames(2915, 2939), about(LEFT, -9), ease(9, 12));
    turn      (ELDREDA,   HEAD,       frames(2896, 2910), about(LEFT, 5), ease(6, 7));
    turn      (ELDREDA,   CHEST,      frames(2903, 2933), about(LEFT, 9), ease(12, 16));
    turn      (ELDREDA,   HEAD,       frames(2906, 2928), about(LEFT, 16), ease(9, 11));
    turn      (ELDREDA,   HEAD,       frames(2914, 2938), about(LEFT, -10), ease(14, 10));
    turn      (LINDVERNE, HEAD,       frames(2896, 2912), about(LEFT, -5), ease(9, 7));
    turn      (LINDVERNE, HEAD,       frames(2900, 2930), about(FRONT, -9), ease(8, 17));
    turn      (LINDVERNE, HEAD,       frames(2905, 2927), about(LEFT, 35), ease(11, 9));
    turn      (LINDVERNE, HEAD,       frames(2914, 2938), about(LEFT, -14), ease(10, 11));
    /* Dracaene looks at the audience past her L, as her dancer does, and does not turn away. */
    look      (DRACAENE,  HEAD,       frames(2936, 3046), AUDIENCE, face_beside(UP, 3), ease(14, 16));
    turn      (DRACAENE,  HEAD,       frames(2942, 2976), about(UP, 16), ease(15, 16));
    fingers   (ALL,       RIGHT_HAND, frames(2940, 3038), ELL, ease(10, 12));
    /* Places and stance. */
    place     (ELDREDA,   BODY,       frames(3124, 3290), to(FRONT, 0.08), ease(20, 30));
    place     (LINDVERNE, RIGHT_LEG,  frames(3128, 3226), to(LEFT, 0.12), ease(15, 14));
    place     (LINDVERNE, HIPS,       frames(3130, 3226), to(LEFT, 0.05), ease(16, 14));
    /* In the L Lindverne reaches out with a straight arm. */
    place     (LINDVERNE, RIGHT_ARM,  frames(2961, 3040), to(FRONT, 0.25, DOWN, 0.04), ease(16, 16));
    /* From 2952 on her arm keeps its direction through the L and does not swing to her left (the owner, 31 December 2026). */
    place     (LINDVERNE, RIGHT_ARM,  frames(2952, 3044), to(LEFT, 0.14), ease(9, 16));
    /* The L of the other two is at the height of the nose. */
    place     (DRACAENE,  RIGHT_ARM,  frames(2961, 3040), to(DOWN, 0.06), ease(16, 16));
    turn      (ELDREDA,   RIGHT_ARM,  frames(2961, 3022), about(UP, -13), ease(16, 24));
    turn      (ELDREDA,   RIGHT_ARM,  frames(2961, 3022), about(FRONT, -4), ease(16, 24));
    /* Eldreda's arm is down by 2968 and stays there; it does not sink through the hold (the owner, 31 December 2026). */
    turn      (ELDREDA,   RIGHT_ARM,  frames(2953, 3003), about(LEFT, 14), ease(15, 29));
    /* The palm of the L looks at the audience, and Dracaene stands tall in it. */
    palm      (DRACAENE,  RIGHT_HAND, frames(2961, 3036), looks(FRONT), point(UP, UP, LEFT), by(0.8), ease(12, 12));
    palm      (LINDVERNE, RIGHT_HAND, frames(2961, 3036), looks(FRONT), point(UP), by(0.7), ease(12, 12));
    place     (DRACAENE,  HIPS,       frames(2961, 3044), to(UP, 0.04), ease(16, 14));
    /* The finger guns of Lindverne are apart. */
    place     (LINDVERNE, RIGHT_ARM,  frames(3046, 3112), to(RIGHT, 0.05), ease(14, 14));
    place     (LINDVERNE, LEFT_ARM,   frames(3046, 3130), to(LEFT, 0.05, UP, 0.13), ease(16, 26));
    /* The wrists cross as in the earlier viewer: the right forearm goes high over the left one, both palms upright; Lindverne's right wrist then comes down over her left one and presses it (3208 to 3214). */
    through   (ELDREDA,   LEFT_ARM,   frames(3178, 3234), table("20_chorus_1/tables/crossing-Eldreda-left.txt"), ease(6, 7));
    through   (ELDREDA,   RIGHT_ARM,  frames(3174, 3234), table("20_chorus_1/tables/crossing-Eldreda-right.txt"), ease(6, 7));
    through   (DRACAENE,  LEFT_ARM,   frames(3178, 3234), table("20_chorus_1/tables/crossing-Dracaene-left.txt"), ease(6, 7));
    through   (DRACAENE,  RIGHT_ARM,  frames(3174, 3260), table("20_chorus_1/tables/crossing-Dracaene-right.txt"), ease(6, 7));
    through   (LINDVERNE, LEFT_ARM,   frames(3178, 3234), table("20_chorus_1/tables/crossing-Lindverne-left.txt"), ease(6, 7));
    through   (LINDVERNE, RIGHT_ARM,  frames(3174, 3250), table("20_chorus_1/tables/crossing-Lindverne-right.txt"), ease(6, 7));
    /* One arm lies on the head and does not arch over it. */
    place     (ELDREDA,   RIGHT_ARM,  frames(3210, 3262), to(DOWN, 0.06, FRONT, 0.08), ease(14, 14));
    place     (ELDREDA,   RIGHT_ARM,  frames(3212, 3246), to(DOWN, 0.05), ease(12, 12));
    /* Meanwhile the left arm is stretched forward, as the maps have it, and not out to the side only; Lindverne's palm looks along it. */
    palm      (LINDVERNE, LEFT_HAND,  frames(3216, 3248), looks(RIGHT, RIGHT, FRONT), point(UP, RIGHT), ease(11, 11));
    place     (ELDREDA,   LEFT_ARM,   frames(3226, 3264), to(FRONT, 0.14), ease(14, 14));
    place     (ELDREDA,   LEFT_ARM,   frames(3250, 3294), to(FRONT, 0.08), ease(14, 14));
    place     (DRACAENE,  LEFT_ARM,   frames(3258, 3300), to(FRONT, 0.16), ease(14, 14));
    /* Fists that are shut. */
    fingers   (dancers(ELDREDA, DRACAENE), HANDS, frames(3285, 3318), FIST37, ease(12, 13));
    place     (ELDREDA,   RIGHT_ARM,  frames(3282, 3316), to(RIGHT, 0.02, DOWN, 0.04, FRONT, 0.03), ease(12, 12));
    /* Lindverne shows her low palms, and Dracaene's hop is one. */
    palm      (LINDVERNE, RIGHT_HAND, frames(3302, 3349), looks(FRONT), point(DOWN, DOWN, LEFT), ease(13, 16));
    place     (LINDVERNE, RIGHT_ARM,  frames(3302, 3349), to(LEFT, 0.06, FRONT, 0.08), ease(13, 16));
    place     (DRACAENE,  BODY,       frames(3304, 3334), to(UP, 0.06), ease(12, 12));
    /* The knees stay soft where hips or legs were moved. */
    soft_knees(ALL,       LEGS,       frames(2961, 3349), 4.5);
    /* The left fist rests on the side of the waist, the elbow out and back, as in the earlier viewer: in the L, and while the right arm points up. */
    through   (DRACAENE,  LEFT_ARM,   frames(2922, 3048), table("20_chorus_1/tables/waist-Dracaene-1.txt"), ease(4, 4));
    through   (ELDREDA,   LEFT_ARM,   frames(2922, 3040), table("20_chorus_1/tables/waist-Eldreda-1.txt"), ease(4, 4));
    through   (LINDVERNE, LEFT_ARM,   frames(2918, 3048), table("20_chorus_1/tables/waist-Lindverne-1.txt"), ease(4, 4));
    fingers   (ALL,       LEFT_HAND,  frames(2926, 3040), WAIST33, ease(26, 22));
    through   (DRACAENE,  LEFT_ARM,   frames(3112, 3174), table("20_chorus_1/tables/waist-Dracaene-2.txt"), ease(4, 4));
    through   (ELDREDA,   LEFT_ARM,   frames(3116, 3174), table("20_chorus_1/tables/waist-Eldreda-2.txt"), ease(4, 4));
    through   (LINDVERNE, LEFT_ARM,   frames(3108, 3168), table("20_chorus_1/tables/waist-Lindverne-2.txt"), ease(4, 4));
    fingers   (ALL,       LEFT_HAND,  frames(3108, 3168), WAIST33, ease(28, 20));
    /* ---- end of bars 33 to 36 once more ---- */
    /* ---- Chorus 1, bars 37 to 40 once more (#28), frames 3330 to 3698 ---- */
    /* Dracaene's finger gun: aimed at the audience before her chest, drawn back beside the temple with the finger out to the side, and on to the L. */
    place     (DRACAENE,  RIGHT_ARM,  frames(3614, 3664), to(RIGHT, 0.07, DOWN, 0.05), ease(16, 14));
    place     (DRACAENE,  RIGHT_ARM,  frames(3630, 3664), to(RIGHT, 0.05), ease(11, 11));
    place     (DRACAENE,  RIGHT_ARM,  frames(3650, 3698), to(RIGHT, 0.055, FRONT, 0.02, DOWN, 0.01), ease(14, 16));
    palm      (DRACAENE,  RIGHT_HAND, frames(3650, 3684), looks(UP, UP, UP, RIGHT), point(LEFT, LEFT, LEFT, UP), by(0.93), ease(11, 11));
    fingers   (DRACAENE,  RIGHT_HAND, frames(3616, 3698), GUN37, ease(17, 14));
    /* ---- end of bars 37 to 40 once more ---- */

    /* ---- Chorus 1, bars 41 to 44 once more (#28), frames 3699 to 4067: the L, as in bar 33 ---- */
    /* Her arm goes straight at the audience like those of the other two (3721). */
    turn      (LINDVERNE, RIGHT_ARM,  frames(3684, 3766), about(UP, 18), ease(13, 14));
    turn      (LINDVERNE, RIGHT_ARM,  frames(3684, 3766), about(LEFT, 11), ease(13, 14));
    /* The left fist on the side of the waist, as in bar 33 and in the earlier viewer (3721). */
    through   (DRACAENE,  LEFT_ARM,   frames(3664, 3766), table("20_chorus_1/tables/waist-Dracaene-3.txt"), ease(4, 4));
    through   (ELDREDA,   LEFT_ARM,   frames(3664, 3770), table("20_chorus_1/tables/waist-Eldreda-3.txt"), ease(4, 4));
    through   (LINDVERNE, LEFT_ARM,   frames(3664, 3770), table("20_chorus_1/tables/waist-Lindverne-3.txt"), ease(4, 4));
    fingers   (ALL,       LEFT_HAND,  frames(3668, 3770), WAIST33, ease(24, 22));
    /* ---- end of bars 41 to 44 once more ---- */
}
