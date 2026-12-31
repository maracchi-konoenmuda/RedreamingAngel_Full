/* 6_bars_29_to_56.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the dancers, moves and shapes of hands by name, names.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance, in the place where the_dance.c has wishes(bars_29_to_56)
 * Test:   tests/shared/test_whole_dance.c */
#include "names.h"

WISHES(bars_29_to_56)
{
    /* ---- Over all bars 29 to 56, frames 2592 to 5175 ---- */
    /* Two lines that move nothing: they tie the three sections together, so that one run makes them all. */
    done(turn    (DRACAENE,  HEAD,       frames(2940, 2982), about(UP, 1), by(0)));
    done(turn    (DRACAENE,  HEAD,       frames(4417, 4459), about(UP, 1), by(0)));
    /* No small ripples; the hops of bars 37 to 40 and 45 to 47 keep their quick legs. In the hops of bars 33 to 36 only the finest shake goes, or the heads would stand still. */
    done(steady  (ALL,       parts(HIPS, CHEST, HEAD, ARMS), frames(2592, 2968), within(0.01, 2), ease(16, 14)));
    done(steady  (dancers(ELDREDA, LINDVERNE), parts(HIPS, CHEST, HEAD), frames(3128, 4470), within(0.01, 0.4), ease(14, 14)));
    done(steady  (DRACAENE,  parts(HIPS, CHEST, HEAD), frames(3128, 3862), within(0.01, 0.4), ease(14, 14)));
    done(steady  (DRACAENE,  parts(HIPS, CHEST, HEAD), frames(3848, 4470), within(0.01, 2), ease(14, 14)));
    done(steady  (ALL,       ARMS,       frames(3128, 4470), within(0.01, 2), ease(14, 14)));
    done(steady  (ALL,       parts(HIPS, CHEST, HEAD, ARMS), frames(4456, 5175), within(0.01, 2), ease(14, 14)));
    done(steady  (ALL,       parts(HIPS, CHEST, HEAD, ARMS), frames(2954, 3142), within(0.01, 0.4), ease(14, 14)));
    done(steady  (ALL,       LEGS,       frames(2592, 3340), within(0, 3), ease(16, 14)));
    done(steady  (ALL,       LEGS,       frames(4300, 5175), within(0, 3), ease(20, 14)));
    /* ---- where their feet point ---- */
    /* The reading of the video turns a foot that is turned out back to the front, by 15 to 40 degrees. So each stand was measured in the picture itself, from heel to toe on the floor, and where ours was more */
    /* than some 10 degrees off it is turned here as the dancer's: mostly at the ankle over the ball, by 30 degrees at most, as the knees were read rightly; what goes beyond comes from the hip. */
         roll    (ELDREDA,   LEFT_FOOT,  frames(2592, 2633), over(TOES_OUT, 16), ease(10, 11));
         turn    (ELDREDA,   LEFT_LEG,   frames(2592, 2633), about(UP, -4), ease(10, 11));
         roll    (ELDREDA,   LEFT_FOOT,  frames(2628, 2662), over(TOES_OUT, 24), ease(7, 8));
         turn    (ELDREDA,   LEFT_LEG,   frames(2628, 2662), about(UP, -6), ease(7, 8));
         roll    (ELDREDA,   RIGHT_FOOT, frames(2650, 2677), over(TOES_OUT, 16), ease(7, 8));
         turn    (ELDREDA,   RIGHT_LEG,  frames(2650, 2677), about(UP, 4), ease(7, 8));
         roll    (ELDREDA,   RIGHT_FOOT, frames(2697, 2776), over(TOES_OUT, 10), ease(10, 12));
         turn    (ELDREDA,   RIGHT_LEG,  frames(2697, 2776), about(UP, 2), ease(10, 12));
         roll    (ELDREDA,   LEFT_FOOT,  frames(2711, 2769), over(TOES_IN, 10), ease(10, 12));
         turn    (ELDREDA,   LEFT_LEG,   frames(2711, 2769), about(UP, 3), ease(10, 12));
         roll    (ELDREDA,   LEFT_FOOT,  frames(2793, 2817), over(TOES_OUT, 19), ease(7, 8));
         turn    (ELDREDA,   LEFT_LEG,   frames(2793, 2817), about(UP, -5), ease(7, 8));
         roll    (ELDREDA,   RIGHT_FOOT, frames(2806, 2833), over(TOES_IN, 10), ease(7, 8));
         turn    (ELDREDA,   RIGHT_LEG,  frames(2806, 2833), about(UP, -3), ease(7, 8));
         roll    (ELDREDA,   LEFT_FOOT,  frames(2820, 2851), over(TOES_OUT, 10), ease(7, 8));
         turn    (ELDREDA,   LEFT_LEG,   frames(2820, 2851), about(UP, -2), ease(7, 8));
         roll    (ELDREDA,   RIGHT_FOOT, frames(2844, 2872), over(TOES_OUT, 18), ease(7, 8));
         turn    (ELDREDA,   RIGHT_LEG,  frames(2844, 2872), about(UP, 5), ease(7, 8));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(2859, 2952), over(TOES_OUT, 20), ease(10, 12)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(2859, 2952), about(UP, 5), ease(10, 12)));
    done(roll    (ELDREDA,   LEFT_FOOT,  frames(2864, 2953), over(TOES_OUT, 18), ease(10, 12)));
    done(turn    (ELDREDA,   LEFT_LEG,   frames(2864, 2953), about(UP, -4), ease(10, 12)));
    done(roll    (ELDREDA,   LEFT_FOOT,  frames(2963, 2987), over(TOES_OUT, 12), ease(7, 8)));
    done(turn    (ELDREDA,   LEFT_LEG,   frames(2963, 2987), about(UP, -3), ease(7, 8)));
    done(roll    (ELDREDA,   LEFT_FOOT,  frames(2974, 3099), over(TOES_OUT, 12), ease(10, 12)));
    done(turn    (ELDREDA,   LEFT_LEG,   frames(2974, 3099), about(UP, -3), ease(10, 12)));
    done(roll    (ELDREDA,   LEFT_FOOT,  frames(3090, 3117), over(TOES_OUT, 14), ease(7, 8)));
    done(turn    (ELDREDA,   LEFT_LEG,   frames(3090, 3117), about(UP, -4), ease(7, 8)));
    done(roll    (ELDREDA,   LEFT_FOOT,  frames(3107, 3125), over(TOES_IN, 12), ease(7, 8)));
    done(turn    (ELDREDA,   LEFT_LEG,   frames(3107, 3125), about(UP, 3), ease(7, 8)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(3153, 3182), over(TOES_OUT, 13), ease(7, 8)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(3153, 3182), about(UP, 3), ease(7, 8)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(3180, 3208), over(TOES_OUT, 22), ease(7, 8)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(3180, 3208), about(UP, 6), ease(7, 8)));
    done(roll    (ELDREDA,   LEFT_FOOT,  frames(3181, 3206), over(TOES_OUT, 12), ease(7, 8)));
    done(turn    (ELDREDA,   LEFT_LEG,   frames(3181, 3206), about(UP, -3), ease(7, 8)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(3198, 3231), over(TOES_OUT, 18), ease(7, 8)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(3198, 3231), about(UP, 4), ease(7, 8)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(3225, 3281), over(TOES_OUT, 10), ease(10, 12)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(3225, 3281), about(UP, 3), ease(10, 12)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(3312, 3346), over(TOES_OUT, 12), ease(7, 8)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(3312, 3346), about(UP, 3), ease(7, 8)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(3548, 3609), over(TOES_OUT, 10), ease(10, 12)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(3548, 3609), about(UP, 2), ease(10, 12)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(3891, 3956), over(TOES_OUT, 14), ease(10, 12)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(3891, 3956), about(UP, 4), ease(10, 12)));
    done(roll    (ELDREDA,   LEFT_FOOT,  frames(3917, 3939), over(TOES_OUT, 16), ease(7, 8)));
    done(turn    (ELDREDA,   LEFT_LEG,   frames(3917, 3939), about(UP, -4), ease(7, 8)));
    done(roll    (ELDREDA,   LEFT_FOOT,  frames(3929, 3947), over(TOES_OUT, 12), ease(7, 8)));
    done(turn    (ELDREDA,   LEFT_LEG,   frames(3929, 3947), about(UP, -3), ease(7, 8)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(3942, 3967), over(TOES_OUT, 16), ease(7, 8)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(3942, 3967), about(UP, 4), ease(7, 8)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(3954, 4012), over(TOES_OUT, 13), ease(10, 12)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(3954, 4012), about(UP, 3), ease(10, 12)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(4027, 4049), over(TOES_OUT, 10), ease(7, 8)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(4027, 4049), about(UP, 3), ease(7, 8)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(4052, 4083), over(TOES_OUT, 12), ease(7, 8)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(4052, 4083), about(UP, 3), ease(7, 8)));
    done(roll    (ELDREDA,   LEFT_FOOT,  frames(4242, 4284), over(TOES_OUT, 10), ease(9, 9)));
    done(turn    (ELDREDA,   LEFT_LEG,   frames(4242, 4284), about(UP, -2), ease(9, 9)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(4682, 4730), over(TOES_OUT, 10), ease(10, 10)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(4682, 4730), about(UP, 2), ease(10, 10)));
    done(roll    (ELDREDA,   LEFT_FOOT,  frames(4704, 4770), over(TOES_OUT, 19), ease(10, 12)));
    done(turn    (ELDREDA,   LEFT_LEG,   frames(4704, 4770), about(UP, -5), ease(10, 12)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(4751, 4875), over(TOES_OUT, 11), ease(10, 12)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(4751, 4875), about(UP, 3), ease(10, 12)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(4896, 4951), over(TOES_OUT, 10), ease(10, 12)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(4896, 4951), about(UP, 3), ease(10, 12)));
    done(roll    (ELDREDA,   RIGHT_FOOT, frames(5066, 5140), over(TOES_OUT, 12), ease(10, 12)));
    done(turn    (ELDREDA,   RIGHT_LEG,  frames(5066, 5140), about(UP, 3), ease(10, 12)));
         roll    (LINDVERNE, LEFT_FOOT,  frames(2592, 2644), over(TOES_OUT, 24), ease(10, 12));
         turn    (LINDVERNE, LEFT_LEG,   frames(2592, 2644), about(UP, -6), ease(10, 12));
         roll    (LINDVERNE, RIGHT_FOOT, frames(2604, 2627), over(TOES_IN, 11), ease(7, 8));
         turn    (LINDVERNE, RIGHT_LEG,  frames(2604, 2627), about(UP, -3), ease(7, 8));
         roll    (LINDVERNE, LEFT_FOOT,  frames(2637, 2717), over(TOES_IN, 8), ease(10, 12));
         turn    (LINDVERNE, LEFT_LEG,   frames(2637, 2717), about(UP, 2), ease(10, 12));
         roll    (LINDVERNE, RIGHT_FOOT, frames(2758, 2789), over(TOES_IN, 10), ease(7, 8));
         turn    (LINDVERNE, RIGHT_LEG,  frames(2758, 2789), about(UP, -2), ease(7, 8));
         roll    (LINDVERNE, RIGHT_FOOT, frames(2791, 2821), over(TOES_OUT, 25), ease(7, 8));
         turn    (LINDVERNE, RIGHT_LEG,  frames(2791, 2821), about(UP, 6), ease(7, 8));
         roll    (LINDVERNE, RIGHT_FOOT, frames(2830, 2856), over(TOES_IN, 20), ease(7, 8));
         turn    (LINDVERNE, RIGHT_LEG,  frames(2830, 2856), about(UP, -5), ease(7, 8));
         roll    (LINDVERNE, RIGHT_FOOT, frames(2846, 2863), over(TOES_IN, 10), ease(7, 8));
         turn    (LINDVERNE, RIGHT_LEG,  frames(2846, 2863), about(UP, -2), ease(7, 8));
    done(roll    (LINDVERNE, RIGHT_FOOT, frames(2850, 2952), over(TOES_OUT, 16), ease(10, 12)));
    done(turn    (LINDVERNE, RIGHT_LEG,  frames(2850, 2952), about(UP, 4), ease(10, 12)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(2855, 2953), over(TOES_OUT, 30), ease(10, 12)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(2855, 2953), about(UP, -10), ease(10, 12)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(2939, 2960), over(TOES_OUT, 13), ease(7, 8)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(2939, 2960), about(UP, -3), ease(7, 8)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(2947, 3143), over(TOES_OUT, 23), ease(10, 12)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(2947, 3143), about(UP, -6), ease(10, 12)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(3145, 3193), over(TOES_OUT, 15), ease(10, 10)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(3145, 3193), about(UP, -4), ease(10, 10)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(3181, 3206), over(TOES_OUT, 22), ease(7, 8)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(3181, 3206), about(UP, -5), ease(7, 8)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(3193, 3247), over(TOES_OUT, 18), ease(10, 12)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(3193, 3247), about(UP, -4), ease(10, 12)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(3265, 3325), over(TOES_OUT, 26), ease(10, 12)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(3265, 3325), about(UP, -7), ease(10, 12)));
    done(roll    (LINDVERNE, RIGHT_FOOT, frames(3293, 3312), over(TOES_IN, 11), ease(7, 8)));
    done(turn    (LINDVERNE, RIGHT_LEG,  frames(3293, 3312), about(UP, -3), ease(7, 8)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(3336, 3368), over(TOES_OUT, 10), ease(7, 8)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(3336, 3368), about(UP, -2), ease(7, 8)));
    done(roll    (LINDVERNE, RIGHT_FOOT, frames(3522, 3540), over(TOES_OUT, 18), ease(7, 8)));
    done(turn    (LINDVERNE, RIGHT_LEG,  frames(3522, 3540), about(UP, 5), ease(7, 8)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(3535, 3567), over(TOES_OUT, 11), ease(7, 8)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(3535, 3567), about(UP, -3), ease(7, 8)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(3587, 3669), over(TOES_OUT, 11), ease(10, 12)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(3587, 3669), about(UP, -3), ease(10, 12)));
    done(roll    (LINDVERNE, RIGHT_FOOT, frames(3593, 3610), over(TOES_OUT, 16), ease(7, 8)));
    done(turn    (LINDVERNE, RIGHT_LEG,  frames(3593, 3610), about(UP, 4), ease(7, 8)));
    done(roll    (LINDVERNE, RIGHT_FOOT, frames(3612, 3664), over(TOES_OUT, 9), ease(10, 11)));
    done(turn    (LINDVERNE, RIGHT_LEG,  frames(3612, 3664), about(UP, 2), ease(10, 11)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(3677, 3715), over(TOES_OUT, 11), ease(8, 8)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(3677, 3715), about(UP, -3), ease(8, 8)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(3702, 3779), over(TOES_OUT, 14), ease(10, 12)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(3702, 3779), about(UP, -4), ease(10, 12)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(3762, 3858), over(TOES_OUT, 17), ease(10, 12)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(3762, 3858), about(UP, -4), ease(10, 12)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(3867, 3984), over(TOES_OUT, 14), ease(10, 12)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(3867, 3984), about(UP, -3), ease(10, 12)));
    done(roll    (LINDVERNE, RIGHT_FOOT, frames(3873, 3905), over(TOES_OUT, 11), ease(7, 8)));
    done(turn    (LINDVERNE, RIGHT_LEG,  frames(3873, 3905), about(UP, 3), ease(7, 8)));
    done(roll    (LINDVERNE, RIGHT_FOOT, frames(3966, 4022), over(TOES_OUT, 12), ease(10, 12)));
    done(turn    (LINDVERNE, RIGHT_LEG,  frames(3966, 4022), about(UP, 3), ease(10, 12)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(4002, 4059), over(TOES_OUT, 14), ease(10, 12)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(4002, 4059), about(UP, -4), ease(10, 12)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(4350, 4543), over(TOES_OUT, 10), ease(10, 12)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(4350, 4543), about(UP, -3), ease(10, 12)));
    done(roll    (LINDVERNE, RIGHT_FOOT, frames(4526, 4592), over(TOES_OUT, 16), ease(10, 12)));
    done(turn    (LINDVERNE, RIGHT_LEG,  frames(4526, 4592), about(UP, 4), ease(10, 12)));
    done(roll    (LINDVERNE, RIGHT_FOOT, frames(4793, 4907), over(TOES_OUT, 8), ease(10, 12)));
    done(turn    (LINDVERNE, RIGHT_LEG,  frames(4793, 4907), about(UP, 2), ease(10, 12)));
    done(roll    (LINDVERNE, LEFT_FOOT,  frames(4955, 4974), over(TOES_OUT, 14), ease(7, 8)));
    done(turn    (LINDVERNE, LEFT_LEG,   frames(4955, 4974), about(UP, -3), ease(7, 8)));
         roll    (DRACAENE,  LEFT_FOOT,  frames(2592, 2644), over(TOES_OUT, 12), ease(10, 12));
         turn    (DRACAENE,  LEFT_LEG,   frames(2592, 2644), about(UP, -3), ease(10, 12));
         roll    (DRACAENE,  LEFT_FOOT,  frames(2627, 2683), over(TOES_OUT, 14), ease(10, 12));
         turn    (DRACAENE,  LEFT_LEG,   frames(2627, 2683), about(UP, -4), ease(10, 12));
         roll    (DRACAENE,  RIGHT_FOOT, frames(2701, 2769), over(TOES_OUT, 18), ease(10, 12));
         turn    (DRACAENE,  RIGHT_LEG,  frames(2701, 2769), about(UP, 4), ease(10, 12));
         later   (DRACAENE,  RIGHT_LEG,  frames(2752, 2782), 4, at(frames(2760, 2766)));
         later   (ELDREDA,   RIGHT_LEG,  frames(2750, 2802), 3, at(frames(2768, 2777)));
         later   (ELDREDA,   LEFT_LEG,   frames(2792, 2836), 3, at(frames(2808, 2817)));
         later   (DRACAENE,  RIGHT_LEG,  frames(2806, 2842), 4, at(frames(2815, 2822)));
         place   (DRACAENE,  RIGHT_LEG,  frames(2759, 2781), to(DOWN, 0.08), ease(10, 9));
         place   (DRACAENE,  LEGS,       frames(2753, 2769), to(DOWN, 0.018), ease(5, 5));
         roll    (DRACAENE,  LEFT_FOOT,  frames(2716, 2743), over(TOES_IN, 12), ease(7, 8));
         turn    (DRACAENE,  LEFT_LEG,   frames(2716, 2743), about(UP, 3), ease(7, 8));
         roll    (DRACAENE,  RIGHT_FOOT, frames(2798, 2822), over(TOES_IN, 26), ease(7, 8));
         turn    (DRACAENE,  RIGHT_LEG,  frames(2798, 2822), about(UP, -6), ease(7, 8));
    done(roll    (DRACAENE,  LEFT_FOOT,  frames(2950, 2973), over(TOES_OUT, 12), ease(7, 8)));
    done(turn    (DRACAENE,  LEFT_LEG,   frames(2950, 2973), about(UP, -3), ease(7, 8)));
    done(roll    (DRACAENE,  RIGHT_FOOT, frames(3180, 3205), over(TOES_OUT, 14), ease(7, 8)));
    done(turn    (DRACAENE,  RIGHT_LEG,  frames(3180, 3205), about(UP, 4), ease(7, 8)));
    done(roll    (DRACAENE,  RIGHT_FOOT, frames(3221, 3280), over(TOES_OUT, 8), ease(10, 12)));
    done(turn    (DRACAENE,  RIGHT_LEG,  frames(3221, 3280), about(UP, 2), ease(10, 12)));
    done(roll    (DRACAENE,  LEFT_FOOT,  frames(3570, 3588), over(TOES_OUT, 12), ease(7, 8)));
    done(turn    (DRACAENE,  LEFT_LEG,   frames(3570, 3588), about(UP, -3), ease(7, 8)));
    done(roll    (DRACAENE,  RIGHT_FOOT, frames(3609, 3657), over(TOES_OUT, 15), ease(10, 10)));
    done(turn    (DRACAENE,  RIGHT_LEG,  frames(3609, 3657), about(UP, 4), ease(10, 10)));
    done(roll    (DRACAENE,  LEFT_FOOT,  frames(3841, 3874), over(TOES_IN, 12), ease(7, 8)));
    done(turn    (DRACAENE,  LEFT_LEG,   frames(3841, 3874), about(UP, 3), ease(7, 8)));
    done(roll    (DRACAENE,  LEFT_FOOT,  frames(3983, 4000), over(TOES_OUT, 22), ease(7, 8)));
    done(turn    (DRACAENE,  LEFT_LEG,   frames(3983, 4000), about(UP, -5), ease(7, 8)));
    done(roll    (DRACAENE,  LEFT_FOOT,  frames(4325, 4368), over(TOES_IN, 16), ease(9, 9)));
    done(turn    (DRACAENE,  LEFT_LEG,   frames(4325, 4368), about(UP, 4), ease(9, 9)));
    done(roll    (DRACAENE,  RIGHT_FOOT, frames(4596, 4673), over(TOES_OUT, 10), ease(10, 12)));
    done(turn    (DRACAENE,  RIGHT_LEG,  frames(4596, 4673), about(UP, 3), ease(10, 12)));
    done(roll    (DRACAENE,  LEFT_FOOT,  frames(4659, 4689), over(TOES_IN, 22), ease(7, 8)));
    done(turn    (DRACAENE,  LEFT_LEG,   frames(4659, 4689), about(UP, 6), ease(7, 8)));
    done(roll    (DRACAENE,  RIGHT_FOOT, frames(4659, 4684), over(TOES_OUT, 24), ease(7, 8)));
    done(turn    (DRACAENE,  RIGHT_LEG,  frames(4659, 4684), about(UP, 6), ease(7, 8)));
    done(roll    (DRACAENE,  LEFT_FOOT,  frames(4793, 4866), over(TOES_OUT, 10), ease(10, 12)));
    done(turn    (DRACAENE,  LEFT_LEG,   frames(4793, 4866), about(UP, -3), ease(10, 12)));
    done(roll    (DRACAENE,  LEFT_FOOT,  frames(4918, 4949), over(TOES_IN, 11), ease(7, 8)));
    done(turn    (DRACAENE,  LEFT_LEG,   frames(4918, 4949), about(UP, 3), ease(7, 8)));

    /* Their bounce as far as the dancers', of which reading and evening had left about half. Where the dancers hop on the standing leg on each beat (bars 33 to 36 and 41 to 44) the feet go up with the hips, heel first; */
    /* the foot leaves the floor once the leg is stretched. */
    done(bounce  (dancers(ELDREDA, LINDVERNE), HIPS, frames(2592, 2954), 1.3, ease(20, 12)));
    done(bounce  (DRACAENE,  HIPS,       frames(2592, 2954), 1.6, ease(20, 12)));
    done(bounce  (ELDREDA,   parts(HIPS, LEGS), frames(2954, 3144), 1.65, hop(1.2), ease(14, 16)));
    done(bounce  (ELDREDA,   HIPS,       frames(3172, 3328), 1.89, ease(14, 12)));
    done(bounce  (LINDVERNE, parts(HIPS, LEGS), frames(2954, 3144), 1.8, hop(1.2), ease(14, 16)));
    done(bounce  (LINDVERNE, HIPS,       frames(3172, 3328), 2.03, ease(14, 12)));
    done(bounce  (DRACAENE,  parts(HIPS, LEGS), frames(2954, 3144), 1.85, hop(1.2), ease(14, 16)));
    done(bounce  (DRACAENE,  HIPS,       frames(3172, 3328), 1.8, ease(14, 12)));
    done(place   (DRACAENE,  RIGHT_LEG,  frames(3041, 3063), to(UP, 0.04, RIGHT, 0.07, FRONT, 0.06), ease(11, 11)));
    done(place   (DRACAENE,  RIGHT_LEG,  frames(3063, 3085), to(UP, 0.02, RIGHT, 0.03, FRONT, 0.05), ease(11, 11)));
    done(place   (DRACAENE,  RIGHT_LEG,  frames(3086, 3108), to(UP, 0.04, RIGHT, 0.05, FRONT, 0.05), ease(11, 11)));
    /* In the last kick all of it stands below the bounce: above it a leg that is stretched far out counts as one she stands on, and lifts the other foot where she lands. */
    done(place   (DRACAENE,  RIGHT_LEG,  frames(3098, 3142), to(RIGHT, 0.06, FRONT, 0.05), ease(18, 18)));
    done(place   (DRACAENE,  RIGHT_LEG,  frames(3110, 3134), to(UP, 0.03, FRONT, 0.06), ease(11, 11)));
    done(place   (LINDVERNE, RIGHT_LEG,  frames(3041, 3061), to(RIGHT, 0.04, UP, 0.02, FRONT, 0.01), ease(10, 10)));
    done(bounce  (ELDREDA,   parts(HIPS, LEGS), frames(3328, 3456), 1.45, hop(0.6), ease(26, 14)));
    done(bounce  (LINDVERNE, parts(HIPS, LEGS), frames(3328, 3456), 1.8, hop(1), ease(26, 14)));
    done(bounce  (DRACAENE,  parts(HIPS, LEGS), frames(3328, 3456), 1.35, hop(0.6), ease(26, 14)));
    done(bounce  (ELDREDA,   HIPS,       frames(3456, 3692), 3.1, ease(18, 10)));
    done(bounce  (LINDVERNE, HIPS,       frames(3456, 3692), 3.33, ease(10, 10)));
    done(bounce  (DRACAENE,  parts(HIPS, LEGS), frames(3456, 3692), 3.2, hop(0.7), ease(14, 10)));
    done(bounce  (ELDREDA,   parts(HIPS, LEGS), frames(3692, 3789), 2.4, hop(1), ease(14, 18)));
    done(bounce  (ELDREDA,   parts(HIPS, LEGS), frames(3789, 3882), 1.3, hop(0.9), ease(8, 16)));
    done(bounce  (ELDREDA,   HIPS,       frames(3882, 4066), 2.16, ease(14, 12)));
    done(bounce  (LINDVERNE, parts(HIPS, LEGS), frames(3692, 3785), 2.15, hop(1), ease(14, 14)));
    done(bounce  (LINDVERNE, parts(HIPS, LEGS), frames(3785, 3882), 1.5, hop(0.9), ease(8, 16)));
    done(bounce  (LINDVERNE, HIPS,       frames(3882, 4066), 2.17, ease(14, 12)));
    done(bounce  (DRACAENE,  parts(HIPS, LEGS), frames(3692, 3778), 2.4, hop(0.95), ease(14, 14)));
    done(bounce  (DRACAENE,  parts(HIPS, LEGS), frames(3764, 3882), 1.25, hop(0.9), ease(14, 16)));
    done(bounce  (DRACAENE,  HIPS,       frames(3882, 4066), 2.4, ease(14, 12)));
    done(bounce  (ELDREDA,   parts(HIPS, LEGS), frames(4066, 4194), 1.45, hop(0.9), ease(14, 10)));
    done(bounce  (LINDVERNE, parts(HIPS, LEGS), frames(4066, 4194), 1.8, hop(0.9), ease(14, 10)));
    done(bounce  (DRACAENE,  parts(HIPS, LEGS), frames(4066, 4194), 1.9, hop(0.85), ease(14, 16)));
    done(bounce  (ELDREDA,   HIPS,       frames(4194, 4440), 3.1, ease(18, 14)));
    done(bounce  (LINDVERNE, HIPS,       frames(4194, 4440), 3.33, ease(10, 14)));
    done(place   (ELDREDA,   LEFT_LEG,   frames(4095, 4116), to(UP, 0.05), ease(10, 11)));
    done(place   (ELDREDA,   LEFT_LEG,   frames(4120, 4143), to(UP, 0.04), ease(9, 14)));
    done(bounce  (DRACAENE,  parts(HIPS, LEGS), frames(4194, 4440), 3.2, hop(0.7), ease(14, 14)));
    done(bounce  (LINDVERNE, HIPS,       frames(4440, 4562), 1.3, ease(14, 14)));
    done(bounce  (LINDVERNE, HIPS,       frames(4604, 4766), 1.3, ease(14, 14)));
    done(place   (LINDVERNE, HIPS,       frames(4778, 4806), to(UP, 0.025), ease(9, 9)));
    done(bounce  (LINDVERNE, HIPS,       frames(4940, 5110), 1.3, ease(14, 20)));
    done(bounce  (DRACAENE,  HIPS,       frames(4440, 4660), 1.5, ease(14, 14)));
    done(bounce  (DRACAENE,  HIPS,       frames(4684, 4808), 1.4, ease(14, 14)));
    done(bounce  (DRACAENE,  HIPS,       frames(4900, 5110), 1.5, ease(14, 20)));
    /* Breath in what is held; each her own. */
    done(life    (ELDREDA,   parts(HIPS, CHEST, HEAD, ARMS), frames(2592, 5174), clip_at("MC_Idle_Loop", 0), elbows(2), by(0.8), ease(40, 20)));
    done(life    (LINDVERNE, parts(HIPS, CHEST, HEAD, ARMS), frames(2592, 5174), clip_at("MC_Idle_Loop", 80), elbows(2), by(0.8), ease(40, 20)));
    done(life    (DRACAENE,  parts(HIPS, CHEST, HEAD, ARMS), frames(2592, 5174), clip_at("MC_Idle_Loop", 160), elbows(2), by(0.8), ease(40, 20)));
         footwork(DRACAENE,  BODY,       frames(2751, 2823), table("18_before_build_1/tables/footwork-Dracaene.txt"));
         through (DRACAENE,  LEFT_ARM,   frames(2538, 2576), table("18_before_build_1/tables/scoop-Dracaene-left.txt"), ease(12, 4));
         through (DRACAENE,  RIGHT_ARM,  frames(2538, 2576), table("18_before_build_1/tables/scoop-Dracaene-right.txt"), ease(12, 4));
         through (LINDVERNE, LEFT_ARM,   frames(2538, 2576), table("18_before_build_1/tables/scoop-Lindverne-left.txt"), ease(12, 4));
         through (LINDVERNE, RIGHT_ARM,  frames(2538, 2576), table("18_before_build_1/tables/scoop-Lindverne-right.txt"), ease(12, 4));
         through (ELDREDA,   LEFT_ARM,   frames(2538, 2576), table("18_before_build_1/tables/scoop-Eldreda-left.txt"), ease(12, 4));
         through (ELDREDA,   RIGHT_ARM,  frames(2538, 2576), table("18_before_build_1/tables/scoop-Eldreda-right.txt"), ease(12, 4));
    done(turn    (LINDVERNE, HEAD,       frames(2640, 3042), tilts("18_before_build_1/tables/tilts-Lindverne.txt"), ease(16, 16)));
    done(turn    (DRACAENE,  HEAD,       frames(2640, 3042), tilts("18_before_build_1/tables/tilts-Dracaene.txt"), ease(16, 16)));
    done(turn    (ELDREDA,   HEAD,       frames(2640, 3042), tilts("18_before_build_1/tables/tilts-Eldreda.txt"), ease(16, 16)));
         poke    (DRACAENE,  LEFT_ARM,   frames(2552, 2672), spot(-0.0158, 0.0658, 0.0354), index_points(-0.332, -0.43, -0.839), thumb_points(-0.965, -0.233, 0.122), elbow_hangs(-0.9, -0.42, 0.13), ease(20, 18));
         poke    (DRACAENE,  RIGHT_ARM,  frames(2552, 2672), spot(-0.0158, 0.0658, -0.0354), index_points(-0.332, -0.43, 0.839), thumb_points(-0.965, -0.233, -0.122), elbow_hangs(0.26, -0.61, 0.75), ease(20, 18));
         poke    (LINDVERNE, LEFT_ARM,   frames(2548, 2636), spot(-0.0091, 0.0665, 0.0301), index_points(-0.178, -0.629, -0.757), thumb_points(-0.992, -0.088, 0.086), elbow_hangs(-0.99, 0.05, 0.13), ease(22, 18));
         poke    (LINDVERNE, RIGHT_ARM,  frames(2548, 2636), spot(-0.0091, 0.0665, -0.0301), index_points(-0.178, -0.629, 0.757), thumb_points(-0.992, -0.088, -0.086), elbow_hangs(0.76, -0.39, 0.51), ease(22, 18));
         poke    (ELDREDA,   LEFT_ARM,   frames(2552, 2662), spot(-0.03, 0.0749, 0.0314), index_points(-0.11, -0.643, -0.758), thumb_points(-0.949, -0.224, 0.221), elbow_hangs(-0.91, -0.18, 0.36), ease(20, 16));
         poke    (ELDREDA,   RIGHT_ARM,  frames(2552, 2662), spot(-0.03, 0.0749, -0.0314), index_points(-0.11, -0.643, 0.758), thumb_points(-0.949, -0.224, -0.221), elbow_hangs(0.81, -0.49, 0.32), ease(20, 16));
    done(through (DRACAENE,  LEFT_ARM,   frames(2654, 3050), table("18_before_build_1/tables/arms-Dracaene-left.txt"), ease(7, 1)));
    done(through (DRACAENE,  RIGHT_ARM,  frames(2654, 3050), table("18_before_build_1/tables/arms-Dracaene-right.txt"), ease(7, 1)));
    done(through (LINDVERNE, LEFT_ARM,   frames(2618, 3050), table("18_before_build_1/tables/arms-Lindverne-left.txt"), ease(1, 1)));
    done(through (LINDVERNE, RIGHT_ARM,  frames(2618, 3050), table("18_before_build_1/tables/arms-Lindverne-right.txt"), ease(1, 1)));
    done(through (ELDREDA,   LEFT_ARM,   frames(2646, 3050), table("18_before_build_1/tables/arms-Eldreda-left.txt"), ease(1, 1)));
    done(through (ELDREDA,   RIGHT_ARM,  frames(2646, 3050), table("18_before_build_1/tables/arms-Eldreda-right.txt"), ease(1, 1)));
         place   (LINDVERNE, RIGHT_ARM,  frames(2621, 2630), to(DOWN, 0.045, LEFT, 0.035), ease(5, 4));
         place   (ELDREDA,   LEFT_ARM,   frames(2557, 2569), to(DOWN, 0.01), ease(4, 6));
         place   (ELDREDA,   RIGHT_ARM,  frames(2557, 2570), to(DOWN, 0.03), ease(5, 6));
         place   (LINDVERNE, RIGHT_ARM,  frames(2555, 2567), to(DOWN, 0.018), ease(5, 6));
    done(meet    (dancers(ELDREDA, LINDVERNE), ARMS, frames(3540, 3594), left_at(IN_PALM), right_at(IN_PALM), apart(OWN_RIGHT, 0.04), ease(16, 11)));
    done(meet    (DRACAENE,  ARMS,       frames(3540, 3586), left_at(IN_PALM), right_at(IN_PALM), apart(OWN_RIGHT, 0.04), ease(16, 9)));
    /* Bars 37 to 40: */
    /* Below the breath, so that they stay together: the wrists in the bowl, and the hands at the heart. */
    /* Bars 41 to 44: */
    /* Below the breath, so that they stay together: the wrists in the bowl, and the hands at the heart. */
    done(meet    (DRACAENE,  ARMS,       frames(4253, 4286), left_at(WRIST), right_at(WRIST), apart(OWN_RIGHT, 0.05), ease(16, 10)));
    done(meet    (ELDREDA,   ARMS,       frames(4241, 4292), left_at(WRIST), right_at(WRIST), apart(OWN_RIGHT, 0.065), ease(16, 14)));
    done(meet    (ELDREDA,   ARMS,       frames(4276, 4604), left_at(WRIST), right_at(WRIST), apart(OWN_RIGHT, 0.06, OWN_FRONT, 0.01), ease(16, 14)));
    done(meet    (LINDVERNE, ARMS,       frames(4242, 4286), left_at(IN_PALM), right_at(ON_BACK), apart(OWN_DOWN, 0.02), ease(10, 10)));
    /* Eldreda's arms before her stand level with the chest and clear of it, and so do her hands at the mouth. */
    done(place   (ELDREDA,   LEFT_ARM,   frames(3908, 3934), to(FRONT, 0.05, UP, 0.03), ease(10, 12)));
    /* Before the arms rise they hang nearer to the hips than the first time. */
    /* Lindverne's left hand goes over less far. */
    /* Heads that turn as far as the dancers'. */
    done(turn    (LINDVERNE, HEAD,       frames(3690, 3732), about(UP, -14), ease(12, 14)));
    done(turn    (DRACAENE,  HEAD,       frames(3970, 4002), about(UP, 14), ease(11, 12)));
    /* Dracaene's last kick comes back closer to the other foot. */
    /* Down out of the V the elbows stay a little open, as the hands pass in front of the shoulders. */
    /* Lindverne's upper arms keep clear of her as she folds the hands. */
    /* Dracaene stands as tall in the L as bars 37 to 40 leave her. */
    /* On the wide stance Eldreda gives way half as deep at each beat, as the dancer does. */
    done(place   (ELDREDA,   HIPS,       frames(3900, 3922), to(UP, 0.018), ease(10, 11)));
    done(place   (ELDREDA,   HIPS,       frames(3919, 3944), to(UP, 0.035), ease(11, 12)));
    done(place   (ELDREDA,   HIPS,       frames(3942, 3963), to(UP, 0.018), ease(11, 9)));
    /* In the L the hand stands beside the face, as it does the first time; from 3723 to 3747 two lines hand over to the two above them. */
    done(place   (DRACAENE,  RIGHT_ARM,  frames(3723, 3776), to(RIGHT, 0.07, UP, 0.06), ease(24, 12)));
    done(place   (DRACAENE,  RIGHT_ARM,  frames(3682, 3747), to(RIGHT, 0.07, FRONT, 0.04), ease(12, 24)));
    /* Dracaene's left arm swings through long, and does not fold on the way. */
    done(place   (DRACAENE,  LEFT_ARM,   frames(3758, 3784), to(LEFT, 0.065), ease(11, 11)));
    /* The hop lands on a knee that gives way. */
    /* In the kicks Dracaene's hips stay over the standing foot; the calmer bounce above keeps her standing knee soft. */
    done(place   (DRACAENE,  HIPS,       frames(3776, 3882), to(UP, 0.006, LEFT, 0.005), ease(10, 16)));
    done(place   (DRACAENE,  HIPS,       frames(3872, 3936), to(UP, 0.045), ease(14, 18)));
    done(place   (ELDREDA,   HIPS,       frames(3777, 3801), to(UP, 0.03), ease(11, 12)));
    done(place   (ELDREDA,   HIPS,       frames(3801, 3825), to(UP, 0.03), ease(12, 12)));
    done(place   (ELDREDA,   HIPS,       frames(3826, 3850), to(UP, 0.03), ease(12, 12)));
    /* Down from the V Eldreda's elbows come forwards and her hands fall beside the head; Lindverne's palms face each other. */
    /* Eldreda's curled hands stand right under the chin. */
    done(place   (ELDREDA,   RIGHT_ARM,  frames(4022, 4054), to(UP, 0.05), ease(11, 12)));
    done(place   (ELDREDA,   LEFT_ARM,   frames(4022, 4054), to(UP, 0.03), ease(11, 12)));
    done(place   (LINDVERNE, LEFT_ARM,   frames(3795, 3815), to(LEFT, 0.08), ease(8, 8)));
    done(place   (LINDVERNE, LEFT_ARM,   frames(3817, 3838), to(LEFT, 0.08), ease(8, 8)));
    done(place   (LINDVERNE, LEFT_ARM,   frames(3839, 3860), to(LEFT, 0.08), ease(8, 8)));
    /* The L holds over the border at 3698, where the lines of bars 37 to 40 go out, until the dancers let it go. */
    done(place   (LINDVERNE, RIGHT_ARM,  frames(3686, 3769), to(RIGHT, 0.17, UP, 0.1), ease(12, 14)));
    done(place   (DRACAENE,  RIGHT_ARM,  frames(3694, 3768), to(LEFT, 0.05, UP, 0.01), ease(10, 13)));
    /* These elbows give a little before the arm gets straight, and as it leaves. */
    done(place   (DRACAENE,  RIGHT_ARM,  frames(3125, 3137), to(DOWN, 0.016, BACK, 0.015), ease(4, 8)));
    done(place   (DRACAENE,  RIGHT_ARM,  frames(4413, 4431), to(UP, 0.018, BACK, 0.013), ease(4, 13)));
    done(place   (DRACAENE,  LEFT_ARM,   frames(4438, 4450), to(RIGHT, 0.005, DOWN, 0.015, BACK, 0.015), ease(8, 4)));
    done(place   (DRACAENE,  RIGHT_ARM,  frames(5078, 5098), to(DOWN, 0.02, BACK, 0.006), ease(14, 5)));
    done(place   (LINDVERNE, LEFT_ARM,   frames(4243, 4255), to(BACK, 0.022), ease(8, 4)));
    done(place   (ELDREDA,   RIGHT_ARM,  frames(3695, 3764), to(LEFT, 0.08, UP, 0.03), ease(9, 15)));
    done(place   (LINDVERNE, LEFT_ARM,   frames(3784, 3864), to(UP, 0.07), ease(12, 12)));
    done(place   (LINDVERNE, RIGHT_ARM,  frames(3795, 3815), to(RIGHT, 0.06), ease(8, 8)));
    done(place   (LINDVERNE, RIGHT_ARM,  frames(3817, 3838), to(RIGHT, 0.06), ease(8, 8)));
    done(place   (LINDVERNE, RIGHT_ARM,  frames(3839, 3860), to(RIGHT, 0.06), ease(8, 8)));
    /* Lindverne's left hand tips outwards as the right one does, all the time the arms are up. */
    /* Eldreda's arms set off sooner. */
    /* Lindverne's right arm swings across long and level, the hand in line with it. */
    /* Bars 45 to 48: */
    /* Below the breath, so that the palms stay together. */
    done(meet    (LINDVERNE, ARMS,       frames(4276, 4530), left_at(IN_PALM), right_at(IN_PALM), apart(OWN_RIGHT, 0.03), ease(16, 14)));
    done(meet    (DRACAENE,  ARMS,       frames(4274, 4396), left_at(IN_PALM), right_at(IN_PALM), apart(OWN_RIGHT, 0.035), ease(14, 14)));
    /* The small kicks come with the dancer's this time too. */
    /* ---- end of what goes over all bars 29 to 56 ---- */
}
