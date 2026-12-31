/* chorus_1_bars_33_to_36.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the names of the dancers, redreaming-angel.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance's text, in the place where a line "code" of it names this file
 * Test:   tests/shared/test_dance_code.c */
#include "redreaming-angel.h"

THE_DANCE
{
    /* Dracaene looks at the audience past her L, as her dancer does, and does not turn away. */
    not_yet_code("2936-3046  Dracaene   head       look audience up 3 comes 14 goes 16");
    turn(DRACAENE, HEAD, frames(2942, 2976), about(UP, 16), ease(15, 16));
    not_yet_code("2940-3038  all        right-hand fingers ell comes 10 goes 12");
    /* Places and stance. */
    place(ELDREDA, BODY, frames(3124, 3290), to(FRONT, 0.08), ease(20, 30));
    place(LINDVERNE, RIGHT_LEG, frames(3128, 3226), to(LEFT, 0.12), ease(15, 14));
    place(LINDVERNE, HIPS, frames(3130, 3226), to(LEFT, 0.05), ease(16, 14));
    /* In the L Lindverne reaches out with a straight arm. */
    place(LINDVERNE, RIGHT_ARM, frames(2961, 3040), to(FRONT, 0.25, DOWN, 0.04), ease(16, 16));
    /* From 2952 on her arm keeps its direction through the L and does not swing to her left (the owner, 31 December 2026). */
    place(LINDVERNE, RIGHT_ARM, frames(2952, 3044), to(LEFT, 0.14), ease(9, 16));
    /* The L of the other two is at the height of the nose. */
    place(DRACAENE, RIGHT_ARM, frames(2961, 3040), to(DOWN, 0.06), ease(16, 16));
    turn(ELDREDA, RIGHT_ARM, frames(2961, 3022), about(UP, -13), ease(16, 24));
    turn(ELDREDA, RIGHT_ARM, frames(2961, 3022), about(FRONT, -4), ease(16, 24));
    /* Eldreda's arm is down by 2968 and stays there; it does not sink through the hold (the owner, 31 December 2026). */
    turn(ELDREDA, RIGHT_ARM, frames(2953, 3003), about(LEFT, 14), ease(15, 29));
    /* The palm of the L looks at the audience, and Dracaene stands tall in it. */
    not_yet_code("2961-3036  Dracaene   right-hand palm front fingers up+up+left by 0.8 comes 12 goes 12");
    not_yet_code("2961-3036  Lindverne  right-hand palm front fingers up by 0.7 comes 12 goes 12");
    place(DRACAENE, HIPS, frames(2961, 3044), to(UP, 0.04), ease(16, 14));
    /* The finger guns of Lindverne are apart. */
    place(LINDVERNE, RIGHT_ARM, frames(3046, 3112), to(RIGHT, 0.05), ease(14, 14));
    place(LINDVERNE, LEFT_ARM, frames(3046, 3130), to(LEFT, 0.05, UP, 0.13), ease(16, 26));
    /* The wrists cross as in the earlier viewer: the right forearm goes high over the left one, both palms upright; Lindverne's right wrist then comes down over her left one and presses it (3208 to 3214). */
    not_yet_code("3178-3234  Eldreda    left-arm   through 20_chorus_1/tables/crossing-Eldreda-left.txt comes 6 goes 7");
    not_yet_code("3174-3234  Eldreda    right-arm  through 20_chorus_1/tables/crossing-Eldreda-right.txt comes 6 goes 7");
    not_yet_code("3178-3234  Dracaene   left-arm   through 20_chorus_1/tables/crossing-Dracaene-left.txt comes 6 goes 7");
    not_yet_code("3174-3260  Dracaene   right-arm  through 20_chorus_1/tables/crossing-Dracaene-right.txt comes 6 goes 7");
    not_yet_code("3178-3234  Lindverne  left-arm   through 20_chorus_1/tables/crossing-Lindverne-left.txt comes 6 goes 7");
    not_yet_code("3174-3250  Lindverne  right-arm  through 20_chorus_1/tables/crossing-Lindverne-right.txt comes 6 goes 7");
    /* One arm lies on the head and does not arch over it. */
    place(ELDREDA, RIGHT_ARM, frames(3210, 3262), to(DOWN, 0.06, FRONT, 0.08), ease(14, 14));
    place(ELDREDA, RIGHT_ARM, frames(3212, 3246), to(DOWN, 0.05), ease(12, 12));
    /* Meanwhile the left arm is stretched forward, as the maps have it, and not out to the side only; Lindverne's palm looks along it. */
    not_yet_code("3216-3248  Lindverne  left-hand  palm right+right+front fingers up+right comes 11 goes 11");
    place(ELDREDA, LEFT_ARM, frames(3226, 3264), to(FRONT, 0.14), ease(14, 14));
    place(ELDREDA, LEFT_ARM, frames(3250, 3294), to(FRONT, 0.08), ease(14, 14));
    place(DRACAENE, LEFT_ARM, frames(3258, 3300), to(FRONT, 0.16), ease(14, 14));
    /* Fists that are shut. */
    not_yet_code("3285-3318  Eldreda,Dracaene hands fingers fist37 comes 12 goes 13");
    place(ELDREDA, RIGHT_ARM, frames(3282, 3316), to(RIGHT, 0.02, DOWN, 0.04, FRONT, 0.03), ease(12, 12));
    /* Lindverne shows her low palms, and Dracaene's hop is one. */
    not_yet_code("3302-3349  Lindverne  right-hand palm front fingers down+down+left comes 13 goes 16");
    place(LINDVERNE, RIGHT_ARM, frames(3302, 3349), to(LEFT, 0.06, FRONT, 0.08), ease(13, 16));
    place(DRACAENE, BODY, frames(3304, 3334), to(UP, 0.06), ease(12, 12));
    /* The knees stay soft where hips or legs were moved. */
    not_yet_code("2961-3349  all        legs       soft-knees 4.5");
    /* The left fist rests on the side of the waist, the elbow out and back, as in the earlier viewer: in the L, and while the right arm points up. */
    not_yet_code("2922-3048  Dracaene   left-arm   through 20_chorus_1/tables/waist-Dracaene-1.txt comes 4 goes 4");
    not_yet_code("2922-3040  Eldreda    left-arm   through 20_chorus_1/tables/waist-Eldreda-1.txt comes 4 goes 4");
    not_yet_code("2918-3048  Lindverne  left-arm   through 20_chorus_1/tables/waist-Lindverne-1.txt comes 4 goes 4");
    not_yet_code("2926-3040  all        left-hand  fingers waist33 comes 26 goes 22");
    not_yet_code("3112-3174  Dracaene   left-arm   through 20_chorus_1/tables/waist-Dracaene-2.txt comes 4 goes 4");
    not_yet_code("3116-3174  Eldreda    left-arm   through 20_chorus_1/tables/waist-Eldreda-2.txt comes 4 goes 4");
    not_yet_code("3108-3168  Lindverne  left-arm   through 20_chorus_1/tables/waist-Lindverne-2.txt comes 4 goes 4");
    not_yet_code("3108-3168  all        left-hand  fingers waist33 comes 28 goes 20");
    /* ---- end of bars 33 to 36 once more ---- */
}
