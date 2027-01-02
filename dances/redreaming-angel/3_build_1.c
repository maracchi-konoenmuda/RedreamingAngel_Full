/* 3_build_1.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the dancers, moves and shapes of hands by name, names.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance, in the place where the_dance.c has wishes(build_1)
 * Test:   tests/shared/test_whole_dance.c */
#include "names.h"

WISHES(build_1)
{
    /* ---- Build 1, bars 29 to 32, frames 2592 to 2960 ---- */
    /* Legs wide, but no wider than the dancers': on so wide a base they stood low. */
    done(place  (ELDREDA,   LEFT_LEG,   frames(2846, 2954), to(LEFT, 0.05), ease(14, 12)));
    done(place  (ELDREDA,   HIPS,       frames(2850, 2954), to(LEFT, 0.05), ease(18, 14)));
         place  (LINDVERNE, LEFT_LEG,   frames(2808, 2848), to(RIGHT, 0.12), ease(10, 14));
    done(place  (LINDVERNE, LEFT_LEG,   frames(2844, 2956), to(LEFT, 0.1), ease(16, 14)));
    done(place  (LINDVERNE, HIPS,       frames(2848, 2956), to(LEFT, 0.02), ease(20, 16)));
    /* The hips stand as high over the leg that carries her as the dancer's: as read all knees were bent by some 20 degrees more. */
         place  (ELDREDA,   HIPS,       frames(2592, 2766), to(UP, 0.03), ease(20, 14));
         place  (ELDREDA,   HIPS,       frames(2624, 2662), to(UP, 0.045), ease(16, 16));
    done(place  (ELDREDA,   HIPS,       frames(2868, 2932), to(UP, 0.04), ease(16, 14)));
         place  (LINDVERNE, HIPS,       frames(2600, 2642), to(UP, 0.06), ease(16, 18));
         place  (LINDVERNE, HIPS,       frames(2638, 2764), to(UP, 0.04), ease(16, 12));
         place  (LINDVERNE, HIPS,       frames(2650, 2722), to(UP, 0.02), ease(14, 14));
         place  (LINDVERNE, HIPS,       frames(2776, 2840), to(UP, 0.01), ease(14, 14));
    done(place  (LINDVERNE, HIPS,       frames(2844, 2932), to(UP, 0.045), ease(18, 14)));
         place  (DRACAENE,  HIPS,       frames(2628, 2672), to(UP, 0.03), ease(18, 14));
         place  (DRACAENE,  HIPS,       frames(2680, 2752), to(UP, 0.02), ease(14, 14));
    /* She sinks into bent knees and turns out of that, on the left foot, which stays on the floor. */
         place  (DRACAENE,  HIPS,       frames(2732, 2784), to(DOWN, 0.05), ease(18, 16));
         place  (DRACAENE,  LEFT_LEG,   frames(2753, 2782), to(DOWN, 0.035), ease(9, 6));
    /* Crossing, Dracaene keeps a hand more room from Lindverne, and Eldreda passes a hand further in front. */
         place  (DRACAENE,  BODY,       frames(2756, 2810), to(RIGHT, 0.17), ease(18, 20));
         place  (ELDREDA,   HIPS,       frames(2784, 2828), to(FRONT, 0.075), ease(14, 14));
         place  (DRACAENE,  HIPS,       frames(2780, 2812), to(UP, 0.07), ease(16, 14));
    done(place  (DRACAENE,  HIPS,       frames(2866, 2932), to(UP, 0.03), ease(16, 14)));
         place  (DRACAENE,  HIPS,       frames(2834, 2864), to(UP, 0.012), ease(10, 10));
    /* At 2928 all three sank into a deep squat, hand and head with them, where the dancers stand still; what they do is to gather for the hop, at 2937. */
    done(place  (ELDREDA,   HIPS,       frames(2915, 2936), to(UP, 0.08), ease(12, 9)));
    done(place  (LINDVERNE, HIPS,       frames(2915, 2936), to(UP, 0.08), ease(12, 9)));
    done(place  (DRACAENE,  HIPS,       frames(2915, 2936), to(UP, 0.06), ease(12, 9)));
    /* The free leg is swung through the air, as high as the dancers', and not set down on the way. */
         place  (ELDREDA,   RIGHT_LEG,  frames(2592, 2656), to(UP, 0.09), ease(12, 10));
         place  (ELDREDA,   LEFT_LEG,   frames(2782, 2802), to(UP, 0.08), ease(10, 10));
         place  (ELDREDA,   RIGHT_LEG,  frames(2607, 2630), to(UP, 0.02), ease(11, 10));
         place  (ELDREDA,   LEFT_LEG,   frames(2708, 2728), to(UP, 0.02), ease(9, 8));
         place  (LINDVERNE, LEFT_LEG,   frames(2703, 2726), to(UP, 0.06), ease(9, 11));
         place  (LINDVERNE, RIGHT_LEG,  frames(2744, 2760), to(UP, 0.025), ease(8, 8));
         place  (LINDVERNE, LEFT_LEG,   frames(2847, 2871), to(UP, 0.12, RIGHT, 0.03), ease(10, 13));
         place  (DRACAENE,  RIGHT_LEG,  frames(2640, 2660), to(UP, 0.05), ease(9, 9));
         place  (DRACAENE,  RIGHT_LEG,  frames(2784, 2812), to(DOWN, 0.1), ease(12, 12));
    /* Read, both of Dracaene's feet were in the air from 2790 to 2806, where nobody sees her: the left one lands ahead of her at 2792 and carries her until the right one is over. */
         place  (DRACAENE,  LEFT_LEG,   frames(2780, 2816), to(RIGHT, 0.18, DOWN, 0.073), ease(11, 8));
         planted(DRACAENE,  LEFT_LEG,   frames(2788, 2812), frame(2793), ease(4, 5));
         place  (DRACAENE,  LEFT_LEG,   frames(2791, 2812), to(DOWN, 0.12), ease(9, 8));
         place  (LINDVERNE, RIGHT_LEG,  frames(2620, 2644), to(UP, 0.05), ease(10, 10));
         place  (DRACAENE,  RIGHT_LEG,  frames(2592, 2660), to(UP, 0.1), ease(24, 12));
         place  (DRACAENE,  RIGHT_LEG,  frames(2630, 2662), to(UP, 0.06), ease(14, 14));
    /* Lindverne lands with her weight still over the right leg, and only then comes to the middle. */
    done(place  (LINDVERNE, HIPS,       frames(2846, 2902), to(LEFT, 0.09), ease(14, 26)));
    /* While the arm is up the knees are straight, as the dancers'. */
    done(place  (ALL,       HIPS,       frames(2872, 2926), to(UP, 0.014), ease(14, 14)));
    /* The deep accent of the landing: Dracaene bends from the hips with the seat back, and only then the arm goes up. */
         place  (DRACAENE,  HIPS,       frames(2854, 2884), to(BACK, 0.06), ease(12, 14));
    done(place  (DRACAENE,  LEFT_LEG,   frames(2850, 2950), to(RIGHT, 0.05), ease(10, 12)));
    done(place  (DRACAENE,  HIPS,       frames(2850, 2950), to(RIGHT, 0.02), ease(12, 12)));
    /* The hop leaves the floor: both feet are in the air at 2950. */
    done(place  (ELDREDA,   BODY,       frames(2944, 2959), to(UP, 0.03), ease(7, 8)));
    done(place  (DRACAENE,  BODY,       frames(2945, 2960), to(UP, 0.03), ease(7, 8)));
    done(place  (LINDVERNE, BODY,       frames(2943, 2960), to(UP, 0.025), ease(8, 8)));
         turn   (DRACAENE,  CHEST,      frames(2852, 2884), about(LEFT, 15), ease(12, 14));
    /* Eldreda winds up for the throw with her whole body: she bows over the low hand, and comes up as the arm is flung out. */
         turn   (ELDREDA,   CHEST,      frames(2850, 2882), about(LEFT, 16), ease(11, 14));
         place  (ELDREDA,   HIPS,       frames(2850, 2882), to(BACK, 0.04), ease(11, 14));
    /* The bow to the side of the last strut comes from the hips, with the seat back. */
         place  (DRACAENE,  HIPS,       frames(2706, 2754), to(BACK, 0.05, RIGHT, 0.02), ease(14, 14));
         turn   (DRACAENE,  CHEST,      frames(2706, 2754), about(LEFT, 8), ease(14, 14));
         turn   (DRACAENE,  CHEST,      frames(2706, 2754), about(FRONT, -5), ease(14, 14));
         place  (ELDREDA,   HIPS,       frames(2704, 2760), to(BACK, 0.06, RIGHT, 0.03), ease(20, 18));
         turn   (ELDREDA,   CHEST,      frames(2708, 2764), about(LEFT, 18), ease(16, 16));
         turn   (ELDREDA,   CHEST,      frames(2708, 2764), about(FRONT, -7), ease(16, 16));
         place  (ELDREDA,   RIGHT_ARM,  frames(2710, 2762), to(DOWN, 0.08, RIGHT, 0.02), ease(16, 16));
         place  (LINDVERNE, HIPS,       frames(2706, 2754), to(BACK, 0.04), ease(14, 14));
         turn   (LINDVERNE, CHEST,      frames(2706, 2754), about(LEFT, 6), ease(14, 14));
    /* Eldreda passes in front of the others, a good step nearer to the audience, as her dancer does. */
         place  (ELDREDA,   BODY,       frames(2740, 2864), to(FRONT, 0.17), ease(50, 38));
    /* The foot that stands leaves the floor for the landing no sooner than the dancer's. */
         place  (DRACAENE,  RIGHT_LEG,  frames(2842, 2857), to(DOWN, 0.03), ease(5, 8));
    /* One give of the standing knee as she lands, and then it is quiet. */
    done(place  (DRACAENE,  HIPS,       frames(2947, 2961), to(DOWN, 0.014), ease(7, 7)));
    /* Lindverne's left foot does not step in before the hop: the stance stays wide, and from there she pushes off. */
    done(place  (LINDVERNE, LEFT_LEG,   frames(2925, 2955), to(RIGHT, 0.07), ease(9, 11)));
    /* After the hop the thigh is all but level and the foot is tucked up to the other knee, until the next beat. */
    /* Her right foot leaves the floor for the hop as soon as the dancer's. */
    done(earlier(LINDVERNE, RIGHT_LEG,  frames(2928, 2959), 3, at(frame(2945))));
    /* Dracaene steps, hops and lands on a longer leg: fewer and smaller bends. */
         place  (DRACAENE,  HIPS,       frames(2834, 2880), to(UP, 0.012), ease(10, 12));
    done(place  (LINDVERNE, HIPS,       frames(2947, 2956), to(UP, 0.02), ease(5, 4)));
    done(place  (LINDVERNE, HIPS,       frames(2953, 2962), to(DOWN, 0.017), ease(4, 5)));
    /* Before the hop Eldreda and Dracaene stand tall, sink into open knees, lowest at 2936, and jump out of it. */
    done(place  (ELDREDA,   HIPS,       frames(2912, 2933), to(UP, 0.03), ease(12, 7)));
    done(place  (ELDREDA,   HIPS,       frames(2928, 2946), to(DOWN, 0.045), ease(9, 9)));
    done(place  (DRACAENE,  HIPS,       frames(2912, 2933), to(UP, 0.025), ease(12, 7)));
    done(place  (DRACAENE,  HIPS,       frames(2928, 2948), to(DOWN, 0.04), ease(9, 10)));
    done(place  (DRACAENE,  LEFT_LEG,   frames(2938, 2949), to(DOWN, 0.022), ease(5, 5)));
    /* With the leg out to the side Dracaene leans over the other one, hands at the cheeks: read, half as far as the dancer. */
         turn   (DRACAENE,  CHEST,      frames(2634, 2674), about(FRONT, 15), ease(16, 14));
    /* As they strut they lean, and the raised chin stays over there with the chest; read, all three leaned 5 degrees less than the dancers. */
         turn   (ELDREDA,   CHEST,      frames(2674, 2846), about(FRONT, -8), ease(16, 20));
         turn   (LINDVERNE, CHEST,      frames(2644, 2780), about(FRONT, -7), ease(16, 16));
         turn   (DRACAENE,  CHEST,      frames(2686, 2766), about(FRONT, -6), ease(14, 14));
    /* Flat hands pressed down beside the hips: the one behind a little out from the body, so that it is seen. */
         place  (ELDREDA,   RIGHT_ARM,  frames(2674, 2846), to(LEFT, 0.12), ease(16, 20));
    /* Her right hand, hidden behind her in the video, was read up at the shoulder and looked out behind the ear: it presses down behind the hip like the other. */
         place  (DRACAENE,  RIGHT_ARM,  frames(2706, 2754), to(DOWN, 0.22, FRONT, 0.1), ease(16, 12));
         steady (DRACAENE,  RIGHT_ARM,  frames(2704, 2756), within(0.05, 4), ease(12, 10));
    /* Behind the others Dracaene's left arm is the mirror image of her right one, as she walks and turns: low, out to her side, the palm pressing down. Read, it flew up behind her. */
         place  (DRACAENE,  LEFT_ARM,   frames(2764, 2788), to(OWN_LEFT, 0.005, DOWN, 0.047, OWN_FRONT, 0.053), ease(12, 12));
         place  (DRACAENE,  LEFT_ARM,   frames(2774, 2802), to(OWN_LEFT, 0.047, DOWN, 0.117, OWN_FRONT, 0.069), ease(14, 13));
         place  (DRACAENE,  LEFT_ARM,   frames(2786, 2814), to(OWN_LEFT, 0.107, DOWN, 0.183, OWN_FRONT, 0.13), ease(14, 13));
         place  (DRACAENE,  LEFT_ARM,   frames(2799, 2829), to(OWN_RIGHT, 0.041, DOWN, 0.187, OWN_FRONT, 0.209), ease(15, 14));
    /* Both clear of the skirt, or the left one alone is moved off it when the dance is made. */
         place  (DRACAENE,  LEFT_ARM,   frames(2762, 2844), to(OWN_LEFT, 0.03, UP, 0.03), ease(14, 14));
         place  (DRACAENE,  RIGHT_ARM,  frames(2764, 2788), to(OWN_RIGHT, 0.016, UP, 0.038, OWN_FRONT, 0.029), ease(12, 12));
         place  (DRACAENE,  RIGHT_ARM,  frames(2774, 2802), to(OWN_RIGHT, 0.029, UP, 0.039, OWN_FRONT, 0.006), ease(14, 13));
         place  (DRACAENE,  RIGHT_ARM,  frames(2786, 2814), to(OWN_RIGHT, 0.02, UP, 0.095, OWN_BACK, 0.028), ease(14, 13));
         place  (DRACAENE,  RIGHT_ARM,  frames(2799, 2829), to(OWN_RIGHT, 0.051, UP, 0.072, OWN_BACK, 0.037), ease(15, 14));
         place  (DRACAENE,  RIGHT_ARM,  frames(2814, 2847), to(OWN_RIGHT, 0.043, UP, 0.04, OWN_BACK, 0.005), ease(15, 16));
    /* From the last strut on, and as she walks across, her left arm keeps clear of her side. */
         place  (ELDREDA,   LEFT_ARM,   frames(2738, 2844), to(DOWN, 0.02, RIGHT, 0.035, FRONT, 0.03), ease(13, 16));
         place  (DRACAENE,  LEFT_ARM,   frames(2736, 2760), to(DOWN, 0.09), ease(10, 12));
         turn   (ELDREDA,   LEFT_ARM,   frames(2824, 2858), about(FRONT, -6), ease(14, 14));
    /* The arm that points swings up at full length, past the cheek and not across the face; the shoulder goes up with it. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(2866, 2908), to(UP, 0.09, OWN_RIGHT, 0.07), ease(18, 14)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2867, 2908), to(UP, 0.12, OWN_RIGHT, 0.08), ease(18, 14)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(2866, 2908), to(UP, 0.09, OWN_RIGHT, 0.05), ease(18, 14)));
    /* Dracaene winds up for it: with the elbow low at her side the hand comes up before the chest, thumb up. */
         turn   (DRACAENE,  RIGHT_ARM,  frames(2839, 2859), about(FRONT, -20), ease(9, 11));
         place  (DRACAENE,  RIGHT_ARM,  frames(2839, 2860), to(UP, 0.12, FRONT, 0.1, RIGHT, 0.08), ease(10, 11));
    /* Around that the hand stays before her and near, in the walk and as it swings down. */
         place  (DRACAENE,  RIGHT_ARM,  frames(2824, 2846), to(RIGHT, 0.06), ease(9, 9));
         place  (DRACAENE,  RIGHT_ARM,  frames(2850, 2880), to(RIGHT, 0.09, FRONT, 0.05), ease(10, 12));
    /* The whole right side is stretched for it, from the hip to the shoulder. */
    done(counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(2864, 2914), sway(LEAN, -8), ease(20, 22)));
    /* Lindverne is read leaning too far already: she is stretched as the others, but over her feet, as her dancer. */
    done(turn   (LINDVERNE, CHEST,      frames(2872, 2926), about(FRONT, 12), ease(20, 22)));
    done(counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(2866, 2912), sway(LEAN, -6), ease(20, 22)));
    done(counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(2864, 2914), sway(LEAN, -7), ease(20, 22)));
    /* The elbow of the hand on the hip hangs, and does not push the shoulder. */
    done(turn   (ELDREDA,   LEFT_ARM,   frames(2864, 2912), about(FRONT, 10), ease(18, 18)));
    /* Lindverne's hand, hidden behind her, was read open before her belly: it lies at the back of the waist as Eldreda's does, and stays there through the turn. */
    done(turn   (LINDVERNE, LEFT_ARM,   frames(2850, 2912), about(FRONT, 12), ease(16, 18)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2850, 2912), to(UP, 0.04, RIGHT, 0.02), ease(16, 18)));
    /* Bent over the head: the elbow far out to the side, the forearm across and the hand over the crown; read, the elbow stood before the ear. From there the arm goes straight up once more before the hop. */
    done(turn   (ALL,       RIGHT_ARM,  frames(2894, 2948), about(FRONT, -21), ease(14, 14)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(2894, 2948), to(RIGHT, 0.12, UP, 0.03), ease(14, 14)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2894, 2948), to(RIGHT, 0.12, UP, 0.07), ease(14, 14)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(2894, 2944), to(RIGHT, 0.1, UP, 0.03), ease(14, 14)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(2930, 2959), to(UP, 0.12, OWN_RIGHT, 0.04), ease(14, 14)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2930, 2959), to(UP, 0.12, OWN_RIGHT, 0.1), ease(14, 14)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(2935, 2959), to(UP, 0.1, OWN_RIGHT, 0.09), ease(10, 14)));
    /* Eldreda's arm swings up in a wide bow, out to her side and clear of the body. */
         place  (ELDREDA,   RIGHT_ARM,  frames(2866, 2892), to(LEFT, 0.08), ease(10, 12));
         turn   (ELDREDA,   RIGHT_ARM,  frames(2862, 2892), about(UP, 20), ease(12, 13));
    /* Lindverne's hands leave the cheeks for the shoulders, wide open, and sink slowly from there. */
         place  (LINDVERNE, LEFT_ARM,   frames(2614, 2652), to(RIGHT, 0.07, UP, 0.06), ease(13, 20));
         place  (LINDVERNE, RIGHT_ARM,  frames(2614, 2652), to(LEFT, 0.07, UP, 0.06), ease(13, 20));
    /* With her back to us her arms stand off as wings. */
         place  (LINDVERNE, LEFT_ARM,   frames(2776, 2832), to(OWN_LEFT, 0.05, UP, 0.05), ease(16, 18));
         place  (LINDVERNE, RIGHT_ARM,  frames(2776, 2832), to(OWN_RIGHT, 0.05, UP, 0.05), ease(16, 18));
    /* After the first beat over the head the elbow was read swinging to the front: it stays out to the side until the arm goes up. */
    done(turn   (ALL,       RIGHT_ARM,  frames(2900, 2950), about(UP, 34), ease(14, 14)));
    done(place  (ALL,       RIGHT_ARM,  frames(2900, 2950), to(RIGHT, 0.08, UP, 0.02), ease(14, 14)));
    /* On the head the hand rests, it does not bob. */
    done(steady (ALL,       RIGHT_ARM,  frames(2900, 2940), within(0.05, 7), ease(8, 8)));
    /* In the bow the arm behind her stays long. */
         place  (DRACAENE,  RIGHT_ARM,  frames(2722, 2750), to(DOWN, 0.07, BACK, 0.05, LEFT, 0.03), ease(12, 12));
    /* With her last dip the arm stays folded, and shoots up out of it together with the hop. */
    done(later  (ALL,       RIGHT_ARM,  frames(2918, 2966), 5, at(frame(2938))));
    /* She aims past her face: Lindverne's and Dracaene's hands stand before it from the landing on, as bars 33 to 36 have them from 3009 on; Eldreda's arm goes further out, clear of her horn. */
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2948, 3038), to(RIGHT, 0.16, UP, 0.115), ease(12, 12)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(2948, 3044), to(LEFT, 0.025, UP, 0.075), ease(12, 14)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(2948, 3034), to(LEFT, 0.09, UP, 0.05), ease(14, 34)));
    /* Dracaene aims from before her cheek and chin. */
    /* The sign on the crown: the thumb stands on the hair, the index finger straight up, before or beside the horns. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(2896, 2949), to(RIGHT, 0.02, UP, -0.05), ease(15, 10)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2896, 2949), to(RIGHT, -0.01, UP, -0.05), ease(15, 10)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(2896, 2949), to(RIGHT, 0.03, UP, -0.05), ease(15, 10)));
    done(place  (ALL,       RIGHT_ARM,  frames(2909, 2949), to(UP, 0.015), ease(18, 10)));
    done(place  (ALL,       RIGHT_ARM,  frames(2893, 2926), to(FRONT, 0.06), ease(13, 12)));
    /* Lindverne's pointing arm draws its way before her body, clear to see. */
         place  (LINDVERNE, RIGHT_ARM,  frames(2850, 2886), to(RIGHT, 0.05, FRONT, 0.07), ease(12, 12));
    /* The palms open beside the head on the dancers' frames, 2626 and 2670. */
         earlier(LINDVERNE, HANDS,      frames(2614, 2642), 4, at(frame(2627)));
         earlier(DRACAENE,  HANDS,      frames(2657, 2684), 5, at(frame(2669)));
    done(earlier(ELDREDA,   RIGHT_ARM,  frames(2862, 2898), 5, at(frame(2882))));
         later  (ELDREDA,   RIGHT_ARM,  frames(2856, 2888), 1, at(frame(2870)));
    /* The accent into the refrain: with the jump the arm of Lindverne and Dracaene shoots up long, highest at 2947, and only then falls before the face. */
    done(place  (dancers(LINDVERNE, DRACAENE), RIGHT_ARM, frames(2938, 2957), to(UP, 0.16), ease(9, 10)));
    /* They look at the audience, chin up in the strut; whoever turns or walks across looks where she goes, as her dancer does. */
         look   (ELDREDA,   HEAD,       frames(2592, 2688), AUDIENCE, face_beside(UP, 4), ease(16, 12));
         look   (ELDREDA,   HEAD,       frames(2676, 2744), AUDIENCE, face_beside(UP, 12, LEFT, 15), ease(12, 14));
         look   (ELDREDA,   HEAD,       frames(2726, 2774), AUDIENCE, face_beside(UP, 10, LEFT, 31), ease(14, 14));
    done(look   (ELDREDA,   HEAD,       frames(2830, 2958), AUDIENCE, face_beside(UP, 8), ease(12, 10)));
         look   (LINDVERNE, HEAD,       frames(2592, 2644), AUDIENCE, face_beside(UP, 6), ease(16, 14));
         look   (LINDVERNE, HEAD,       frames(2620, 2736), AUDIENCE, face_beside(UP, 22, LEFT, 9), ease(14, 16));
         look   (LINDVERNE, HEAD,       frames(2716, 2758), AUDIENCE, face_beside(UP, 22, LEFT, 27), ease(14, 18));
    done(look   (LINDVERNE, HEAD,       frames(2844, 2914), AUDIENCE, face_beside(UP, 22, RIGHT, 4), ease(16, 14)));
    done(look   (LINDVERNE, HEAD,       frames(2898, 2958), AUDIENCE, face_beside(UP, 5), ease(16, 10)));
         look   (DRACAENE,  HEAD,       frames(2676, 2762), AUDIENCE, face_beside(UP, 12, LEFT, 17), ease(14, 22));
    done(look   (DRACAENE,  HEAD,       frames(2806, 2958), AUDIENCE, face_beside(UP, 5), ease(12, 10)));
    /* As they turn and walk across the chin does not sink on the chest. */
         turn   (ELDREDA,   HEAD,       frames(2770, 2850), about(FRONT, 30), ease(16, 14));
         turn   (LINDVERNE, HEAD,       frames(2744, 2770), about(FRONT, 13), ease(10, 14));
    /* Dracaene's head goes down with the accent and up with the arm. */
         look   (DRACAENE,  HEAD,       frames(2852, 2880), AUDIENCE, face_beside(DOWN, 10), ease(12, 14));
    /* In the lunge to the side Dracaene's head goes over with it, the ear towards the shoulder. */
         turn   (DRACAENE,  HEAD,       frames(2636, 2672), about(FRONT, 20), ease(13, 13));
    /* Eldreda bows her head behind the opening hands, and lifts it out of it. */
         turn   (ELDREDA,   HEAD,       frames(2656, 2684), about(LEFT, 12), ease(12, 12));
    /* Chin up: Eldreda looks up along her raised arm. */
    done(look   (ELDREDA,   HEAD,       frames(2882, 2908), AUDIENCE, face_beside(UP, 30, LEFT, 8), ease(9, 9)));
    /* Over the low hand her head goes down, and the chin comes up before the arm does. */
         turn   (ELDREDA,   HEAD,       frames(2850, 2876), about(LEFT, 20), ease(10, 12));
         turn   (ELDREDA,   HEAD,       frames(2868, 2892), about(LEFT, -12), ease(8, 14));
    /* Hands. `press`: flat, pressed down, the fingers together and the thumb off; `fling`: the same as it lands, the fingers stretched back; `slack`: a hand that hangs. */
    /* At the cheeks the hand lies folded over the wrist, its palm down and to herself, and the index finger is level. */
    /* Lindverne's left forearm comes level from the side, at the height of the mouth, and not down from the temple. */
         fingers(LINDVERNE, HANDS,      frames(2618, 2862), PRESS, ease(16, 20));
         fingers(ELDREDA,   HANDS,      frames(2648, 2864), PRESS, ease(18, 20));
         fingers(DRACAENE,  HANDS,      frames(2660, 2856), PRESS, ease(14, 20));
         bend   (LINDVERNE, HANDS,      frames(2626, 2850), wrist(BACK, 62, IN, 10, THUMB, 0), ease(18, 14));
         bend   (ELDREDA,   HANDS,      frames(2656, 2850), wrist(BACK, 62, IN, 10, THUMB, 0), ease(18, 14));
         bend   (DRACAENE,  HANDS,      frames(2670, 2846), wrist(BACK, 62, IN, 10, THUMB, 0), ease(18, 12));
         palm   (LINDVERNE, LEFT_HAND,  frames(2636, 2770), looks(DOWN, DOWN, RIGHT), point(RIGHT, RIGHT, UP), ease(20, 14));
    /* As they open beside the head Eldreda's palms look at the audience; from there on they press down, the fingers out to the sides, the hand behind her too as she walks across. */
         palm   (ELDREDA,   HANDS,      frames(2646, 2670), looks(FRONT), point(UP), ease(9, 10));
         palm   (ELDREDA,   LEFT_HAND,  frames(2664, 2850), looks(DOWN, DOWN, DOWN, RIGHT), point(RIGHT, RIGHT, RIGHT, UP), ease(16, 14));
         palm   (ELDREDA,   RIGHT_HAND, frames(2664, 2762), looks(DOWN, DOWN, DOWN, LEFT), point(LEFT, LEFT, LEFT, UP), ease(16, 18));
         palm   (ELDREDA,   RIGHT_HAND, frames(2742, 2842), looks(DOWN, DOWN, DOWN, RIGHT), point(LEFT, LEFT, LEFT, DOWN), ease(18, 14));
         palm   (DRACAENE,  LEFT_HAND,  frames(2694, 2756), looks(RIGHT, RIGHT, DOWN), point(UP, UP, RIGHT), ease(14, 12));
         fingers(ELDREDA,   RIGHT_HAND, frames(2840, 2866), SLACK, ease(12, 14));
    /* The other hand does not close: it lies open on the waist over a folded wrist, the fingers down, and still does as Chorus 1 begins. */
    done(fingers(ALL,       LEFT_HAND,  frames(2836, 2992), SLACK, ease(20, 36)));
    /* Dracaene's closes loosely on its way there, as her dancer's. */
         fingers(DRACAENE,  LEFT_HAND,  frames(2828, 2862), HALF, ease(14, 14));
         palm   (DRACAENE,  LEFT_HAND,  frames(2830, 2858), looks(BACK), point(DOWN), ease(11, 12));
    done(palm   (dancers(LINDVERNE, DRACAENE), LEFT_HAND, frames(2848, 2960), looks(OWN_RIGHT, OWN_RIGHT, DOWN), point(DOWN, DOWN, OWN_RIGHT), ease(16, 14)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(2844, 3036), looks(OWN_BACK, OWN_BACK, OWN_RIGHT), point(OWN_RIGHT, DOWN), ease(16, 12)));
         palm   (DRACAENE,  LEFT_HAND,  frames(2762, 2850), looks(DOWN), point(OWN_LEFT, OWN_LEFT, OWN_FRONT), ease(14, 14));
         palm   (DRACAENE,  RIGHT_HAND, frames(2762, 2842), looks(DOWN), point(OWN_RIGHT, OWN_RIGHT, OWN_FRONT), ease(14, 10));
    /* With her back to us we see Lindverne's palms: the hands stay behind as she turns round. */
         palm   (LINDVERNE, LEFT_HAND,  frames(2756, 2788), looks(FRONT, RIGHT, DOWN), point(UP, RIGHT), ease(12, 14));
         palm   (LINDVERNE, LEFT_HAND,  frames(2628, 2654), looks(FRONT, RIGHT), point(UP, UP, RIGHT), ease(10, 12));
         palm   (LINDVERNE, RIGHT_HAND, frames(2756, 2802), looks(DOWN, DOWN, FRONT), point(RIGHT, RIGHT, UP), ease(13, 13));
         palm   (LINDVERNE, RIGHT_HAND, frames(2787, 2819), looks(FRONT, FRONT, DOWN), point(UP, UP, RIGHT), ease(12, 13));
         palm   (LINDVERNE, RIGHT_HAND, frames(2803, 2842), looks(DOWN, DOWN, FRONT), point(LEFT, LEFT, UP), ease(13, 14));
    /* The arm that points: index finger and thumb stretched, the others in the palm. Up with the palm to the front, then as an L on the head, the thumb on the hair. */
    done(fingers(LINDVERNE, RIGHT_HAND, frames(2834, 2956), POINT, ease(24, 12)));
    done(fingers(DRACAENE,  RIGHT_HAND, frames(2826, 2956), POINT, ease(23, 12)));
         palm   (DRACAENE,  RIGHT_HAND, frames(2836, 2860), looks(RIGHT, BACK), point(RIGHT, UP), ease(10, 10));
    done(fingers(ELDREDA,   RIGHT_HAND, frames(2848, 2956), POINT, ease(16, 12)));
    done(palm   (dancers(ELDREDA, LINDVERNE), RIGHT_HAND, frames(2876, 2910), looks(FRONT, FRONT, RIGHT), point(UP), ease(14, 10)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(2876, 2910), looks(FRONT, RIGHT, RIGHT), point(UP), ease(14, 10)));
    done(fingers(ALL,       RIGHT_HAND, frames(2892, 2950), HORN, ease(12, 12)));
    done(palm   (ALL,       RIGHT_HAND, frames(2894, 2944), looks(OWN_LEFT, FRONT, DOWN), point(UP, UP, RIGHT), ease(12, 12)));
    /* The hand gathers before the sign lands on the crown, and again before it shoots up with the hop: the index finger folds in and the wrist gives, each as her dancer's. */
    done(fingers(ELDREDA,   RIGHT_HAND, frames(2886, 2913), GATHER, by(0.7), ease(13, 8)));
    done(fingers(dancers(LINDVERNE, DRACAENE), RIGHT_HAND, frames(2893, 2910), GATHER, by(0.7), ease(9, 8)));
    done(turn   (ELDREDA,   RIGHT_HAND, frames(2901, 2914), about(PALM, 34), ease(6, 7)));
    done(turn   (LINDVERNE, RIGHT_HAND, frames(2893, 2909), about(PALM, 22), ease(8, 8)));
    done(turn   (DRACAENE,  RIGHT_HAND, frames(2893, 2908), about(PALM, 26), ease(8, 7)));
    done(fingers(ALL,       RIGHT_HAND, frames(2925, 2950), GATHER, ease(11, 11)));
    done(turn   (ELDREDA,   RIGHT_HAND, frames(2926, 2950), about(PALM, 22), ease(11, 11)));
    done(turn   (LINDVERNE, RIGHT_HAND, frames(2926, 2950), about(PALM, 34), ease(11, 11)));
    done(turn   (DRACAENE,  RIGHT_HAND, frames(2925, 2947), about(BACK, 40), ease(11, 11)));
    /* No hand is dead in a hold: the folded fingers give and close again with the kicks, and flat hands stretch as an arm lands or is flung up. */
         fingers(LINDVERNE, HANDS,      frames(2636, 2668), FLING, ease(10, 18));
         fingers(LINDVERNE, HANDS,      frames(2678, 2706), FLING, by(0.6), ease(14, 14));
         fingers(LINDVERNE, HANDS,      frames(2706, 2732), FLING, ease(10, 14));
         fingers(LINDVERNE, HANDS,      frames(2730, 2756), FLING, ease(10, 14));
         fingers(LINDVERNE, HANDS,      frames(2772, 2802), FLING, ease(12, 16));
         fingers(LINDVERNE, HANDS,      frames(2808, 2840), FLING, ease(14, 16));
         fingers(ELDREDA,   HANDS,      frames(2672, 2704), FLING, ease(10, 18));
         fingers(ELDREDA,   HANDS,      frames(2706, 2732), FLING, ease(10, 14));
         fingers(ELDREDA,   HANDS,      frames(2732, 2758), FLING, ease(10, 14));
         fingers(ELDREDA,   HANDS,      frames(2766, 2794), FLING, ease(12, 14));
         fingers(ELDREDA,   HANDS,      frames(2798, 2832), FLING, ease(14, 16));
         fingers(DRACAENE,  HANDS,      frames(2676, 2702), FLING, ease(10, 14));
         fingers(DRACAENE,  HANDS,      frames(2706, 2730), FLING, ease(10, 12));
         fingers(DRACAENE,  HANDS,      frames(2730, 2756), FLING, ease(10, 14));
         fingers(DRACAENE,  HANDS,      frames(2766, 2796), FLING, ease(14, 14));
         fingers(DRACAENE,  HANDS,      frames(2806, 2838), FLING, ease(14, 16));
    done(fingers(ALL,       LEFT_HAND,  frames(2868, 2900), PRESS, by(0.35), ease(16, 16)));
    done(fingers(ALL,       LEFT_HAND,  frames(2904, 2938), PRESS, by(0.35), ease(17, 17)));
    /* The life of it: the chest answers the hips, ways of the hands bow and the hands hang behind. */
         counter(ALL,       parts(CHEST, HEAD, ARMS), frames(2640, 2850), sway(CHEST_TURNS, 1.3), ease(20, 20));
         curve  (ALL,       ARMS,       frames(2612, 2858), 0.17, ease(12, 12));
         drag   (LINDVERNE, HANDS,      frames(2620, 2850), 10, ease(12, 12));
         drag   (ELDREDA,   HANDS,      frames(2650, 2850), 9, ease(12, 12));
         drag   (DRACAENE,  HANDS,      frames(2664, 2850), 8, ease(12, 12));
    done(drag   (ALL,       RIGHT_HAND, frames(2850, 2912), 14, ease(12, 10)));
    /* Dracaene leads: her hands leave the cheeks, and her arm shoots up, as soon as the dancer's. Eldreda's leave them outwards. */
         earlier(DRACAENE,  ARMS,       frames(2652, 2682), 3, at(frame(2667)));
    done(earlier(DRACAENE,  RIGHT_ARM,  frames(2862, 2898), 4, at(frame(2880))));
         place  (ELDREDA,   LEFT_ARM,   frames(2644, 2666), to(OWN_LEFT, 0.07), ease(10, 12));
         place  (ELDREDA,   RIGHT_ARM,  frames(2644, 2666), to(OWN_RIGHT, 0.07), ease(10, 12));
         turn   (DRACAENE,  CHEST,      frames(2616, 2676), about(UP, -8), ease(20, 14));
    done(turn   (DRACAENE,  CHEST,      frames(2866, 2900), about(UP, -14), ease(12, 14)));
    done(turn   (DRACAENE,  CHEST,      frames(2936, 2972), about(UP, -14), ease(12, 14)));
         place  (DRACAENE,  RIGHT_LEG,  frames(2612, 2632), to(RIGHT, 0.075, DOWN, 0.029, BACK, 0.019), ease(12, 8));
         place  (DRACAENE,  RIGHT_LEG,  frames(2624, 2640), to(RIGHT, 0.124, DOWN, 0.005, FRONT, 0.002), ease(8, 8));
         place  (DRACAENE,  RIGHT_LEG,  frames(2632, 2652), to(RIGHT, 0.116, DOWN, 0.028, BACK, 0.017), ease(8, 12));
         place  (ELDREDA,   RIGHT_LEG,  frames(2608, 2630), to(RIGHT, 0.031, UP, 0.029, FRONT, 0.117), ease(12, 10));
         place  (ELDREDA,   RIGHT_LEG,  frames(2620, 2642), to(RIGHT, 0.05, DOWN, 0.016, FRONT, 0.116), ease(10, 12));
         place  (ELDREDA,   RIGHT_LEG,  frames(2630, 2654), to(LEFT, 0.021, DOWN, 0.004, FRONT, 0.014), ease(12, 12));
         fingers(LINDVERNE, HANDS,      frames(2608, 2640), POINT2, ease(12, 18));
         fingers(ELDREDA,   HANDS,      frames(2636, 2668), POINT2, ease(12, 18));
         turn   (ELDREDA,   RIGHT_ARM,  frames(2864, 2884), about(LEFT, 20), ease(12, 8));
         turn   (ELDREDA,   RIGHT_ARM,  frames(2864, 2884), about(UP, -22), ease(12, 8));
         turn   (ELDREDA,   RIGHT_ARM,  frames(2864, 2884), about(FRONT, -14), ease(12, 8));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2876, 2896), about(LEFT, 7), ease(8, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2876, 2896), about(UP, -6), ease(8, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2876, 2896), about(FRONT, 3), ease(8, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2936, 2954), about(LEFT, -3), ease(12, 6)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2936, 2954), about(FRONT, -1), ease(12, 6)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2948, 2960), about(LEFT, 16), ease(6, 6)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2948, 2960), about(UP, -2), ease(6, 6)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2948, 2960), about(FRONT, -2), ease(6, 6)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2954, 2972), about(LEFT, 10), ease(6, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2954, 2972), about(UP, -6), ease(6, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2960, 2984), about(LEFT, 8), ease(12, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2960, 2984), about(UP, -4), ease(12, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2960, 2984), about(FRONT, -2), ease(12, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2972, 3008), about(LEFT, 3), ease(12, 24)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2972, 3008), about(FRONT, -1), ease(12, 24)));
         turn   (LINDVERNE, RIGHT_ARM,  frames(2864, 2884), about(LEFT, 10), ease(12, 8));
         turn   (LINDVERNE, RIGHT_ARM,  frames(2864, 2884), about(UP, -1), ease(12, 8));
         turn   (LINDVERNE, RIGHT_ARM,  frames(2864, 2884), about(FRONT, 1), ease(12, 8));
    done(turn   (LINDVERNE, RIGHT_ARM,  frames(2876, 2896), about(LEFT, 10), ease(8, 12)));
    done(turn   (LINDVERNE, RIGHT_ARM,  frames(2876, 2896), about(UP, -5), ease(8, 12)));
    done(turn   (LINDVERNE, RIGHT_ARM,  frames(2876, 2896), about(FRONT, 2), ease(8, 12)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2936, 2954), to(RIGHT, 0.033, DOWN, 0.081, FRONT, 0.078), ease(12, 6)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2948, 2966), to(RIGHT, 0.005, DOWN, 0.06, FRONT, 0.021), ease(6, 12)));
         place  (LINDVERNE, RIGHT_ARM,  frames(2780, 2800), to(LEFT, 0.002, UP, 0.002, BACK, 0.002), ease(12, 8));
         place  (LINDVERNE, RIGHT_ARM,  frames(2792, 2808), to(RIGHT, 0.007, DOWN, 0.014, FRONT, 0.019), ease(8, 8));
         place  (LINDVERNE, RIGHT_ARM,  frames(2800, 2816), to(RIGHT, 0.002, DOWN, 0.021, FRONT, 0.029), ease(8, 8));
         place  (LINDVERNE, RIGHT_ARM,  frames(2808, 2822), to(LEFT, 0.009, DOWN, 0.02, FRONT, 0.03), ease(8, 6));
         place  (LINDVERNE, RIGHT_ARM,  frames(2816, 2834), to(LEFT, 0.007, DOWN, 0.018, FRONT, 0.012), ease(6, 12));
         turn   (DRACAENE,  RIGHT_ARM,  frames(2864, 2884), about(LEFT, 13), ease(12, 8));
         turn   (DRACAENE,  RIGHT_ARM,  frames(2864, 2884), about(UP, 9), ease(12, 8));
         turn   (DRACAENE,  RIGHT_ARM,  frames(2864, 2884), about(FRONT, 3), ease(12, 8));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(2876, 2896), about(LEFT, 13), ease(8, 12)));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(2876, 2896), about(UP, 9), ease(8, 12)));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(2876, 2896), about(FRONT, -5), ease(8, 12)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(2936, 2954), to(DOWN, 0.064, FRONT, 0.05), ease(12, 6)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(2948, 2959), to(LEFT, 0.071, DOWN, 0.042, FRONT, 0.022), ease(6, 5)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(2954, 2971), to(LEFT, 0.086, UP, 0.01, FRONT, 0.028), ease(5, 12)));
         place  (DRACAENE,  LEFT_ARM,   frames(2792, 2808), to(LEFT, 0.001, DOWN, 0.007, BACK, 0.005), ease(8, 8));
         place  (DRACAENE,  LEFT_ARM,   frames(2800, 2816), to(DOWN, 0.006, BACK, 0.005), ease(8, 8));
         place  (DRACAENE,  LEFT_ARM,   frames(2808, 2824), to(RIGHT, 0.007, DOWN, 0.014, BACK, 0.007), ease(8, 8));
         place  (DRACAENE,  RIGHT_ARM,  frames(2772, 2792), to(RIGHT, 0.004, DOWN, 0.008, FRONT, 0.004), ease(12, 8));
         place  (DRACAENE,  RIGHT_ARM,  frames(2784, 2800), to(RIGHT, 0.004, DOWN, 0.026, FRONT, 0.018), ease(8, 8));
         place  (DRACAENE,  RIGHT_ARM,  frames(2792, 2808), to(LEFT, 0.025, DOWN, 0.049, FRONT, 0.026), ease(8, 8));
         place  (DRACAENE,  RIGHT_ARM,  frames(2800, 2816), to(LEFT, 0.02, DOWN, 0.028, FRONT, 0.005), ease(8, 8));
         place  (DRACAENE,  RIGHT_ARM,  frames(2808, 2824), to(LEFT, 0.013, DOWN, 0.016, BACK, 0.001), ease(8, 8));
         place  (DRACAENE,  RIGHT_ARM,  frames(2824, 2844), to(LEFT, 0.006, DOWN, 0.02, BACK, 0.011), ease(8, 12));
         look   (DRACAENE,  HEAD,       frames(2554, 2690), AUDIENCE, face_beside(UP, 4, RIGHT, 11), ease(12, 14));
         turn   (DRACAENE,  HEAD,       frames(2556, 2596), about(UP, -9), ease(9, 16));
    /* The tips of the index fingers lie on the cheeks beside the mouth and stay there while the head moves, until each dancer takes hers away. Measured at the skin. */
    /* The left hand rests on the waist, a little behind the side: the palm lies on her as far as her dress lets it, and goes along with her hips. */
         place  (ELDREDA,   LEFT_ARM,   frames(2844, 2872), to(LEFT, 0.007, FRONT, 0.078), ease(16, 12));
         place  (ELDREDA,   LEFT_ARM,   frames(2860, 2884), to(RIGHT, 0.006, DOWN, 0.034, FRONT, 0.01), ease(12, 12));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2872, 2896), to(RIGHT, 0.003, UP, 0.009, FRONT, 0.048), ease(12, 12)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2884, 2908), to(LEFT, 0.009, UP, 0.028, FRONT, 0.067), ease(12, 12)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2896, 2920), to(RIGHT, 0.016, DOWN, 0.006, FRONT, 0.038), ease(12, 12)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2908, 2932), to(RIGHT, 0.021, DOWN, 0.047, FRONT, 0.013), ease(12, 12)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2920, 2944), to(LEFT, 0.008, DOWN, 0.057, FRONT, 0.022), ease(12, 12)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2932, 2954), to(LEFT, 0.05, DOWN, 0.045, BACK, 0.039), ease(12, 10)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2944, 2974), to(LEFT, 0.091, DOWN, 0.021, BACK, 0.037), ease(10, 20)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2944, 3034), to(LEFT, 0.03, UP, 0.01, BACK, 0.02), ease(14, 12)));
         place  (LINDVERNE, LEFT_ARM,   frames(2844, 2872), to(RIGHT, 0.028, UP, 0.049, FRONT, 0.05), ease(16, 12));
         place  (LINDVERNE, LEFT_ARM,   frames(2860, 2884), to(RIGHT, 0.025, UP, 0.071, FRONT, 0.061), ease(12, 12));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2872, 2896), to(RIGHT, 0.01, UP, 0.078, FRONT, 0.054), ease(12, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2884, 2908), to(RIGHT, 0.012, UP, 0.062, FRONT, 0.054), ease(12, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2896, 2920), to(RIGHT, 0.034, UP, 0.062, FRONT, 0.032), ease(12, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2908, 2932), to(RIGHT, 0.034, UP, 0.034, FRONT, 0.019), ease(12, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2920, 2944), to(RIGHT, 0.021, UP, 0.003, FRONT, 0.002), ease(12, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2932, 2954), to(LEFT, 0.006, UP, 0.004, BACK, 0.041), ease(12, 10)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2944, 2974), to(LEFT, 0.024, UP, 0.025, BACK, 0.045), ease(10, 20)));
         place  (DRACAENE,  LEFT_ARM,   frames(2842, 2872), to(LEFT, 0.118, DOWN, 0.006, BACK, 0.04), ease(15, 15));
         place  (DRACAENE,  LEFT_ARM,   frames(2857, 2884), to(LEFT, 0.107, UP, 0.003, BACK, 0.035), ease(15, 12));
    done(place  (DRACAENE,  LEFT_ARM,   frames(2872, 2896), to(LEFT, 0.106, UP, 0.038, BACK, 0.025), ease(12, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(2884, 2908), to(LEFT, 0.092, UP, 0.041, BACK, 0.036), ease(12, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(2896, 2920), to(LEFT, 0.051, UP, 0.017, BACK, 0.052), ease(12, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(2908, 2932), to(LEFT, 0.053, DOWN, 0.006, BACK, 0.068), ease(12, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(2920, 2944), to(LEFT, 0.084, BACK, 0.044), ease(12, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(2932, 2960), to(LEFT, 0.111, UP, 0.014, BACK, 0.015), ease(12, 16)));
    /* The owner on 1 January 2027, of 2816 to 2837: "her left elbow turned a bit. It should be stretched stable like her right arm before she is ready to get settled for the big upcoming chorus." A line that drew the hand 9 cm */
    /* towards her, 2814 to 2847, folded the elbow from 166 to 149 degrees and let it open again; that line is gone, and two short ones that worked against it. Now the arm goes round with her as one piece, a little out from the skirt, and the elbow stays at 163 to 167. */
    /* From 2838 on the table is the arm as it was: there it folds and goes to the waist. */
         through(DRACAENE,  LEFT_ARM,   frames(2812, 2846), table("23_left_elbow_in_build_1/tables/Dracaene-left.txt"), ease(2, 2));
    /* The owner wants the same of Lindverne's left arm. No line here folded it: her own dancer's left arm is hidden from 2823 to 2844, and there the body estimate guessed a bend, to 145 degrees at 2830. Before and after, it is seen */
    /* stretched and low. Now it goes round with her as one piece, a little out from the skirt, the elbow at 165 and more, and from 2844 on the table is the arm as it was. */
         through(LINDVERNE, LEFT_ARM,   frames(2815, 2846), table("23_left_elbow_in_build_1/tables/Lindverne-left.txt"), ease(2, 2));
    /* As her head goes over to the side Dracaene's right wrist gives, and the tip stays on the cheek. */
         turn   (DRACAENE,  RIGHT_HAND, frames(2655, 2676), about(PALM, 18), ease(9, 10));
    /* The wrist is bent back over the waist: palm to the body, fingers down. Dracaene's hand goes on behind her back, as far as is seen, the back of it to her. */
    done(palm   (LINDVERNE, LEFT_HAND,  frames(2844, 2986), looks(OWN_RIGHT, OWN_RIGHT, OWN_RIGHT, DOWN), point(DOWN), ease(16, 30)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(2842, 2986), looks(OWN_RIGHT, OWN_BACK), point(DOWN, DOWN, OWN_BACK), ease(15, 30)));
    /* Eldreda's right foot goes low over the floor in the step across. */
         place  (ELDREDA,   RIGHT_LEG,  frames(2768, 2788), to(DOWN, 0.035), ease(8, 8));
    /* Lindverne's left hand hung beside the waist from 2866 to 2925, 16 to 21 degrees further towards the little finger than a wrist goes: that palm, fingers down, over a skirt that keeps the hand away from her. */
    /* Now the fist that Chorus 1 puts on the side of her waist comes there with the arm's own way in, finger after finger, and rests until Chorus 1 has it. Her locks at that arm (Ctr_Wis_BL_Hair_*) were swung anew for it, 2832 to 2960. */
    /* For that swing alone her round arms were as thick as the drawn sleeve and cuff with half a lock: upper arm 0.055 to 0.065, forearm 0.065, hand 0.06, fingers 0.045; and BL_Hair_10 and 11 might turn 52 degrees and not 20, or they could not get out of the arm's way. They go on like that into Chorus 1 (7_chorus_1_once_more.c). */
    done(through(LINDVERNE, LEFT_ARM,   frames(2848, 2952), table("20_chorus_1/tables/waist-early-Lindverne.txt"), ease(4, 4)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(2846, 2960), bent(little_finger(91, 60), spread(0)), ease(18, 8)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(2848, 2960), bent(ring_finger(85, 59)), ease(18, 8)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(2850, 2960), bent(middle_finger(69, 87)), ease(18, 8)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(2852, 2960), bent(index_finger(41, 110, 60)), ease(18, 8)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(2854, 2960), bent(thumb(20, 44, 34, 40)), ease(18, 8)));
    /* The owner on 1 January 2027: "make all three do the fist on the waist". Eldreda and Dracaene had open hands there until Chorus 1. Each one's fist is her own of Chorus 1, as it is fitted to her body and clothes; */
    /* it closes, finger after finger, as her hand arrives: Eldreda's rests from 2868, as Lindverne's does, and Dracaene's, who is at the waist sooner, from 2864. Eldreda's left back lock (Ctr_L_Hair_D_*) and */
    /* Dracaene's left wristband were swung anew for it, hers from 2845 and the lock from 2825, as from 2845 it came to lie over the raised elbow and was drawn out like a sheet; both to 2960. */
    /* After the spin only that left lock was swung anew, 2495 to 2620, so that it falls behind her shoulder. With all of her long hair it rolled up behind the right forearm. */
    done(through(ELDREDA,   LEFT_ARM,   frames(2848, 2952), table("20_chorus_1/tables/waist-early-Eldreda.txt"), ease(4, 4)));
    done(fingers(ELDREDA,   LEFT_HAND,  frames(2846, 2960), bent(little_finger(91, 60), spread(0)), ease(18, 8)));
    done(fingers(ELDREDA,   LEFT_HAND,  frames(2848, 2960), bent(ring_finger(85, 59)), ease(18, 8)));
    done(fingers(ELDREDA,   LEFT_HAND,  frames(2850, 2960), bent(middle_finger(69, 87)), ease(18, 8)));
    done(fingers(ELDREDA,   LEFT_HAND,  frames(2852, 2960), bent(index_finger(41, 110, 60)), ease(18, 8)));
    done(fingers(ELDREDA,   LEFT_HAND,  frames(2854, 2960), bent(thumb(20, 44, 34, 40)), ease(18, 8)));
    done(through(DRACAENE,  LEFT_ARM,   frames(2844, 2952), table("20_chorus_1/tables/waist-early-Dracaene.txt"), ease(4, 4)));
    done(fingers(DRACAENE,  LEFT_HAND,  frames(2842, 2960), bent(little_finger(91, 60), spread(0)), ease(18, 8)));
    done(fingers(DRACAENE,  LEFT_HAND,  frames(2844, 2960), bent(ring_finger(85, 59)), ease(18, 8)));
    done(fingers(DRACAENE,  LEFT_HAND,  frames(2846, 2960), bent(middle_finger(69, 87)), ease(18, 8)));
    done(fingers(DRACAENE,  LEFT_HAND,  frames(2848, 2960), bent(index_finger(41, 110, 60)), ease(18, 8)));
    done(fingers(DRACAENE,  LEFT_HAND,  frames(2850, 2960), bent(thumb(20, 44, 34, 40)), ease(18, 8)));
    /* ---- end of bars 29 to 32 ---- */
}
