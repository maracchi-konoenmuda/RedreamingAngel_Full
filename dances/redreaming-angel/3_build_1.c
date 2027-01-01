/* 3_build_1.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the dancers, moves and shapes of hands by name, names.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance, in the place where the_dance.c has wishes(build_1)
 * Test:   tests/shared/test_whole_dance.c */
#include "names.h"

WISHES(build_1)
{
    /* ---- Build 1, bars 29 to 32, frames 2592 to 2960 ---- */
    /* Legs wide, but no wider than the dancers': on so wide a base they stood low. */
    /* done: change     2846-2954  Eldreda    left-leg   place left 0.05 comes 14 goes 12 */
    /* done: change     2850-2954  Eldreda    hips       place left 0.05 comes 18 goes 14 */
    place(LINDVERNE, LEFT_LEG, frames(2808, 2848), to(RIGHT, 0.12), ease(10, 14));
    /* done: change     2844-2956  Lindverne  left-leg   place left 0.10 comes 16 goes 14 */
    /* done: change     2848-2956  Lindverne  hips       place left 0.02 comes 20 goes 16 */
    /* The hips stand as high over the leg that carries her as the dancer's: as read all knees were bent by some 20 degrees more. */
    place(ELDREDA, HIPS, frames(2592, 2766), to(UP, 0.03), ease(20, 14));
    place(ELDREDA, HIPS, frames(2624, 2662), to(UP, 0.045), ease(16, 16));
    /* done: change     2868-2932  Eldreda    hips       place up 0.04 comes 16 goes 14 */
    place(LINDVERNE, HIPS, frames(2600, 2642), to(UP, 0.06), ease(16, 18));
    place(LINDVERNE, HIPS, frames(2638, 2764), to(UP, 0.04), ease(16, 12));
    place(LINDVERNE, HIPS, frames(2650, 2722), to(UP, 0.02), ease(14, 14));
    place(LINDVERNE, HIPS, frames(2776, 2840), to(UP, 0.01), ease(14, 14));
    /* done: change     2844-2932  Lindverne  hips       place up 0.045 comes 18 goes 14 */
    place(DRACAENE, HIPS, frames(2628, 2672), to(UP, 0.03), ease(18, 14));
    place(DRACAENE, HIPS, frames(2680, 2752), to(UP, 0.02), ease(14, 14));
    /* She sinks into bent knees and turns out of that, on the left foot, which stays on the floor. */
    place(DRACAENE, HIPS, frames(2732, 2784), to(DOWN, 0.05), ease(18, 16));
    place(DRACAENE, LEFT_LEG, frames(2753, 2782), to(DOWN, 0.035), ease(9, 6));
    /* Crossing, Dracaene keeps a hand more room from Lindverne, and Eldreda passes a hand further in front. */
    place(DRACAENE, BODY, frames(2756, 2810), to(RIGHT, 0.17), ease(18, 20));
    place(ELDREDA, HIPS, frames(2784, 2828), to(FRONT, 0.075), ease(14, 14));
    place(DRACAENE, HIPS, frames(2780, 2812), to(UP, 0.07), ease(16, 14));
    /* done: change     2866-2932  Dracaene   hips       place up 0.03 comes 16 goes 14 */
    place(DRACAENE, HIPS, frames(2834, 2864), to(UP, 0.012), ease(10, 10));
    /* At 2928 all three sank into a deep squat, hand and head with them, where the dancers stand still; what they do is to gather for the hop, at 2937. */
    /* done: change     2915-2936  Eldreda    hips       place up 0.08 comes 12 goes 9 */
    /* done: change     2915-2936  Lindverne  hips       place up 0.08 comes 12 goes 9 */
    /* done: change     2915-2936  Dracaene   hips       place up 0.06 comes 12 goes 9 */
    /* The free leg is swung through the air, as high as the dancers', and not set down on the way. */
    place(ELDREDA, RIGHT_LEG, frames(2592, 2656), to(UP, 0.09), ease(12, 10));
    place(ELDREDA, LEFT_LEG, frames(2782, 2802), to(UP, 0.08), ease(10, 10));
    place(ELDREDA, RIGHT_LEG, frames(2607, 2630), to(UP, 0.02), ease(11, 10));
    place(ELDREDA, LEFT_LEG, frames(2708, 2728), to(UP, 0.02), ease(9, 8));
    place(LINDVERNE, LEFT_LEG, frames(2703, 2726), to(UP, 0.06), ease(9, 11));
    place(LINDVERNE, RIGHT_LEG, frames(2744, 2760), to(UP, 0.025), ease(8, 8));
    place(LINDVERNE, LEFT_LEG, frames(2847, 2871), to(UP, 0.12, RIGHT, 0.03), ease(10, 13));
    place(DRACAENE, RIGHT_LEG, frames(2640, 2660), to(UP, 0.05), ease(9, 9));
    place(DRACAENE, RIGHT_LEG, frames(2784, 2812), to(DOWN, 0.1), ease(12, 12));
    /* Read, both of Dracaene's feet were in the air from 2790 to 2806, where nobody sees her: the left one lands ahead of her at 2792 and carries her until the right one is over. */
    place(DRACAENE, LEFT_LEG, frames(2780, 2816), to(RIGHT, 0.18, DOWN, 0.073), ease(11, 8));
    planted(DRACAENE, LEFT_LEG, frames(2788, 2812), frame(2793), ease(4, 5));
    place(DRACAENE, LEFT_LEG, frames(2791, 2812), to(DOWN, 0.12), ease(9, 8));
    place(LINDVERNE, RIGHT_LEG, frames(2620, 2644), to(UP, 0.05), ease(10, 10));
    place(DRACAENE, RIGHT_LEG, frames(2592, 2660), to(UP, 0.1), ease(24, 12));
    place(DRACAENE, RIGHT_LEG, frames(2630, 2662), to(UP, 0.06), ease(14, 14));
    /* Lindverne lands with her weight still over the right leg, and only then comes to the middle. */
    /* done: change     2846-2902  Lindverne  hips       place left 0.09 comes 14 goes 26 */
    /* While the arm is up the knees are straight, as the dancers'. */
    /* done: change     2872-2926  all        hips       place up 0.014 comes 14 goes 14 */
    /* The deep accent of the landing: Dracaene bends from the hips with the seat back, and only then the arm goes up. */
    place(DRACAENE, HIPS, frames(2854, 2884), to(BACK, 0.06), ease(12, 14));
    /* done: change     2850-2950  Dracaene   left-leg   place right 0.05 comes 10 goes 12 */
    /* done: change     2850-2950  Dracaene   hips       place right 0.02 comes 12 goes 12 */
    /* The hop leaves the floor: both feet are in the air at 2950. */
    /* done: change     2944-2959  Eldreda    body       place up 0.03 comes 7 goes 8 */
    /* done: change     2945-2960  Dracaene   body       place up 0.03 comes 7 goes 8 */
    /* done: change     2943-2960  Lindverne  body       place up 0.025 comes 8 goes 8 */
    turn(DRACAENE, CHEST, frames(2852, 2884), about(LEFT, 15), ease(12, 14));
    /* Eldreda winds up for the throw with her whole body: she bows over the low hand, and comes up as the arm is flung out. */
    turn(ELDREDA, CHEST, frames(2850, 2882), about(LEFT, 16), ease(11, 14));
    place(ELDREDA, HIPS, frames(2850, 2882), to(BACK, 0.04), ease(11, 14));
    /* The bow to the side of the last strut comes from the hips, with the seat back. */
    place(DRACAENE, HIPS, frames(2706, 2754), to(BACK, 0.05, RIGHT, 0.02), ease(14, 14));
    turn(DRACAENE, CHEST, frames(2706, 2754), about(LEFT, 8), ease(14, 14));
    turn(DRACAENE, CHEST, frames(2706, 2754), about(FRONT, -5), ease(14, 14));
    place(ELDREDA, HIPS, frames(2704, 2760), to(BACK, 0.06, RIGHT, 0.03), ease(20, 18));
    turn(ELDREDA, CHEST, frames(2708, 2764), about(LEFT, 18), ease(16, 16));
    turn(ELDREDA, CHEST, frames(2708, 2764), about(FRONT, -7), ease(16, 16));
    place(ELDREDA, RIGHT_ARM, frames(2710, 2762), to(DOWN, 0.08, RIGHT, 0.02), ease(16, 16));
    place(LINDVERNE, HIPS, frames(2706, 2754), to(BACK, 0.04), ease(14, 14));
    turn(LINDVERNE, CHEST, frames(2706, 2754), about(LEFT, 6), ease(14, 14));
    /* Eldreda passes in front of the others, a good step nearer to the audience, as her dancer does. */
    place(ELDREDA, BODY, frames(2740, 2864), to(FRONT, 0.17), ease(50, 38));
    /* The foot that stands leaves the floor for the landing no sooner than the dancer's. */
    place(DRACAENE, RIGHT_LEG, frames(2842, 2857), to(DOWN, 0.03), ease(5, 8));
    /* One give of the standing knee as she lands, and then it is quiet. */
    /* done: change     2947-2961  Dracaene   hips       place down 0.014 comes 7 goes 7 */
    /* Lindverne's left foot does not step in before the hop: the stance stays wide, and from there she pushes off. */
    /* done: change     2925-2955  Lindverne  left-leg   place right 0.07 comes 9 goes 11 */
    /* After the hop the thigh is all but level and the foot is tucked up to the other knee, until the next beat. */
    /* Her right foot leaves the floor for the hop as soon as the dancer's. */
    /* done: change     2928-2959  Lindverne  right-leg  earlier 3 at 2945 */
    /* Dracaene steps, hops and lands on a longer leg: fewer and smaller bends. */
    place(DRACAENE, HIPS, frames(2834, 2880), to(UP, 0.012), ease(10, 12));
    /* done: change     2947-2956  Lindverne  hips       place up 0.02 comes 5 goes 4 */
    /* done: change     2953-2962  Lindverne  hips       place down 0.017 comes 4 goes 5 */
    /* Before the hop Eldreda and Dracaene stand tall, sink into open knees, lowest at 2936, and jump out of it. */
    /* done: change     2912-2933  Eldreda    hips       place up 0.03 comes 12 goes 7 */
    /* done: change     2928-2946  Eldreda    hips       place down 0.045 comes 9 goes 9 */
    /* done: change     2912-2933  Dracaene   hips       place up 0.025 comes 12 goes 7 */
    /* done: change     2928-2948  Dracaene   hips       place down 0.04 comes 9 goes 10 */
    /* done: change     2938-2949  Dracaene   left-leg   place down 0.022 comes 5 goes 5 */
    /* With the leg out to the side Dracaene leans over the other one, hands at the cheeks: read, half as far as the dancer. */
    turn(DRACAENE, CHEST, frames(2634, 2674), about(FRONT, 15), ease(16, 14));
    /* As they strut they lean, and the raised chin stays over there with the chest; read, all three leaned 5 degrees less than the dancers. */
    turn(ELDREDA, CHEST, frames(2674, 2846), about(FRONT, -8), ease(16, 20));
    turn(LINDVERNE, CHEST, frames(2644, 2780), about(FRONT, -7), ease(16, 16));
    turn(DRACAENE, CHEST, frames(2686, 2766), about(FRONT, -6), ease(14, 14));
    /* Flat hands pressed down beside the hips: the one behind a little out from the body, so that it is seen. */
    place(ELDREDA, RIGHT_ARM, frames(2674, 2846), to(LEFT, 0.12), ease(16, 20));
    /* Her right hand, hidden behind her in the video, was read up at the shoulder and looked out behind the ear: it presses down behind the hip like the other. */
    place(DRACAENE, RIGHT_ARM, frames(2706, 2754), to(DOWN, 0.22, FRONT, 0.1), ease(16, 12));
    steady(DRACAENE, RIGHT_ARM, frames(2704, 2756), within(0.05, 4), ease(12, 10));
    /* Behind the others Dracaene's left arm is the mirror image of her right one, as she walks and turns: low, out to her side, the palm pressing down. Read, it flew up behind her. */
    place(DRACAENE, LEFT_ARM, frames(2764, 2788), to(OWN_LEFT, 0.005, DOWN, 0.047, OWN_FRONT, 0.053), ease(12, 12));
    place(DRACAENE, LEFT_ARM, frames(2774, 2802), to(OWN_LEFT, 0.047, DOWN, 0.117, OWN_FRONT, 0.069), ease(14, 13));
    place(DRACAENE, LEFT_ARM, frames(2786, 2814), to(OWN_LEFT, 0.107, DOWN, 0.183, OWN_FRONT, 0.13), ease(14, 13));
    place(DRACAENE, LEFT_ARM, frames(2799, 2829), to(OWN_RIGHT, 0.041, DOWN, 0.187, OWN_FRONT, 0.209), ease(15, 14));
    /* Both clear of the skirt, or the left one alone is moved off it when the dance is made. */
    place(DRACAENE, LEFT_ARM, frames(2762, 2844), to(OWN_LEFT, 0.03, UP, 0.03), ease(14, 14));
    place(DRACAENE, RIGHT_ARM, frames(2764, 2788), to(OWN_RIGHT, 0.016, UP, 0.038, OWN_FRONT, 0.029), ease(12, 12));
    place(DRACAENE, RIGHT_ARM, frames(2774, 2802), to(OWN_RIGHT, 0.029, UP, 0.039, OWN_FRONT, 0.006), ease(14, 13));
    place(DRACAENE, RIGHT_ARM, frames(2786, 2814), to(OWN_RIGHT, 0.02, UP, 0.095, OWN_BACK, 0.028), ease(14, 13));
    place(DRACAENE, RIGHT_ARM, frames(2799, 2829), to(OWN_RIGHT, 0.051, UP, 0.072, OWN_BACK, 0.037), ease(15, 14));
    place(DRACAENE, RIGHT_ARM, frames(2814, 2847), to(OWN_RIGHT, 0.043, UP, 0.04, OWN_BACK, 0.005), ease(15, 16));
    /* From the last strut on, and as she walks across, her left arm keeps clear of her side. */
    place(ELDREDA, LEFT_ARM, frames(2738, 2844), to(DOWN, 0.02, RIGHT, 0.035, FRONT, 0.03), ease(13, 16));
    place(DRACAENE, LEFT_ARM, frames(2736, 2760), to(DOWN, 0.09), ease(10, 12));
    turn(ELDREDA, LEFT_ARM, frames(2824, 2858), about(FRONT, -6), ease(14, 14));
    /* The arm that points swings up at full length, past the cheek and not across the face; the shoulder goes up with it. */
    /* done: change     2866-2908  Eldreda    right-arm  place up 0.09 own-right 0.07 comes 18 goes 14 */
    /* done: change     2867-2908  Lindverne  right-arm  place up 0.12 own-right 0.08 comes 18 goes 14 */
    /* done: change     2866-2908  Dracaene   right-arm  place up 0.09 own-right 0.05 comes 18 goes 14 */
    /* Dracaene winds up for it: with the elbow low at her side the hand comes up before the chest, thumb up. */
    turn(DRACAENE, RIGHT_ARM, frames(2839, 2859), about(FRONT, -20), ease(9, 11));
    place(DRACAENE, RIGHT_ARM, frames(2839, 2860), to(UP, 0.12, FRONT, 0.1, RIGHT, 0.08), ease(10, 11));
    /* Around that the hand stays before her and near, in the walk and as it swings down. */
    place(DRACAENE, RIGHT_ARM, frames(2824, 2846), to(RIGHT, 0.06), ease(9, 9));
    place(DRACAENE, RIGHT_ARM, frames(2850, 2880), to(RIGHT, 0.09, FRONT, 0.05), ease(10, 12));
    /* The whole right side is stretched for it, from the hip to the shoulder. */
    /* done: change     2864-2914  Eldreda    chest,head,arms counter lean -8 comes 20 goes 22 */
    /* Lindverne is read leaning too far already: she is stretched as the others, but over her feet, as her dancer. */
    /* done: change     2872-2926  Lindverne  chest      turn 12 front comes 20 goes 22 */
    /* done: change     2866-2912  Lindverne  chest,head,arms counter lean -6 comes 20 goes 22 */
    /* done: change     2864-2914  Dracaene   chest,head,arms counter lean -7 comes 20 goes 22 */
    /* The elbow of the hand on the hip hangs, and does not push the shoulder. */
    /* done: change     2864-2912  Eldreda    left-arm   turn 10 front comes 18 goes 18 */
    /* Lindverne's hand, hidden behind her, was read open before her belly: it lies at the back of the waist as Eldreda's does, and stays there through the turn. */
    /* done: change     2850-2912  Lindverne  left-arm   turn 12 front comes 16 goes 18 */
    /* done: change     2850-2912  Lindverne  left-arm   place up 0.04 right 0.02 comes 16 goes 18 */
    /* Bent over the head: the elbow far out to the side, the forearm across and the hand over the crown; read, the elbow stood before the ear. From there the arm goes straight up once more before the hop. */
    /* done: change     2894-2948  all        right-arm  turn -21 front comes 14 goes 14 */
    /* done: change     2894-2948  Eldreda    right-arm  place right 0.12 up 0.03 comes 14 goes 14 */
    /* done: change     2894-2948  Lindverne  right-arm  place right 0.12 up 0.07 comes 14 goes 14 */
    /* done: change     2894-2944  Dracaene   right-arm  place right 0.10 up 0.03 comes 14 goes 14 */
    /* done: change     2930-2959  Eldreda    right-arm  place up 0.12 own-right 0.04 comes 14 goes 14 */
    /* done: change     2930-2959  Lindverne  right-arm  place up 0.12 own-right 0.10 comes 14 goes 14 */
    /* done: change     2935-2959  Dracaene   right-arm  place up 0.10 own-right 0.09 comes 10 goes 14 */
    /* Eldreda's arm swings up in a wide bow, out to her side and clear of the body. */
    place(ELDREDA, RIGHT_ARM, frames(2866, 2892), to(LEFT, 0.08), ease(10, 12));
    turn(ELDREDA, RIGHT_ARM, frames(2862, 2892), about(UP, 20), ease(12, 13));
    /* Lindverne's hands leave the cheeks for the shoulders, wide open, and sink slowly from there. */
    place(LINDVERNE, LEFT_ARM, frames(2614, 2652), to(RIGHT, 0.07, UP, 0.06), ease(13, 20));
    place(LINDVERNE, RIGHT_ARM, frames(2614, 2652), to(LEFT, 0.07, UP, 0.06), ease(13, 20));
    /* With her back to us her arms stand off as wings. */
    place(LINDVERNE, LEFT_ARM, frames(2776, 2832), to(OWN_LEFT, 0.05, UP, 0.05), ease(16, 18));
    place(LINDVERNE, RIGHT_ARM, frames(2776, 2832), to(OWN_RIGHT, 0.05, UP, 0.05), ease(16, 18));
    /* After the first beat over the head the elbow was read swinging to the front: it stays out to the side until the arm goes up. */
    /* done: change     2900-2950  all        right-arm  turn 34 up comes 14 goes 14 */
    /* done: change     2900-2950  all        right-arm  place right 0.08 up 0.02 comes 14 goes 14 */
    /* On the head the hand rests, it does not bob. */
    /* done: change     2900-2940  all        right-arm  steady 0.05 7 comes 8 goes 8 */
    /* In the bow the arm behind her stays long. */
    place(DRACAENE, RIGHT_ARM, frames(2722, 2750), to(DOWN, 0.07, BACK, 0.05, LEFT, 0.03), ease(12, 12));
    /* With her last dip the arm stays folded, and shoots up out of it together with the hop. */
    /* done: change     2918-2966  all        right-arm  later 5 at 2938 */
    /* She aims past her face: Lindverne's and Dracaene's hands stand before it from the landing on, as bars 33 to 36 have them from 3009 on; Eldreda's arm goes further out, clear of her horn. */
    /* done: change     2948-3038  Lindverne          right-arm   place right 0.16 up 0.115 comes 12 goes 12 */
    /* done: change     2948-3044  Dracaene           right-arm   place left 0.025 up 0.075 comes 12 goes 14 */
    /* done: change     2948-3034  Eldreda    right-arm  place left 0.09 up 0.05 comes 14 goes 34 */
    /* Dracaene aims from before her cheek and chin. */
    /* The sign on the crown: the thumb stands on the hair, the index finger straight up, before or beside the horns. */
    /* done: change     2896-2949  Eldreda    right-arm  place right 0.02 up -0.05 comes 15 goes 10 */
    /* done: change     2896-2949  Lindverne  right-arm  place right -0.01 up -0.05 comes 15 goes 10 */
    /* done: change     2896-2949  Dracaene   right-arm  place right 0.03 up -0.05 comes 15 goes 10 */
    /* done: change     2909-2949  all        right-arm  place up 0.015 comes 18 goes 10 */
    /* done: change     2893-2926  all        right-arm  place front 0.06 comes 13 goes 12 */
    /* Lindverne's pointing arm draws its way before her body, clear to see. */
    place(LINDVERNE, RIGHT_ARM, frames(2850, 2886), to(RIGHT, 0.05, FRONT, 0.07), ease(12, 12));
    /* The palms open beside the head on the dancers' frames, 2626 and 2670. */
    earlier(LINDVERNE, HANDS, frames(2614, 2642), 4, at(frame(2627)));
    earlier(DRACAENE, HANDS, frames(2657, 2684), 5, at(frame(2669)));
    /* done: change     2862-2898  Eldreda    right-arm  earlier 5 at 2882 */
    later(ELDREDA, RIGHT_ARM, frames(2856, 2888), 1, at(frame(2870)));
    /* The accent into the refrain: with the jump the arm of Lindverne and Dracaene shoots up long, highest at 2947, and only then falls before the face. */
    /* done: change     2938-2957  Lindverne,Dracaene right-arm  place up 0.16 comes 9 goes 10 */
    /* They look at the audience, chin up in the strut; whoever turns or walks across looks where she goes, as her dancer does. */
    look(ELDREDA, HEAD, frames(2592, 2688), AUDIENCE, face_beside(UP, 4), ease(16, 12));
    look(ELDREDA, HEAD, frames(2676, 2744), AUDIENCE, face_beside(UP, 12, LEFT, 15), ease(12, 14));
    look(ELDREDA, HEAD, frames(2726, 2774), AUDIENCE, face_beside(UP, 10, LEFT, 31), ease(14, 14));
    /* done: change     2830-2958  Eldreda    head       look audience up 8 comes 12 goes 10 */
    look(LINDVERNE, HEAD, frames(2592, 2644), AUDIENCE, face_beside(UP, 6), ease(16, 14));
    look(LINDVERNE, HEAD, frames(2620, 2736), AUDIENCE, face_beside(UP, 22, LEFT, 9), ease(14, 16));
    look(LINDVERNE, HEAD, frames(2716, 2758), AUDIENCE, face_beside(UP, 22, LEFT, 27), ease(14, 18));
    /* done: change     2844-2914  Lindverne  head       look audience up 22 right 4 comes 16 goes 14 */
    /* done: change     2898-2958  Lindverne  head       look audience up 5 comes 16 goes 10 */
    look(DRACAENE, HEAD, frames(2676, 2762), AUDIENCE, face_beside(UP, 12, LEFT, 17), ease(14, 22));
    /* done: change     2806-2958  Dracaene   head       look audience up 5 comes 12 goes 10 */
    /* As they turn and walk across the chin does not sink on the chest. */
    turn(ELDREDA, HEAD, frames(2770, 2850), about(FRONT, 30), ease(16, 14));
    turn(LINDVERNE, HEAD, frames(2744, 2770), about(FRONT, 13), ease(10, 14));
    /* Dracaene's head goes down with the accent and up with the arm. */
    look(DRACAENE, HEAD, frames(2852, 2880), AUDIENCE, face_beside(DOWN, 10), ease(12, 14));
    /* In the lunge to the side Dracaene's head goes over with it, the ear towards the shoulder. */
    turn(DRACAENE, HEAD, frames(2636, 2672), about(FRONT, 20), ease(13, 13));
    /* Eldreda bows her head behind the opening hands, and lifts it out of it. */
    turn(ELDREDA, HEAD, frames(2656, 2684), about(LEFT, 12), ease(12, 12));
    /* Chin up: Eldreda looks up along her raised arm. */
    /* done: change     2882-2908  Eldreda    head       look audience up 30 left 8 comes 9 goes 9 */
    /* Over the low hand her head goes down, and the chin comes up before the arm does. */
    turn(ELDREDA, HEAD, frames(2850, 2876), about(LEFT, 20), ease(10, 12));
    turn(ELDREDA, HEAD, frames(2868, 2892), about(LEFT, -12), ease(8, 14));
    /* Hands. `press`: flat, pressed down, the fingers together and the thumb off; `fling`: the same as it lands, the fingers stretched back; `slack`: a hand that hangs. */
    /* Here stood the shapes PRESS, FLING, SLACK, POINT2: they are in names.h. */
    /* At the cheeks the hand lies folded over the wrist, its palm down and to herself, and the index finger is level. */
    /* Lindverne's left forearm comes level from the side, at the height of the mouth, and not down from the temple. */
    fingers(LINDVERNE, HANDS, frames(2618, 2862), PRESS, ease(16, 20));
    fingers(ELDREDA, HANDS, frames(2648, 2864), PRESS, ease(18, 20));
    fingers(DRACAENE, HANDS, frames(2660, 2856), PRESS, ease(14, 20));
    bend(LINDVERNE, HANDS, frames(2626, 2850), wrist(BACK, 62, IN, 10, THUMB, 0), ease(18, 14));
    bend(ELDREDA, HANDS, frames(2656, 2850), wrist(BACK, 62, IN, 10, THUMB, 0), ease(18, 14));
    bend(DRACAENE, HANDS, frames(2670, 2846), wrist(BACK, 62, IN, 10, THUMB, 0), ease(18, 12));
    palm(LINDVERNE, LEFT_HAND, frames(2636, 2770), looks(DOWN, DOWN, RIGHT), point(RIGHT, RIGHT, UP), ease(20, 14));
    /* As they open beside the head Eldreda's palms look at the audience; from there on they press down, the fingers out to the sides, the hand behind her too as she walks across. */
    palm(ELDREDA, HANDS, frames(2646, 2670), looks(FRONT), point(UP), ease(9, 10));
    palm(ELDREDA, LEFT_HAND, frames(2664, 2850), looks(DOWN, DOWN, DOWN, RIGHT), point(RIGHT, RIGHT, RIGHT, UP), ease(16, 14));
    palm(ELDREDA, RIGHT_HAND, frames(2664, 2762), looks(DOWN, DOWN, DOWN, LEFT), point(LEFT, LEFT, LEFT, UP), ease(16, 18));
    palm(ELDREDA, RIGHT_HAND, frames(2742, 2842), looks(DOWN, DOWN, DOWN, RIGHT), point(LEFT, LEFT, LEFT, DOWN), ease(18, 14));
    palm(DRACAENE, LEFT_HAND, frames(2694, 2756), looks(RIGHT, RIGHT, DOWN), point(UP, UP, RIGHT), ease(14, 12));
    fingers(ELDREDA, RIGHT_HAND, frames(2840, 2866), SLACK, ease(12, 14));
    /* The other hand does not close: it lies open on the waist over a folded wrist, the fingers down, and still does as Chorus 1 begins. */
    /* done: change     2836-2992  all        left-hand  fingers slack comes 20 goes 36 */
    /* Dracaene's closes loosely on its way there, as her dancer's. */
    /* Here stood the shapes HALF: they are in names.h. */
    fingers(DRACAENE, LEFT_HAND, frames(2828, 2862), HALF, ease(14, 14));
    palm(DRACAENE, LEFT_HAND, frames(2830, 2858), looks(BACK), point(DOWN), ease(11, 12));
    /* done: change     2848-2960  Lindverne,Dracaene  left-hand  palm own-right+own-right+down fingers down+down+own-right comes 16 goes 14 */
    /* done: change     2844-3036  Eldreda    left-hand  palm own-back+own-back+own-right fingers own-right+down comes 16 goes 12 */
    palm(DRACAENE, LEFT_HAND, frames(2762, 2850), looks(DOWN), point(OWN_LEFT, OWN_LEFT, OWN_FRONT), ease(14, 14));
    palm(DRACAENE, RIGHT_HAND, frames(2762, 2842), looks(DOWN), point(OWN_RIGHT, OWN_RIGHT, OWN_FRONT), ease(14, 10));
    /* With her back to us we see Lindverne's palms: the hands stay behind as she turns round. */
    palm(LINDVERNE, LEFT_HAND, frames(2756, 2788), looks(FRONT, RIGHT, DOWN), point(UP, RIGHT), ease(12, 14));
    palm(LINDVERNE, LEFT_HAND, frames(2628, 2654), looks(FRONT, RIGHT), point(UP, UP, RIGHT), ease(10, 12));
    palm(LINDVERNE, RIGHT_HAND, frames(2756, 2802), looks(DOWN, DOWN, FRONT), point(RIGHT, RIGHT, UP), ease(13, 13));
    palm(LINDVERNE, RIGHT_HAND, frames(2787, 2819), looks(FRONT, FRONT, DOWN), point(UP, UP, RIGHT), ease(12, 13));
    palm(LINDVERNE, RIGHT_HAND, frames(2803, 2842), looks(DOWN, DOWN, FRONT), point(LEFT, LEFT, UP), ease(13, 14));
    /* The arm that points: index finger and thumb stretched, the others in the palm. Up with the palm to the front, then as an L on the head, the thumb on the hair. */
    /* done: change     2834-2956  Lindverne  right-hand fingers point comes 24 goes 12 */
    /* done: change     2826-2956  Dracaene   right-hand fingers point comes 23 goes 12 */
    palm(DRACAENE, RIGHT_HAND, frames(2836, 2860), looks(RIGHT, BACK), point(RIGHT, UP), ease(10, 10));
    /* done: change     2848-2956  Eldreda    right-hand fingers point comes 16 goes 12 */
    /* done: change     2876-2910  Eldreda,Lindverne right-hand palm front+front+right fingers up comes 14 goes 10 */
    /* done: change     2876-2910  Dracaene   right-hand palm front+right+right fingers up comes 14 goes 10 */
    /* Here stood the shapes HORN: they are in names.h. */
    /* done: change     2892-2950  all        right-hand fingers horn comes 12 goes 12 */
    /* done: change     2894-2944  all        right-hand palm own-left+front+down fingers up+up+right comes 12 goes 12 */
    /* The hand gathers before the sign lands on the crown, and again before it shoots up with the hop: the index finger folds in and the wrist gives, each as her dancer's. */
    /* Here stood the shapes GATHER: they are in names.h. */
    /* done: change     2886-2913  Eldreda    right-hand fingers gather by 0.7 comes 13 goes 8 */
    /* done: change     2893-2910  Lindverne,Dracaene right-hand fingers gather by 0.7 comes 9 goes 8 */
    /* done: change     2901-2914  Eldreda    right-hand turn 34 palm comes 6 goes 7 */
    /* done: change     2893-2909  Lindverne  right-hand turn 22 palm comes 8 goes 8 */
    /* done: change     2893-2908  Dracaene   right-hand turn 26 palm comes 8 goes 7 */
    /* done: change     2925-2950  all        right-hand fingers gather comes 11 goes 11 */
    /* done: change     2926-2950  Eldreda    right-hand turn 22 palm comes 11 goes 11 */
    /* done: change     2926-2950  Lindverne  right-hand turn 34 palm comes 11 goes 11 */
    /* done: change     2925-2947  Dracaene   right-hand turn 40 back comes 11 goes 11 */
    /* No hand is dead in a hold: the folded fingers give and close again with the kicks, and flat hands stretch as an arm lands or is flung up. */
    fingers(LINDVERNE, HANDS, frames(2636, 2668), FLING, ease(10, 18));
    fingers(LINDVERNE, HANDS, frames(2678, 2706), FLING, by(0.6), ease(14, 14));
    fingers(LINDVERNE, HANDS, frames(2706, 2732), FLING, ease(10, 14));
    fingers(LINDVERNE, HANDS, frames(2730, 2756), FLING, ease(10, 14));
    fingers(LINDVERNE, HANDS, frames(2772, 2802), FLING, ease(12, 16));
    fingers(LINDVERNE, HANDS, frames(2808, 2840), FLING, ease(14, 16));
    fingers(ELDREDA, HANDS, frames(2672, 2704), FLING, ease(10, 18));
    fingers(ELDREDA, HANDS, frames(2706, 2732), FLING, ease(10, 14));
    fingers(ELDREDA, HANDS, frames(2732, 2758), FLING, ease(10, 14));
    fingers(ELDREDA, HANDS, frames(2766, 2794), FLING, ease(12, 14));
    fingers(ELDREDA, HANDS, frames(2798, 2832), FLING, ease(14, 16));
    fingers(DRACAENE, HANDS, frames(2676, 2702), FLING, ease(10, 14));
    fingers(DRACAENE, HANDS, frames(2706, 2730), FLING, ease(10, 12));
    fingers(DRACAENE, HANDS, frames(2730, 2756), FLING, ease(10, 14));
    fingers(DRACAENE, HANDS, frames(2766, 2796), FLING, ease(14, 14));
    fingers(DRACAENE, HANDS, frames(2806, 2838), FLING, ease(14, 16));
    /* done: change     2868-2900  all        left-hand  fingers press by 0.35 comes 16 goes 16 */
    /* done: change     2904-2938  all        left-hand  fingers press by 0.35 comes 17 goes 17 */
    /* The life of it: the chest answers the hips, ways of the hands bow and the hands hang behind. */
    counter(ALL, parts(CHEST, HEAD, ARMS), frames(2640, 2850), sway(CHEST_TURNS, 1.3), ease(20, 20));
    curve(ALL, ARMS, frames(2612, 2858), 0.17, ease(12, 12));
    drag(LINDVERNE, HANDS, frames(2620, 2850), 10, ease(12, 12));
    drag(ELDREDA, HANDS, frames(2650, 2850), 9, ease(12, 12));
    drag(DRACAENE, HANDS, frames(2664, 2850), 8, ease(12, 12));
    /* done: change     2850-2912  all        right-hand drag 14 comes 12 goes 10 */
    /* Dracaene leads: her hands leave the cheeks, and her arm shoots up, as soon as the dancer's. Eldreda's leave them outwards. */
    earlier(DRACAENE, ARMS, frames(2652, 2682), 3, at(frame(2667)));
    /* done: change     2862-2898  Dracaene   right-arm  earlier 4 at 2880 */
    place(ELDREDA, LEFT_ARM, frames(2644, 2666), to(OWN_LEFT, 0.07), ease(10, 12));
    place(ELDREDA, RIGHT_ARM, frames(2644, 2666), to(OWN_RIGHT, 0.07), ease(10, 12));
    turn(DRACAENE, CHEST, frames(2616, 2676), about(UP, -8), ease(20, 14));
    /* done: change     2866-2900  Dracaene   chest      turn -14 up comes 12 goes 14 */
    /* done: change     2936-2972  Dracaene   chest      turn -14 up comes 12 goes 14 */
    place(DRACAENE, RIGHT_LEG, frames(2612, 2632), to(RIGHT, 0.075, DOWN, 0.029, BACK, 0.019), ease(12, 8));
    place(DRACAENE, RIGHT_LEG, frames(2624, 2640), to(RIGHT, 0.124, DOWN, 0.005, FRONT, 0.002), ease(8, 8));
    place(DRACAENE, RIGHT_LEG, frames(2632, 2652), to(RIGHT, 0.116, DOWN, 0.028, BACK, 0.017), ease(8, 12));
    place(ELDREDA, RIGHT_LEG, frames(2608, 2630), to(RIGHT, 0.031, UP, 0.029, FRONT, 0.117), ease(12, 10));
    place(ELDREDA, RIGHT_LEG, frames(2620, 2642), to(RIGHT, 0.05, DOWN, 0.016, FRONT, 0.116), ease(10, 12));
    place(ELDREDA, RIGHT_LEG, frames(2630, 2654), to(LEFT, 0.021, DOWN, 0.004, FRONT, 0.014), ease(12, 12));
    fingers(LINDVERNE, HANDS, frames(2608, 2640), POINT2, ease(12, 18));
    fingers(ELDREDA, HANDS, frames(2636, 2668), POINT2, ease(12, 18));
    turn(ELDREDA, RIGHT_ARM, frames(2864, 2884), about(LEFT, 20), ease(12, 8));
    turn(ELDREDA, RIGHT_ARM, frames(2864, 2884), about(UP, -22), ease(12, 8));
    turn(ELDREDA, RIGHT_ARM, frames(2864, 2884), about(FRONT, -14), ease(12, 8));
    /* done: change     2876-2896  Eldreda    right-arm  turn 7 left comes 8 goes 12 */
    /* done: change     2876-2896  Eldreda    right-arm  turn -6 up comes 8 goes 12 */
    /* done: change     2876-2896  Eldreda    right-arm  turn 3 front comes 8 goes 12 */
    /* done: change     2936-2954  Eldreda    right-arm  turn -3 left comes 12 goes 6 */
    /* done: change     2936-2954  Eldreda    right-arm  turn -1 front comes 12 goes 6 */
    /* done: change     2948-2960  Eldreda    right-arm  turn 16 left comes 6 goes 6 */
    /* done: change     2948-2960  Eldreda    right-arm  turn -2 up comes 6 goes 6 */
    /* done: change     2948-2960  Eldreda    right-arm  turn -2 front comes 6 goes 6 */
    /* done: change     2954-2972  Eldreda    right-arm  turn 10 left comes 6 goes 12 */
    /* done: change     2954-2972  Eldreda    right-arm  turn -6 up comes 6 goes 12 */
    /* done: change     2960-2984  Eldreda    right-arm  turn 8 left comes 12 goes 12 */
    /* done: change     2960-2984  Eldreda    right-arm  turn -4 up comes 12 goes 12 */
    /* done: change     2960-2984  Eldreda    right-arm  turn -2 front comes 12 goes 12 */
    /* done: change     2972-3008  Eldreda    right-arm  turn 3 left comes 12 goes 24 */
    /* done: change     2972-3008  Eldreda    right-arm  turn -1 front comes 12 goes 24 */
    turn(LINDVERNE, RIGHT_ARM, frames(2864, 2884), about(LEFT, 10), ease(12, 8));
    turn(LINDVERNE, RIGHT_ARM, frames(2864, 2884), about(UP, -1), ease(12, 8));
    turn(LINDVERNE, RIGHT_ARM, frames(2864, 2884), about(FRONT, 1), ease(12, 8));
    /* done: change     2876-2896  Lindverne  right-arm  turn 10 left comes 8 goes 12 */
    /* done: change     2876-2896  Lindverne  right-arm  turn -5 up comes 8 goes 12 */
    /* done: change     2876-2896  Lindverne  right-arm  turn 2 front comes 8 goes 12 */
    /* done: change     2936-2954  Lindverne  right-arm  place right 0.033 down 0.081 front 0.078 comes 12 goes 6 */
    /* done: change     2948-2966  Lindverne  right-arm  place right 0.005 down 0.060 front 0.021 comes 6 goes 12 */
    place(LINDVERNE, RIGHT_ARM, frames(2780, 2800), to(LEFT, 0.002, UP, 0.002, BACK, 0.002), ease(12, 8));
    place(LINDVERNE, RIGHT_ARM, frames(2792, 2808), to(RIGHT, 0.007, DOWN, 0.014, FRONT, 0.019), ease(8, 8));
    place(LINDVERNE, RIGHT_ARM, frames(2800, 2816), to(RIGHT, 0.002, DOWN, 0.021, FRONT, 0.029), ease(8, 8));
    place(LINDVERNE, RIGHT_ARM, frames(2808, 2822), to(LEFT, 0.009, DOWN, 0.02, FRONT, 0.03), ease(8, 6));
    place(LINDVERNE, RIGHT_ARM, frames(2816, 2834), to(LEFT, 0.007, DOWN, 0.018, FRONT, 0.012), ease(6, 12));
    turn(DRACAENE, RIGHT_ARM, frames(2864, 2884), about(LEFT, 13), ease(12, 8));
    turn(DRACAENE, RIGHT_ARM, frames(2864, 2884), about(UP, 9), ease(12, 8));
    turn(DRACAENE, RIGHT_ARM, frames(2864, 2884), about(FRONT, 3), ease(12, 8));
    /* done: change     2876-2896  Dracaene   right-arm  turn 13 left comes 8 goes 12 */
    /* done: change     2876-2896  Dracaene   right-arm  turn 9 up comes 8 goes 12 */
    /* done: change     2876-2896  Dracaene   right-arm  turn -5 front comes 8 goes 12 */
    /* done: change     2936-2954  Dracaene   right-arm  place down 0.064 front 0.050 comes 12 goes 6 */
    /* done: change     2948-2959  Dracaene   right-arm  place left 0.071 down 0.042 front 0.022 comes 6 goes 5 */
    /* done: change     2954-2971  Dracaene   right-arm  place left 0.086 up 0.010 front 0.028 comes 5 goes 12 */
    place(DRACAENE, LEFT_ARM, frames(2792, 2808), to(LEFT, 0.001, DOWN, 0.007, BACK, 0.005), ease(8, 8));
    place(DRACAENE, LEFT_ARM, frames(2800, 2816), to(DOWN, 0.006, BACK, 0.005), ease(8, 8));
    place(DRACAENE, LEFT_ARM, frames(2808, 2824), to(RIGHT, 0.007, DOWN, 0.014, BACK, 0.007), ease(8, 8));
    place(DRACAENE, RIGHT_ARM, frames(2772, 2792), to(RIGHT, 0.004, DOWN, 0.008, FRONT, 0.004), ease(12, 8));
    place(DRACAENE, RIGHT_ARM, frames(2784, 2800), to(RIGHT, 0.004, DOWN, 0.026, FRONT, 0.018), ease(8, 8));
    place(DRACAENE, RIGHT_ARM, frames(2792, 2808), to(LEFT, 0.025, DOWN, 0.049, FRONT, 0.026), ease(8, 8));
    place(DRACAENE, RIGHT_ARM, frames(2800, 2816), to(LEFT, 0.02, DOWN, 0.028, FRONT, 0.005), ease(8, 8));
    place(DRACAENE, RIGHT_ARM, frames(2808, 2824), to(LEFT, 0.013, DOWN, 0.016, BACK, 0.001), ease(8, 8));
    place(DRACAENE, RIGHT_ARM, frames(2824, 2844), to(LEFT, 0.006, DOWN, 0.02, BACK, 0.011), ease(8, 12));
    look(DRACAENE, HEAD, frames(2554, 2690), AUDIENCE, face_beside(UP, 4, RIGHT, 11), ease(12, 14));
    turn(DRACAENE, HEAD, frames(2556, 2596), about(UP, -9), ease(9, 16));
    /* The tips of the index fingers lie on the cheeks beside the mouth and stay there while the head moves, until each dancer takes hers away. Measured at the skin. */
    /* The left hand rests on the waist, a little behind the side: the palm lies on her as far as her dress lets it, and goes along with her hips. */
    place(ELDREDA, LEFT_ARM, frames(2844, 2872), to(LEFT, 0.007, FRONT, 0.078), ease(16, 12));
    place(ELDREDA, LEFT_ARM, frames(2860, 2884), to(RIGHT, 0.006, DOWN, 0.034, FRONT, 0.01), ease(12, 12));
    /* done: change     2872-2896  Eldreda    left-arm   place right 0.003 up 0.009 front 0.048 comes 12 goes 12 */
    /* done: change     2884-2908  Eldreda    left-arm   place left 0.009 up 0.028 front 0.067 comes 12 goes 12 */
    /* done: change     2896-2920  Eldreda    left-arm   place right 0.016 down 0.006 front 0.038 comes 12 goes 12 */
    /* done: change     2908-2932  Eldreda    left-arm   place right 0.021 down 0.047 front 0.013 comes 12 goes 12 */
    /* done: change     2920-2944  Eldreda    left-arm   place left 0.008 down 0.057 front 0.022 comes 12 goes 12 */
    /* done: change     2932-2954  Eldreda    left-arm   place left 0.050 down 0.045 back 0.039 comes 12 goes 10 */
    /* done: change     2944-2974  Eldreda    left-arm   place left 0.091 down 0.021 back 0.037 comes 10 goes 20 */
    /* done: change     2944-3034  Eldreda    left-arm   place left 0.03 up 0.01 back 0.02 comes 14 goes 12 */
    place(LINDVERNE, LEFT_ARM, frames(2844, 2872), to(RIGHT, 0.028, UP, 0.049, FRONT, 0.05), ease(16, 12));
    place(LINDVERNE, LEFT_ARM, frames(2860, 2884), to(RIGHT, 0.025, UP, 0.071, FRONT, 0.061), ease(12, 12));
    /* done: change     2872-2896  Lindverne  left-arm   place right 0.010 up 0.078 front 0.054 comes 12 goes 12 */
    /* done: change     2884-2908  Lindverne  left-arm   place right 0.012 up 0.062 front 0.054 comes 12 goes 12 */
    /* done: change     2896-2920  Lindverne  left-arm   place right 0.034 up 0.062 front 0.032 comes 12 goes 12 */
    /* done: change     2908-2932  Lindverne  left-arm   place right 0.034 up 0.034 front 0.019 comes 12 goes 12 */
    /* done: change     2920-2944  Lindverne  left-arm   place right 0.021 up 0.003 front 0.002 comes 12 goes 12 */
    /* done: change     2932-2954  Lindverne  left-arm   place left 0.006 up 0.004 back 0.041 comes 12 goes 10 */
    /* done: change     2944-2974  Lindverne  left-arm   place left 0.024 up 0.025 back 0.045 comes 10 goes 20 */
    place(DRACAENE, LEFT_ARM, frames(2842, 2872), to(LEFT, 0.118, DOWN, 0.006, BACK, 0.04), ease(15, 15));
    place(DRACAENE, LEFT_ARM, frames(2857, 2884), to(LEFT, 0.107, UP, 0.003, BACK, 0.035), ease(15, 12));
    /* done: change     2872-2896  Dracaene   left-arm   place left 0.106 up 0.038 back 0.025 comes 12 goes 12 */
    /* done: change     2884-2908  Dracaene   left-arm   place left 0.092 up 0.041 back 0.036 comes 12 goes 12 */
    /* done: change     2896-2920  Dracaene   left-arm   place left 0.051 up 0.017 back 0.052 comes 12 goes 12 */
    /* done: change     2908-2932  Dracaene   left-arm   place left 0.053 down 0.006 back 0.068 comes 12 goes 12 */
    /* done: change     2920-2944  Dracaene   left-arm   place left 0.084 back 0.044 comes 12 goes 12 */
    /* done: change     2932-2960  Dracaene   left-arm   place left 0.111 up 0.014 back 0.015 comes 12 goes 16 */
    /* The owner on 1 January 2027, of 2816 to 2837: "her left elbow turned a bit. It should be stretched stable like her right arm before she is ready to get settled for the big upcoming chorus." A line that drew the hand 9 cm */
    /* towards her, 2814 to 2847, folded the elbow from 166 to 149 degrees and let it open again; that line is gone, and two short ones that worked against it. Now the arm goes round with her as one piece, a little out from the skirt, and the elbow stays at 163 to 167. */
    /* From 2838 on the table is the arm as it was: there it folds and goes to the waist. */
    through(DRACAENE, LEFT_ARM, frames(2812, 2846), table("23_left_elbow_in_build_1/tables/Dracaene-left.txt"), ease(2, 2));
    /* The owner wants the same of Lindverne's left arm. No line here folded it: her own dancer's left arm is hidden from 2823 to 2844, and there the body estimate guessed a bend, to 145 degrees at 2830. Before and after, it is seen */
    /* stretched and low. Now it goes round with her as one piece, a little out from the skirt, the elbow at 165 and more, and from 2844 on the table is the arm as it was. */
    through(LINDVERNE, LEFT_ARM, frames(2815, 2846), table("23_left_elbow_in_build_1/tables/Lindverne-left.txt"), ease(2, 2));
    /* As her head goes over to the side Dracaene's right wrist gives, and the tip stays on the cheek. */
    turn(DRACAENE, RIGHT_HAND, frames(2655, 2676), about(PALM, 18), ease(9, 10));
    /* The wrist is bent back over the waist: palm to the body, fingers down. Dracaene's hand goes on behind her back, as far as is seen, the back of it to her. */
    /* done: change     2844-2986  Lindverne  left-hand  palm own-right+own-right+own-right+down fingers down comes 16 goes 30 */
    /* done: change     2842-2986  Dracaene   left-hand  palm own-right+own-back fingers down+down+own-back comes 15 goes 30 */
    /* Eldreda's right foot goes low over the floor in the step across. */
    place(ELDREDA, RIGHT_LEG, frames(2768, 2788), to(DOWN, 0.035), ease(8, 8));
    /* Lindverne's left hand hung beside the waist from 2866 to 2925, 16 to 21 degrees further towards the little finger than a wrist goes: that palm, fingers down, over a skirt that keeps the hand away from her. */
    /* Now the fist that Chorus 1 puts on the side of her waist comes there with the arm's own way in, finger after finger, and rests until Chorus 1 has it. Her locks at that arm (Ctr_Wis_BL_Hair_*) were swung anew for it, 2832 to 2960. */
    /* For that swing alone her round arms were as thick as the drawn sleeve and cuff with half a lock: upper arm 0.055 to 0.065, forearm 0.065, hand 0.06, fingers 0.045; and BL_Hair_10 and 11 might turn 52 degrees and not 20, or they could not get out of the arm's way. They go on like that into Chorus 1 (7_chorus_1_once_more.c). */
    /* done: change     2848-2952  Lindverne  left-arm   through 20_chorus_1/tables/waist-early-Lindverne.txt comes 4 goes 4 */
    /* done: change     2846-2960  Lindverne  left-hand  fingers little 91 60 spread 0 comes 18 goes 8 */
    /* done: change     2848-2960  Lindverne  left-hand  fingers ring 85 59 comes 18 goes 8 */
    /* done: change     2850-2960  Lindverne  left-hand  fingers middle 69 87 comes 18 goes 8 */
    /* done: change     2852-2960  Lindverne  left-hand  fingers index 41 110 60 comes 18 goes 8 */
    /* done: change     2854-2960  Lindverne  left-hand  fingers thumb 20 44 34 40 comes 18 goes 8 */
    /* The owner on 1 January 2027: "make all three do the fist on the waist". Eldreda and Dracaene had open hands there until Chorus 1. Each one's fist is her own of Chorus 1, as it is fitted to her body and clothes; */
    /* it closes, finger after finger, as her hand arrives: Eldreda's rests from 2868, as Lindverne's does, and Dracaene's, who is at the waist sooner, from 2864. Eldreda's left back lock (Ctr_L_Hair_D_*) and */
    /* Dracaene's left wristband were swung anew for it, hers from 2845 and the lock from 2825, as from 2845 it came to lie over the raised elbow and was drawn out like a sheet; both to 2960. */
    /* After the spin only that left lock was swung anew, 2495 to 2620, so that it falls behind her shoulder. With all of her long hair it rolled up behind the right forearm. */
    /* done: change     2848-2952  Eldreda    left-arm   through 20_chorus_1/tables/waist-early-Eldreda.txt comes 4 goes 4 */
    /* done: change     2846-2960  Eldreda    left-hand  fingers little 91 60 spread 0 comes 18 goes 8 */
    /* done: change     2848-2960  Eldreda    left-hand  fingers ring 85 59 comes 18 goes 8 */
    /* done: change     2850-2960  Eldreda    left-hand  fingers middle 69 87 comes 18 goes 8 */
    /* done: change     2852-2960  Eldreda    left-hand  fingers index 41 110 60 comes 18 goes 8 */
    /* done: change     2854-2960  Eldreda    left-hand  fingers thumb 20 44 34 40 comes 18 goes 8 */
    /* done: change     2844-2952  Dracaene   left-arm   through 20_chorus_1/tables/waist-early-Dracaene.txt comes 4 goes 4 */
    /* done: change     2842-2960  Dracaene   left-hand  fingers little 91 60 spread 0 comes 18 goes 8 */
    /* done: change     2844-2960  Dracaene   left-hand  fingers ring 85 59 comes 18 goes 8 */
    /* done: change     2846-2960  Dracaene   left-hand  fingers middle 69 87 comes 18 goes 8 */
    /* done: change     2848-2960  Dracaene   left-hand  fingers index 41 110 60 comes 18 goes 8 */
    /* done: change     2850-2960  Dracaene   left-hand  fingers thumb 20 44 34 40 comes 18 goes 8 */
    /* ---- end of bars 29 to 32 ---- */
}
