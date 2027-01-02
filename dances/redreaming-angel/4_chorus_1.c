/* 4_chorus_1.c: a stretch of the dance in code of which nothing is carried out any more: its wishes are in the dance already, and stand here in done( ), to be read.
 * In:     the dancers, moves and shapes of hands by name, names.h, and the words of src/shared/dance_words.h
 * Out:    nothing, until a call stands here outside of done( ) again: it would be carried out in the place where the_dance.c has wishes(chorus_1)
 * Test:   tests/shared/test_whole_dance.c */
#include "names.h"

WISHES(chorus_1)
{
    /* ---- Chorus 1, bars 33 to 36, frames 2961 to 3329 ---- */
    /* Legs. The triangle of the three is carried and not bent: at the end Eldreda and Lindverne stand equally far back. */
    done(place  (ELDREDA,   BODY,       frames(3200, 3329), to(FRONT, 0.05), ease(60, 30)));
    done(place  (LINDVERNE, BODY,       frames(3214, 3329), to(BACK, 0.045), ease(60, 30)));
    /* The free leg through the hops: one shift for each of them, and one push in each kick, so that the knee is straight where the dancer's is. */
    done(place  (ELDREDA,   RIGHT_LEG,  frames(2944, 3142), to(RIGHT, 0.06, FRONT, 0.05, UP, 0.01), ease(20, 18)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(2944, 3042), to(UP, 0.05, FRONT, 0.05), ease(18, 24)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3039, 3061), to(UP, 0.05, FRONT, 0.03, RIGHT, 0.02), ease(11, 11)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3063, 3085), to(UP, 0.05, FRONT, 0.03), ease(11, 11)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3087, 3109), to(UP, 0.05, FRONT, 0.03), ease(11, 11)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3110, 3132), to(UP, 0.03, FRONT, 0.04), ease(11, 11)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(2944, 3142), to(BACK, 0.04, RIGHT, 0.01, DOWN, 0.03), ease(20, 18)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3039, 3061), to(UP, 0.1, FRONT, 0.1, RIGHT, 0.02), ease(11, 11)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3063, 3085), to(UP, 0.08, FRONT, 0.05), ease(11, 11)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3087, 3109), to(UP, 0.09, FRONT, 0.06), ease(11, 11)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(2944, 3116), to(RIGHT, 0.08, FRONT, 0.05), ease(20, 18)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3116, 3232), to(LEFT, 0.06), ease(14, 16)));
    /* The wide stances: nobody sits deeper in her knees than the dancers, and Dracaene's feet are as far apart as her dancer's. */
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3134, 3246), to(LEFT, 0.05), ease(10, 14)));
    done(place  (ALL,       HIPS,       frames(3142, 3320), to(UP, 0.03), ease(14, 14)));
    done(place  (DRACAENE,  HIPS,       frames(3142, 3188), to(UP, 0.07, LEFT, 0.035, BACK, 0.03), ease(12, 14)));
    /* Lindverne sinks into a wide lunge: her left foot lands further out and the hips stay between the feet. */
    done(place  (LINDVERNE, LEFT_LEG,   frames(3128, 3246), to(RIGHT, 0.06), ease(12, 10)));
    done(place  (LINDVERNE, HIPS,       frames(3130, 3248), to(RIGHT, 0.03), ease(14, 18)));
    /* Eldreda's back kick: the knees stay close, the shin folds up behind her. */
    done(place  (ELDREDA,   LEFT_LEG,   frames(3225, 3264), to(LEFT, 0.12, UP, 0.02, BACK, 0.05), ease(12, 20)));
    done(place  (ELDREDA,   LEFT_LEG,   frames(3250, 3286), to(LEFT, 0.08), ease(14, 14)));
    done(place  (ELDREDA,   HIPS,       frames(3216, 3248), to(RIGHT, 0.04, BACK, 0.04), ease(15, 16)));
    done(place  (ELDREDA,   LEFT_LEG,   frames(3238, 3280), to(LEFT, 0.12), ease(18, 17)));
    done(place  (LINDVERNE, LEFT_LEG,   frames(3230, 3262), to(LEFT, 0.07), ease(12, 14)));
    done(place  (dancers(LINDVERNE, DRACAENE), LEFT_LEG, frames(3246, 3276), to(UP, 0.06), ease(14, 12)));
    /* Drawn in behind, the right foot stays off the floor as the dancers' does, and the knee does not bend anew. */
    done(place  (ALL,       RIGHT_LEG,  frames(3281, 3322), to(UP, 0.055), ease(12, 12)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3288, 3328), to(UP, 0.08, BACK, 0.06), ease(13, 16)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3284, 3328), to(UP, 0.06), ease(13, 16)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3268, 3294), to(RIGHT, 0.1, DOWN, 0.05), ease(12, 13)));
    /* Lindverne lifts her own left knee before her. */
    done(place  (LINDVERNE, LEFT_LEG,   frames(3314, 3340), to(FRONT, 0.12, UP, 0.1), ease(12, 13)));
    /* At the end of each kick the toes come up, as the dancers' do. */
    done(roll   (dancers(ELDREDA, LINDVERNE), RIGHT_FOOT, frames(3040, 3058), over(TOES_UP, 18), ease(9, 9)));
    done(roll   (dancers(ELDREDA, LINDVERNE), RIGHT_FOOT, frames(3063, 3081), over(TOES_UP, 18), ease(9, 9)));
    done(roll   (dancers(ELDREDA, LINDVERNE), RIGHT_FOOT, frames(3088, 3106), over(TOES_UP, 18), ease(9, 9)));
    done(roll   (ELDREDA,   RIGHT_FOOT, frames(3110, 3128), over(TOES_UP, 18), ease(9, 9)));
    done(roll   (LINDVERNE, RIGHT_FOOT, frames(3112, 3144), over(HEEL_UP, 13), ease(12, 14)));
    done(roll   (DRACAENE,  RIGHT_FOOT, frames(3043, 3061), over(TOES_UP, 20), ease(9, 9)));
    done(roll   (DRACAENE,  RIGHT_FOOT, frames(3066, 3084), over(TOES_UP, 20), ease(9, 9)));
    done(roll   (DRACAENE,  RIGHT_FOOT, frames(3087, 3105), over(TOES_UP, 20), ease(9, 9)));
    /* Drawn in, her right foot waits on its toes, heel up. */
    done(roll   (ELDREDA,   RIGHT_FOOT, frames(3288, 3318), over(HEEL_UP, 12), ease(13, 13)));
    /* Arms. The L is aimed at the audience with a long arm, at the height of the eyes. It stands beside the face, so that she peeps past it; Eldreda's further out, beside her head. */
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2946, 3040), about(LEFT, -7), ease(14, 16)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2946, 3040), about(UP, 19), ease(14, 16)));
    done(turn   (LINDVERNE, RIGHT_ARM,  frames(2946, 3040), about(LEFT, -5), ease(14, 16)));
    done(turn   (LINDVERNE, RIGHT_ARM,  frames(2946, 3040), about(UP, 14), ease(14, 16)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3006, 3046), to(RIGHT, 0.07, UP, 0.04, FRONT, 0.12), ease(22, 16)));
    /* The left hand rests at the back of the waist while she aims; the video hides it behind her, and the reading had it wave about there. */
    /* The finger guns roll before the left shoulder, up at the chin and an open arm's length before her. */
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(3040, 3126), about(OWN_FRONT, 8), ease(10, 12)));
    done(place  (ELDREDA,   ARMS,       frames(3036, 3126), to(UP, 0.075, RIGHT, 0.04, FRONT, 0.03), ease(14, 12)));
    done(size   (ELDREDA,   RIGHT_ARM,  frames(3040, 3124), 1.5, stays(frame(3073)), ease(12, 12)));
    done(size   (ELDREDA,   LEFT_ARM,   frames(3040, 3124), 1.3, stays(frame(3073)), ease(12, 12)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3036, 3126), to(UP, 0.075, RIGHT, 0.03), ease(14, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3036, 3126), to(UP, 0.01, RIGHT, 0.09, FRONT, 0.06), ease(14, 12)));
    done(place  (DRACAENE,  ARMS,       frames(3036, 3126), to(UP, 0.03, RIGHT, 0.03), ease(14, 12)));
    /* To the sky: Lindverne's arm goes over her head as early as her dancer's. */
    done(earlier(LINDVERNE, RIGHT_ARM,  frames(3114, 3158), 5, at(frame(3133))));
    /* On its way to the sky the arm passes over the head and not across the eyes. */
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3118, 3138), to(DOWN, 0.09, FRONT, 0.05), ease(10, 10)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3112, 3144), to(UP, 0.13), ease(13, 14)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3113, 3174), to(UP, 0.15, LEFT, 0.11), ease(12, 18)));
    /* The crossed hands: higher and further before her than read; the way of the hands is the dancers' own. */
    done(place  (ELDREDA,   ARMS,       frames(3172, 3224), to(UP, 0.055, FRONT, 0.12), ease(16, 14)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3180, 3208), to(UP, 0.09), ease(12, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(3186, 3224), about(OWN_FRONT, 14), ease(15, 12)));
    done(place  (LINDVERNE, ARMS,       frames(3174, 3224), to(UP, 0.08, FRONT, 0.1, LEFT, 0.05), ease(16, 14)));
    /* The push to her own right: the left arm goes out long and low, away from the skirt, before the hands cross. */
    done(place  (DRACAENE,  LEFT_ARM,   frames(3170, 3208), to(LEFT, 0.17, DOWN, 0.06, BACK, 0.08), ease(20, 16)));
    done(place  (DRACAENE,  ARMS,       frames(3192, 3224), to(UP, 0.07, FRONT, 0.06, LEFT, 0.04), ease(14, 14)));
    /* From the crossing over the head: above the brow and not across the eyes. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3208, 3260), to(UP, 0.13, FRONT, 0.04), ease(11, 18)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3208, 3258), to(UP, 0.09, BACK, 0.03), ease(12, 26)));
    done(earlier(DRACAENE,  RIGHT_ARM,  frames(3204, 3250), 3, at(frame(3223))));
    done(earlier(LINDVERNE, LEFT_ARM,   frames(3208, 3250), 3, at(frame(3227))));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3208, 3250), to(UP, 0.09, LEFT, 0.03, BACK, 0.02), ease(10, 20)));
    /* One long line: the arm that is opened lies as high as the shoulder. */
    done(place  (LINDVERNE, LEFT_ARM,   frames(3209, 3256), to(UP, 0.1, FRONT, 0.03), ease(11, 16)));
    /* Open arms and fists: a little higher, Eldreda's fists apart under the chin, the mouth free; Dracaene's right hand comes up before the belly. */
    done(place  (dancers(LINDVERNE, DRACAENE), ARMS, frames(3248, 3306), to(UP, 0.06), ease(16, 14)));
    done(place  (ELDREDA,   ARMS,       frames(3248, 3316), to(UP, 0.055), ease(24, 14)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3252, 3316), to(LEFT, 0.115), ease(14, 14)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3282, 3314), to(RIGHT, 0.07, FRONT, 0.07), ease(11, 12)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3248, 3276), to(RIGHT, 0.06, UP, 0.03, FRONT, 0.06), ease(13, 12)));
    /* The bow of Eldreda, from hips and chest with her face up, and all arms out to the audience, palms open; bars 37 to 40 take over from 3330 to 3350. */
    done(turn   (ELDREDA,   HIPS,       frames(3312, 3346), about(OWN_LEFT, -7), ease(12, 16)));
    done(turn   (ELDREDA,   CHEST,      frames(3312, 3346), about(OWN_LEFT, -14), ease(12, 16)));
    done(turn   (ELDREDA,   HEAD,       frames(3312, 3348), about(OWN_LEFT, 14), ease(12, 16)));
    /* Hands. `ell`: index finger up, thumb far out. `flat`: fingers together, pushing. `loose`: a small soft fist. */
    done(fingers(ALL,       RIGHT_HAND, frames(2942, 3040), ELL, ease(10, 12)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(2944, 3038), looks(FRONT), point(UP, UP, UP, LEFT), ease(12, 14)));
    /* The L leans outwards with the arm, as the dancers'. */
    done(palm   (dancers(ELDREDA, DRACAENE), RIGHT_HAND, frames(2944, 3038), looks(FRONT), point(UP, UP, LEFT), ease(12, 14)));
    /* The right gun shows its back to the audience, the left one its palm. Each swings from the wrist: up at the chin, level as it is thrown out. */
    done(palm   (dancers(LINDVERNE, DRACAENE), RIGHT_HAND, frames(3040, 3126), looks(BACK, RIGHT), point(UP, UP, RIGHT), by(0.6), ease(14, 12)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3040, 3126), looks(BACK, RIGHT), point(UP), by(0.85), ease(14, 12)));
    done(palm   (dancers(LINDVERNE, DRACAENE), LEFT_HAND, frames(3040, 3126), looks(FRONT), point(UP, UP, RIGHT), by(0.6), ease(14, 12)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3040, 3126), looks(FRONT), point(UP), by(0.6), ease(14, 12)));
    done(palm   (dancers(LINDVERNE, DRACAENE), RIGHT_HAND, frames(3036, 3056), looks(BACK), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), RIGHT_HAND, frames(3056, 3077), looks(BACK), point(RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), RIGHT_HAND, frames(3077, 3098), looks(BACK), point(RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), RIGHT_HAND, frames(3097, 3119), looks(BACK), point(RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), LEFT_HAND, frames(3044, 3064), looks(FRONT), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), LEFT_HAND, frames(3064, 3084), looks(FRONT), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), LEFT_HAND, frames(3084, 3105), looks(FRONT), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3064, 3086), looks(BACK), point(RIGHT, UP), ease(9, 9)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3082, 3103), looks(BACK), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3108, 3130), looks(BACK), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3070, 3092), looks(FRONT), point(UP, RIGHT), ease(9, 9)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3094, 3116), looks(FRONT), point(UP, RIGHT), ease(9, 9)));
    /* The left hand comes to rest at the waist: soft fists, Lindverne's fingers hang. */
    done(fingers(dancers(ELDREDA, DRACAENE), LEFT_HAND, frames(3116, 3178), LOOSE, ease(18, 14)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(3116, 3178), SLACK, ease(18, 14)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3122, 3172), looks(LEFT, BACK), point(DOWN, DOWN, LEFT), by(0.7), ease(12, 12)));
    /* Up into the sky; Eldreda and Lindverne point until about 3168, Dracaene closes the hand over her head before. */
    done(palm   (dancers(ELDREDA, LINDVERNE), RIGHT_HAND, frames(3130, 3174), looks(FRONT), point(UP, UP, LEFT), by(0.8), ease(10, 12)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3130, 3164), looks(FRONT), point(LEFT, UP), by(0.9), ease(10, 14)));
    /* The fingers curl one after another, the little one first, and open again the same way. */
    done(fingers(DRACAENE,  RIGHT_HAND, frames(3155, 3200), LOOSE, ease(14, 14)));
    done(fingers(ELDREDA,   RIGHT_HAND, frames(3162, 3204), LOOSE, ease(14, 12)));
    done(fingers(LINDVERNE, RIGHT_HAND, frames(3170, 3218), FLAT, ease(16, 12)));
    done(fingers(DRACAENE,  RIGHT_HAND, frames(3180, 3226), FLAT, ease(14, 20)));
    /* The left palm is pushed across, fingers together, and stays so until the arm has opened to the other side. */
    done(fingers(dancers(ELDREDA, DRACAENE), LEFT_HAND, frames(3160, 3254), FLAT, ease(16, 14)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(3160, 3246), FLAT, ease(16, 14)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3162, 3224), looks(DOWN, FRONT, LEFT), point(LEFT, LEFT, UP), ease(13, 8)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3166, 3202), looks(LEFT, LEFT, DOWN), point(LEFT, UP, UP), ease(13, 11)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3192, 3224), looks(FRONT, FRONT, DOWN, LEFT), point(UP, UP, LEFT), ease(13, 8)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3172, 3219), looks(DOWN, FRONT), point(LEFT, LEFT, UP), ease(13, 9)));
    /* The right hand stands upright, palm to the audience, as it comes down over the left. */
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3178, 3218), looks(FRONT, FRONT, RIGHT), point(UP), ease(12, 8)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3178, 3208), looks(FRONT, UP), point(UP, UP, LEFT), ease(12, 9)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3180, 3219), looks(FRONT), point(UP), by(0.85), ease(12, 11)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3201, 3221), looks(FRONT, DOWN), point(RIGHT, UP), ease(9, 9)));
    /* Over the head the hand hangs from the wrist, Dracaene's straight down, and the left palm pushes down and out to the side. */
    done(fingers(LINDVERNE, RIGHT_HAND, frames(3204, 3264), SLACK, ease(18, 14)));
    done(bend   (ELDREDA,   RIGHT_HAND, frames(3214, 3246), wrist(PALM, 40), ease(12, 13)));
    done(bend   (DRACAENE,  RIGHT_HAND, frames(3210, 3246), wrist(PALM, 62), ease(11, 14)));
    done(bend   (LINDVERNE, RIGHT_HAND, frames(3216, 3246), wrist(PALM, 25), ease(11, 13)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3217, 3252), looks(RIGHT, DOWN, FRONT), point(RIGHT, UP), ease(11, 14)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3216, 3248), looks(DOWN, RIGHT), point(RIGHT, UP), ease(9, 14)));
    /* Loose fists, the little finger first. */
    done(fingers(dancers(ELDREDA, DRACAENE), HANDS, frames(3237, 3272), LOOSE, by(0.8), ease(16, 13)));
    done(fingers(LINDVERNE, HANDS,      frames(3230, 3268), LOOSE, by(0.8), ease(16, 13)));
    /* Open to the audience: Eldreda's fingers down, thumbs out; the other two's out to the sides, thumbs up. */
    done(fingers(ALL,       HANDS,      frames(3249, 3298), OPEN, ease(22, 16)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3260, 3292), looks(FRONT), point(DOWN, DOWN, LEFT), ease(12, 13)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3260, 3292), looks(FRONT), point(DOWN, DOWN, RIGHT), ease(12, 13)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3255, 3292), looks(FRONT, FRONT, RIGHT), point(LEFT), ease(12, 13)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3255, 3292), looks(FRONT), point(RIGHT), ease(12, 13)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3262, 3290), looks(FRONT), point(LEFT, UP), ease(11, 12)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3260, 3290), looks(FRONT), point(RIGHT), ease(12, 12)));
    /* Closing again: the little finger leads, the index finger comes last. */
    done(fingers(ALL,       HANDS,      frames(3275, 3318), bent(ring_finger(62, 72), little_finger(64, 72)), ease(14, 17)));
    done(fingers(ELDREDA,   HANDS,      frames(3279, 3322), LOOSE, ease(16, 19)));
    /* The open palms; bars 37 to 40 take over. */
    done(bend   (DRACAENE,  HANDS,      frames(3308, 3349), wrist(BACK, 18, THUMB, 0, OUT, 78), ease(16, 19)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3307, 3331), looks(OWN_LEFT), point(DOWN), ease(8, 9)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3307, 3331), looks(OWN_RIGHT), point(DOWN), ease(8, 9)));
    done(bend   (ELDREDA,   HANDS,      frames(3308, 3349), wrist(BACK, 34, THUMB, 0, OUT, 80), ease(16, 19)));
    done(bend   (LINDVERNE, HANDS,      frames(3298, 3349), wrist(BACK, 34, THUMB, 0, OUT, 80), ease(11, 19)));
    done(fingers(dancers(ELDREDA, DRACAENE), HANDS, frames(3298, 3349), OFFER, ease(24, 19)));
    done(fingers(LINDVERNE, HANDS,      frames(3294, 3349), OFFER, ease(23, 19)));
    /* Out of the aim the right hand folds with its back to the audience, and Eldreda's left gun swings up from below, finger down. */
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3018, 3044), looks(RIGHT, BACK), point(UP), ease(10, 9)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3025, 3047), looks(BACK), point(DOWN), ease(10, 9)));
    /* Stretched out level the hand lies with its back up, the thumb below. */
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3217, 3242), looks(RIGHT, DOWN, FRONT), point(RIGHT, UP), ease(11, 12)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3224, 3252), looks(BACK, DOWN), point(RIGHT, RIGHT, UP), ease(11, 10)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3240, 3270), looks(LEFT, BACK), point(DOWN, DOWN, FRONT), ease(11, 9)));
    /* The fists are laid back at the wrist, knuckles to the audience, the palm to herself; then the forearms roll down, the backs of the hands ahead. */
    done(bend   (ELDREDA,   RIGHT_HAND, frames(3276, 3306), wrist(BACK, 50, OUT, 45, THUMB, 0), ease(12, 10)));
    done(bend   (ELDREDA,   LEFT_HAND,  frames(3278, 3306), wrist(BACK, 50, OUT, 45, THUMB, 0), ease(14, 10)));
    done(bend   (DRACAENE,  RIGHT_HAND, frames(3278, 3308), wrist(BACK, 50, OUT, 45, THUMB, 0), ease(14, 10)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3273, 3300), looks(UP, FRONT), point(RIGHT, UP), ease(9, 9)));
    done(bend   (DRACAENE,  LEFT_HAND,  frames(3282, 3308), wrist(BACK, 50, OUT, 45, THUMB, 0), ease(14, 10)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3278, 3308), looks(BACK, UP, RIGHT), point(UP, FRONT), ease(14, 10)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3278, 3312), looks(LEFT, LEFT, UP, BACK), point(UP, RIGHT), ease(14, 10)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3299, 3318), looks(BACK, DOWN), point(RIGHT, RIGHT, UP), ease(10, 9)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3299, 3318), looks(BACK, DOWN), point(LEFT), ease(10, 9)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3299, 3317), looks(BACK, DOWN), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3299, 3317), looks(BACK, DOWN), point(LEFT), ease(9, 9)));
    /* The chest answers the hips, the hands go in bows and hang behind; where a hand points or touches it does not drag. */
    done(counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(2966, 3326), sway(CHEST_TURNS, 1.5), ease(20, 20)));
    done(counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(2966, 3326), sway(CHEST_TURNS, 1.7), ease(20, 20)));
    done(counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(2966, 3326), sway(CHEST_TURNS, 1.4), ease(20, 20)));
    done(size   (ALL,       parts(CHEST, HEAD), frames(2966, 3118), 1.6, stays(frame(3060)), ease(20, 20)));
    done(curve  (ALL,       ARMS,       frames(3030, 3326), 0.17, ease(12, 12)));
    done(drag   (ALL,       HANDS,      frames(3034, 3136), 7, ease(12, 10)));
    done(drag   (ALL,       HANDS,      frames(3166, 3326), 10, ease(12, 10)));
    /* They look at the audience; Lindverne's chin goes up wherever her dancer's does, that sets her apart from the other two. */
    done(look   (ELDREDA,   HEAD,       frames(2961, 3136), AUDIENCE, face_beside(RIGHT, 6, UP, 3), ease(14, 14)));
    done(look   (DRACAENE,  HEAD,       frames(2961, 3136), AUDIENCE, face_beside(RIGHT, 26, UP, 3), ease(14, 14)));
    done(look   (LINDVERNE, HEAD,       frames(2961, 3046), AUDIENCE, face_beside(RIGHT, 16, UP, 3), ease(14, 16)));
    done(look   (LINDVERNE, HEAD,       frames(2985, 3046), AUDIENCE, face_beside(RIGHT, 22, UP, 3), ease(14, 16)));
    done(look   (DRACAENE,  HEAD,       frames(2985, 3046), AUDIENCE, face_beside(RIGHT, 32, UP, 3), ease(14, 16)));
    done(look   (LINDVERNE, HEAD,       frames(3034, 3128), AUDIENCE, face_beside(RIGHT, 22, UP, 20), ease(14, 14)));
    done(look   (ELDREDA,   HEAD,       frames(3126, 3176), AUDIENCE, face_beside(LEFT, 26, UP, 8), ease(12, 12)));
    done(look   (DRACAENE,  HEAD,       frames(3126, 3182), AUDIENCE, face_beside(UP, 6), ease(12, 12)));
    done(look   (LINDVERNE, HEAD,       frames(3120, 3180), AUDIENCE, face_beside(UP, 5), ease(12, 12)));
    done(look   (dancers(ELDREDA, DRACAENE), HEAD, frames(3170, 3206), AUDIENCE, face_beside(LEFT, 14, UP, 4), ease(12, 12)));
    done(look   (LINDVERNE, HEAD,       frames(3172, 3208), AUDIENCE, face_beside(UP, 16), ease(12, 12)));
    done(look   (dancers(ELDREDA, DRACAENE), HEAD, frames(3194, 3260), AUDIENCE, face_beside(UP, 6), ease(12, 12)));
    done(look   (LINDVERNE, HEAD,       frames(3218, 3252), AUDIENCE, face_beside(UP, 20), ease(12, 12)));
    done(look   (ELDREDA,   HEAD,       frames(3252, 3322), AUDIENCE, face_beside(UP, 6), ease(12, 12)));
    done(look   (DRACAENE,  HEAD,       frames(3252, 3329), AUDIENCE, face_beside(UP, 3), ease(12, 12)));
    done(look   (LINDVERNE, HEAD,       frames(3256, 3296), AUDIENCE, face_beside(RIGHT, 20, UP, 22), ease(12, 13)));
    done(look   (LINDVERNE, HEAD,       frames(3286, 3312), AUDIENCE, face_beside(UP, 2), ease(11, 11)));
    done(look   (LINDVERNE, HEAD,       frames(3302, 3349), AUDIENCE, face_beside(UP, 17), ease(9, 19)));
    /* The small kicks come with the dancer's, and the third goes as far out. */
    /* Eldreda's aim lasts as long as the dancer's. */
    done(later  (ELDREDA,   RIGHT_ARM,  frames(3012, 3046), 3, at(frame(3027))));
    /* ---- end of bars 33 to 36 ---- */

    /* ---- Chorus 1, bars 37 to 40, frames 3330 to 3698 ---- */
    /* One triangle for all three, carried and not bent: each goes the way that the three have in common. */
    done(place  (ELDREDA,   BODY,       frames(3330, 3384), to(RIGHT, 0.026, FRONT, 0.018), ease(12, 42)));
    done(place  (ELDREDA,   BODY,       frames(3342, 3426), to(RIGHT, 0.024, BACK, 0.033), ease(42, 42)));
    done(place  (ELDREDA,   BODY,       frames(3384, 3480), to(RIGHT, 0.007, BACK, 0.029), ease(42, 54)));
    done(place  (ELDREDA,   BODY,       frames(3426, 3528), to(RIGHT, 0.023, BACK, 0.071), ease(54, 48)));
    done(place  (ELDREDA,   BODY,       frames(3480, 3582), to(LEFT, 0.037, FRONT, 0.096), ease(48, 54)));
    done(place  (ELDREDA,   BODY,       frames(3528, 3630), to(RIGHT, 0.064, BACK, 0.048), ease(54, 48)));
    done(place  (ELDREDA,   BODY,       frames(3582, 3672), to(RIGHT, 0.033, FRONT, 0.044), ease(48, 42)));
    done(place  (ELDREDA,   BODY,       frames(3630, 3698), to(RIGHT, 0.019, BACK, 0.008), ease(42, 26)));
    done(place  (LINDVERNE, BODY,       frames(3330, 3384), to(LEFT, 0.03, BACK, 0.057), ease(12, 42)));
    done(place  (LINDVERNE, BODY,       frames(3342, 3426), to(LEFT, 0.03, FRONT, 0.007), ease(42, 42)));
    done(place  (LINDVERNE, BODY,       frames(3384, 3480), to(LEFT, 0.011, FRONT, 0.025), ease(42, 54)));
    done(place  (LINDVERNE, BODY,       frames(3426, 3528), to(LEFT, 0.023, FRONT, 0.089), ease(54, 48)));
    done(place  (LINDVERNE, BODY,       frames(3480, 3582), to(RIGHT, 0.037, BACK, 0.066), ease(48, 54)));
    done(place  (LINDVERNE, BODY,       frames(3528, 3630), to(LEFT, 0.011, FRONT, 0.042), ease(54, 48)));
    done(place  (LINDVERNE, BODY,       frames(3582, 3672), to(LEFT, 0.043, BACK, 0.016), ease(48, 42)));
    done(place  (LINDVERNE, BODY,       frames(3630, 3698), to(LEFT, 0.051, FRONT, 0.019), ease(42, 26)));
    done(place  (DRACAENE,  BODY,       frames(3330, 3384), to(RIGHT, 0.004, FRONT, 0.04), ease(12, 42)));
    done(place  (DRACAENE,  BODY,       frames(3342, 3426), to(RIGHT, 0.007, FRONT, 0.026), ease(42, 42)));
    done(place  (DRACAENE,  BODY,       frames(3384, 3480), to(RIGHT, 0.004, FRONT, 0.004), ease(42, 54)));
    done(place  (DRACAENE,  BODY,       frames(3426, 3528), to(BACK, 0.019), ease(54, 48)));
    done(place  (DRACAENE,  BODY,       frames(3480, 3582), to(BACK, 0.029), ease(48, 54)));
    done(place  (DRACAENE,  BODY,       frames(3528, 3630), to(LEFT, 0.053, FRONT, 0.006), ease(54, 48)));
    done(place  (DRACAENE,  BODY,       frames(3582, 3672), to(RIGHT, 0.01, BACK, 0.027), ease(48, 42)));
    done(place  (DRACAENE,  BODY,       frames(3630, 3698), to(RIGHT, 0.031, BACK, 0.011), ease(42, 26)));
    /* Running on the spot she stands taller on the leg that carries her, as the dancers do: they bounce from heel and ankle, ours sat into the knee. */
    /* The free foot is thrown up behind, as high as the dancers'. */
    done(place  (ELDREDA,   LEFT_LEG,   frames(3324, 3347), to(UP, 0.07, BACK, 0.02), ease(8, 15)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3343, 3367), to(UP, 0.05, BACK, 0.02), ease(12, 12)));
    done(place  (ELDREDA,   LEFT_LEG,   frames(3367, 3392), to(UP, 0.04, BACK, 0.02), ease(12, 13)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3390, 3414), to(UP, 0.075, BACK, 0.02), ease(12, 12)));
    done(place  (ELDREDA,   LEFT_LEG,   frames(3413, 3438), to(UP, 0.08, BACK, 0.02), ease(12, 13)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3437, 3462), to(UP, 0.04, BACK, 0.02), ease(12, 13)));
    done(place  (LINDVERNE, LEFT_LEG,   frames(3324, 3347), to(UP, 0.05, BACK, 0.02), ease(8, 15)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3343, 3367), to(UP, 0.08, BACK, 0.02, LEFT, 0.05), ease(12, 12)));
    done(place  (LINDVERNE, LEFT_LEG,   frames(3367, 3392), to(UP, 0.05, BACK, 0.02), ease(12, 13)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3390, 3414), to(UP, 0.065, BACK, 0.02, LEFT, 0.05), ease(12, 12)));
    done(place  (LINDVERNE, LEFT_LEG,   frames(3413, 3438), to(UP, 0.05, BACK, 0.02), ease(12, 13)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3437, 3462), to(UP, 0.045, BACK, 0.02), ease(12, 13)));
    done(place  (DRACAENE,  LEFT_LEG,   frames(3324, 3347), to(UP, 0.05, BACK, 0.02), ease(8, 15)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3343, 3367), to(UP, 0.06, BACK, 0.02), ease(12, 12)));
    done(place  (DRACAENE,  LEFT_LEG,   frames(3367, 3392), to(UP, 0.045, BACK, 0.02), ease(12, 13)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3390, 3414), to(UP, 0.055, BACK, 0.02), ease(12, 12)));
    done(place  (DRACAENE,  LEFT_LEG,   frames(3413, 3438), to(UP, 0.05, BACK, 0.02), ease(12, 13)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3437, 3462), to(UP, 0.04, BACK, 0.02), ease(12, 13)));
    /* Lindverne: her standing knee opens from softer to straight and not from a deep bend. */
    /* The steps to the side go over the floor and not along it. */
    /* The free foot as high as the dancer's; and before bar 41 they hop once more on the standing leg. */
    done(place  (ELDREDA,   LEGS,       frames(3678, 3702), to(UP, 0.045), ease(11, 11)));
    done(place  (LINDVERNE, LEGS,       frames(3671, 3694), to(UP, 0.045), ease(10, 10)));
    done(place  (DRACAENE,  LEGS,       frames(3667, 3693), to(UP, 0.06), ease(12, 12)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3516, 3533), to(UP, 0.05), ease(8, 9)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3533, 3551), to(UP, 0.05), ease(8, 10)));
    /* Dracaene's right foot flies up behind as she flings her arms open, and then stands on its toes, heel up, until it leaves the floor for the L. */
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3652, 3704), to(UP, 0.045), ease(12, 18)));
    /* Dracaene: her knee stays soft as she pushes off; and she stands taller on her toes. */
    done(place  (DRACAENE,  HIPS,       frames(3546, 3574), to(DOWN, 0.014), ease(14, 14)));
    done(place  (DRACAENE,  HIPS,       frames(3612, 3664), to(UP, 0.03), ease(20, 14)));
    done(place  (DRACAENE,  HIPS,       frames(3650, 3704), to(UP, 0.036), ease(14, 10)));
    done(place  (DRACAENE,  HIPS,       frames(3656, 3680), to(UP, 0.022), ease(12, 12)));
    done(place  (DRACAENE,  HIPS,       frames(3680, 3704), to(UP, 0.017), ease(13, 11)));
    done(roll   (DRACAENE,  RIGHT_FOOT, frames(3606, 3660), over(HEEL_UP, 24), ease(14, 12)));
    /* The right foot of Eldreda, and a little Dracaene's, lands further out, as wide as the dancers stand, and so goes a whole step back in at 3600 to 3620. */
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3534, 3620), to(LEFT, 0.08), ease(18, 18)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3534, 3620), to(LEFT, 0.02), ease(18, 18)));
    /* Eldreda's right foot leaves the floor for the L as early as the dancer's. */
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3648, 3676), to(UP, 0.03), ease(11, 17)));
    /* Lindverne looks up to the ceiling as the arms go up; her way there begins in bars 33 to 36. */
    done(turn   (LINDVERNE, CHEST,      frames(3330, 3372), about(OWN_LEFT, 8), ease(19, 16)));
    done(turn   (LINDVERNE, HEAD,       frames(3326, 3438), about(LEFT, 4), ease(20, 26)));
    done(turn   (LINDVERNE, HEAD,       frames(3537, 3568), about(OWN_LEFT, 9), ease(9, 9)));
    /* At the ear she tips her head back and turns it to the audience. */
    done(turn   (LINDVERNE, HEAD,       frames(3653, 3685), about(UP, 13), ease(13, 14)));
    done(turn   (LINDVERNE, HEAD,       frames(3655, 3683), about(OWN_LEFT, 6), ease(12, 13)));
    done(turn   (ELDREDA,   HEAD,       frames(3540, 3584), about(OWN_LEFT, 8), ease(12, 14)));
    /* The arms, long as the dancers': each hand goes one way, one line coming as the one before goes. Down beside the thighs, forward and up as one slow scoop */
    /* to a wide V; flung open; offered with both hands; a bowl under the chin; clasped at the heart; flung open; the finger gun, at the ear, up over the head, and down to the L. */
    /* Where an arm is to be straight the hand is asked to go some way further than it can, so that the elbow does not bend between two places. */
    /* The arms: slow corrections only, all three axes in one line, one coming as the one before goes; the way itself is in the movement below them. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3305, 3377), to(LEFT, 0.012, UP, 0.012, FRONT, 0.07), ease(21, 51)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3326, 3385), to(LEFT, 0.079), ease(51, 8)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3377, 3396), to(LEFT, 0.223, UP, 0.031, BACK, 0.048), ease(8, 11)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3385, 3405), to(LEFT, 0.363, UP, 0.146, BACK, 0.161), ease(11, 9)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3396, 3422), to(LEFT, 0.36, UP, 0.169, BACK, 0.228), ease(9, 17)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3405, 3447), to(LEFT, 0.23, UP, 0.145, BACK, 0.255), ease(17, 25)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3422, 3481), to(RIGHT, 0.007, DOWN, 0.015, FRONT, 0.017), ease(25, 34)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3447, 3497), to(LEFT, 0.018, UP, 0.016, BACK, 0.02), ease(34, 16)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3481, 3516), to(LEFT, 0.088, UP, 0.215, FRONT, 0.034), ease(16, 19)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3497, 3534), to(RIGHT, 0.042, UP, 0.095, BACK, 0.018), ease(19, 18)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3516, 3578), to(LEFT, 0.013, FRONT, 0.017), ease(18, 44)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3534, 3587), to(LEFT, 0.015, UP, 0.073), ease(44, 9)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3578, 3596), to(LEFT, 0.103, UP, 0.007, BACK, 0.028), ease(9, 9)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3587, 3630), to(LEFT, 0.168, UP, 0.038, FRONT, 0.051), ease(9, 34)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3596, 3642), to(LEFT, 0.136, UP, 0.066, BACK, 0.036), ease(34, 12)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3630, 3675), to(LEFT, 0.104, UP, 0.047, FRONT, 0.026), ease(12, 33)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3642, 3684), to(LEFT, 0.085, DOWN, 0.017, BACK, 0.059), ease(33, 9)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3675, 3704), to(LEFT, 0.102, UP, 0.121, BACK, 0.096), ease(9, 20)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3305, 3348), to(RIGHT, 0.05, UP, 0.017, FRONT, 0.093), ease(24, 19)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3329, 3373), to(RIGHT, 0.012, FRONT, 0.031), ease(19, 25)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3348, 3381), to(RIGHT, 0.075, UP, 0.015, BACK, 0.016), ease(25, 8)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3373, 3389), to(RIGHT, 0.154, UP, 0.023, BACK, 0.083), ease(8, 8)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3381, 3401), to(RIGHT, 0.225, UP, 0.086, BACK, 0.181), ease(8, 12)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3389, 3412), to(RIGHT, 0.298, UP, 0.166, BACK, 0.311), ease(12, 11)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3401, 3428), to(RIGHT, 0.159, UP, 0.145, BACK, 0.332), ease(11, 16)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3412, 3445), to(RIGHT, 0.108, UP, 0.131, BACK, 0.286), ease(16, 17)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3428, 3504), to(LEFT, 0.007, DOWN, 0.009, FRONT, 0.009), ease(17, 59)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3445, 3513), to(RIGHT, 0.066, UP, 0.091, BACK, 0.02), ease(59, 9)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3504, 3528), to(RIGHT, 0.025, UP, 0.09, BACK, 0.019), ease(9, 15)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3513, 3559), to(RIGHT, 0.064, UP, 0.05), ease(15, 31)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3528, 3592), to(RIGHT, 0.032, DOWN, 0.01, FRONT, 0.016), ease(31, 33)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3559, 3599), to(RIGHT, 0.021, UP, 0.029, BACK, 0.038), ease(33, 7)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3592, 3626), to(RIGHT, 0.054, UP, 0.033, BACK, 0.031), ease(7, 27)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3599, 3634), to(LEFT, 0.022, UP, 0.013, BACK, 0.011), ease(27, 8)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3626, 3659), to(LEFT, 0.024, DOWN, 0.015, BACK, 0.059), ease(8, 25)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3634, 3696), to(UP, 0.008, BACK, 0.046), ease(25, 37)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3659, 3772), to(LEFT, 0.029, DOWN, 0.007, BACK, 0.031), ease(37, 12)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3305, 3364), to(LEFT, 0.016, DOWN, 0.041, BACK, 0.032), ease(29, 30)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3294, 3318), to(FRONT, 0.06, RIGHT, 0.02), ease(12, 8)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3334, 3381), to(DOWN, 0.03, FRONT, 0.025), ease(30, 17)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3364, 3389), to(LEFT, 0.149, BACK, 0.03), ease(17, 8)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3381, 3399), to(LEFT, 0.385, UP, 0.076, BACK, 0.118), ease(8, 10)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3389, 3408), to(LEFT, 0.608, UP, 0.235, BACK, 0.296), ease(10, 9)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3399, 3421), to(LEFT, 0.383, UP, 0.168, BACK, 0.31), ease(9, 13)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3408, 3431), to(LEFT, 0.219, UP, 0.117, BACK, 0.269), ease(13, 10)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3421, 3447), to(LEFT, 0.123, UP, 0.14, BACK, 0.206), ease(10, 16)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3431, 3462), to(RIGHT, 0.028, DOWN, 0.025, FRONT, 0.028), ease(16, 15)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3447, 3487), to(LEFT, 0.012, UP, 0.017, BACK, 0.01), ease(15, 25)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3462, 3608), to(LEFT, 0.041, FRONT, 0.011), ease(25, 121)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3487, 3625), to(UP, 0.044, BACK, 0.008), ease(121, 17)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3608, 3648), to(UP, 0.055, FRONT, 0.027), ease(17, 23)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3625, 3668), to(RIGHT, 0.087, UP, 0.117, BACK, 0.047), ease(23, 20)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3648, 3692), to(LEFT, 0.062, DOWN, 0.016, BACK, 0.052), ease(20, 24)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3668, 3704), to(RIGHT, 0.089, UP, 0.097, BACK, 0.038), ease(24, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3305, 3363), to(LEFT, 0.019, DOWN, 0.017, FRONT, 0.026), ease(19, 39)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3324, 3380), to(RIGHT, 0.032), ease(39, 17)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3363, 3390), to(RIGHT, 0.177, UP, 0.012, BACK, 0.05), ease(17, 10)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3380, 3399), to(RIGHT, 0.384, UP, 0.115, BACK, 0.208), ease(10, 9)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3390, 3411), to(RIGHT, 0.491, UP, 0.23, BACK, 0.365), ease(9, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3399, 3424), to(RIGHT, 0.302, UP, 0.172, BACK, 0.344), ease(12, 13)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3411, 3447), to(RIGHT, 0.21, UP, 0.144, BACK, 0.286), ease(13, 23)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3424, 3454), to(DOWN, 0.025), ease(23, 7)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3447, 3509), to(RIGHT, 0.007, UP, 0.021, FRONT, 0.013), ease(7, 55)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3454, 3582), to(RIGHT, 0.051, UP, 0.028, BACK, 0.022), ease(55, 73)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3509, 3596), to(RIGHT, 0.019, UP, 0.015, FRONT, 0.02), ease(73, 14)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3582, 3672), to(RIGHT, 0.028, UP, 0.034, BACK, 0.031), ease(14, 76)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3596, 3689), to(RIGHT, 0.026, UP, 0.017, FRONT, 0.045), ease(76, 17)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3672, 3704), to(RIGHT, 0.085, UP, 0.038, FRONT, 0.042), ease(17, 15)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3305, 3375), to(RIGHT, 0.063, DOWN, 0.013, FRONT, 0.037), ease(31, 39)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3336, 3391), to(LEFT, 0.061, UP, 0.008, FRONT, 0.015), ease(39, 16)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3375, 3399), to(LEFT, 0.263, UP, 0.083, BACK, 0.106), ease(16, 8)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3391, 3406), to(LEFT, 0.385, UP, 0.177, BACK, 0.202), ease(8, 7)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3399, 3416), to(LEFT, 0.284, UP, 0.129, BACK, 0.242), ease(7, 10)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3406, 3427), to(LEFT, 0.129, UP, 0.055, BACK, 0.201), ease(10, 11)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3416, 3434), to(LEFT, 0.12, UP, 0.04, BACK, 0.193), ease(11, 7)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3427, 3442), to(LEFT, 0.044, UP, 0.043, BACK, 0.096), ease(7, 8)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3434, 3464), to(DOWN, 0.018, FRONT, 0.013), ease(8, 22)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3442, 3480), to(RIGHT, 0.011, BACK, 0.011), ease(22, 16)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3464, 3498), to(LEFT, 0.047, BACK, 0.02), ease(16, 18)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3480, 3517), to(UP, 0.193), ease(18, 19)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3498, 3537), to(RIGHT, 0.111, UP, 0.06, BACK, 0.052), ease(19, 20)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3517, 3557), to(UP, 0.013, BACK, 0.01), ease(20, 20)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3537, 3576), to(LEFT, 0.029, UP, 0.021, FRONT, 0.024), ease(20, 19)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3557, 3587), to(LEFT, 0.162, UP, 0.031, FRONT, 0.033), ease(19, 11)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3576, 3604), to(LEFT, 0.029, UP, 0.047), ease(11, 17)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3587, 3640), to(LEFT, 0.03, UP, 0.023), ease(17, 36)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3604, 3662), to(LEFT, 0.152, UP, 0.052), ease(36, 22)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3640, 3677), to(LEFT, 0.105, UP, 0.026, BACK, 0.015), ease(22, 15)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3662, 3692), to(LEFT, 0.098, UP, 0.08, BACK, 0.041), ease(15, 15)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3677, 3704), to(LEFT, 0.092, UP, 0.035, FRONT, 0.015), ease(15, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3305, 3354), to(LEFT, 0.041, DOWN, 0.012, FRONT, 0.039), ease(25, 24)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3330, 3374), to(LEFT, 0.04, DOWN, 0.028, FRONT, 0.025), ease(24, 20)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3354, 3387), to(RIGHT, 0.057, DOWN, 0.019), ease(20, 13)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3374, 3396), to(RIGHT, 0.252, UP, 0.07, BACK, 0.099), ease(13, 9)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3387, 3407), to(RIGHT, 0.346, UP, 0.182, BACK, 0.227), ease(9, 11)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3396, 3420), to(RIGHT, 0.23, UP, 0.113, BACK, 0.228), ease(11, 13)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3407, 3446), to(RIGHT, 0.084, UP, 0.067, BACK, 0.193), ease(13, 26)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3420, 3454), to(RIGHT, 0.01, DOWN, 0.012), ease(26, 8)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3446, 3482), to(LEFT, 0.01, UP, 0.02), ease(8, 28)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3454, 3510), to(RIGHT, 0.034, DOWN, 0.017, BACK, 0.011), ease(28, 28)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3482, 3543), to(RIGHT, 0.043, UP, 0.078, BACK, 0.024), ease(28, 33)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3510, 3560), to(RIGHT, 0.013, UP, 0.016, BACK, 0.015), ease(33, 17)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3543, 3578), to(RIGHT, 0.043, UP, 0.036, BACK, 0.035), ease(17, 18)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3560, 3585), to(RIGHT, 0.13, FRONT, 0.013), ease(18, 7)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3578, 3597), to(LEFT, 0.016, DOWN, 0.022, FRONT, 0.102), ease(7, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3585, 3638), to(RIGHT, 0.025, DOWN, 0.059, FRONT, 0.017), ease(12, 41)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3597, 3682), to(RIGHT, 0.017, DOWN, 0.023, BACK, 0.064), ease(41, 44)));
    /* Over the head the arms are turned out about their length, so that the hands can lie back with the palm up. */
    done(turn   (ALL,       RIGHT_ARM,  frames(3372, 3446), about(UP, -62), ease(32, 18)));
    done(turn   (ALL,       LEFT_ARM,   frames(3372, 3446), about(UP, 62), ease(32, 18)));
    done(time   (ALL,       ARMS,       frames(3422, 3474), seen_in(frames(3440, 3452)), comes_in(frames(3442, 3454))));
    /* On the way down the fists pass a hand's width outside the head, the elbows open. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3428, 3466), to(LEFT, 0.11), ease(14, 14)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3428, 3466), to(RIGHT, 0.09), ease(14, 14)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3428, 3466), to(LEFT, 0.09), ease(14, 14)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3428, 3466), to(RIGHT, 0.07), ease(14, 14)));
    /* So too in the offering, about the arm that reaches forward; and they come down together, a little after the reading. */
    done(turn   (dancers(ELDREDA, DRACAENE), RIGHT_ARM, frames(3480, 3542), about(OWN_FRONT, -40), ease(20, 22)));
    done(turn   (ELDREDA,   LEFT_ARM,   frames(3480, 3538), about(OWN_FRONT, 24), ease(20, 22)));
    done(time   (ALL,       ARMS,       frames(3358, 3392), seen_in(frames(3365, 3380)), comes_in(frames(3367, 3378))));
    done(time   (ALL,       ARMS,       frames(3320, 3364), seen_in(frames(3341, 3357)), comes_in(frames(3343, 3354))));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3682, 3706), to(RIGHT, 0.03, DOWN, 0.05, FRONT, 0.1), ease(10, 9)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3685, 3704), to(RIGHT, 0.053), ease(10, 9)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3685, 3704), to(UP, 0.085), ease(10, 9)));
    /* The hands, as the dancers hold them. In the scoop the palms are open to the audience, then carry, and overhead lie under the sky, bent back at the wrist, fingers outwards. */
    /* The hands, one way after another: each line stays until the next one is wholly there, so that no hand falls back in between; and fingers go one after another. */
    /* The scoop is one offering: from the thighs up over the head the forearms stay turned up. Low the palms look at the audience, fingers down, thumbs out; on the way they are trays, fingers outwards; */
    /* at the top the palm looks up and back, so that the audience sees the back of the hand, the fingers fanned up and outwards, the thumb behind (Lindverne's watch shows its dial there). */
    done(palm   (ALL,       RIGHT_HAND, frames(3330, 3376), looks(OWN_FRONT, OWN_FRONT, OWN_FRONT, UP), point(DOWN, DOWN, DOWN, OWN_FRONT, OWN_RIGHT), by(0.93), ease(19, 13)));
    done(palm   (ALL,       LEFT_HAND,  frames(3330, 3376), looks(OWN_FRONT, OWN_FRONT, OWN_FRONT, UP), point(DOWN, DOWN, DOWN, OWN_FRONT, OWN_LEFT), by(0.79), ease(19, 13)));
    done(fingers(ALL,       HANDS,      frames(3330, 3386), DOWN37, ease(17, 12)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3354, 3404), looks(UP, OWN_FRONT), point(OWN_RIGHT, OWN_RIGHT, OWN_FRONT), by(0.93), ease(18, 10)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3354, 3404), looks(UP, UP, OWN_FRONT), point(OWN_FRONT, OWN_FRONT, OWN_LEFT), by(0.74), ease(18, 10)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3356, 3406), looks(UP, UP, OWN_FRONT), point(OWN_FRONT, OWN_FRONT, OWN_FRONT, OWN_RIGHT), by(0.9), ease(18, 10)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3356, 3406), looks(UP, OWN_FRONT), point(OWN_LEFT, OWN_LEFT, OWN_FRONT), ease(18, 10)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3354, 3404), looks(UP, OWN_FRONT), point(OWN_FRONT, OWN_FRONT, OWN_RIGHT), by(0.85), ease(18, 10)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3354, 3404), looks(UP, OWN_FRONT), point(OWN_FRONT, OWN_FRONT, OWN_LEFT), by(0.85), ease(18, 10)));
    done(fingers(ALL,       HANDS,      frames(3358, 3410), TRAY37, ease(18, 10)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3382, 3450), looks(OWN_BACK, UP), point(UP, OWN_RIGHT), ease(18, 14)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3382, 3450), looks(OWN_BACK, UP), point(UP, OWN_LEFT), by(0.92), ease(18, 14)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3384, 3458), looks(OWN_BACK, UP, OWN_LEFT), point(UP, UP, OWN_RIGHT), ease(18, 12)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3384, 3458), looks(OWN_BACK, UP, OWN_RIGHT), point(UP, OWN_LEFT), ease(18, 12)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3382, 3450), looks(OWN_BACK, UP), point(UP, OWN_RIGHT), ease(20, 14)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3382, 3446), looks(OWN_BACK, UP, UP), point(UP, OWN_LEFT, OWN_LEFT), ease(20, 14)));
    done(fingers(dancers(ELDREDA, DRACAENE), HANDS, frames(3390, 3450), FAN37, ease(16, 12)));
    done(fingers(LINDVERNE, RIGHT_HAND, frames(3390, 3462), FAN37, ease(16, 12)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(3390, 3462), TRAY37, ease(16, 12)));
    /* Before Eldreda and Dracaene let them droop into loose fists the hands open once more; the little finger closes first. Lindverne waves hers down open, the backs to the audience. */
    done(fingers(ELDREDA,   HANDS,      frames(3422, 3446), FLARE37, ease(10, 8)));
    done(fingers(DRACAENE,  HANDS,      frames(3418, 3443), FLARE37, ease(10, 8)));
    done(fingers(ELDREDA,   HANDS,      frames(3432, 3460), bent(index_finger(8, 14), middle_finger(27, 28), ring_finger(42, 40), little_finger(48, 44), spread(10), thumb(39, 11, 10, 12)), ease(11, 10)));
    done(fingers(ELDREDA,   HANDS,      frames(3436, 3470), DROOP37, ease(12, 10)));
    done(bend   (ELDREDA,   HANDS,      frames(3446, 3468), wrist(PALM, 66), ease(10, 10)));
    done(fingers(DRACAENE,  HANDS,      frames(3429, 3457), bent(index_finger(8, 14), middle_finger(27, 28), ring_finger(42, 40), little_finger(48, 44), spread(10), thumb(39, 11, 10, 12)), ease(11, 10)));
    done(fingers(DRACAENE,  HANDS,      frames(3433, 3466), DROOP37, ease(12, 10)));
    done(bend   (DRACAENE,  HANDS,      frames(3441, 3465), wrist(PALM, 66), ease(11, 12)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3436, 3464), looks(OWN_BACK, OWN_BACK, OWN_BACK, OWN_LEFT), point(UP, UP, UP, OWN_RIGHT), ease(12, 12)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3436, 3464), looks(OWN_BACK, OWN_BACK, OWN_BACK, OWN_RIGHT), point(UP, UP, UP, OWN_LEFT), ease(12, 12)));
    /* Flung wide: the palm to the audience, thumb up, the fingers closed to a blade that points outwards and a little down. */
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3455, 3498), looks(OWN_FRONT), point(OWN_RIGHT, OWN_RIGHT, OWN_RIGHT, DOWN), ease(13, 14)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3455, 3498), looks(OWN_FRONT), point(OWN_LEFT, OWN_LEFT, DOWN), ease(13, 14)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3447, 3504), looks(OWN_FRONT), point(OWN_RIGHT, OWN_RIGHT, DOWN), ease(13, 14)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3447, 3504), looks(OWN_FRONT), point(OWN_LEFT, OWN_LEFT, DOWN), ease(13, 14)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3453, 3498), looks(OWN_FRONT, DOWN), point(OWN_RIGHT, OWN_RIGHT, OWN_RIGHT, DOWN), ease(13, 14)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3453, 3504), looks(OWN_FRONT, DOWN), point(OWN_LEFT, OWN_LEFT, DOWN), ease(13, 14)));
    done(fingers(ELDREDA,   HANDS,      frames(3453, 3482), bent(index_finger(6, 8), middle_finger(18, 19), ring_finger(30, 28), little_finger(39, 35), spread(3), thumb(48, 8, 7, 9)), ease(12, 10)));
    done(fingers(ELDREDA,   HANDS,      frames(3457, 3512), BLADE37, ease(13, 14)));
    done(fingers(LINDVERNE, HANDS,      frames(3449, 3479), bent(index_finger(2, 4), middle_finger(4, 7), ring_finger(4, 7), little_finger(-2, 6), spread(7), thumb(53, 4, 4, 6)), ease(13, 10)));
    done(fingers(LINDVERNE, HANDS,      frames(3453, 3512), BLADE37, ease(14, 14)));
    done(fingers(DRACAENE,  HANDS,      frames(3451, 3480), bent(index_finger(6, 8), middle_finger(18, 19), ring_finger(30, 28), little_finger(39, 35), spread(3), thumb(48, 8, 7, 9)), ease(12, 10)));
    done(fingers(DRACAENE,  HANDS,      frames(3455, 3512), BLADE37, ease(13, 14)));
    /* The offer: palms up, fingers to the audience, thumbs outwards; Lindverne lays hers over each other to the side, Dracaene's left one shows its palm; then the bowl, and the hands close round each other at the heart. */
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3484, 3546), looks(UP), point(OWN_FRONT, OWN_FRONT, OWN_RIGHT), by(0.93), ease(16, 14)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3484, 3536), looks(UP, OWN_RIGHT), point(OWN_FRONT), ease(16, 14)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3533, 3564), looks(OWN_BACK, UP), point(UP, OWN_FRONT), ease(14, 14)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3520, 3558), looks(UP, UP, OWN_BACK), point(OWN_FRONT, OWN_FRONT, OWN_RIGHT), ease(14, 14)));
    done(fingers(ELDREDA,   HANDS,      frames(3494, 3523), bent(index_finger(9, 13), middle_finger(10, 12), ring_finger(8, 10), little_finger(5, 8), spread(2), thumb(46, 6, 6, 6)), ease(15, 10)));
    done(fingers(ELDREDA,   HANDS,      frames(3496, 3564), BOWL37, ease(16, 12)));
    done(fingers(DRACAENE,  HANDS,      frames(3506, 3564), TRAY37, ease(14, 14)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3486, 3536), looks(BACK, BACK, UP), point(RIGHT, RIGHT, RIGHT, FRONT), ease(17, 14)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3486, 3532), looks(UP, UP, FRONT), point(RIGHT, RIGHT, RIGHT, FRONT), ease(17, 14)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3482, 3532), looks(UP), point(RIGHT, RIGHT, FRONT), by(0.95), ease(16, 14)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3488, 3530), looks(OWN_FRONT, UP), point(OWN_LEFT, DOWN, OWN_FRONT), by(0.72), ease(17, 14)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3514, 3556), looks(UP, UP, OWN_BACK), point(OWN_RIGHT, OWN_RIGHT, OWN_FRONT, UP), by(0.92), ease(16, 16)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3514, 3556), looks(UP, UP, OWN_BACK), point(OWN_LEFT, OWN_LEFT, OWN_FRONT, UP), by(0.82), ease(16, 16)));
    done(fingers(ALL,       HANDS,      frames(3532, 3595), FOLD47, ease(20, 11)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3538, 3588), looks(OWN_RIGHT, OWN_RIGHT, OWN_BACK), point(UP, UP, OWN_RIGHT), ease(16, 11)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3538, 3588), looks(OWN_LEFT, OWN_LEFT, OWN_BACK), point(UP, UP, OWN_LEFT), ease(16, 11)));
    done(palm   (dancers(ELDREDA, LINDVERNE), LEFT_HAND, frames(3538, 3596), looks(OWN_RIGHT, OWN_RIGHT, OWN_BACK), point(UP, UP, OWN_RIGHT), ease(16, 10)));
    done(palm   (dancers(ELDREDA, LINDVERNE), RIGHT_HAND, frames(3538, 3596), looks(OWN_LEFT, OWN_LEFT, OWN_BACK), point(UP, UP, OWN_LEFT), ease(16, 10)));
    /* Flung open: Dracaene pushes her right palm at the audience and her left one at Lindverne, Eldreda offers, and Lindverne shows her left palm. Then all grab: the little finger first, the thumb last. */
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3576, 3610), looks(FRONT), point(UP), ease(11, 8)));
    done(fingers(DRACAENE,  HANDS,      frames(3569, 3597), bent(index_finger(-3, 6), middle_finger(12, 15), ring_finger(24, 24), little_finger(32, 30), spread(14), thumb(48, 8, 5, 6)), ease(11, 10)));
    done(fingers(DRACAENE,  HANDS,      frames(3573, 3612), FLARE37, ease(12, 10)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3571, 3596), looks(FRONT), point(UP), ease(12, 10)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3583, 3611), looks(RIGHT, RIGHT, DOWN, FRONT), point(UP, UP, RIGHT), ease(12, 10)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3584, 3614), looks(OWN_LEFT, UP), point(OWN_FRONT), ease(10, 11)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3584, 3614), looks(OWN_RIGHT, OWN_FRONT, UP), point(OWN_FRONT, OWN_LEFT), ease(10, 11)));
    done(fingers(dancers(ELDREDA, LINDVERNE), HANDS, frames(3580, 3608), bent(index_finger(7, 9), middle_finger(19, 19), ring_finger(29, 26), little_finger(35, 31), spread(10), thumb(44, 10, 7, 8)), ease(11, 10)));
    done(fingers(ELDREDA,   HANDS,      frames(3584, 3616), TRAY37, ease(12, 10)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3581, 3634), looks(RIGHT, RIGHT, FRONT), point(UP, UP, RIGHT), ease(12, 10)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3581, 3616), looks(FRONT), point(RIGHT, RIGHT, UP), ease(12, 10)));
    done(fingers(LINDVERNE, HANDS,      frames(3584, 3618), TRAY37, ease(12, 10)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3600, 3634), looks(OWN_LEFT, OWN_LEFT, OWN_BACK), point(UP), ease(10, 12)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3602, 3628), looks(OWN_RIGHT, OWN_FRONT), point(UP), ease(12, 10)));
    /* Then the left one is a fist planted on her hip, and stays on it as she hops. */
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3630, 3772), looks(OWN_BACK, OWN_BACK, OWN_RIGHT), point(OWN_RIGHT, DOWN), ease(12, 12)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3595, 3622), looks(FRONT), point(UP, UP, RIGHT), ease(9, 10)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3602, 3684), looks(FRONT), point(UP), ease(13, 12)));
    done(fingers(ELDREDA,   HANDS,      frames(3602, 3631), bent(index_finger(20, 24), middle_finger(42, 46), ring_finger(62, 65), little_finger(72, 73), thumb(40, 16, 13, 16)), ease(12, 10)));
    done(fingers(ELDREDA,   HANDS,      frames(3606, 3642), FIST37, ease(13, 12)));
    done(fingers(LINDVERNE, HANDS,      frames(3601, 3630), bent(index_finger(20, 24), middle_finger(42, 46), ring_finger(62, 65), little_finger(72, 73), thumb(40, 16, 13, 16)), ease(12, 10)));
    done(fingers(LINDVERNE, RIGHT_HAND, frames(3605, 3642), FIST37, ease(13, 12)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(3605, 3684), FIST37, ease(13, 12)));
    done(fingers(DRACAENE,  HANDS,      frames(3594, 3623), bent(index_finger(11, 21), middle_finger(37, 44), ring_finger(60, 64), little_finger(71, 72), thumb(42, 15, 12, 15)), ease(12, 10)));
    done(fingers(DRACAENE,  RIGHT_HAND, frames(3598, 3642), FIST37, ease(13, 12)));
    done(fingers(DRACAENE,  LEFT_HAND,  frames(3598, 3684), FIST37, ease(13, 12)));
    /* The finger gun, thumb up. Then the hand never turns its palm outwards on the way: the palm stays towards the head, folds down beside the ear with the finger out to the side, and turns to the audience only as the L goes up. */
    done(fingers(ALL,       RIGHT_HAND, frames(3619, 3646), bent(index_finger(7, 10, 0), middle_finger(80, 90), ring_finger(84, 88), little_finger(82, 84), thumb(57, 9, 8, 11)), ease(13, 10)));
    done(fingers(ALL,       RIGHT_HAND, frames(3621, 3704), GUN37, ease(14, 8)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3624, 3666), looks(RIGHT, RIGHT, FRONT), point(FRONT, FRONT, FRONT, LEFT), by(0.82), ease(11, 10)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3624, 3666), looks(RIGHT), point(FRONT, FRONT, FRONT, UP), by(0.82), ease(11, 10)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3624, 3666), looks(RIGHT, RIGHT, FRONT), point(FRONT, FRONT, LEFT), ease(11, 10)));
    done(palm   (ALL,       RIGHT_HAND, frames(3644, 3666), looks(OWN_LEFT, OWN_FRONT), point(UP, UP, OWN_FRONT), ease(10, 8)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3650, 3684), looks(UP, OWN_LEFT), point(OWN_RIGHT, OWN_RIGHT, UP), ease(11, 10)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3654, 3688), looks(OWN_BACK, OWN_LEFT, OWN_LEFT), point(OWN_RIGHT, OWN_RIGHT, OWN_RIGHT, UP), ease(11, 12)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3645, 3674), looks(UP, OWN_LEFT), point(OWN_RIGHT, OWN_RIGHT, UP), ease(11, 10)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3674, 3704), looks(FRONT), point(UP, UP, FRONT), ease(14, 6)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3671, 3704), looks(FRONT), point(UP, UP, FRONT), ease(14, 6)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3657, 3704), looks(FRONT), point(UP, UP, FRONT), ease(13, 6)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3618, 3682), looks(OWN_BACK, DOWN, OWN_RIGHT), point(OWN_RIGHT, OWN_RIGHT, UP), ease(12, 12)));
    /* Eldreda and Dracaene let them droop into loose fists; Lindverne keeps hers open. Then all flick open, thumbs up. */
    /* The offer: Eldreda's open palms that come together to a dish at the mouth, Lindverne's tray, Dracaene's bowl under the chin; and the hands close round each other at the heart. */
    /* Flung open: Dracaene pushes her right palm at the audience and her left one at Lindverne, Eldreda offers, and Lindverne bends her right hand back upright and shows her left palm. The hands grab into fists. */
    /* The finger gun, thumb up; it goes up, is drawn back beside the ear, finger out to the side, and up again; and the L at the audience, palm to it. */
    /* The left fist lies loose at the collarbone, elbow down. */
    /* Eldreda's arms set off sooner. */
    /* Lindverne's right arm swings across long and level, the hand in line with it. */
    /* The chest answers the hips; the ways of the hands bow, and the hands hang back behind them, but where they point or are clasped. */
    done(counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(3330, 3698), sway(TILT, -0.9, CHEST_TURNS, 1.7), ease(16, 14)));
    done(counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(3330, 3698), sway(TILT, -0.9, CHEST_TURNS, 1.7), ease(16, 14)));
    done(counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(3330, 3698), sway(TILT, -0.9, CHEST_TURNS, 1.35), ease(16, 14)));
    done(drag   (ALL,       HANDS,      frames(3330, 3546), 9, ease(12, 12)));
    done(drag   (ALL,       HANDS,      frames(3578, 3626), 9, ease(10, 10)));
    /* Before she points, the hand goes up to the crown. */
    /* ---- end of bars 37 to 40 ---- */

    /* ---- Chorus 1, bars 41 to 44, frames 3699 to 4067 ---- */
    /* ---- Bars 41 to 47 beat 3 are bars 33 to 39 beat 3 once more, 738 frames later, alike to a few centimetres. Where they stand and step is not copied from there: it stays as the dance had it for these bars (see better-than-read), and the lines of the first time come again on top of it, below. */
    /* Whoever alters a line of bars 33 to 39 alters the same one here, 738 frames later. */
    /* The free leg through the hops, half beat by half beat, as high, as far and as straight as each dancer's: gathered before the shin, shot out, drawn back. */
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3682, 3766), to(LEFT, 0.08, BACK, 0.03), ease(17, 17)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3682, 3785), to(RIGHT, 0.02), ease(17, 22)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3682, 3785), to(RIGHT, 0.022, FRONT, 0.075), ease(17, 22)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3774, 3808), to(LEFT, -0.027, UP, 0.035, FRONT, 0.066), ease(17, 17)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3786, 3820), to(LEFT, 0.033, UP, -0.032, FRONT, -0.023), ease(17, 17)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3797, 3831), to(LEFT, -0.005, UP, 0.058, FRONT, 0.071), ease(17, 17)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3809, 3843), to(LEFT, 0.031, UP, -0.055, FRONT, -0.04), ease(17, 17)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3820, 3854), to(LEFT, -0.018, UP, 0.049, FRONT, 0.06), ease(17, 17)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3832, 3866), to(LEFT, -0.03, UP, -0.041, FRONT, -0.016), ease(17, 17)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3844, 3878), to(LEFT, -0.03, UP, 0.036, FRONT, -0.021), ease(17, 17)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(3855, 3889), to(LEFT, -0.049, UP, 0, FRONT, -0.058), ease(17, 17)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3763, 3797), to(LEFT, 0.045, UP, 0.018, FRONT, 0.013), ease(17, 17)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3771, 3805), to(LEFT, 0.01, UP, 0.031, FRONT, 0.074), ease(17, 17)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3786, 3820), to(LEFT, 0.055, UP, 0.005, FRONT, 0.066), ease(17, 17)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3794, 3828), to(LEFT, -0.012, UP, 0.067, FRONT, 0.1), ease(17, 17)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3809, 3843), to(LEFT, 0.068, UP, 0.003, FRONT, 0.078), ease(17, 17)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3817, 3851), to(LEFT, -0.05, UP, 0.075, FRONT, 0.115), ease(17, 17)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3832, 3866), to(LEFT, 0.035, UP, -0.004, FRONT, 0.065), ease(17, 17)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3844, 3878), to(LEFT, 0.065, UP, 0.022, FRONT, 0.074), ease(17, 17)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3855, 3889), to(LEFT, 0.079, UP, 0.017, FRONT, 0.1), ease(17, 17)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3763, 3797), to(LEFT, 0.03, UP, -0.011, FRONT, -0.001), ease(17, 17)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3774, 3808), to(LEFT, -0.016, UP, 0.042, FRONT, 0.021), ease(17, 17)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3786, 3820), to(LEFT, 0.062, UP, -0.032, FRONT, 0.025), ease(17, 17)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3797, 3831), to(LEFT, -0.037, UP, 0.079, FRONT, 0.05), ease(17, 17)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3809, 3843), to(LEFT, 0.05, UP, -0.035, FRONT, 0.036), ease(17, 17)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3820, 3854), to(LEFT, -0.022, UP, 0.046, FRONT, 0.037), ease(17, 17)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3844, 3878), to(LEFT, 0.079, UP, 0.043, FRONT, -0.006), ease(17, 17)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(3855, 3889), to(LEFT, 0.017, UP, 0.014, FRONT, -0.06), ease(17, 17)));
    /* On the last hop her hips come a little less far up than read: nothing would push her there so fast. */
    done(place  (ELDREDA,   HIPS,       frames(3842, 3866), to(DOWN, 0.02), ease(12, 12)));
    /* Dracaene stands on a nearly straight leg, and the first kick swings from it. */
    /* The wide stances: Dracaene's feet as far apart as her dancer's, and nobody sits deeper in her knees than the dancers. */
    done(place  (DRACAENE,  RIGHT_LEG,  frames(3872, 3984), to(LEFT, 0.03), ease(8, 14)));
    done(place  (ALL,       HIPS,       frames(3890, 3920), to(UP, 0.022), ease(12, 12)));
    done(place  (ALL,       HIPS,       frames(3938, 3968), to(UP, 0.02), ease(12, 12)));
    /* Eldreda's back kick: the knees stay close, the shin folds up behind her. */
    done(place  (ELDREDA,   LEFT_LEG,   frames(3963, 4002), to(RIGHT, 0.07, UP, 0.03), ease(12, 20)));
    done(place  (ELDREDA,   HIPS,       frames(3954, 3986), to(RIGHT, 0.04, BACK, 0.04), ease(15, 16)));
    done(place  (DRACAENE,  HIPS,       frames(3958, 3988), to(DOWN, 0.02), ease(14, 14)));
    done(place  (LINDVERNE, LEFT_LEG,   frames(3968, 4000), to(LEFT, 0.07), ease(12, 14)));
    done(place  (LINDVERNE, LEFT_LEG,   frames(3984, 4014), to(UP, 0.06), ease(14, 12)));
    /* Drawn in behind, the right foot stays off the floor as the dancers' does, and the knee does not bend anew. */
    done(place  (ALL,       RIGHT_LEG,  frames(4019, 4060), to(UP, 0.055), ease(12, 12)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(4014, 4064), to(UP, 0.1, LEFT, 0.02), ease(14, 16)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(4006, 4032), to(RIGHT, 0.1, DOWN, 0.05), ease(12, 13)));
    done(place  (ALL,       HIPS,       frames(4022, 4058), to(UP, 0.022), ease(12, 12)));
    /* Lindverne lifts her own left knee before her. */
    done(place  (LINDVERNE, LEFT_LEG,   frames(4052, 4078), to(FRONT, 0.12, UP, 0.1), ease(12, 13)));
    /* At the end of each kick the toes come up, as the dancers' do. */
    done(roll   (ELDREDA,   RIGHT_FOOT, frames(3779, 3797), over(TOES_UP, 26), ease(9, 9)));
    done(roll   (ELDREDA,   RIGHT_FOOT, frames(3802, 3820), over(TOES_UP, 26), ease(9, 9)));
    done(roll   (ELDREDA,   RIGHT_FOOT, frames(3828, 3848), over(TOES_UP, 28), ease(10, 10)));
    done(roll   (LINDVERNE, RIGHT_FOOT, frames(3778, 3796), over(TOES_UP, 15), ease(9, 9)));
    done(roll   (LINDVERNE, RIGHT_FOOT, frames(3801, 3819), over(TOES_UP, 15), ease(9, 9)));
    done(roll   (LINDVERNE, RIGHT_FOOT, frames(3829, 3847), over(TOES_UP, 15), ease(9, 9)));
    done(roll   (DRACAENE,  RIGHT_FOOT, frames(3780, 3798), over(TOES_UP, 20), ease(9, 9)));
    done(roll   (DRACAENE,  RIGHT_FOOT, frames(3802, 3820), over(TOES_UP, 20), ease(9, 9)));
    done(roll   (DRACAENE,  RIGHT_FOOT, frames(3823, 3841), over(TOES_UP, 20), ease(9, 9)));
    done(roll   (DRACAENE,  RIGHT_FOOT, frames(3844, 3862), over(TOES_UP, 10), ease(9, 9)));
    /* Arms. The L is aimed at the audience with a long arm, at the height of the eyes. It stands beside the face, so that she peeps past it; Eldreda's further out, beside her head. */
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(3684, 3778), about(LEFT, -7), ease(14, 16)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(3684, 3778), about(UP, 19), ease(14, 16)));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(3684, 3778), about(LEFT, -13), ease(14, 16)));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(3684, 3778), about(UP, 13), ease(14, 16)));
    done(turn   (LINDVERNE, RIGHT_ARM,  frames(3684, 3778), about(LEFT, -5), ease(14, 16)));
    done(turn   (LINDVERNE, RIGHT_ARM,  frames(3684, 3778), about(UP, 14), ease(14, 16)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3744, 3784), to(RIGHT, 0.07, UP, 0.03, FRONT, 0.16), ease(22, 16)));
    /* The left hand rests at the back of the waist while she aims; the video hides it behind her, and the reading had it wave about there. */
    done(take   (DRACAENE,  LEFT_ARM,   frames(3684, 3776), done_in(frames(3684, 3776)), done_by(ELDREDA), ease(16, 20)));
    /* The finger guns roll before the left shoulder, up at the chin and an open arm's length before her. */
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(3778, 3864), about(OWN_FRONT, 8), ease(10, 12)));
    done(place  (ELDREDA,   ARMS,       frames(3774, 3864), to(UP, 0.075, RIGHT, 0.04, FRONT, 0.03), ease(14, 12)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3774, 3864), to(UP, 0.075, RIGHT, 0.03), ease(14, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3774, 3864), to(UP, 0.01, RIGHT, 0.09, FRONT, 0.06), ease(14, 12)));
    done(place  (DRACAENE,  ARMS,       frames(3774, 3864), to(UP, 0.03, RIGHT, 0.03), ease(14, 12)));
    /* To the sky: Lindverne's arm goes over her head as early as her dancer's. */
    done(earlier(LINDVERNE, RIGHT_ARM,  frames(3852, 3896), 5, at(frame(3871))));
    /* On its way to the sky the arm passes over the head and not across the eyes. */
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3854, 3880), to(UP, 0.13), ease(13, 13)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3849, 3873), to(DOWN, 0.03), ease(12, 12)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3859, 3880), to(UP, 0.1), ease(10, 11)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3856, 3876), to(DOWN, 0.09, FRONT, 0.05), ease(10, 10)));
    /* And again over the head from the crossed hands, on time. */
    done(earlier(ALL,       RIGHT_ARM,  frames(3942, 3988), 3, at(frame(3961))));
    done(earlier(LINDVERNE, LEFT_ARM,   frames(3946, 3988), 4, at(frame(3966))));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3946, 3994), to(UP, 0.14, FRONT, 0.05, LEFT, 0.03), ease(14, 14)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3948, 3976), to(UP, 0.035), ease(12, 15)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3946, 3988), to(UP, 0.09, LEFT, 0.03, BACK, 0.02), ease(12, 18)));
    /* The left palm is pushed away at the height of the waist with a long arm, not down at the skirt. */
    done(place  (ELDREDA,   LEFT_ARM,   frames(3912, 3942), to(LEFT, 0.07, UP, 0.05), ease(11, 10)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3912, 3942), to(LEFT, 0.07, UP, 0.08), ease(11, 10)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3912, 3942), to(LEFT, 0.07, UP, 0.13), ease(11, 10)));
    /* Then both are crossed and pressed down, well before her. */
    done(turn   (ELDREDA,   LEFT_ARM,   frames(3914, 3960), about(OWN_FRONT, -22), ease(14, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(3914, 3960), about(OWN_FRONT, 26), ease(14, 12)));
    done(place  (ELDREDA,   ARMS,       frames(3932, 3958), to(LEFT, 0.08, FRONT, 0.16, DOWN, 0.03), ease(11, 11)));
    done(place  (LINDVERNE, ARMS,       frames(3932, 3958), to(FRONT, 0.18, DOWN, 0.01), ease(11, 11)));
    done(place  (DRACAENE,  ARMS,       frames(3932, 3960), to(FRONT, 0.08, UP, 0.03), ease(11, 11)));
    /* "Stop, no further": the crossed hands push away before the ribs and not before the belly, one hand upright; Dracaene's under her chin. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3922, 3960), to(UP, 0.14, FRONT, 0.03), ease(14, 14)));
    /* The right wrist comes to lie upon the left one. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3931, 3957), to(DOWN, 0.11, FRONT, 0.02), ease(13, 11)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3922, 3960), to(UP, 0.09, FRONT, 0.07, LEFT, 0.07), ease(14, 14)));
    /* Lindverne's upper hand stays at the shoulder, clear of the lower one, and goes down into the crossing only from 3936 on. */
    done(place  (LINDVERNE, LEFT_ARM,   frames(3922, 3960), to(DOWN, 0.055, FRONT, 0.1), ease(14, 14)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3916, 3944), to(UP, 0.05), ease(9, 8)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3934, 3960), to(DOWN, 0.055, FRONT, 0.1), ease(9, 14)));
    done(place  (LINDVERNE, ARMS,       frames(3926, 3960), to(UP, 0.04), ease(13, 13)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3922, 3960), to(UP, 0.055, BACK, 0.04), ease(14, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3922, 3960), to(UP, 0.05, LEFT, 0.03), ease(14, 14)));
    /* As the first time: the upper arm rolls off the chest, the hands stay. */
    done(turn   (ELDREDA,   CHEST,      frames(3910, 3946), about(UP, 5), ease(12, 12)));
    done(turn   (ELDREDA,   LEFT_ARM,   frames(3910, 3946), about(LEFT, -15), ease(12, 12)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3910, 3946), to(DOWN, 0.08, BACK, 0.03, RIGHT, 0.03), ease(12, 12)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3910, 3946), to(RIGHT, 0.02, FRONT, 0.01), ease(12, 12)));
    /* One long line: the arm that is opened lies as high as the shoulder. */
    done(place  (ELDREDA,   LEFT_ARM,   frames(3960, 3994), to(UP, 0.06, RIGHT, 0.02), ease(11, 14)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(3952, 3994), to(UP, 0.1), ease(11, 16)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(3960, 3992), to(UP, 0.05), ease(11, 14)));
    /* Arms open to the audience: Eldreda's low and wide, Dracaene's at the shoulder, Lindverne's higher. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3998, 4030), to(LEFT, 0.03, UP, 0.08), ease(12, 13)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3998, 4030), to(RIGHT, 0.02, UP, 0.03), ease(12, 13)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3984, 4010), to(UP, 0.08, LEFT, 0.03), ease(11, 12)));
    done(place  (dancers(LINDVERNE, DRACAENE), ARMS, frames(3998, 4030), to(UP, 0.05), ease(12, 13)));
    /* The fists at the cheeks, Dracaene's and Lindverne's beside the shoulders. */
    done(place  (ELDREDA,   LEFT_ARM,   frames(4020, 4054), to(UP, 0.03, RIGHT, 0.02, FRONT, 0.06), ease(11, 12)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4020, 4054), to(DOWN, 0.01, LEFT, 0.05, FRONT, 0.05), ease(11, 12)));
    done(place  (DRACAENE,  ARMS,       frames(4020, 4054), to(UP, 0.03, FRONT, 0.02), ease(11, 12)));
    done(place  (LINDVERNE, ARMS,       frames(4020, 4054), to(UP, 0.05), ease(11, 12)));
    /* The bow of Eldreda, from hips and chest with her face up, and all arms out to the audience, palms open; bars 45 to 48 take over from 4068 to 4088. */
    /* They run on the spot on longer legs, and hop on each beat. */
    done(place  (LINDVERNE, HIPS,       frames(4062, 4200), to(UP, 0.015), ease(14, 16)));
    done(place  (DRACAENE,  HIPS,       frames(4062, 4200), to(UP, 0.02), ease(14, 16)));
    done(turn   (ELDREDA,   CHEST,      frames(4050, 4084), about(OWN_LEFT, -12), ease(12, 16)));
    done(turn   (ELDREDA,   HEAD,       frames(4050, 4086), about(OWN_LEFT, 14), ease(12, 16)));
    /* Eldreda's finger guns: the hand that is up is well over the other one, and further from it. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3790, 3810), to(LEFT, 0.09, UP, 0.05), ease(9, 9)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3790, 3810), to(RIGHT, 0.05), ease(9, 9)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3812, 3832), to(LEFT, 0.09, UP, 0.05), ease(9, 9)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3812, 3832), to(RIGHT, 0.05), ease(9, 9)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3833, 3853), to(LEFT, 0.09, UP, 0.05), ease(9, 9)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3833, 3853), to(RIGHT, 0.05), ease(9, 9)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3779, 3797), to(UP, 0.05), ease(8, 8)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3800, 3818), to(UP, 0.05), ease(8, 8)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3821, 3839), to(UP, 0.05), ease(8, 8)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(3840, 3858), to(UP, 0.05), ease(8, 8)));
    /* From over the head the hand goes past the back of it, and not across brow and eyes. */
    done(place  (LINDVERNE, RIGHT_ARM,  frames(3966, 3992), to(UP, 0.1, BACK, 0.07, LEFT, 0.04), ease(12, 11)));
    /* Dracaene's right hand comes up before the belly, not beside the hip. */
    done(place  (DRACAENE,  RIGHT_ARM,  frames(3984, 4008), to(RIGHT, 0.03, UP, 0.03, FRONT, 0.06), ease(12, 10)));
    /* The fists stand right under the chin, the mouth free. */
    done(place  (ELDREDA,   ARMS,       frames(4018, 4046), to(DOWN, 0.005, FRONT, 0.05), ease(12, 10)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4018, 4046), to(LEFT, 0.005), ease(12, 12)));
    /* The L is struck with the dancers: out of the throw the hand goes down outside the head, long, and not across the face. */
    /* Out of the L the arm swings across high and long. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(3758, 3784), to(UP, 0.12, RIGHT, 0.06), ease(11, 11)));
    /* Hands. `ell`: index finger up, thumb far out. `flat`: fingers together, pushing. `loose`: a small soft fist. */
    done(fingers(ALL,       RIGHT_HAND, frames(3684, 3778), ELL, ease(10, 12)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3684, 3776), looks(FRONT), point(UP, UP, UP, LEFT), ease(12, 14)));
    /* The L leans outwards with the arm, as the dancers'. */
    done(palm   (dancers(ELDREDA, DRACAENE), RIGHT_HAND, frames(3684, 3776), looks(FRONT), point(UP, UP, LEFT), ease(12, 14)));
    done(fingers(ALL,       HANDS,      frames(3766, 3870), POINT, ease(14, 14)));
    /* The right gun shows its back to the audience, the left one its palm. Each swings from the wrist: up at the chin, level as it is thrown out. */
    done(palm   (ALL,       RIGHT_HAND, frames(3778, 3864), looks(BACK, RIGHT), point(UP, UP, RIGHT), by(0.6), ease(14, 12)));
    done(palm   (dancers(LINDVERNE, DRACAENE), LEFT_HAND, frames(3778, 3864), looks(FRONT), point(UP, UP, RIGHT), by(0.6), ease(14, 12)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3778, 3864), looks(FRONT), point(UP), by(0.6), ease(14, 12)));
    done(palm   (dancers(LINDVERNE, DRACAENE), RIGHT_HAND, frames(3774, 3794), looks(BACK), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), RIGHT_HAND, frames(3794, 3815), looks(BACK), point(RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), RIGHT_HAND, frames(3815, 3836), looks(BACK), point(RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), RIGHT_HAND, frames(3835, 3857), looks(BACK), point(RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), LEFT_HAND, frames(3782, 3802), looks(FRONT), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), LEFT_HAND, frames(3802, 3822), looks(FRONT), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (dancers(LINDVERNE, DRACAENE), LEFT_HAND, frames(3822, 3843), looks(FRONT), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3802, 3824), looks(BACK), point(RIGHT, UP), ease(9, 9)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3824, 3847), looks(BACK), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3846, 3868), looks(BACK), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3808, 3830), looks(FRONT), point(UP, RIGHT), ease(9, 9)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3832, 3854), looks(FRONT), point(UP, RIGHT), ease(9, 9)));
    /* The left hand comes to rest at the waist: soft fists, Lindverne's fingers hang. */
    done(fingers(dancers(ELDREDA, DRACAENE), LEFT_HAND, frames(3854, 3916), LOOSE, ease(18, 14)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(3854, 3916), SLACK, ease(18, 14)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3860, 3910), looks(LEFT, BACK), point(DOWN, DOWN, LEFT), by(0.7), ease(12, 12)));
    /* Up into the sky; Eldreda and Lindverne point until about 3906, Dracaene closes the hand over her head before. */
    done(fingers(dancers(ELDREDA, LINDVERNE), RIGHT_HAND, frames(3860, 3920), ELL, ease(14, 14)));
    done(fingers(DRACAENE,  RIGHT_HAND, frames(3860, 3908), ELL, ease(14, 14)));
    done(palm   (dancers(ELDREDA, LINDVERNE), RIGHT_HAND, frames(3868, 3912), looks(FRONT), point(UP, UP, LEFT), by(0.8), ease(10, 12)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3868, 3902), looks(FRONT), point(LEFT, UP), by(0.9), ease(10, 14)));
    /* The fingers curl one after another, the little one first, and open again the same way. */
    done(fingers(DRACAENE,  RIGHT_HAND, frames(3890, 3920), bent(ring_finger(62, 72), little_finger(64, 72)), ease(14, 14)));
    done(fingers(DRACAENE,  RIGHT_HAND, frames(3893, 3938), LOOSE, ease(14, 14)));
    done(fingers(ELDREDA,   RIGHT_HAND, frames(3900, 3940), LOOSE, ease(14, 12)));
    done(fingers(LINDVERNE, RIGHT_HAND, frames(3897, 3926), LOOSE, by(0.8), ease(13, 13)));
    done(fingers(LINDVERNE, RIGHT_HAND, frames(3908, 3956), FLAT, ease(16, 12)));
    done(fingers(ELDREDA,   RIGHT_HAND, frames(3921, 3964), FLAT, ease(14, 20)));
    done(fingers(DRACAENE,  RIGHT_HAND, frames(3918, 3964), FLAT, ease(14, 20)));
    /* The left palm is pushed across, fingers together, and stays so until the arm has opened to the other side. */
    done(fingers(dancers(ELDREDA, DRACAENE), LEFT_HAND, frames(3898, 3992), FLAT, ease(16, 14)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(3898, 3984), FLAT, ease(16, 14)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3910, 3962), looks(DOWN, FRONT, LEFT), point(LEFT, UP), ease(13, 8)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3910, 3940), looks(LEFT, DOWN, FRONT), point(LEFT, UP, UP), ease(13, 11)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3930, 3962), looks(FRONT, FRONT, DOWN, LEFT), point(UP, UP, LEFT), ease(13, 8)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3910, 3957), looks(DOWN, FRONT), point(LEFT, LEFT, UP), ease(13, 9)));
    /* The right hand stands upright, palm to the audience, as it comes down over the left. */
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3916, 3956), looks(FRONT, FRONT, RIGHT), point(UP), ease(12, 8)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3916, 3946), looks(FRONT, UP), point(UP, UP, LEFT), ease(12, 9)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3918, 3957), looks(FRONT), point(UP), by(0.85), ease(12, 11)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3939, 3959), looks(FRONT, DOWN), point(RIGHT, UP), ease(9, 9)));
    /* Over the head the hand hangs from the wrist, Dracaene's straight down, and the left palm pushes down and out to the side. */
    done(fingers(ALL,       RIGHT_HAND, frames(3942, 4002), SLACK, ease(18, 14)));
    done(bend   (ELDREDA,   RIGHT_HAND, frames(3952, 3984), wrist(PALM, 40), ease(12, 13)));
    done(bend   (DRACAENE,  RIGHT_HAND, frames(3948, 3982), wrist(PALM, 65), ease(11, 13)));
    done(bend   (LINDVERNE, RIGHT_HAND, frames(3954, 3984), wrist(PALM, 25), ease(11, 13)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3955, 3990), looks(RIGHT, DOWN, FRONT), point(RIGHT, UP), ease(11, 14)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3952, 3986), looks(DOWN, BACK), point(RIGHT), ease(11, 12)));
    /* Loose fists, the little finger first. */
    /* This time Eldreda's and Dracaene's hands only go soft and never shut. */
    done(fingers(dancers(ELDREDA, DRACAENE), HANDS, frames(3968, 4008), SLACK, ease(16, 13)));
    done(fingers(LINDVERNE, HANDS,      frames(3968, 4006), LOOSE, by(0.8), ease(16, 13)));
    /* Open to the audience: Eldreda's fingers down, thumbs out; the other two's out to the sides, thumbs up. */
    done(fingers(ALL,       HANDS,      frames(3987, 4036), OPEN, ease(22, 16)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(3998, 4030), looks(FRONT), point(DOWN, DOWN, LEFT), ease(12, 13)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3998, 4030), looks(FRONT), point(DOWN, DOWN, RIGHT), ease(12, 13)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(4001, 4030), looks(FRONT, FRONT, RIGHT), point(LEFT), ease(11, 13)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3998, 4030), looks(FRONT), point(RIGHT), ease(12, 13)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(4000, 4028), looks(FRONT), point(LEFT, UP), ease(11, 12)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(3998, 4028), looks(FRONT), point(RIGHT), ease(12, 12)));
    /* Closing again: the little finger leads, the index finger comes last. */
    done(fingers(ALL,       HANDS,      frames(4013, 4056), bent(ring_finger(62, 72), little_finger(64, 72)), ease(14, 17)));
    done(fingers(dancers(ELDREDA, DRACAENE), HANDS, frames(4017, 4060), LOOSE, ease(16, 19)));
    done(fingers(LINDVERNE, HANDS,      frames(4017, 4056), LOOSE, ease(16, 17)));
    /* The open palms; bars 45 to 48 take over. */
    done(bend   (DRACAENE,  HANDS,      frames(4046, 4087), wrist(BACK, 18, THUMB, 0, OUT, 78), ease(16, 19)));
    done(bend   (ELDREDA,   HANDS,      frames(4046, 4087), wrist(BACK, 34, THUMB, 0, OUT, 80), ease(16, 19)));
    done(bend   (LINDVERNE, HANDS,      frames(4036, 4087), wrist(BACK, 34, THUMB, 0, OUT, 80), ease(11, 19)));
    done(fingers(dancers(ELDREDA, DRACAENE), HANDS, frames(4036, 4087), OFFER, ease(24, 19)));
    done(fingers(LINDVERNE, HANDS,      frames(4032, 4087), OFFER, ease(23, 19)));
    /* Out of the aim the right hand folds with its back to the audience, and Eldreda's left gun swings up from below, finger down. */
    done(palm   (LINDVERNE, RIGHT_HAND, frames(3756, 3782), looks(RIGHT, BACK), point(UP), ease(10, 9)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(3763, 3785), looks(BACK), point(DOWN), ease(10, 9)));
    /* Stretched out level the hand lies with its back up, the thumb below. */
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3955, 3980), looks(RIGHT, DOWN, FRONT), point(RIGHT, UP), ease(11, 12)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3964, 3994), looks(DOWN, DOWN, BACK, RIGHT), point(RIGHT, RIGHT, UP), ease(13, 12)));
    /* The fists are laid back at the wrist, knuckles to the audience, the palm to herself; then the forearms roll down, the backs of the hands ahead. */
    done(bend   (ELDREDA,   RIGHT_HAND, frames(4016, 4044), wrist(BACK, 50, OUT, 45, THUMB, 0), ease(14, 10)));
    done(bend   (ELDREDA,   LEFT_HAND,  frames(4016, 4044), wrist(BACK, 50, OUT, 45, THUMB, 0), ease(14, 10)));
    done(bend   (DRACAENE,  RIGHT_HAND, frames(4016, 4046), wrist(BACK, 50, OUT, 45, THUMB, 0), ease(12, 10)));
    done(bend   (DRACAENE,  LEFT_HAND,  frames(4016, 4046), wrist(BACK, 50, OUT, 45, THUMB, 0), ease(12, 10)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(4016, 4046), looks(BACK, UP, RIGHT), point(UP, FRONT), ease(14, 10)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(4016, 4050), looks(OWN_FRONT, UP), point(OWN_LEFT, UP), ease(12, 10)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(4037, 4056), looks(BACK, DOWN), point(RIGHT, RIGHT, UP), ease(10, 9)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(4037, 4056), looks(BACK, DOWN), point(LEFT), ease(10, 9)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(4037, 4055), looks(BACK, DOWN), point(RIGHT, RIGHT, UP), ease(9, 9)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(4037, 4055), looks(BACK, DOWN), point(LEFT), ease(9, 9)));
    /* Lindverne's finger folds in too, before it flicks out as a gun. */
    done(fingers(LINDVERNE, RIGHT_HAND, frames(3753, 3785), bent(index_finger(56, 66)), ease(12, 12)));
    /* Dracaene's hands hang loosely with their backs to the audience before they open. */
    done(palm   (DRACAENE,  LEFT_HAND,  frames(3978, 4006), looks(BACK, LEFT), point(DOWN, DOWN, LEFT), ease(11, 10)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(3996, 4012), looks(BACK), point(RIGHT, UP), ease(8, 8)));
    /* The chest answers the hips, the hands go in bows and hang behind; where a hand points or touches it does not drag. */
    done(counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(3704, 4064), sway(CHEST_TURNS, 1.5), ease(20, 20)));
    done(counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(3704, 4064), sway(CHEST_TURNS, 1.7), ease(20, 20)));
    done(counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(3704, 4064), sway(CHEST_TURNS, 1.4), ease(20, 20)));
    done(curve  (ALL,       ARMS,       frames(3768, 4064), 0.17, ease(12, 12)));
    done(drag   (ALL,       HANDS,      frames(3772, 3874), 7, ease(12, 10)));
    done(drag   (ALL,       HANDS,      frames(3904, 4064), 10, ease(12, 10)));
    /* They look at the audience; Lindverne's chin goes up wherever her dancer's does, that sets her apart from the other two. */
    done(look   (ELDREDA,   HEAD,       frames(3684, 3874), AUDIENCE, face_beside(RIGHT, 6, UP, 3), ease(15, 14)));
    done(look   (DRACAENE,  HEAD,       frames(3684, 3874), AUDIENCE, face_beside(RIGHT, 26, UP, 3), ease(15, 14)));
    done(look   (LINDVERNE, HEAD,       frames(3684, 3784), AUDIENCE, face_beside(RIGHT, 16, UP, 3), ease(15, 16)));
    done(look   (LINDVERNE, HEAD,       frames(3723, 3784), AUDIENCE, face_beside(RIGHT, 22, UP, 3), ease(14, 16)));
    done(look   (DRACAENE,  HEAD,       frames(3723, 3784), AUDIENCE, face_beside(RIGHT, 32, UP, 3), ease(14, 16)));
    done(look   (LINDVERNE, HEAD,       frames(3772, 3866), AUDIENCE, face_beside(RIGHT, 22, UP, 20), ease(14, 14)));
    done(look   (ELDREDA,   HEAD,       frames(3864, 3914), AUDIENCE, face_beside(LEFT, 26, UP, 8), ease(12, 12)));
    done(look   (DRACAENE,  HEAD,       frames(3864, 3920), AUDIENCE, face_beside(UP, 6), ease(12, 12)));
    done(look   (LINDVERNE, HEAD,       frames(3858, 3918), AUDIENCE, face_beside(UP, 5), ease(12, 12)));
    done(look   (dancers(ELDREDA, DRACAENE), HEAD, frames(3908, 3944), AUDIENCE, face_beside(LEFT, 14, UP, 4), ease(12, 12)));
    done(look   (LINDVERNE, HEAD,       frames(3910, 3946), AUDIENCE, face_beside(UP, 16), ease(12, 12)));
    done(look   (dancers(ELDREDA, DRACAENE), HEAD, frames(3932, 3998), AUDIENCE, face_beside(UP, 6), ease(12, 12)));
    done(look   (LINDVERNE, HEAD,       frames(3956, 3990), AUDIENCE, face_beside(UP, 25), ease(12, 12)));
    done(look   (ELDREDA,   HEAD,       frames(3990, 4060), AUDIENCE, face_beside(UP, 6), ease(12, 12)));
    done(look   (DRACAENE,  HEAD,       frames(3990, 4067), AUDIENCE, face_beside(UP, 3), ease(12, 12)));
    done(look   (LINDVERNE, HEAD,       frames(3994, 4034), AUDIENCE, face_beside(RIGHT, 20, UP, 22), ease(12, 13)));
    done(look   (LINDVERNE, HEAD,       frames(4024, 4050), AUDIENCE, face_beside(UP, 2), ease(11, 11)));
    done(look   (LINDVERNE, HEAD,       frames(4040, 4087), AUDIENCE, face_beside(UP, 22), ease(9, 19)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(4081, 4105), to(UP, 0.08, BACK, 0.02, LEFT, 0.05), ease(12, 12)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(4128, 4152), to(UP, 0.065, BACK, 0.02, LEFT, 0.05), ease(12, 12)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(4175, 4200), to(UP, 0.045, BACK, 0.02), ease(12, 13)));
    /* The free foot as high as the dancer's; and before bar 41 they hop once more on the standing leg. */
    done(place  (LINDVERNE, RIGHT_LEG,  frames(4254, 4271), to(UP, 0.05), ease(8, 9)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(4271, 4289), to(UP, 0.05), ease(8, 10)));
    done(place  (DRACAENE,  HIPS,       frames(4284, 4312), to(DOWN, 0.014), ease(14, 14)));
    done(turn   (LINDVERNE, CHEST,      frames(4068, 4110), about(OWN_LEFT, 8), ease(19, 16)));
    /* With the arms spread she hangs over to one side, shoulders aslant, until the free foot is drawn in. */
    done(turn   (ELDREDA,   CHEST,      frames(4204, 4244), about(FRONT, 4), ease(14, 14)));
    done(turn   (LINDVERNE, HEAD,       frames(4275, 4306), about(OWN_LEFT, 4), ease(9, 9)));
    done(turn   (ELDREDA,   HEAD,       frames(4278, 4322), about(OWN_LEFT, 8), ease(12, 14)));
    /* The arms by the dancers' own curves: each axis goes from turning point to turning point, the second time by the second time's. */
    /* Over the head the arms are turned out about their length, so that the hands can lie back with the palm up. */
    done(turn   (ALL,       RIGHT_ARM,  frames(4114, 4196), about(UP, -30), ease(22, 18)));
    done(turn   (ELDREDA,   LEFT_ARM,   frames(4114, 4196), about(UP, 42), ease(22, 18)));
    done(turn   (dancers(LINDVERNE, DRACAENE), LEFT_ARM, frames(4114, 4196), about(UP, 30), ease(22, 18)));
    /* One way for each hand, by the dancers' second time. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4046, 4070), to(LEFT, 0.009, UP, 0.021, FRONT, 0.105), ease(16, 8)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4062, 4078), to(LEFT, 0.016, UP, -0.025, FRONT, 0.126), ease(8, 8)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4070, 4086), to(LEFT, 0.054, UP, -0.009, FRONT, 0.08), ease(8, 8)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4078, 4094), to(LEFT, 0.028, UP, 0.023, FRONT, 0.005), ease(8, 8)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4086, 4102), to(LEFT, 0.044, UP, 0.073, FRONT, -0.002), ease(8, 8)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4094, 4111), to(LEFT, 0.027, UP, 0.03, FRONT, -0.01), ease(8, 9)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4102, 4119), to(LEFT, 0.051, UP, 0.036, FRONT, -0.034), ease(9, 8)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4111, 4129), to(LEFT, 0.112, UP, 0.146, FRONT, 0.008), ease(8, 10)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4119, 4137), to(LEFT, 0.236, UP, 0.187, FRONT, 0.083), ease(10, 8)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4129, 4152), to(LEFT, 0.227, UP, 0.191, FRONT, 0.014), ease(8, 15)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4137, 4162), to(LEFT, 0.237, UP, 0.153, FRONT, -0.02), ease(15, 10)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4152, 4171), to(LEFT, 0.184, UP, 0.154, FRONT, -0.063), ease(10, 9)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4162, 4183), to(LEFT, 0.155, UP, 0.016, FRONT, -0.031), ease(9, 12)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4171, 4198), to(LEFT, 0.099, UP, 0.052, FRONT, -0.097), ease(12, 15)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4208, 4235), to(LEFT, 0.036, UP, 0.035, FRONT, -0.036), ease(8, 19)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4216, 4243), to(LEFT, 0.057, UP, 0.067, FRONT, -0.009), ease(19, 8)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4226, 4254), to(LEFT, 0.014, UP, 0.046, FRONT, 0.091), ease(14, 14)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4240, 4266), to(LEFT, 0.11, UP, 0.04, FRONT, 0.032), ease(14, 12)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4254, 4280), to(LEFT, -0.022, UP, 0.015, FRONT, 0.01), ease(12, 14)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4266, 4298), to(LEFT, -0.037, UP, -0.006, FRONT, 0.012), ease(14, 18)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4046, 4070), to(LEFT, -0.035, UP, 0.013, FRONT, 0.132), ease(16, 8)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4062, 4078), to(LEFT, -0.035, UP, 0.007, FRONT, 0.156), ease(8, 8)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4070, 4087), to(LEFT, -0.048, UP, -0.003, FRONT, 0.065), ease(8, 9)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4078, 4097), to(LEFT, -0.031, UP, 0.044, FRONT, 0.008), ease(9, 10)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4087, 4113), to(LEFT, -0.049, UP, 0.084, FRONT, -0.022), ease(10, 16)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4097, 4122), to(LEFT, -0.068, UP, 0.071, FRONT, -0.029), ease(16, 9)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4113, 4130), to(LEFT, -0.214, UP, 0.289, FRONT, 0.047), ease(9, 8)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4122, 4139), to(LEFT, -0.361, UP, 0.285, FRONT, 0.027), ease(8, 9)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4130, 4148), to(LEFT, -0.226, UP, 0.274, FRONT, -0.086), ease(9, 9)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4139, 4158), to(LEFT, -0.28, UP, 0.225, FRONT, -0.093), ease(9, 10)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4148, 4173), to(LEFT, -0.195, UP, 0.233, FRONT, -0.146), ease(10, 15)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4158, 4187), to(LEFT, -0.19, UP, 0.038, FRONT, -0.122), ease(15, 14)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4173, 4196), to(LEFT, -0.095, UP, 0.049, FRONT, -0.076), ease(14, 9)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4187, 4210), to(LEFT, 0, UP, 0.041, FRONT, 0.039), ease(9, 14)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4168, 4206), to(RIGHT, 0.05), ease(14, 14)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(4168, 4206), to(LEFT, 0.04), ease(14, 14)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4196, 4223), to(LEFT, -0.029, UP, 0.041, FRONT, 0.011), ease(14, 13)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4210, 4237), to(LEFT, -0.303, UP, 0.021, FRONT, 0.079), ease(13, 14)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4226, 4254), to(LEFT, -0.084, UP, 0.049, FRONT, 0.036), ease(14, 14)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4240, 4266), to(LEFT, -0.048, UP, 0.043, FRONT, -0.034), ease(14, 12)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4254, 4280), to(LEFT, 0.055, UP, 0.002, FRONT, -0.053), ease(12, 14)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(4266, 4298), to(LEFT, 0.008, UP, -0.01, FRONT, 0.028), ease(14, 18)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4046, 4070), to(LEFT, -0.052, UP, -0.004, FRONT, 0.031), ease(16, 8)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4062, 4078), to(LEFT, 0.011, UP, -0.098, FRONT, 0.08), ease(8, 8)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4070, 4087), to(LEFT, -0.011, UP, -0.04, FRONT, 0.026), ease(8, 9)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4078, 4105), to(LEFT, 0.048, UP, -0.001, FRONT, -0.028), ease(9, 18)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4087, 4116), to(LEFT, 0.094, UP, -0.021, FRONT, -0.019), ease(18, 11)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4105, 4130), to(LEFT, 0.209, UP, 0.319, FRONT, 0.123), ease(11, 14)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4116, 4139), to(LEFT, 0.348, UP, 0.266, FRONT, 0.102), ease(14, 9)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4130, 4149), to(LEFT, 0.263, UP, 0.295, FRONT, -0.033), ease(9, 10)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4139, 4160), to(LEFT, 0.324, UP, 0.224, FRONT, -0.014), ease(10, 11)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4149, 4173), to(LEFT, 0.238, UP, 0.228, FRONT, -0.095), ease(11, 13)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4160, 4181), to(LEFT, 0.264, UP, 0.178, FRONT, -0.079), ease(13, 8)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4173, 4191), to(LEFT, 0.162, UP, 0.002, FRONT, -0.115), ease(8, 10)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4181, 4201), to(LEFT, -0.002, UP, 0.04, FRONT, -0.013), ease(10, 10)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4201, 4219), to(LEFT, 0.135, UP, 0.057, FRONT, -0.039), ease(9, 9)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4210, 4227), to(LEFT, 0.029, UP, 0.056, FRONT, -0.008), ease(9, 8)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4219, 4236), to(LEFT, 0.057, UP, 0.045, FRONT, -0.042), ease(8, 9)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4227, 4244), to(LEFT, 0.044, UP, 0.058, FRONT, 0.016), ease(9, 8)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4236, 4258), to(LEFT, 0.031, UP, 0.079, FRONT, 0.017), ease(8, 14)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4244, 4270), to(LEFT, 0.325, UP, -0.137, FRONT, 0.619), ease(14, 12)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4258, 4294), to(LEFT, 0.275, UP, 0.068, FRONT, 0.147), ease(12, 24)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4046, 4070), to(LEFT, 0.053, UP, -0.008, FRONT, 0.068), ease(16, 8)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4062, 4082), to(LEFT, -0.004, UP, -0.055, FRONT, 0.087), ease(8, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4070, 4090), to(LEFT, -0.064, UP, -0.069, FRONT, 0.013), ease(12, 8)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4082, 4105), to(LEFT, -0.094, UP, 0.007, FRONT, -0.052), ease(8, 15)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4090, 4113), to(LEFT, -0.163, UP, 0.018, FRONT, 0.009), ease(15, 8)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4105, 4125), to(LEFT, -0.246, UP, 0.284, FRONT, 0.07), ease(8, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4113, 4138), to(LEFT, -0.386, UP, 0.303, FRONT, 0.065), ease(12, 13)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4125, 4149), to(LEFT, -0.316, UP, 0.31, FRONT, -0.068), ease(13, 11)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4138, 4159), to(LEFT, -0.298, UP, 0.268, FRONT, -0.008), ease(11, 10)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4149, 4171), to(LEFT, -0.189, UP, 0.284, FRONT, -0.071), ease(10, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4159, 4179), to(LEFT, -0.243, UP, 0.226, FRONT, -0.043), ease(12, 8)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4171, 4191), to(LEFT, -0.164, UP, 0.014, FRONT, -0.102), ease(8, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4179, 4199), to(LEFT, -0.008, UP, 0.078, FRONT, -0.037), ease(12, 8)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4191, 4209), to(LEFT, -0.019, UP, 0.062, FRONT, 0.019), ease(8, 10)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4199, 4217), to(LEFT, -0.033, UP, 0.082, FRONT, 0.004), ease(10, 8)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4209, 4232), to(LEFT, -0.129, UP, 0.031, FRONT, 0.018), ease(8, 15)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4217, 4246), to(LEFT, -0.049, UP, 0.082, FRONT, 0.002), ease(15, 14)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4232, 4258), to(LEFT, -0.067, UP, 0.044, FRONT, -0.014), ease(14, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4246, 4270), to(LEFT, -0.602, UP, 0.148, FRONT, -0.11), ease(12, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4258, 4294), to(LEFT, -0.278, UP, 0.068, FRONT, -0.116), ease(12, 24)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4046, 4070), to(LEFT, -0.04, UP, -0.007, FRONT, 0.066), ease(16, 8)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4062, 4078), to(LEFT, -0.031, UP, -0.138, FRONT, 0.099), ease(8, 8)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4070, 4091), to(LEFT, 0.015, UP, -0.04, FRONT, 0.075), ease(8, 13)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4078, 4113), to(LEFT, 0.032, UP, 0.046, FRONT, -0.008), ease(13, 22)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4091, 4121), to(LEFT, 0.063, UP, 0.04, FRONT, -0.027), ease(22, 8)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4113, 4130), to(LEFT, 0.144, UP, 0.13, FRONT, 0.027), ease(8, 9)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4121, 4139), to(LEFT, 0.265, UP, 0.119, FRONT, 0.073), ease(9, 9)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4130, 4151), to(LEFT, 0.255, UP, 0.177, FRONT, -0.006), ease(9, 12)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4139, 4162), to(LEFT, 0.244, UP, 0.139, FRONT, -0.032), ease(12, 11)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4151, 4170), to(LEFT, 0.175, UP, 0.12, FRONT, -0.072), ease(11, 8)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4162, 4180), to(LEFT, 0.189, UP, 0.077, FRONT, -0.042), ease(8, 10)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4170, 4188), to(LEFT, 0.12, UP, 0.017, FRONT, -0.086), ease(10, 8)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4205, 4230), to(LEFT, 0.16, UP, 0.004, FRONT, -0.026), ease(14, 11)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4222, 4252), to(LEFT, 0.033, UP, 0.105, FRONT, 0.046), ease(16, 14)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4238, 4264), to(LEFT, -0.046, UP, 0.103, FRONT, 0.066), ease(14, 12)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4252, 4278), to(LEFT, -0.013, UP, 0.042, FRONT, -0.016), ease(12, 14)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4264, 4294), to(LEFT, -0.016, UP, 0.002, FRONT, -0.031), ease(14, 16)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4046, 4070), to(LEFT, 0.019, UP, 0.005, FRONT, 0.065), ease(16, 8)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4062, 4078), to(LEFT, -0.033, UP, -0.137, FRONT, 0.111), ease(8, 8)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4070, 4091), to(LEFT, -0.042, UP, -0.064, FRONT, 0.073), ease(8, 13)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4078, 4100), to(LEFT, -0.038, UP, 0.046, FRONT, -0.014), ease(13, 9)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4091, 4111), to(LEFT, -0.057, UP, 0.007, FRONT, -0.032), ease(9, 11)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4100, 4119), to(LEFT, -0.083, UP, 0.029, FRONT, -0.034), ease(11, 8)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4111, 4129), to(LEFT, -0.165, UP, 0.165, FRONT, 0.052), ease(8, 10)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4119, 4139), to(LEFT, -0.294, UP, 0.178, FRONT, 0.066), ease(10, 10)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4129, 4153), to(LEFT, -0.227, UP, 0.226, FRONT, -0.011), ease(10, 14)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4139, 4161), to(LEFT, -0.161, UP, 0.17, FRONT, -0.014), ease(14, 8)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4153, 4169), to(LEFT, -0.124, UP, 0.164, FRONT, -0.082), ease(8, 8)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4161, 4177), to(LEFT, -0.165, UP, 0.129, FRONT, -0.065), ease(8, 8)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4169, 4190), to(LEFT, -0.102, UP, 0.02, FRONT, -0.083), ease(8, 13)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4177, 4201), to(LEFT, -0.015, UP, 0.029, FRONT, -0.033), ease(13, 11)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4175, 4204), to(RIGHT, 0.035), ease(8, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4190, 4214), to(LEFT, 0.002, UP, 0.039, FRONT, -0.024), ease(11, 13)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4201, 4222), to(LEFT, -0.415, UP, -0.01, FRONT, 0.146), ease(13, 8)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4214, 4233), to(LEFT, -0.116, UP, 0.014, FRONT, 0.04), ease(8, 11)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4222, 4252), to(LEFT, -0.079, UP, 0.04, FRONT, 0.009), ease(16, 14)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4238, 4264), to(LEFT, -0.075, UP, 0.073, FRONT, -0.002), ease(14, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4252, 4278), to(LEFT, -0.025, UP, 0.036, FRONT, -0.027), ease(12, 14)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4264, 4294), to(LEFT, -0.002, UP, 0.005, FRONT, -0.001), ease(14, 16)));
    /* The hands, one way after another: each line stays until the next one is wholly there, so that no hand falls back in between; and fingers go one after another. */
    /* The scoop is one offering: from the thighs up over the head the forearms stay turned up. Low the palms look at the audience, fingers down, thumbs out; on the way they are trays, fingers outwards; */
    /* at the top the palm looks up and back, so that the audience sees the back of the hand, the fingers fanned up and outwards, the thumb behind (Lindverne's watch shows its dial there). */
    done(palm   (ALL,       RIGHT_HAND, frames(4068, 4114), looks(OWN_FRONT, OWN_FRONT, OWN_FRONT, UP), point(DOWN, DOWN, DOWN, OWN_FRONT, OWN_RIGHT), by(0.93), ease(19, 13)));
    done(palm   (ALL,       LEFT_HAND,  frames(4068, 4114), looks(OWN_FRONT, OWN_FRONT, OWN_FRONT, UP), point(DOWN, DOWN, DOWN, OWN_FRONT, OWN_LEFT), by(0.82), ease(19, 13)));
    done(fingers(ELDREDA,   HANDS,      frames(4068, 4124), DOWN37, ease(17, 12)));
    done(fingers(DRACAENE,  HANDS,      frames(4068, 4124), DOWN37, ease(17, 12)));
    done(fingers(LINDVERNE, HANDS,      frames(4068, 4124), BLADE37, ease(17, 12)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(4092, 4142), looks(UP, UP, OWN_FRONT), point(OWN_RIGHT, OWN_RIGHT, UP), by(0.86), ease(18, 10)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(4092, 4142), looks(UP, UP, OWN_FRONT), point(OWN_FRONT, OWN_FRONT, OWN_LEFT), by(0.73), ease(18, 10)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(4088, 4136), looks(UP, UP, OWN_FRONT), point(OWN_FRONT, OWN_FRONT, OWN_RIGHT, OWN_RIGHT), ease(18, 10)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(4088, 4136), looks(UP, OWN_FRONT), point(OWN_LEFT, OWN_LEFT, OWN_FRONT), ease(18, 10)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(4092, 4142), looks(OWN_FRONT, UP), point(OWN_RIGHT, OWN_RIGHT, DOWN, OWN_FRONT), by(0.92), ease(18, 10)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(4092, 4142), looks(OWN_FRONT, UP), point(OWN_LEFT, DOWN, OWN_FRONT), by(0.8), ease(18, 10)));
    done(fingers(ELDREDA,   HANDS,      frames(4094, 4146), bent(index_finger(3, 8), middle_finger(10, 14), ring_finger(16, 18), little_finger(8, 14), spread(4), thumb(46, 6, 6, 8)), ease(16, 12)));
    done(fingers(LINDVERNE, HANDS,      frames(4094, 4125), bent(index_finger(2, 6), middle_finger(4, 7), ring_finger(4, 7), little_finger(1, 6), spread(10), thumb(49, 4, 4, 6)), ease(17, 10)));
    done(fingers(LINDVERNE, HANDS,      frames(4096, 4148), TRAY37, ease(18, 10)));
    done(fingers(DRACAENE,  HANDS,      frames(4094, 4146), bent(index_finger(3, 8), middle_finger(10, 14), ring_finger(16, 18), little_finger(8, 14), spread(9), thumb(46, 6, 6, 8)), ease(16, 12)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(4120, 4204), looks(OWN_BACK, OWN_BACK, OWN_BACK, OWN_LEFT, UP), point(UP, UP, OWN_RIGHT), by(0.95), ease(18, 12)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(4120, 4204), looks(OWN_BACK, OWN_BACK, OWN_BACK, OWN_RIGHT, UP), point(UP, UP, OWN_LEFT), by(0.86), ease(18, 12)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(4113, 4196), looks(OWN_BACK, OWN_BACK, OWN_BACK, OWN_LEFT, UP), point(UP, UP, OWN_RIGHT), by(0.64), ease(18, 12)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(4113, 4196), looks(OWN_BACK, OWN_BACK, OWN_RIGHT, UP), point(UP, UP, OWN_LEFT, OWN_LEFT), by(0.62), ease(18, 12)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(4120, 4200), looks(OWN_BACK, OWN_BACK, UP, OWN_LEFT), point(UP, OWN_RIGHT), by(0.96), ease(20, 14)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(4120, 4200), looks(OWN_BACK, UP, UP, OWN_RIGHT), point(UP, OWN_LEFT, OWN_LEFT), ease(20, 14)));
    done(fingers(ELDREDA,   HANDS,      frames(4124, 4156), bent(index_finger(-2, 6), middle_finger(3, 8), ring_finger(2, 8), little_finger(-4, 6), spread(16), thumb(45, 6, 6, 8)), ease(15, 10)));
    done(fingers(ELDREDA,   HANDS,      frames(4128, 4188), FAN37, ease(16, 12)));
    done(fingers(DRACAENE,  HANDS,      frames(4124, 4156), bent(index_finger(-2, 6), middle_finger(3, 8), ring_finger(2, 8), little_finger(-4, 6), spread(16), thumb(45, 6, 6, 8)), ease(15, 10)));
    done(fingers(DRACAENE,  HANDS,      frames(4128, 4188), FAN37, ease(16, 12)));
    done(fingers(LINDVERNE, RIGHT_HAND, frames(4116, 4148), bent(index_finger(-2, 6), middle_finger(3, 8), ring_finger(2, 8), little_finger(-4, 6), spread(16), thumb(45, 6, 6, 8)), ease(15, 10)));
    done(fingers(LINDVERNE, RIGHT_HAND, frames(4120, 4200), FAN37, ease(16, 12)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(4116, 4148), bent(index_finger(2, 6), middle_finger(4, 8), ring_finger(2, 8), little_finger(-4, 6), spread(14), thumb(48, 4, 4, 6)), ease(15, 10)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(4120, 4200), TRAY37, ease(16, 12)));
    /* Before Eldreda and Dracaene let them droop into loose fists the hands open once more; the little finger closes first. Lindverne waves hers down open, the backs to the audience. */
    done(fingers(ELDREDA,   HANDS,      frames(4156, 4180), FLARE37, ease(10, 8)));
    done(fingers(DRACAENE,  HANDS,      frames(4156, 4181), FLARE37, ease(10, 8)));
    done(fingers(ELDREDA,   HANDS,      frames(4166, 4194), bent(index_finger(8, 14), middle_finger(27, 28), ring_finger(42, 40), little_finger(48, 44), spread(10), thumb(39, 11, 10, 12)), ease(11, 10)));
    done(fingers(ELDREDA,   HANDS,      frames(4170, 4208), DROOP37, ease(12, 10)));
    done(bend   (ELDREDA,   HANDS,      frames(4170, 4204), wrist(PALM, 66), ease(12, 12)));
    done(fingers(DRACAENE,  HANDS,      frames(4167, 4195), bent(index_finger(8, 14), middle_finger(27, 28), ring_finger(42, 40), little_finger(48, 44), spread(10), thumb(39, 11, 10, 12)), ease(11, 10)));
    done(fingers(DRACAENE,  HANDS,      frames(4171, 4204), DROOP37, ease(12, 10)));
    done(bend   (DRACAENE,  HANDS,      frames(4171, 4200), wrist(PALM, 66), ease(12, 14)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(4174, 4202), looks(OWN_BACK, OWN_BACK, OWN_BACK, OWN_LEFT), point(UP, UP, UP, OWN_RIGHT), ease(12, 12)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(4174, 4202), looks(OWN_BACK, OWN_BACK, OWN_BACK, OWN_RIGHT), point(UP, UP, UP, OWN_LEFT), ease(12, 12)));
    /* Flung wide: the palm to the audience, thumb up, the fingers closed to a blade that points outwards and a little down. */
    done(palm   (ELDREDA,   RIGHT_HAND, frames(4193, 4244), looks(OWN_FRONT, OWN_FRONT, DOWN), point(OWN_RIGHT, OWN_RIGHT, DOWN), ease(26, 14)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(4193, 4244), looks(OWN_FRONT), point(OWN_LEFT, DOWN), ease(26, 14)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(4188, 4242), looks(OWN_FRONT), point(OWN_RIGHT, DOWN), ease(26, 14)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(4188, 4242), looks(OWN_FRONT), point(OWN_LEFT, DOWN), ease(26, 14)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(4191, 4244), looks(OWN_FRONT, DOWN), point(OWN_RIGHT, OWN_RIGHT, DOWN), ease(24, 14)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(4191, 4244), looks(OWN_FRONT, DOWN), point(OWN_LEFT, DOWN), ease(24, 14)));
    done(fingers(ELDREDA,   HANDS,      frames(4191, 4220), bent(index_finger(6, 8), middle_finger(18, 19), ring_finger(30, 28), little_finger(39, 35), spread(3), thumb(48, 8, 7, 9)), ease(12, 10)));
    done(fingers(ELDREDA,   HANDS,      frames(4195, 4256), bent(index_finger(5, 8), middle_finger(10, 12), ring_finger(14, 14), little_finger(15, 14), spread(2), thumb(42, 6, 6, 8)), ease(13, 18)));
    done(fingers(LINDVERNE, HANDS,      frames(4187, 4217), bent(index_finger(2, 4), middle_finger(4, 7), ring_finger(4, 7), little_finger(-2, 6), spread(7), thumb(53, 4, 4, 6)), ease(13, 10)));
    done(fingers(LINDVERNE, HANDS,      frames(4191, 4250), bent(index_finger(5, 8), middle_finger(10, 12), ring_finger(14, 14), little_finger(15, 14), spread(2), thumb(42, 6, 6, 8)), ease(14, 14)));
    done(fingers(DRACAENE,  HANDS,      frames(4189, 4218), bent(index_finger(6, 8), middle_finger(18, 19), ring_finger(30, 28), little_finger(39, 35), spread(3), thumb(48, 8, 7, 9)), ease(12, 10)));
    done(fingers(DRACAENE,  HANDS,      frames(4193, 4280), bent(index_finger(5, 8), middle_finger(10, 12), ring_finger(14, 14), little_finger(15, 14), spread(2), thumb(42, 6, 6, 8)), ease(13, 14)));
    /* The offer: palms up, fingers to the audience, thumbs outwards; Lindverne lays hers over each other to the side, Dracaene's left one shows its palm; then the bowl, and the hands close round each other at the heart. */
    done(palm   (ELDREDA,   RIGHT_HAND, frames(4218, 4262), looks(UP), point(OWN_FRONT, OWN_FRONT, OWN_LEFT), by(0.82), ease(17, 16)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(4218, 4262), looks(UP, UP, OWN_RIGHT), point(OWN_FRONT), by(0.8), ease(17, 16)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(4248, 4318), looks(UP, UP, OWN_BACK), point(OWN_FRONT, UP), by(0.9), ease(16, 26)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(4248, 4318), looks(UP, UP, OWN_RIGHT), point(OWN_FRONT, OWN_RIGHT, UP), by(0.75), ease(16, 26)));
    done(fingers(ELDREDA,   HANDS,      frames(4232, 4261), bent(index_finger(9, 13), middle_finger(10, 12), ring_finger(8, 10), little_finger(5, 8), spread(2), thumb(46, 6, 6, 6)), ease(15, 10)));
    done(fingers(ELDREDA,   HANDS,      frames(4234, 4320), BOWL37, ease(16, 26)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(4224, 4274), looks(BACK, BACK, UP), point(RIGHT, RIGHT, RIGHT, FRONT), ease(17, 14)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(4258, 4290), looks(UP, BACK), point(RIGHT, UP, FRONT), ease(16, 12)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(4224, 4274), looks(UP), point(RIGHT, RIGHT, RIGHT, FRONT), by(0.93), ease(17, 14)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(4258, 4290), looks(UP, BACK), point(RIGHT, UP, FRONT), ease(16, 12)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(4226, 4268), looks(UP), point(RIGHT, FRONT, FRONT), by(0.93), ease(17, 14)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(4226, 4256), looks(OWN_FRONT, UP), point(OWN_LEFT, DOWN, OWN_FRONT), by(0.81), ease(16, 13)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(4238, 4272), looks(UP), point(OWN_FRONT), by(0.72), ease(14, 14)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(4254, 4290), looks(UP, OWN_BACK), point(OWN_FRONT, UP), by(0.9), ease(16, 12)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(4254, 4290), looks(UP, OWN_BACK), point(OWN_FRONT, UP), by(0.9), ease(16, 12)));
    done(counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(4068, 4319), sway(CHEST_TURNS, 1.7), ease(16, 20)));
    done(counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(4068, 4319), sway(CHEST_TURNS, 1.7), ease(16, 20)));
    done(counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(4068, 4319), sway(CHEST_TURNS, 1.35), ease(16, 20)));
    done(drag   (ALL,       HANDS,      frames(4068, 4284), 9, ease(12, 12)));
    /* ---- end of bars 41 to 44 ---- */

    /* ---- Chorus 1, bars 45 to 48, frames 4068 to 4436 ---- */
    /* The end of Chorus 1, 4318 to 4436, bar 47 beat 4 on. The hands are clasped from 4281 on, so what holds them begins at 4276, over whatever the repeat of bars 33 to 39 above makes there. Two poses */
    /* are held over the border: Eldreda's fists under her chin until 4592, Lindverne's folded hands until 4522; and Dracaene's palms rise side by side into bar 49. */
    /* Hands under a chin, hands folded into one another, fingers leaning on each other as a roof, and flat and offering hands. */
    /* The same three, the fingers a little closer or looser: they breathe while the body steps. */
    /* They stood up to 12 cm too far to their left in bar 46. Put right there, the step at 4320 to 4337 is as long as the dancers' too. */
    done(place  (ELDREDA,   BODY,       frames(4186, 4376), to(LEFT, 0.035), ease(36, 48)));
    done(place  (dancers(LINDVERNE, DRACAENE), BODY, frames(4186, 4376), to(LEFT, 0.05), ease(36, 48)));
    /* Tall in the still, over the leg she stands on: the hips come in over the feet, as the dancers', and the knees stretch. */
    done(place  (ELDREDA,   HIPS,       frames(4334, 4506), to(LEFT, 0.035, UP, 0.006), ease(18, 20)));
    done(place  (LINDVERNE, HIPS,       frames(4334, 4516), to(LEFT, 0.03), ease(18, 20)));
    done(place  (DRACAENE,  HIPS,       frames(4334, 4448), to(LEFT, 0.025, UP, 0.006), ease(18, 14)));
    done(place  (ELDREDA,   HIPS,       frames(4378, 4506), to(UP, 0.01), ease(16, 20)));
    done(place  (LINDVERNE, HIPS,       frames(4384, 4536), to(UP, 0.012), ease(16, 20)));
    /* The free foot: Eldreda's behind her, Lindverne's shin thrown up to the horizontal. */
    done(place  (ELDREDA,   LEFT_LEG,   frames(4306, 4340), to(UP, 0.04), ease(12, 12)));
    done(place  (LINDVERNE, LEFT_LEG,   frames(4306, 4338), to(UP, 0.07), ease(14, 12)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(4334, 4368), to(RIGHT, 0, LEFT, 0.04), ease(12, 12)));
    done(roll   (LINDVERNE, LEFT_FOOT,  frames(4326, 4366), over(TOES_OUT, 18), ease(10, 12)));
    done(roll   (DRACAENE,  LEFT_FOOT,  frames(4318, 4366), over(TOES_OUT, 18), ease(10, 14)));
    done(place  (DRACAENE,  LEFT_LEG,   frames(4320, 4352), to(RIGHT, 0.06), ease(12, 13)));
    done(roll   (ELDREDA,   RIGHT_FOOT, frames(4342, 4368), over(HEEL_UP, 14), ease(10, 10)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(4342, 4368), to(DOWN, 0.04), ease(10, 10)));
    done(roll   (DRACAENE,  RIGHT_FOOT, frames(4342, 4372), over(HEEL_UP, 24), ease(10, 12)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(4354, 4392), to(UP, 0.06, LEFT, 0.05, BACK, 0.02), ease(14, 14)));
    /* Lindverne dreams, her chin up; Dracaene looks back over her shoulder, chin up, her head tipped. */
    done(turn   (LINDVERNE, HEAD,       frames(4318, 4364), about(OWN_LEFT, 4), ease(16, 16)));
    done(turn   (ELDREDA,   CHEST,      frames(4280, 4338), about(FRONT, 6), ease(26, 14)));
    /* Dracaene turns her chest away, nearly to profile, and looks back over the shoulder with her chin up and her head tipped back. */
    /* Eldreda: her chin rests on a shelf: the wrists touch, the hands stand up and open from there with their backs to the audience, the fingers folded flat under the chin, elbows wide. It is one pose, and it goes with her chest. */
    done(size   (ELDREDA,   ARMS,       frames(4276, 4606), 0, stays(frame(4401)), ease(16, 14)));
    done(turn   (ELDREDA,   LEFT_ARM,   frames(4276, 4606), about(OWN_FRONT, -20), ease(18, 14)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(4276, 4606), about(OWN_FRONT, 12), ease(18, 14)));
    done(place  (ELDREDA,   ARMS,       frames(4276, 4606), to(LEFT, 0.03, UP, 0.08), ease(16, 22)));
    done(place  (ELDREDA,   ARMS,       frames(4276, 4338), to(LEFT, -0.02, UP, 0.028), ease(18, 30)));
    /* Down from the mouth to under the chin the hands stay an open bowl, the thumbs apart, and leave the face free; only then the fingers fold. */
    done(palm   (ELDREDA,   RIGHT_HAND, frames(4290, 4606), looks(OWN_BACK), point(UP, OWN_RIGHT), by(0.45), ease(34, 14)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(4290, 4606), looks(OWN_BACK, OWN_BACK, OWN_RIGHT), point(UP, OWN_LEFT), by(0.82), ease(34, 14)));
    done(fingers(ELDREDA,   HANDS,      frames(4292, 4606), CHIN47, ease(36, 14)));
    /* Lindverne: hands folded at her left collarbone, beside the chin. */
    done(size   (LINDVERNE, ARMS,       frames(4276, 4536), 0, stays(frame(4401)), ease(16, 14)));
    done(turn   (LINDVERNE, LEFT_ARM,   frames(4276, 4437), about(OWN_FRONT, 12), ease(16, 30)));
    done(turn   (LINDVERNE, RIGHT_ARM,  frames(4276, 4437), about(OWN_FRONT, -14), ease(16, 30)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(4276, 4536), looks(OWN_LEFT, OWN_LEFT, OWN_BACK), point(UP, UP, OWN_LEFT), ease(16, 14)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(4276, 4536), looks(OWN_RIGHT, OWN_RIGHT, DOWN), point(UP, UP, OWN_RIGHT), ease(16, 14)));
    done(place  (LINDVERNE, ARMS,       frames(4276, 4437), to(OWN_FRONT, 0.06, DOWN, 0.015, LEFT, 0.02), ease(16, 30)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(4407, 4536), to(UP, 0.03, OWN_LEFT, 0.05, OWN_FRONT, 0.015), ease(30, 14)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(4407, 4536), to(UP, 0.03, OWN_RIGHT, 0.03, OWN_FRONT, 0.015), ease(30, 14)));
    done(place  (LINDVERNE, ARMS,       frames(4407, 4536), to(LEFT, 0.03, UP, 0.012), ease(30, 14)));
    done(fingers(LINDVERNE, HANDS,      frames(4276, 4536), FOLD47, ease(16, 14)));
    done(fingers(LINDVERNE, HANDS,      frames(4324, 4376), FOLD48, ease(24, 28)));
    /* Dracaene: hands folded before the upper chest, close to her as she turns aside. */
    done(turn   (DRACAENE,  HEAD,       frames(4236, 4276), about(FRONT, 8), ease(14, 16)));
    done(size   (DRACAENE,  ARMS,       frames(4274, 4396), 0, stays(frame(4372)), ease(14, 14)));
    done(turn   (DRACAENE,  LEFT_ARM,   frames(4274, 4396), about(OWN_FRONT, 14), ease(14, 14)));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(4274, 4396), about(OWN_FRONT, -14), ease(14, 14)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(4274, 4396), looks(OWN_LEFT, OWN_LEFT, DOWN), point(UP, UP, OWN_LEFT), ease(14, 14)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(4274, 4396), looks(OWN_RIGHT, OWN_RIGHT, DOWN), point(UP, UP, OWN_RIGHT), ease(14, 14)));
    done(fingers(DRACAENE,  HANDS,      frames(4274, 4400), HELD47, ease(14, 14)));
    done(place  (DRACAENE,  ARMS,       frames(4274, 4400), to(UP, 0.03), ease(14, 10)));
    done(place  (DRACAENE,  ARMS,       frames(4384, 4410), to(UP, 0.035), ease(10, 9)));
    /* Then she goes on alone. The elbows rise to a level bar of hands under the chin, the hands press down before her, turn round and rise side by side, the palms up. The arms are solved against the dancer. */
    done(turn   (DRACAENE,  LEFT_ARM,   frames(4407, 4434), about(UP, -8), ease(13, 10)));
    done(turn   (DRACAENE,  LEFT_ARM,   frames(4407, 4434), about(FRONT, -18), ease(13, 10)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4407, 4434), to(LEFT, 0.164, UP, -0.087, FRONT, -0.032), ease(13, 10)));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(4407, 4434), about(UP, -10), ease(13, 10)));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(4407, 4434), about(FRONT, -7), ease(13, 10)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4407, 4434), to(LEFT, -0.028, UP, -0.009, FRONT, -0.035), ease(13, 10)));
    done(turn   (DRACAENE,  LEFT_ARM,   frames(4422, 4450), about(UP, 20), ease(12, 10)));
    done(turn   (DRACAENE,  LEFT_ARM,   frames(4422, 4450), about(FRONT, -13), ease(12, 10)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4422, 4450), to(LEFT, -0.111, UP, -0.019, FRONT, 0.096), ease(12, 10)));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(4422, 4450), about(UP, -15), ease(12, 10)));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(4422, 4450), about(FRONT, 4), ease(12, 10)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4422, 4450), to(LEFT, 0.075, UP, -0.015, FRONT, 0.027), ease(12, 10)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4413, 4433), to(RIGHT, 0.05, DOWN, 0.05), ease(9, 9)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4397, 4417), to(LEFT, 0.045, UP, 0.01), ease(9, 7)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4397, 4417), to(RIGHT, 0.045), ease(9, 7)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4410, 4432), to(LEFT, 0.01, FRONT, 0.09), ease(9, 10)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4410, 4432), to(LEFT, 0.02, FRONT, 0.09), ease(9, 10)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(4427, 4450), to(LEFT, -0.07, UP, 0.055, FRONT, 0.02), ease(8, 10)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(4427, 4450), to(LEFT, 0.055, UP, 0.04, FRONT, 0.03), ease(8, 10)));
    /* The hands turn over once: palms down in the bar, thumbs ahead at the bottom, then up. */
    done(palm   (DRACAENE,  RIGHT_HAND, frames(4386, 4419), looks(DOWN, DOWN, OWN_BACK), point(OWN_LEFT), ease(13, 9)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(4386, 4419), looks(DOWN, DOWN, OWN_BACK), point(OWN_RIGHT), ease(13, 9)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(4408, 4427), looks(OWN_LEFT, OWN_LEFT, OWN_BACK), point(DOWN, DOWN, OWN_LEFT), ease(9, 9)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(4408, 4427), looks(OWN_RIGHT, OWN_RIGHT, OWN_BACK), point(DOWN, DOWN, OWN_RIGHT), ease(9, 9)));
    /* As the arms come up the hands still hang from the wrists, their backs to the audience; only over the head they flick up. */
    done(palm   (DRACAENE,  RIGHT_HAND, frames(4419, 4438), looks(OWN_BACK, DOWN), point(DOWN, OWN_FRONT, OWN_RIGHT), by(0.95), ease(9, 9)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(4419, 4438), looks(OWN_BACK, DOWN), point(DOWN, OWN_FRONT, OWN_LEFT), by(0.95), ease(9, 9)));
    done(bend   (DRACAENE,  HANDS,      frames(4431, 4450), wrist(BACK, 14, OUT, 50, THUMB, 0), ease(9, 10)));
    done(fingers(DRACAENE,  HANDS,      frames(4386, 4418), FLAT48, ease(12, 8)));
    done(fingers(DRACAENE,  HANDS,      frames(4406, 4448), GIVE48, ease(12, 8)));
    /* Chest against hips, hands that hang back. */
    done(counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(4300, 4470), sway(TILT, 0.3, CHEST_TURNS, 1.7), ease(20, 20)));
    done(counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(4300, 4470), sway(TILT, 0.3, CHEST_TURNS, 1.35), ease(20, 20)));
    done(counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(4300, 4436), sway(TILT, 0.3, CHEST_TURNS, 1.2), ease(20, 14)));
    done(drag   (DRACAENE,  HANDS,      frames(4390, 4446), 9, ease(10, 9)));
    /* Eyes: the audience, but for Lindverne while she dreams. */
    done(look   (ELDREDA,   HEAD,       frames(4300, 4506), AUDIENCE, ease(16, 20)));
    done(look   (LINDVERNE, HEAD,       frames(4358, 4508), AUDIENCE, ease(12, 20)));
    done(look   (DRACAENE,  HEAD,       frames(4300, 4450), AUDIENCE, ease(16, 14)));
    done(look   (DRACAENE,  HEAD,       frames(4318, 4372), AUDIENCE, face_beside(UP, 3), ease(16, 18)));
    /* Below the look, or it would undo them: the head tipped back towards the shoulder. */
    done(turn   (DRACAENE,  HEAD,       frames(4320, 4368), about(FRONT, -20), ease(15, 17)));
    /* ---- end of bars 45 to 48 ---- */
}
