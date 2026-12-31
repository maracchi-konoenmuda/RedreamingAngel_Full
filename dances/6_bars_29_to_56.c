/* 6_bars_29_to_56.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the dancers, moves and shapes of hands by name, redreaming-angel.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance's text, in the place where a line "code" of it names this file
 * Test:   tests/shared/test_dance_code.c */
#include "redreaming-angel.h"

THE_DANCE
{
    /* ---- Over all bars 29 to 56, frames 2592 to 5175 ---- */
    /* Two lines that move nothing: they tie the three sections together, so that one run makes them all. */
    /* done: change     2940-2982  Dracaene   head       turn 1 up by 0 */
    /* done: change     4417-4459  Dracaene   head       turn 1 up by 0 */
    /* No small ripples; the hops of bars 37 to 40 and 45 to 47 keep their quick legs. In the hops of bars 33 to 36 only the finest shake goes, or the heads would stand still. */
    /* done: change     2592-2968  all        hips,chest,head,arms steady 0.01 2 comes 16 goes 14 */
    /* done: change     3128-4470  Eldreda,Lindverne hips,chest,head steady 0.01 0.4 comes 14 goes 14 */
    /* done: change     3128-3862  Dracaene   hips,chest,head steady 0.01 0.4 comes 14 goes 14 */
    /* done: change     3848-4470  Dracaene   hips,chest,head steady 0.01 2 comes 14 goes 14 */
    /* done: change     3128-4470  all        arms       steady 0.01 2 comes 14 goes 14 */
    /* done: change     4456-5175  all        hips,chest,head,arms steady 0.01 2 comes 14 goes 14 */
    /* done: change     2954-3142  all        hips,chest,head,arms steady 0.01 0.4 comes 14 goes 14 */
    /* done: change     2592-3340  all        legs       steady 0 3 comes 16 goes 14 */
    /* done: change     4300-5175  all        legs       steady 0 3 comes 20 goes 14 */
    /* ---- where their feet point ---- */
    /* The reading of the video turns a foot that is turned out back to the front, by 15 to 40 degrees. So each stand was measured in the picture itself, from heel to toe on the floor, and where ours was more */
    /* than some 10 degrees off it is turned here as the dancer's: mostly at the ankle over the ball, by 30 degrees at most, as the knees were read rightly; what goes beyond comes from the hip. */
    roll(ELDREDA, LEFT_FOOT, frames(2592, 2633), over(TOES_OUT, 16), ease(10, 11));
    turn(ELDREDA, LEFT_LEG, frames(2592, 2633), about(UP, -4), ease(10, 11));
    roll(ELDREDA, LEFT_FOOT, frames(2628, 2662), over(TOES_OUT, 24), ease(7, 8));
    turn(ELDREDA, LEFT_LEG, frames(2628, 2662), about(UP, -6), ease(7, 8));
    roll(ELDREDA, RIGHT_FOOT, frames(2650, 2677), over(TOES_OUT, 16), ease(7, 8));
    turn(ELDREDA, RIGHT_LEG, frames(2650, 2677), about(UP, 4), ease(7, 8));
    roll(ELDREDA, RIGHT_FOOT, frames(2697, 2776), over(TOES_OUT, 10), ease(10, 12));
    turn(ELDREDA, RIGHT_LEG, frames(2697, 2776), about(UP, 2), ease(10, 12));
    roll(ELDREDA, LEFT_FOOT, frames(2711, 2769), over(TOES_IN, 10), ease(10, 12));
    turn(ELDREDA, LEFT_LEG, frames(2711, 2769), about(UP, 3), ease(10, 12));
    roll(ELDREDA, LEFT_FOOT, frames(2793, 2817), over(TOES_OUT, 19), ease(7, 8));
    turn(ELDREDA, LEFT_LEG, frames(2793, 2817), about(UP, -5), ease(7, 8));
    roll(ELDREDA, RIGHT_FOOT, frames(2806, 2833), over(TOES_IN, 10), ease(7, 8));
    turn(ELDREDA, RIGHT_LEG, frames(2806, 2833), about(UP, -3), ease(7, 8));
    roll(ELDREDA, LEFT_FOOT, frames(2820, 2851), over(TOES_OUT, 10), ease(7, 8));
    turn(ELDREDA, LEFT_LEG, frames(2820, 2851), about(UP, -2), ease(7, 8));
    roll(ELDREDA, RIGHT_FOOT, frames(2844, 2872), over(TOES_OUT, 18), ease(7, 8));
    turn(ELDREDA, RIGHT_LEG, frames(2844, 2872), about(UP, 5), ease(7, 8));
    /* done: change     2859-2952  Eldreda    right-foot roll out 20 comes 10 goes 12 */
    /* done: change     2859-2952  Eldreda    right-leg  turn 5 up comes 10 goes 12 */
    /* done: change     2864-2953  Eldreda    left-foot  roll out 18 comes 10 goes 12 */
    /* done: change     2864-2953  Eldreda    left-leg   turn -4 up comes 10 goes 12 */
    /* done: change     2963-2987  Eldreda    left-foot  roll out 12 comes 7 goes 8 */
    /* done: change     2963-2987  Eldreda    left-leg   turn -3 up comes 7 goes 8 */
    /* done: change     2974-3099  Eldreda    left-foot  roll out 12 comes 10 goes 12 */
    /* done: change     2974-3099  Eldreda    left-leg   turn -3 up comes 10 goes 12 */
    /* done: change     3090-3117  Eldreda    left-foot  roll out 14 comes 7 goes 8 */
    /* done: change     3090-3117  Eldreda    left-leg   turn -4 up comes 7 goes 8 */
    /* done: change     3107-3125  Eldreda    left-foot  roll in 12 comes 7 goes 8 */
    /* done: change     3107-3125  Eldreda    left-leg   turn 3 up comes 7 goes 8 */
    /* done: change     3153-3182  Eldreda    right-foot roll out 13 comes 7 goes 8 */
    /* done: change     3153-3182  Eldreda    right-leg  turn 3 up comes 7 goes 8 */
    /* done: change     3180-3208  Eldreda    right-foot roll out 22 comes 7 goes 8 */
    /* done: change     3180-3208  Eldreda    right-leg  turn 6 up comes 7 goes 8 */
    /* done: change     3181-3206  Eldreda    left-foot  roll out 12 comes 7 goes 8 */
    /* done: change     3181-3206  Eldreda    left-leg   turn -3 up comes 7 goes 8 */
    /* done: change     3198-3231  Eldreda    right-foot roll out 18 comes 7 goes 8 */
    /* done: change     3198-3231  Eldreda    right-leg  turn 4 up comes 7 goes 8 */
    /* done: change     3225-3281  Eldreda    right-foot roll out 10 comes 10 goes 12 */
    /* done: change     3225-3281  Eldreda    right-leg  turn 3 up comes 10 goes 12 */
    /* done: change     3312-3346  Eldreda    right-foot roll out 12 comes 7 goes 8 */
    /* done: change     3312-3346  Eldreda    right-leg  turn 3 up comes 7 goes 8 */
    /* done: change     3548-3609  Eldreda    right-foot roll out 10 comes 10 goes 12 */
    /* done: change     3548-3609  Eldreda    right-leg  turn 2 up comes 10 goes 12 */
    /* done: change     3891-3956  Eldreda    right-foot roll out 14 comes 10 goes 12 */
    /* done: change     3891-3956  Eldreda    right-leg  turn 4 up comes 10 goes 12 */
    /* done: change     3917-3939  Eldreda    left-foot  roll out 16 comes 7 goes 8 */
    /* done: change     3917-3939  Eldreda    left-leg   turn -4 up comes 7 goes 8 */
    /* done: change     3929-3947  Eldreda    left-foot  roll out 12 comes 7 goes 8 */
    /* done: change     3929-3947  Eldreda    left-leg   turn -3 up comes 7 goes 8 */
    /* done: change     3942-3967  Eldreda    right-foot roll out 16 comes 7 goes 8 */
    /* done: change     3942-3967  Eldreda    right-leg  turn 4 up comes 7 goes 8 */
    /* done: change     3954-4012  Eldreda    right-foot roll out 13 comes 10 goes 12 */
    /* done: change     3954-4012  Eldreda    right-leg  turn 3 up comes 10 goes 12 */
    /* done: change     4027-4049  Eldreda    right-foot roll out 10 comes 7 goes 8 */
    /* done: change     4027-4049  Eldreda    right-leg  turn 3 up comes 7 goes 8 */
    /* done: change     4052-4083  Eldreda    right-foot roll out 12 comes 7 goes 8 */
    /* done: change     4052-4083  Eldreda    right-leg  turn 3 up comes 7 goes 8 */
    /* done: change     4242-4284  Eldreda    left-foot  roll out 10 comes 9 goes 9 */
    /* done: change     4242-4284  Eldreda    left-leg   turn -2 up comes 9 goes 9 */
    /* done: change     4682-4730  Eldreda    right-foot roll out 10 comes 10 goes 10 */
    /* done: change     4682-4730  Eldreda    right-leg  turn 2 up comes 10 goes 10 */
    /* done: change     4704-4770  Eldreda    left-foot  roll out 19 comes 10 goes 12 */
    /* done: change     4704-4770  Eldreda    left-leg   turn -5 up comes 10 goes 12 */
    /* done: change     4751-4875  Eldreda    right-foot roll out 11 comes 10 goes 12 */
    /* done: change     4751-4875  Eldreda    right-leg  turn 3 up comes 10 goes 12 */
    /* done: change     4896-4951  Eldreda    right-foot roll out 10 comes 10 goes 12 */
    /* done: change     4896-4951  Eldreda    right-leg  turn 3 up comes 10 goes 12 */
    /* done: change     5066-5140  Eldreda    right-foot roll out 12 comes 10 goes 12 */
    /* done: change     5066-5140  Eldreda    right-leg  turn 3 up comes 10 goes 12 */
    roll(LINDVERNE, LEFT_FOOT, frames(2592, 2644), over(TOES_OUT, 24), ease(10, 12));
    turn(LINDVERNE, LEFT_LEG, frames(2592, 2644), about(UP, -6), ease(10, 12));
    roll(LINDVERNE, RIGHT_FOOT, frames(2604, 2627), over(TOES_IN, 11), ease(7, 8));
    turn(LINDVERNE, RIGHT_LEG, frames(2604, 2627), about(UP, -3), ease(7, 8));
    roll(LINDVERNE, LEFT_FOOT, frames(2637, 2717), over(TOES_IN, 8), ease(10, 12));
    turn(LINDVERNE, LEFT_LEG, frames(2637, 2717), about(UP, 2), ease(10, 12));
    roll(LINDVERNE, RIGHT_FOOT, frames(2758, 2789), over(TOES_IN, 10), ease(7, 8));
    turn(LINDVERNE, RIGHT_LEG, frames(2758, 2789), about(UP, -2), ease(7, 8));
    roll(LINDVERNE, RIGHT_FOOT, frames(2791, 2821), over(TOES_OUT, 25), ease(7, 8));
    turn(LINDVERNE, RIGHT_LEG, frames(2791, 2821), about(UP, 6), ease(7, 8));
    roll(LINDVERNE, RIGHT_FOOT, frames(2830, 2856), over(TOES_IN, 20), ease(7, 8));
    turn(LINDVERNE, RIGHT_LEG, frames(2830, 2856), about(UP, -5), ease(7, 8));
    roll(LINDVERNE, RIGHT_FOOT, frames(2846, 2863), over(TOES_IN, 10), ease(7, 8));
    turn(LINDVERNE, RIGHT_LEG, frames(2846, 2863), about(UP, -2), ease(7, 8));
    /* done: change     2850-2952  Lindverne  right-foot roll out 16 comes 10 goes 12 */
    /* done: change     2850-2952  Lindverne  right-leg  turn 4 up comes 10 goes 12 */
    /* done: change     2855-2953  Lindverne  left-foot  roll out 30 comes 10 goes 12 */
    /* done: change     2855-2953  Lindverne  left-leg   turn -10 up comes 10 goes 12 */
    /* done: change     2939-2960  Lindverne  left-foot  roll out 13 comes 7 goes 8 */
    /* done: change     2939-2960  Lindverne  left-leg   turn -3 up comes 7 goes 8 */
    /* done: change     2947-3143  Lindverne  left-foot  roll out 23 comes 10 goes 12 */
    /* done: change     2947-3143  Lindverne  left-leg   turn -6 up comes 10 goes 12 */
    /* done: change     3145-3193  Lindverne  left-foot  roll out 15 comes 10 goes 10 */
    /* done: change     3145-3193  Lindverne  left-leg   turn -4 up comes 10 goes 10 */
    /* done: change     3181-3206  Lindverne  left-foot  roll out 22 comes 7 goes 8 */
    /* done: change     3181-3206  Lindverne  left-leg   turn -5 up comes 7 goes 8 */
    /* done: change     3193-3247  Lindverne  left-foot  roll out 18 comes 10 goes 12 */
    /* done: change     3193-3247  Lindverne  left-leg   turn -4 up comes 10 goes 12 */
    /* done: change     3265-3325  Lindverne  left-foot  roll out 26 comes 10 goes 12 */
    /* done: change     3265-3325  Lindverne  left-leg   turn -7 up comes 10 goes 12 */
    /* done: change     3293-3312  Lindverne  right-foot roll in 11 comes 7 goes 8 */
    /* done: change     3293-3312  Lindverne  right-leg  turn -3 up comes 7 goes 8 */
    /* done: change     3336-3368  Lindverne  left-foot  roll out 10 comes 7 goes 8 */
    /* done: change     3336-3368  Lindverne  left-leg   turn -2 up comes 7 goes 8 */
    /* done: change     3522-3540  Lindverne  right-foot roll out 18 comes 7 goes 8 */
    /* done: change     3522-3540  Lindverne  right-leg  turn 5 up comes 7 goes 8 */
    /* done: change     3535-3567  Lindverne  left-foot  roll out 11 comes 7 goes 8 */
    /* done: change     3535-3567  Lindverne  left-leg   turn -3 up comes 7 goes 8 */
    /* done: change     3587-3669  Lindverne  left-foot  roll out 11 comes 10 goes 12 */
    /* done: change     3587-3669  Lindverne  left-leg   turn -3 up comes 10 goes 12 */
    /* done: change     3593-3610  Lindverne  right-foot roll out 16 comes 7 goes 8 */
    /* done: change     3593-3610  Lindverne  right-leg  turn 4 up comes 7 goes 8 */
    /* done: change     3612-3664  Lindverne  right-foot roll out 9 comes 10 goes 11 */
    /* done: change     3612-3664  Lindverne  right-leg  turn 2 up comes 10 goes 11 */
    /* done: change     3677-3715  Lindverne  left-foot  roll out 11 comes 8 goes 8 */
    /* done: change     3677-3715  Lindverne  left-leg   turn -3 up comes 8 goes 8 */
    /* done: change     3702-3779  Lindverne  left-foot  roll out 14 comes 10 goes 12 */
    /* done: change     3702-3779  Lindverne  left-leg   turn -4 up comes 10 goes 12 */
    /* done: change     3762-3858  Lindverne  left-foot  roll out 17 comes 10 goes 12 */
    /* done: change     3762-3858  Lindverne  left-leg   turn -4 up comes 10 goes 12 */
    /* done: change     3867-3984  Lindverne  left-foot  roll out 14 comes 10 goes 12 */
    /* done: change     3867-3984  Lindverne  left-leg   turn -3 up comes 10 goes 12 */
    /* done: change     3873-3905  Lindverne  right-foot roll out 11 comes 7 goes 8 */
    /* done: change     3873-3905  Lindverne  right-leg  turn 3 up comes 7 goes 8 */
    /* done: change     3966-4022  Lindverne  right-foot roll out 12 comes 10 goes 12 */
    /* done: change     3966-4022  Lindverne  right-leg  turn 3 up comes 10 goes 12 */
    /* done: change     4002-4059  Lindverne  left-foot  roll out 14 comes 10 goes 12 */
    /* done: change     4002-4059  Lindverne  left-leg   turn -4 up comes 10 goes 12 */
    /* done: change     4350-4543  Lindverne  left-foot  roll out 10 comes 10 goes 12 */
    /* done: change     4350-4543  Lindverne  left-leg   turn -3 up comes 10 goes 12 */
    /* done: change     4526-4592  Lindverne  right-foot roll out 16 comes 10 goes 12 */
    /* done: change     4526-4592  Lindverne  right-leg  turn 4 up comes 10 goes 12 */
    /* done: change     4793-4907  Lindverne  right-foot roll out 8 comes 10 goes 12 */
    /* done: change     4793-4907  Lindverne  right-leg  turn 2 up comes 10 goes 12 */
    /* done: change     4955-4974  Lindverne  left-foot  roll out 14 comes 7 goes 8 */
    /* done: change     4955-4974  Lindverne  left-leg   turn -3 up comes 7 goes 8 */
    roll(DRACAENE, LEFT_FOOT, frames(2592, 2644), over(TOES_OUT, 12), ease(10, 12));
    turn(DRACAENE, LEFT_LEG, frames(2592, 2644), about(UP, -3), ease(10, 12));
    roll(DRACAENE, LEFT_FOOT, frames(2627, 2683), over(TOES_OUT, 14), ease(10, 12));
    turn(DRACAENE, LEFT_LEG, frames(2627, 2683), about(UP, -4), ease(10, 12));
    roll(DRACAENE, RIGHT_FOOT, frames(2701, 2769), over(TOES_OUT, 18), ease(10, 12));
    turn(DRACAENE, RIGHT_LEG, frames(2701, 2769), about(UP, 4), ease(10, 12));
    later(DRACAENE, RIGHT_LEG, frames(2752, 2782), 4, at(frames(2760, 2766)));
    later(ELDREDA, RIGHT_LEG, frames(2750, 2802), 3, at(frames(2768, 2777)));
    later(ELDREDA, LEFT_LEG, frames(2792, 2836), 3, at(frames(2808, 2817)));
    later(DRACAENE, RIGHT_LEG, frames(2806, 2842), 4, at(frames(2815, 2822)));
    place(DRACAENE, RIGHT_LEG, frames(2759, 2781), to(DOWN, 0.08), ease(10, 9));
    place(DRACAENE, LEGS, frames(2753, 2769), to(DOWN, 0.018), ease(5, 5));
    roll(DRACAENE, LEFT_FOOT, frames(2716, 2743), over(TOES_IN, 12), ease(7, 8));
    turn(DRACAENE, LEFT_LEG, frames(2716, 2743), about(UP, 3), ease(7, 8));
    roll(DRACAENE, RIGHT_FOOT, frames(2798, 2822), over(TOES_IN, 26), ease(7, 8));
    turn(DRACAENE, RIGHT_LEG, frames(2798, 2822), about(UP, -6), ease(7, 8));
    /* done: change     2950-2973  Dracaene   left-foot  roll out 12 comes 7 goes 8 */
    /* done: change     2950-2973  Dracaene   left-leg   turn -3 up comes 7 goes 8 */
    /* done: change     3180-3205  Dracaene   right-foot roll out 14 comes 7 goes 8 */
    /* done: change     3180-3205  Dracaene   right-leg  turn 4 up comes 7 goes 8 */
    /* done: change     3221-3280  Dracaene   right-foot roll out 8 comes 10 goes 12 */
    /* done: change     3221-3280  Dracaene   right-leg  turn 2 up comes 10 goes 12 */
    /* done: change     3570-3588  Dracaene   left-foot  roll out 12 comes 7 goes 8 */
    /* done: change     3570-3588  Dracaene   left-leg   turn -3 up comes 7 goes 8 */
    /* done: change     3609-3657  Dracaene   right-foot roll out 15 comes 10 goes 10 */
    /* done: change     3609-3657  Dracaene   right-leg  turn 4 up comes 10 goes 10 */
    /* done: change     3841-3874  Dracaene   left-foot  roll in 12 comes 7 goes 8 */
    /* done: change     3841-3874  Dracaene   left-leg   turn 3 up comes 7 goes 8 */
    /* done: change     3983-4000  Dracaene   left-foot  roll out 22 comes 7 goes 8 */
    /* done: change     3983-4000  Dracaene   left-leg   turn -5 up comes 7 goes 8 */
    /* done: change     4325-4368  Dracaene   left-foot  roll in 16 comes 9 goes 9 */
    /* done: change     4325-4368  Dracaene   left-leg   turn 4 up comes 9 goes 9 */
    /* done: change     4596-4673  Dracaene   right-foot roll out 10 comes 10 goes 12 */
    /* done: change     4596-4673  Dracaene   right-leg  turn 3 up comes 10 goes 12 */
    /* done: change     4659-4689  Dracaene   left-foot  roll in 22 comes 7 goes 8 */
    /* done: change     4659-4689  Dracaene   left-leg   turn 6 up comes 7 goes 8 */
    /* done: change     4659-4684  Dracaene   right-foot roll out 24 comes 7 goes 8 */
    /* done: change     4659-4684  Dracaene   right-leg  turn 6 up comes 7 goes 8 */
    /* done: change     4793-4866  Dracaene   left-foot  roll out 10 comes 10 goes 12 */
    /* done: change     4793-4866  Dracaene   left-leg   turn -3 up comes 10 goes 12 */
    /* done: change     4918-4949  Dracaene   left-foot  roll in 11 comes 7 goes 8 */
    /* done: change     4918-4949  Dracaene   left-leg   turn 3 up comes 7 goes 8 */

    /* Their bounce as far as the dancers', of which reading and evening had left about half. Where the dancers hop on the standing leg on each beat (bars 33 to 36 and 41 to 44) the feet go up with the hips, heel first; */
    /* the foot leaves the floor once the leg is stretched. */
    /* done: change     2592-2954  Eldreda,Lindverne hips  bounce 1.3 comes 20 goes 12 */
    /* done: change     2592-2954  Dracaene   hips       bounce 1.6 comes 20 goes 12 */
    /* done: change     2954-3144  Eldreda    hips,legs  bounce 1.65 hop 1.2 comes 14 goes 16 */
    /* done: change     3172-3328  Eldreda    hips       bounce 1.89 comes 14 goes 12 */
    /* done: change     2954-3144  Lindverne  hips,legs  bounce 1.8 hop 1.2 comes 14 goes 16 */
    /* done: change     3172-3328  Lindverne  hips       bounce 2.03 comes 14 goes 12 */
    /* done: change     2954-3144  Dracaene   hips,legs  bounce 1.85 hop 1.2 comes 14 goes 16 */
    /* done: change     3172-3328  Dracaene   hips       bounce 1.8 comes 14 goes 12 */
    /* done: change     3041-3063  Dracaene           right-leg   place up 0.04 right 0.07 front 0.06 comes 11 goes 11 */
    /* done: change     3063-3085  Dracaene           right-leg   place up 0.02 right 0.03 front 0.05 comes 11 goes 11 */
    /* done: change     3086-3108  Dracaene           right-leg   place up 0.04 right 0.05 front 0.05 comes 11 goes 11 */
    /* In the last kick all of it stands below the bounce: above it a leg that is stretched far out counts as one she stands on, and lifts the other foot where she lands. */
    /* done: change     3098-3142  Dracaene           right-leg   place right 0.06 front 0.05 comes 18 goes 18 */
    /* done: change     3110-3134  Dracaene           right-leg   place up 0.03 front 0.06 comes 11 goes 11 */
    /* done: change     3041-3061  Lindverne          right-leg   place right 0.04 up 0.02 front 0.01 comes 10 goes 10 */
    /* done: change     3328-3456  Eldreda hips,legs bounce 1.45 hop 0.6 comes 26 goes 14 */
    /* done: change     3328-3456  Lindverne hips,legs bounce 1.8 hop 1 comes 26 goes 14 */
    /* done: change     3328-3456  Dracaene hips,legs bounce 1.35 hop 0.6 comes 26 goes 14 */
    /* done: change     3456-3692  Eldreda hips  bounce 3.10 comes 18 goes 10 */
    /* done: change     3456-3692  Lindverne hips  bounce 3.33 comes 10 goes 10 */
    /* done: change     3456-3692  Dracaene   hips,legs  bounce 3.2 hop 0.7 comes 14 goes 10 */
    /* done: change     3692-3789  Eldreda    hips,legs  bounce 2.4 hop 1.0 comes 14 goes 18 */
    /* done: change     3789-3882  Eldreda    hips,legs  bounce 1.3 hop 0.9 comes 8 goes 16 */
    /* done: change     3882-4066  Eldreda    hips       bounce 2.16 comes 14 goes 12 */
    /* done: change     3692-3785  Lindverne  hips,legs  bounce 2.15 hop 1.0 comes 14 goes 14 */
    /* done: change     3785-3882  Lindverne  hips,legs  bounce 1.5 hop 0.9 comes 8 goes 16 */
    /* done: change     3882-4066  Lindverne  hips       bounce 2.17 comes 14 goes 12 */
    /* done: change     3692-3778  Dracaene   hips,legs  bounce 2.4 hop 0.95 comes 14 goes 14 */
    /* done: change     3764-3882  Dracaene   hips,legs  bounce 1.25 hop 0.9 comes 14 goes 16 */
    /* done: change     3882-4066  Dracaene   hips       bounce 2.4 comes 14 goes 12 */
    /* done: change     4066-4194  Eldreda    hips,legs  bounce 1.45 hop 0.9 comes 14 goes 10 */
    /* done: change     4066-4194  Lindverne  hips,legs  bounce 1.8 hop 0.9 comes 14 goes 10 */
    /* done: change     4066-4194  Dracaene   hips,legs  bounce 1.9 hop 0.85 comes 14 goes 16 */
    /* done: change     4194-4440 Eldreda hips       bounce 3.10 comes 18 goes 14 */
    /* done: change     4194-4440 Lindverne hips       bounce 3.33 comes 10 goes 14 */
    /* done: change     4095-4116  Eldreda    left-leg   place up 0.05 comes 10 goes 11 */
    /* done: change     4120-4143  Eldreda    left-leg   place up 0.04 comes 9 goes 14 */
    /* done: change     4194-4440  Dracaene   hips,legs  bounce 3.2 hop 0.7 comes 14 goes 14 */
    /* done: change     4440-4562  Lindverne  hips       bounce 1.3 comes 14 goes 14 */
    /* done: change     4604-4766  Lindverne  hips       bounce 1.3 comes 14 goes 14 */
    /* done: change     4778-4806  Lindverne  hips       place up 0.025 comes 9 goes 9 */
    /* done: change     4940-5110  Lindverne  hips       bounce 1.3 comes 14 goes 20 */
    /* done: change     4440-4660  Dracaene   hips       bounce 1.5 comes 14 goes 14 */
    /* done: change     4684-4808  Dracaene   hips       bounce 1.4 comes 14 goes 14 */
    /* done: change     4900-5110  Dracaene   hips       bounce 1.5 comes 14 goes 20 */
    /* Breath in what is held; each her own. */
    /* done: change     2592-5174  Eldreda    hips,chest,head,arms life MC_Idle_Loop 0 elbows 2 by 0.8 comes 40 goes 20 */
    /* done: change     2592-5174  Lindverne  hips,chest,head,arms life MC_Idle_Loop 80 elbows 2 by 0.8 comes 40 goes 20 */
    /* done: change     2592-5174  Dracaene   hips,chest,head,arms life MC_Idle_Loop 160 elbows 2 by 0.8 comes 40 goes 20 */
    footwork(DRACAENE, BODY, frames(2751, 2823), table("18_before_build_1/tables/footwork-Dracaene.txt"));
    through(DRACAENE, LEFT_ARM, frames(2538, 2576), table("18_before_build_1/tables/scoop-Dracaene-left.txt"), ease(12, 4));
    through(DRACAENE, RIGHT_ARM, frames(2538, 2576), table("18_before_build_1/tables/scoop-Dracaene-right.txt"), ease(12, 4));
    through(LINDVERNE, LEFT_ARM, frames(2538, 2576), table("18_before_build_1/tables/scoop-Lindverne-left.txt"), ease(12, 4));
    through(LINDVERNE, RIGHT_ARM, frames(2538, 2576), table("18_before_build_1/tables/scoop-Lindverne-right.txt"), ease(12, 4));
    through(ELDREDA, LEFT_ARM, frames(2538, 2576), table("18_before_build_1/tables/scoop-Eldreda-left.txt"), ease(12, 4));
    through(ELDREDA, RIGHT_ARM, frames(2538, 2576), table("18_before_build_1/tables/scoop-Eldreda-right.txt"), ease(12, 4));
    /* done: change     2640-3042  Lindverne  head       turn tilts 18_before_build_1/tables/tilts-Lindverne.txt comes 16 goes 16 */
    /* done: change     2640-3042  Dracaene   head       turn tilts 18_before_build_1/tables/tilts-Dracaene.txt comes 16 goes 16 */
    /* done: change     2640-3042  Eldreda    head       turn tilts 18_before_build_1/tables/tilts-Eldreda.txt comes 16 goes 16 */
    poke(DRACAENE, LEFT_ARM, frames(2552, 2672), spot(-0.0158, 0.0658, 0.0354), index_points(-0.332, -0.43, -0.839), thumb_points(-0.965, -0.233, 0.122), elbow_hangs(-0.9, -0.42, 0.13), ease(20, 18));
    poke(DRACAENE, RIGHT_ARM, frames(2552, 2672), spot(-0.0158, 0.0658, -0.0354), index_points(-0.332, -0.43, 0.839), thumb_points(-0.965, -0.233, -0.122), elbow_hangs(0.26, -0.61, 0.75), ease(20, 18));
    poke(LINDVERNE, LEFT_ARM, frames(2548, 2636), spot(-0.0091, 0.0665, 0.0301), index_points(-0.178, -0.629, -0.757), thumb_points(-0.992, -0.088, 0.086), elbow_hangs(-0.99, 0.05, 0.13), ease(22, 18));
    poke(LINDVERNE, RIGHT_ARM, frames(2548, 2636), spot(-0.0091, 0.0665, -0.0301), index_points(-0.178, -0.629, 0.757), thumb_points(-0.992, -0.088, -0.086), elbow_hangs(0.76, -0.39, 0.51), ease(22, 18));
    poke(ELDREDA, LEFT_ARM, frames(2552, 2662), spot(-0.03, 0.0749, 0.0314), index_points(-0.11, -0.643, -0.758), thumb_points(-0.949, -0.224, 0.221), elbow_hangs(-0.91, -0.18, 0.36), ease(20, 16));
    poke(ELDREDA, RIGHT_ARM, frames(2552, 2662), spot(-0.03, 0.0749, -0.0314), index_points(-0.11, -0.643, 0.758), thumb_points(-0.949, -0.224, -0.221), elbow_hangs(0.81, -0.49, 0.32), ease(20, 16));
    /* done: change     2654-3050  Dracaene   left-arm   through 18_before_build_1/tables/arms-Dracaene-left.txt comes 7 goes 1 */
    /* done: change     2654-3050  Dracaene   right-arm  through 18_before_build_1/tables/arms-Dracaene-right.txt comes 7 goes 1 */
    /* done: change     2618-3050  Lindverne  left-arm   through 18_before_build_1/tables/arms-Lindverne-left.txt comes 1 goes 1 */
    /* done: change     2618-3050  Lindverne  right-arm  through 18_before_build_1/tables/arms-Lindverne-right.txt comes 1 goes 1 */
    /* done: change     2646-3050  Eldreda    left-arm   through 18_before_build_1/tables/arms-Eldreda-left.txt comes 1 goes 1 */
    /* done: change     2646-3050  Eldreda    right-arm  through 18_before_build_1/tables/arms-Eldreda-right.txt comes 1 goes 1 */
    place(LINDVERNE, RIGHT_ARM, frames(2621, 2630), to(DOWN, 0.045, LEFT, 0.035), ease(5, 4));
    place(ELDREDA, LEFT_ARM, frames(2557, 2569), to(DOWN, 0.01), ease(4, 6));
    place(ELDREDA, RIGHT_ARM, frames(2557, 2570), to(DOWN, 0.03), ease(5, 6));
    place(LINDVERNE, RIGHT_ARM, frames(2555, 2567), to(DOWN, 0.018), ease(5, 6));
    /* done: change     3540-3594  Eldreda,Lindverne arms meet palm palm own-right 0.04 comes 16 goes 11 */
    /* done: change     3540-3586  Dracaene   arms       meet palm palm own-right 0.04 comes 16 goes 9 */
    /* Bars 37 to 40: */
    /* Below the breath, so that they stay together: the wrists in the bowl, and the hands at the heart. */
    /* Bars 41 to 44: */
    /* Below the breath, so that they stay together: the wrists in the bowl, and the hands at the heart. */
    /* done: change     4253-4286  Dracaene   arms       meet wrist wrist own-right 0.05 comes 16 goes 10 */
    /* done: change     4241-4292  Eldreda    arms       meet wrist wrist own-right 0.065 comes 16 goes 14 */
    /* done: change     4276-4604  Eldreda    arms       meet wrist wrist own-right 0.06 own-front 0.01 comes 16 goes 14 */
    /* done: change     4242-4286  Lindverne  arms       meet palm back own-down 0.02 comes 10 goes 10 */
    /* Eldreda's arms before her stand level with the chest and clear of it, and so do her hands at the mouth. */
    /* done: change     3908-3934  Eldreda    left-arm   place front 0.05 up 0.03 comes 10 goes 12 */
    /* Before the arms rise they hang nearer to the hips than the first time. */
    /* Lindverne's left hand goes over less far. */
    /* Heads that turn as far as the dancers'. */
    /* done: change     3690-3732  Lindverne  head       turn -14 up comes 12 goes 14 */
    /* done: change     3970-4002  Dracaene   head       turn 14 up comes 11 goes 12 */
    /* Dracaene's last kick comes back closer to the other foot. */
    /* Down out of the V the elbows stay a little open, as the hands pass in front of the shoulders. */
    /* Lindverne's upper arms keep clear of her as she folds the hands. */
    /* Dracaene stands as tall in the L as bars 37 to 40 leave her. */
    /* On the wide stance Eldreda gives way half as deep at each beat, as the dancer does. */
    /* done: change     3900-3922  Eldreda    hips       place up 0.018 comes 10 goes 11 */
    /* done: change     3919-3944  Eldreda    hips       place up 0.035 comes 11 goes 12 */
    /* done: change     3942-3963  Eldreda    hips       place up 0.018 comes 11 goes 9 */
    /* In the L the hand stands beside the face, as it does the first time; from 3723 to 3747 two lines hand over to the two above them. */
    /* done: change     3723-3776  Dracaene   right-arm  place right 0.07 up 0.06 comes 24 goes 12 */
    /* done: change     3682-3747  Dracaene   right-arm  place right 0.07 front 0.04 comes 12 goes 24 */
    /* Dracaene's left arm swings through long, and does not fold on the way. */
    /* done: change     3758-3784  Dracaene   left-arm   place left 0.065 comes 11 goes 11 */
    /* The hop lands on a knee that gives way. */
    /* In the kicks Dracaene's hips stay over the standing foot; the calmer bounce above keeps her standing knee soft. */
    /* done: change     3776-3882  Dracaene   hips       place up 0.006 left 0.005 comes 10 goes 16 */
    /* done: change     3872-3936  Dracaene   hips       place up 0.045 comes 14 goes 18 */
    /* done: change     3777-3801  Eldreda    hips       place up 0.03 comes 11 goes 12 */
    /* done: change     3801-3825  Eldreda    hips       place up 0.03 comes 12 goes 12 */
    /* done: change     3826-3850  Eldreda    hips       place up 0.03 comes 12 goes 12 */
    /* Down from the V Eldreda's elbows come forwards and her hands fall beside the head; Lindverne's palms face each other. */
    /* Eldreda's curled hands stand right under the chin. */
    /* done: change     4022-4054  Eldreda    right-arm  place up 0.05 comes 11 goes 12 */
    /* done: change     4022-4054  Eldreda    left-arm   place up 0.03 comes 11 goes 12 */
    /* done: change     3795-3815  Lindverne  left-arm   place left 0.08 comes 8 goes 8 */
    /* done: change     3817-3838  Lindverne  left-arm   place left 0.08 comes 8 goes 8 */
    /* done: change     3839-3860  Lindverne  left-arm   place left 0.08 comes 8 goes 8 */
    /* The L holds over the border at 3698, where the lines of bars 37 to 40 go out, until the dancers let it go. */
    /* done: change     3686-3769  Lindverne  right-arm  place right 0.17 up 0.10 comes 12 goes 14 */
    /* done: change     3694-3768  Dracaene   right-arm  place left 0.05 up 0.01 comes 10 goes 13 */
    /* These elbows give a little before the arm gets straight, and as it leaves. */
    /* done: change     3125-3137  Dracaene   right-arm  place down 0.016 back 0.015 comes 4 goes 8 */
    /* done: change     4413-4431  Dracaene   right-arm  place up 0.018 back 0.013 comes 4 goes 13 */
    /* done: change     4438-4450  Dracaene   left-arm   place right 0.005 down 0.015 back 0.015 comes 8 goes 4 */
    /* done: change     5078-5098  Dracaene   right-arm  place down 0.02 back 0.006 comes 14 goes 5 */
    /* done: change     4243-4255  Lindverne  left-arm   place back 0.022 comes 8 goes 4 */
    /* done: change     3695-3764  Eldreda    right-arm  place left 0.08 up 0.03 comes 9 goes 15 */
    /* done: change     3784-3864  Lindverne  left-arm   place up 0.07 comes 12 goes 12 */
    /* done: change     3795-3815  Lindverne  right-arm  place right 0.06 comes 8 goes 8 */
    /* done: change     3817-3838  Lindverne  right-arm  place right 0.06 comes 8 goes 8 */
    /* done: change     3839-3860  Lindverne  right-arm  place right 0.06 comes 8 goes 8 */
    /* Lindverne's left hand tips outwards as the right one does, all the time the arms are up. */
    /* Eldreda's arms set off sooner. */
    /* Lindverne's right arm swings across long and level, the hand in line with it. */
    /* Bars 45 to 48: */
    /* Below the breath, so that the palms stay together. */
    /* done: change     4276-4530 Lindverne  arms       meet palm palm own-right 0.03 comes 16 goes 14 */
    /* done: change     4274-4396 Dracaene   arms       meet palm palm own-right 0.035 comes 14 goes 14 */
    /* The small kicks come with the dancer's this time too. */
    /* ---- end of what goes over all bars 29 to 56 ---- */
}
