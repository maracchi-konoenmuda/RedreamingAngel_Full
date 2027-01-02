/* 1_intro_and_verse_1.c: a stretch of the dance in code: wishes, carried out from top to bottom, each on what those above it made.
 * In:     the dancers, moves and shapes of hands by name, names.h, and the words of src/shared/dance_words.h
 * Out:    these wishes, for all programs that read the dance, in the place where the_dance.c has wishes(intro_and_verse_1)
 * Test:   tests/shared/test_whole_dance.c */
#include "names.h"

WISHES(intro_and_verse_1)
{
    /* Intro. All three stand with their hands clasped before the chest, as the owner showed it, breathing as each does in her own standing clip, but not all at once. */
    /* Then one hand opens, flat and spread, closes again from the little finger on, and opens once more high up; the other stays a fist. The */
    /* frames are those of the dancers in the video. The fist and the open hand are those of the game's animators, in the clip of Drop 1. */
    /* Dracaene's half turn is two steps, as in the video. The left foot lifts at 271, the shin folds back so that the sole is seen, crosses behind the right one and lands */
    /* on its ball at 287. On both balls, heels up, she turns to the audience, and her weight goes over the left foot, whose heel comes down at 318. Only then the right foot */
    /* lifts, passes behind the left one and lands beside it at 339. Both steps go as they were read. */
    /* Her legs are short for the size of her shoes, so that the dancer's narrow crossing has the one go through the other. So she stands a little further back */
    /* and to the side until she turns, and both steps are that much longer. */
         place  (DRACAENE,  BODY,       frames(0, 345),     to(BACK, 0.03, RIGHT, 0.03), goes(75));
         place  (DRACAENE,  HIPS,       frames(296, 390),   to(FRONT, 0.045, RIGHT, 0.01), ease(24, 50));
         planted(DRACAENE,  RIGHT_LEG,  frames(0, 320),     frame(258), goes(4));
         planted(DRACAENE,  LEFT_LEG,   frames(284, 385),   frame(362), ease(3, 20));
    /* A shoe that only rests, or that she turns on, has its heel clearly up. A line roll ends before the reading's own heel goes higher, as past the upright it would turn the foot back. */
         roll   (DRACAENE,  LEFT_FOOT,  frames(262, 274),   over(HEEL_UP, 14), ease(7, 4));
         roll   (DRACAENE,  LEFT_FOOT,  frames(297, 322),   over(HEEL_UP, 12), ease(8, 10));
         roll   (DRACAENE,  RIGHT_FOOT, frames(286, 320),   over(HEEL_UP, 14), ease(8, 6));
         roll   (DRACAENE,  RIGHT_FOOT, frames(855, 886),   over(HEEL_UP, 18), ease(8, 15));
    done(roll   (DRACAENE,  LEFT_FOOT,  frames(1596, 1626), over(HEEL_UP, 18), ease(8, 15)));
    done(roll   (DRACAENE,  LEFT_FOOT,  frames(1638, 1652), over(HEEL_UP, 14), ease(5, 6)));
    /* The AI model reads all three tilted: the upper back some 12 degrees further back than in their own standing clips, and before the turn all of the back */
    /* towards the camera, which looks up from below. So each stands as upright as in the clip in which they stand: by the frames before the turn, by those */
    /* between turn and bow, and by those after the bow. As they look up at the raised hand then, only what tilts a head to the side is taken out there. */
    /* Dracaene tilts otherwise only as they land from the turn, and so goes over later than the others. */
         stand  (dancers(ELDREDA, LINDVERNE), BODY, frames(0, 325), clip("MC_Idle_Loop"), standing_in(frames(10, 280)), goes(40));
         stand  (DRACAENE,  BODY,       frames(0, 350),     clip("MC_Idle_Loop"), standing_in(frames(10, 280)), goes(30));
         stand  (ELDREDA,   parts(HIPS, CHEST), frames(285, 560), clip("MC_Idle_Loop"), standing_in(frames(345, 390)), ease(40, 40));
         stand  (LINDVERNE, parts(HIPS, CHEST), frames(285, 560), clip("MC_Idle_Loop"), standing_in(frames(345, 372)), ease(40, 40));
         stand  (DRACAENE,  parts(HIPS, CHEST), frames(320, 560), clip("MC_Idle_Loop"), standing_in(frames(345, 372)), ease(30, 40));
         stand  (ELDREDA,   HEAD,       frames(285, 1165),  clip("MC_Idle_Loop"), standing_in(frames(345, 372)), ease(40, 30));
    done(stand  (LINDVERNE, HEAD,       frames(285, 1255),  clip("MC_Idle_Loop"), standing_in(frames(345, 372)), ease(40, 30)));
         stand  (DRACAENE,  HEAD,       frames(320, 800),   clip("MC_Idle_Loop"), standing_in(frames(345, 372)), ease(30, 40));
         stand  (ELDREDA,   parts(HIPS, CHEST), frames(520, 1165), clip("MC_Idle_Loop"), standing_in(frames(560, 680)), ease(40, 30));
    done(stand  (LINDVERNE, parts(HIPS, CHEST), frames(520, 1255), clip("MC_Idle_Loop"), standing_in(frames(560, 680)), ease(40, 30)));
         stand  (DRACAENE,  parts(HIPS, CHEST), frames(520, 800), clip("MC_Idle_Loop"), standing_in(frames(560, 680)), ease(40, 40));
         stand  (ELDREDA,   HEAD,       frames(520, 1165),  clip("MC_Idle_Loop"), standing_in(frames(560, 680)), sideways(), ease(40, 30));
    done(stand  (LINDVERNE, HEAD,       frames(520, 1255),  clip("MC_Idle_Loop"), standing_in(frames(560, 680)), sideways(), ease(40, 30)));
         stand  (DRACAENE,  HEAD,       frames(520, 800),   clip("MC_Idle_Loop"), standing_in(frames(560, 680)), sideways(), ease(40, 40));
    /* Lindverne holds both hands together at the throat, wrist beside wrist. They were read as crossed, and the forearms went through each other as she turned. So the pose is set */
    /* right where she stands turned, and stays with the chest from the start. In the bow her right fist is hidden behind her; it stays at the throat until it is seen again. */
         place  (LINDVERNE, LEFT_ARM,   frames(330, 385),   to(OWN_LEFT, 0.052, UP, 0.02, OWN_FRONT, 0.018), ease(14, 14));
         place  (LINDVERNE, RIGHT_ARM,  frames(330, 385),   to(OWN_RIGHT, 0.059, UP, 0.021, OWN_FRONT, 0.016), ease(14, 14));
         size   (LINDVERNE, LEFT_ARM,   frames(0, 378),     0, stays(frame(356)), goes(18));
         place  (LINDVERNE, ARMS,       frames(0, 378),     to(DOWN, 0.015, OWN_FRONT, 0.01), goes(18));
    done(size   (LINDVERNE, RIGHT_ARM,  frames(0, 1234),    0, stays(frame(356)), goes(26)));
         turn   (LINDVERNE, LEFT_ARM,   frames(0, 376),     about(OWN_LEFT, -17), goes(18));
         turn   (LINDVERNE, LEFT_ARM,   frames(0, 376),     about(OWN_FRONT, 8), goes(18));
         place  (LINDVERNE, LEFT_ARM,   frames(0, 376),     to(OWN_LEFT, 0.01, DOWN, 0.017, OWN_FRONT, 0.046), goes(18));
         turn   (LINDVERNE, RIGHT_ARM,  frames(0, 376),     about(OWN_LEFT, -16), goes(18));
         turn   (LINDVERNE, RIGHT_ARM,  frames(0, 376),     about(OWN_FRONT, -9), goes(18));
         place  (LINDVERNE, RIGHT_ARM,  frames(0, 376),     to(OWN_RIGHT, 0.016, DOWN, 0.009, OWN_FRONT, 0.046), goes(18));
    /* Until the right hand leaves, Eldreda's two hands go as one, as hands do that hold each other, close together and not in each other. They are */
    /* set so in frame 120, and all the others go by that one, so that they stay with her chest; as she turns round they rise a little. As the owner showed it */
    /* for her alone the forearms rise close along the sides of her chest to the hands at the collarbone; the two others hold them lower, on the chest. */
         turn   (ELDREDA,   LEFT_ARM,   frames(60, 180),    about(OWN_LEFT, -6), ease(30, 30));
         turn   (ELDREDA,   LEFT_ARM,   frames(60, 180),    about(OWN_FRONT, 9), ease(30, 30));
         place  (ELDREDA,   LEFT_ARM,   frames(60, 180),    to(OWN_LEFT, 0.044, UP, 0.029, OWN_FRONT, 0.016), ease(30, 30));
         turn   (ELDREDA,   RIGHT_ARM,  frames(60, 180),    about(OWN_LEFT, 18), ease(30, 30));
         turn   (ELDREDA,   RIGHT_ARM,  frames(60, 180),    about(OWN_FRONT, -27), ease(30, 30));
         place  (ELDREDA,   RIGHT_ARM,  frames(60, 180),    to(OWN_LEFT, 0.042, DOWN, 0.013, OWN_BACK, 0.019), ease(30, 30));
         size   (ELDREDA,   ARMS,       frames(0, 378),     0, stays(frame(120)), goes(18));
         place  (ELDREDA,   ARMS,       frames(284, 352),   to(UP, 0.015), ease(22, 22));
    /* In the bow the dancer's left arm is hidden behind the body, and what was read of it falls to the hip and up again. The fist stays at the chest, as it is seen there */
    /* before and after, and as Dracaene's dancer shows it all through. */
         size   (ELDREDA,   LEFT_ARM,   frames(362, 560),   0, stays(frame(540)), ease(24, 30));
    /* As the open hand pushes forward it was read sinking at once; the dancer's stays at the height of her chest a little longer. */
         place  (ELDREDA,   RIGHT_ARM,  frames(376, 470),   to(UP, 0.045), ease(14, 30));
    /* It says stop: the palm is pushed ahead, the fingers up, and it stays bent back at the wrist all through the bow, the fingers higher than the heel of the hand, until they close. */
         bend   (ELDREDA,   RIGHT_HAND, frames(364, 506),   wrist(BACK, 68), ease(18, 40));
    /* Bowing, the two at the sides reach out to each other, far ahead of them and over the floor; read, their arms hung down. */
         place  (ELDREDA,   RIGHT_ARM,  frames(396, 556),   to(OWN_FRONT, 0.12, UP, 0.04), ease(26, 26));
         place  (LINDVERNE, LEFT_ARM,   frames(396, 552),   to(OWN_FRONT, 0.09, UP, 0.02), ease(26, 26));
    /* Lindverne's hand lies level over the floor there, the palm down, until it closes. */
         bend   (LINDVERNE, LEFT_HAND,  frames(366, 494),   wrist(BACK, 48), ease(14, 16));
    /* The arm raised to the sky was read leaning forward and with the elbow far out. The dancer's elbow leads up beside the ear and the forearm lies over the brow like a roof. It stays there as the hand opens, and the elbow softly bent. */
         turn   (ELDREDA,   RIGHT_ARM,  frames(528, 1158),  about(FRONT, -10), ease(30, 24));
         turn   (ELDREDA,   RIGHT_ARM,  frames(540, 1158),  about(UP, 28), ease(60, 24));
         turn   (ELDREDA,   RIGHT_ARM,  frames(528, 1158),  about(LEFT, -14), ease(30, 24));
         place  (ELDREDA,   RIGHT_ARM,  frames(682, 1158),  to(OWN_LEFT, 0.07, DOWN, 0.01), ease(18, 24));
    /* As the hand opens the arm stretches: the forearm goes up, not ahead, some 20 degrees off the upright seen from the side, and the hand is over the brow. So does Lindverne's further below. */
         turn   (ELDREDA,   RIGHT_ARM,  frames(604, 1158),  about(OWN_LEFT, -6), ease(88, 24));
         turn   (ELDREDA,   RIGHT_ARM,  frames(604, 1158),  about(OWN_FRONT, -3), ease(88, 24));
         place  (ELDREDA,   RIGHT_ARM,  frames(604, 1158),  to(OWN_RIGHT, 0.066, UP, 0.079, OWN_BACK, 0.056), ease(88, 24));
    /* At its end the hand opens across, as Dracaene's does at the same moment: a fan above the brow, its palm to the front and its fingers to her left, not up. The shadow of */
    /* Lindverne's dancer on the wall shows it. */
         palm   (ELDREDA,   RIGHT_HAND, frames(688, 1154),  looks(OWN_FRONT, OWN_FRONT, OWN_RIGHT), point(OWN_LEFT, OWN_LEFT, OWN_LEFT, OWN_FRONT, UP), ease(13, 18));
    /* As Dracaene's dancer passes before hers, the reading takes the arm raised there for Eldreda's right one. In the mirror hers stays low and level. */
         size   (ELDREDA,   RIGHT_ARM,  frames(2000, 2066), 0, stays(frame(2016)), ease(16, 18));
    /* It trails a little as she turns to the audience. */
         turn   (ELDREDA,   RIGHT_ARM,  frames(2018, 2060), about(UP, 10), ease(14, 14));
    /* As Eldreda sways to one side in Verse 1 the reading turns her too far from the audience: hips and chest by some 25 degrees where both arms reach over, and later, with */
    /* a fist beside each cheek, the chest alone by some 9, as wide as the dancer's hips and shoulders are in the picture. The arms that reach over stay where they were. */
    done(turn   (ELDREDA,   HIPS,       frames(1270, 1360), about(UP, 24), ease(20, 20)));
    done(turn   (ELDREDA,   ARMS,       frames(1276, 1360), about(UP, -20), ease(20, 20)));
    done(turn   (ELDREDA,   CHEST,      frames(1460, 1650), about(UP, 9), ease(14, 20)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(1455, 1650), to(LEFT, 0.03, UP, 0.05), ease(14, 20)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(1460, 1650), to(RIGHT, 0.04, UP, 0.05), ease(14, 20)));
    /* The left arm that reaches up at the side was read going up behind her head, which pushed her collar against the cheek. */
         place  (ELDREDA,   LEFT_ARM,   frames(1712, 1764), to(FRONT, 0.1, DOWN, 0.09, RIGHT, 0.04), ease(14, 14));
    /* As the arms sink after 1172 the dancer stands tall on her right leg, and the left one is soft, its heel up. As read the left foot was too far behind, so that its leg was stretched and drew the hips down. The lines "down" keep the toe on the floor, or low over it, while the shift moves the foot. */
    done(place  (ELDREDA,   BODY,       frames(1136, 1384), to(BACK, 0.05, RIGHT, 0.05), ease(24, 24)));
         place  (ELDREDA,   RIGHT_LEG,  frames(1362, 1380), to(DOWN, 0.022), ease(8, 9));
         place  (ELDREDA,   LEFT_LEG,   frames(1347, 1359), to(DOWN, 0.02), ease(6, 6));
    done(place  (ELDREDA,   LEFT_LEG,   frames(1174, 1291), to(LEFT, 0.05, FRONT, 0.02), ease(44, 14)));
    done(place  (ELDREDA,   LEFT_LEG,   frames(1172, 1234), to(DOWN, 0.036), ease(28, 30)));
    done(place  (ELDREDA,   LEFT_LEG,   frames(1269, 1290), to(DOWN, 0.024), ease(9, 7)));
    done(place  (ELDREDA,   HIPS,       frames(1162, 1290), to(UP, 0.047), ease(16, 20)));
    /* As a foot is drawn in or set over in the turn and in the small sways the heel leads and the toe only skims the floor; her shoes carried it too high. */
         place  (ELDREDA,   LEFT_LEG,   frames(281, 294),   to(DOWN, 0.05), ease(6, 6));
         place  (ELDREDA,   RIGHT_LEG,  frames(337, 350),   to(DOWN, 0.055), ease(6, 7));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(1490, 1507), to(DOWN, 0.012), ease(8, 8)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(1535, 1553), to(DOWN, 0.015), ease(8, 9)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(1579, 1600), to(DOWN, 0.013), ease(8, 11)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(1646, 1663), to(DOWN, 0.03), ease(8, 8)));
    /* After the third sway she stands up tall on the left leg. */
    done(place  (ELDREDA,   HIPS,       frames(1600, 1624), to(UP, 0.014, OWN_LEFT, 0.01), ease(9, 11)));
    /* Until she turns round nobody sees Dracaene's arms. By what is seen right after it, she has both hands before the chest like the others. */
    /* As read they stood in each other there, and the thumb went through the other hand; the dancer's lie together below the chin. */
         place  (DRACAENE,  RIGHT_ARM,  frames(316, 394),   to(LEFT, 0.034, UP, 0.055), ease(18, 30));
         place  (DRACAENE,  LEFT_ARM,   frames(316, 376),   to(RIGHT, 0.035, UP, 0.055), ease(18, 24));
         size   (DRACAENE,  ARMS,       frames(0, 342),     0, stays(frame(340)), goes(22));
         hand   (DRACAENE,  ARMS,       frames(0, 850),     clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), goes(16));
         hand   (ELDREDA,   ARMS,       frames(0, 1165),    clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), goes(16));
    done(hand   (LINDVERNE, ARMS,       frames(0, 1255),    clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), goes(16)));
         hand   (DRACAENE,  RIGHT_ARM,  frames(350, 494),   clip_at("Dancing01_Loop", 95), as_its(RIGHT_HAND), ease(10, 36));
         hand   (ELDREDA,   RIGHT_ARM,  frames(371, 498),   clip_at("Dancing01_Loop", 95), as_its(RIGHT_HAND), ease(9, 24));
         hand   (LINDVERNE, LEFT_ARM,   frames(363, 480),   clip_at("Dancing01_Loop", 95), as_its(RIGHT_HAND), ease(8, 18));
    /* Dracaene's right hand is half a fist and hangs loose all the slow way from the bow to above the head, as the dancer's does. */
         hand   (DRACAENE,  RIGHT_ARM,  frames(486, 704),   clip_at("MC_Walk_End_L", 17), as_its(LEFT_HAND), by(0.65), ease(50, 14));
         hand   (DRACAENE,  RIGHT_ARM,  frames(686, 840),   clip_at("Dancing01_Loop", 95), as_its(RIGHT_HAND), ease(10, 16));
         hand   (ELDREDA,   RIGHT_ARM,  frames(689, 1165),  clip_at("Dancing01_Loop", 95), as_its(RIGHT_HAND), ease(10, 16));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(689, 1255),  bent(four_fingers(-4, 8), spread(9), thumb(45, 42, 4, 4)), ease(10, 16)));
    /* In Verse 1 each hand has the shape that it has in the video: flat, a fist like a cat's paw, spread, pointing with the thumb up or without, */
    /* and closed around the hand that it holds. Each stays until the next is there. */
         hand   (DRACAENE,  LEFT_ARM,   frames(811, 1132),  clip_at("MC_AFK", 538), as_its(LEFT_HAND), ease(9, 8));
         hand   (DRACAENE,  RIGHT_ARM,  frames(773, 1132),  clip_at("MC_AFK", 538), as_its(LEFT_HAND), ease(9, 8));
         hand   (DRACAENE,  ARMS,       frames(1113, 1166), clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), ease(9, 8));
         hand   (DRACAENE,  ARMS,       frames(1147, 1208), clip_at("MC_Stand_Photo", 560), as_its(RIGHT_HAND), ease(9, 8));
    done(hand   (DRACAENE,  ARMS,       frames(1189, 1246), clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), ease(9, 8)));
    done(hand   (DRACAENE,  ARMS,       frames(1227, 1286), clip_at("MC_Stand_Photo", 560), as_its(RIGHT_HAND), ease(9, 8)));
    done(hand   (DRACAENE,  ARMS,       frames(1267, 1388), clip_at("MC_AFK", 538), as_its(LEFT_HAND), ease(9, 8)));
    done(hand   (DRACAENE,  ARMS,       frames(1448, 1666), clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), ease(10, 8)));
    done(hand   (DRACAENE,  ARMS,       frames(1647, 1850), clip_at("MC_Stand_Think_Loop", 0), as_its(RIGHT_HAND), ease(9, 8)));
         hand   (DRACAENE,  ARMS,       frames(1831, 1924), clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), ease(9, 8));
         hand   (DRACAENE,  LEFT_ARM,   frames(1905, 2016), clip_at("MC_Stand_Photo", 560), as_its(RIGHT_HAND), ease(9, 8));
         hand   (DRACAENE,  RIGHT_ARM,  frames(1905, 1932), clip_at("MC_Stand_Photo", 560), as_its(RIGHT_HAND), ease(9, 8));
         hand   (DRACAENE,  ARMS,       frames(1997, 2090), clip_at("MC_AFK", 538), as_its(LEFT_HAND), ease(9, 8));
    done(hand   (DRACAENE,  ARMS,       frames(2071, 2220), clip_at("MC_Walk_End_L", 17), as_its(LEFT_HAND), ease(9, 8)));
    done(hand   (DRACAENE,  ARMS,       frames(2201, 2262), clip_at("MC_AFK", 538), as_its(LEFT_HAND), ease(9, 10)));
    /* Dracaene's right hand holds the left forearm from 1950 on and goes up with it, and the left hand comes before nose and mouth, so that the eyes look over it. */
    /* As read, the right hand hung 12 cm behind the forearm and then went through the elbow, and the left one was before the eyes. */
         turn   (DRACAENE,  LEFT_ARM,   frames(1998, 2025), about(FRONT, 36), ease(12, 9));
         place  (DRACAENE,  LEFT_ARM,   frames(1998, 2025), to(DOWN, 0.075, LEFT, 0.065, FRONT, 0.02), ease(12, 9));
         place  (DRACAENE,  RIGHT_ARM,  frames(1940, 2010), to(LEFT, 0.04, FRONT, 0.08), ease(26, 16));
         place  (DRACAENE,  RIGHT_ARM,  frames(1994, 2032), to(UP, 0.045, LEFT, 0.025), ease(14, 12));
         place  (DRACAENE,  RIGHT_ARM,  frames(2010, 2030), to(RIGHT, 0.02, FRONT, 0.02), ease(8, 8));
         hand   (DRACAENE,  RIGHT_ARM,  frames(1924, 2032), clip_at("MC_Walk_End_L", 17), as_its(LEFT_HAND), ease(14, 12));
    /* The throw of both arms goes straight up, as the dancer's does, and the face is free between them; as read they pointed to the front, and the left forearm */
    /* lay across the face. The right fist comes down beside the temple, not into the hair. */
         turn   (DRACAENE,  LEFT_ARM,   frames(1106, 1148), about(LEFT, -50), ease(18, 24));
         turn   (DRACAENE,  RIGHT_ARM,  frames(1102, 1142), about(LEFT, -28), ease(19, 18));
         place  (DRACAENE,  LEFT_ARM,   frames(1122, 1148), to(FRONT, 0.025), ease(12, 12));
         place  (DRACAENE,  RIGHT_ARM,  frames(1122, 1160), to(LEFT, 0.04, FRONT, 0.04), ease(14, 16));
    /* At 700 to 734 the right hand shades the eyes from above the brow, so that the face is free; as read it was */
    /* before the one eye that is seen. */
         place  (DRACAENE,  RIGHT_ARM,  frames(684, 744),   to(UP, 0.055, LEFT, 0.03), ease(16, 16));
    /* The left arm goes up in one long slope at 816 to 840, as the dancer's does; as read it pointed to the front. */
         turn   (DRACAENE,  LEFT_ARM,   frames(808, 852),   about(LEFT, -28), ease(16, 20));
    /* Four times more an arm that goes up over the head was read going to the front: the left fist over the hair near 1210, both arms opening wide before the heart, */
    /* the throw of the left arm before she points, and the left arm rising out of the covered mouth. */
    done(turn   (DRACAENE,  LEFT_ARM,   frames(1198, 1232), about(LEFT, -32), ease(9, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(1208, 1224), to(UP, 0.05), ease(7, 8)));
         turn   (DRACAENE,  LEFT_ARM,   frames(1342, 1365), about(LEFT, -30), ease(10, 13));
         turn   (DRACAENE,  RIGHT_ARM,  frames(1346, 1366), about(LEFT, -28), ease(9, 11));
         earlier(DRACAENE,  LEFT_ARM,   frames(1896, 1924), 2, at(frame(1911)));
         turn   (DRACAENE,  LEFT_ARM,   frames(1898, 1916), about(OWN_LEFT, 28), ease(8, 8));
         turn   (DRACAENE,  LEFT_ARM,   frames(2018, 2041), about(LEFT, -32), ease(9, 11));
    /* The right hand lies on the front of the pointing left arm as that lands, dips under it at 1926 to 1932 and goes behind it into the hold. */
         place  (DRACAENE,  RIGHT_ARM,  frames(1908, 1934), to(FRONT, 0.07), ease(9, 12));
         place  (DRACAENE,  RIGHT_ARM,  frames(1920, 1936), to(DOWN, 0.045), ease(8, 8));
    /* From 1150 on the AI model reads the back tilted away from the camera once more, some 7 degrees further than Dracaene stands before, with the hips pushed to */
    /* the front. So the hips go back over the feet and the back upright; the head looks where it did. */
    done(place  (DRACAENE,  HIPS,       frames(1134, 1346), to(BACK, 0.035), ease(36, 22)));
    done(turn   (DRACAENE,  CHEST,      frames(1134, 1346), about(LEFT, 7), ease(36, 22)));
    done(turn   (DRACAENE,  HEAD,       frames(1134, 1346), about(LEFT, -7), ease(36, 22)));
    /* Her chin follows the hand that climbs over her head. */
         turn   (DRACAENE,  HEAD,       frames(608, 700),   about(LEFT, -7), ease(30, 16));
    /* On every beat Dracaene springs as the dancer does. Her legs are nearly straight at the top and have no room upwards, so she sinks deeper in between. */
    /* Her feet stay on the floor at the tops: lifted by a line, the left knee kicked there. */
         place  (DRACAENE,  HIPS,       frames(894, 917),   to(DOWN, 0.03), ease(11, 10));
         place  (DRACAENE,  HIPS,       frames(942, 965),   to(DOWN, 0.03), ease(11, 10));
         place  (DRACAENE,  HIPS,       frames(990, 1013),  to(DOWN, 0.03), ease(11, 10));
         place  (DRACAENE,  HIPS,       frames(1034, 1057), to(DOWN, 0.03), ease(11, 10));
         place  (DRACAENE,  HIPS,       frames(1679, 1701), to(DOWN, 0.025), ease(8, 13));
         place  (DRACAENE,  HIPS,       frames(1702, 1724), to(DOWN, 0.025), ease(8, 13));
         place  (DRACAENE,  HIPS,       frames(1726, 1748), to(DOWN, 0.025), ease(8, 13));
         place  (DRACAENE,  HIPS,       frames(1749, 1771), to(DOWN, 0.025), ease(8, 13));
         place  (DRACAENE,  HIPS,       frames(1772, 1794), to(DOWN, 0.025), ease(8, 13));
         place  (DRACAENE,  HIPS,       frames(1796, 1818), to(DOWN, 0.025), ease(8, 13));
         place  (DRACAENE,  HIPS,       frames(1818, 1840), to(DOWN, 0.02), ease(8, 13));
    /* As she passes behind Eldreda the dancer is hidden, and the reading guesses a deep dip of 10 cm; the mirror shows her walking on level. The right foot passes further */
    /* behind the left one, as the shoes went through each other. */
    done(place  (DRACAENE,  HIPS,       frames(1499, 1515), to(UP, 0.08), ease(8, 8)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(1493, 1512), to(BACK, 0.05), ease(6, 7)));
    /* With the arms up before the bow Dracaene stands over the feet, not behind the heels; the hands stay in those of the two others. */
         place  (DRACAENE,  HIPS,       frames(2098, 2168), to(FRONT, 0.045), ease(24, 20));
         place  (DRACAENE,  ARMS,       frames(2098, 2168), to(BACK, 0.045), ease(24, 20));
    /* In all those fists of Dracaene the thumb stood off like a hitch-hiker's; it lies over the fingers. */
    /* The clasp of the Intro is the same for all three: one hand is a fist, upright, its thumb beside it, and the other lies against it palm to palm, a centimetre higher, so that its */
    /* fingers fold over the knuckles of the fist and their tips rest on its back. The little fingers are to the front, the heels of the hands together. The hand that */
    /* will open is the one on top: Lindverne's left one, and the right one of the two others. Lines meet, below the lines life, keep the hands together. */
         fingers(DRACAENE,  LEFT_HAND,  frames(0, 820),     bent(thumb(53, 46, 60, 66, 65)), goes(9));
         turn   (DRACAENE,  LEFT_ARM,   frames(0, 374),     about(OWN_FRONT, -14), goes(14));
    /* Her arms are tucked in as those of the two others are, but for the flowers of her dress, which the elbows keep clear of. */
         turn   (DRACAENE,  LEFT_ARM,   frames(0, 374),     about(OWN_LEFT, -10), goes(18));
         turn   (DRACAENE,  LEFT_ARM,   frames(0, 374),     about(OWN_FRONT, -5), goes(18));
         place  (DRACAENE,  LEFT_ARM,   frames(0, 374),     to(OWN_LEFT, 0.001, DOWN, 0.002, OWN_FRONT, 0.008), goes(18));
         turn   (DRACAENE,  RIGHT_ARM,  frames(0, 374),     about(OWN_LEFT, -12), goes(18));
         turn   (DRACAENE,  RIGHT_ARM,  frames(0, 374),     about(OWN_FRONT, 1), goes(18));
         place  (DRACAENE,  RIGHT_ARM,  frames(0, 374),     to(OWN_LEFT, 0.008, DOWN, 0.014, OWN_FRONT, 0.009), goes(18));
    /* With their eyes shut they bow their heads over their hands, and lift them again as the eyes have opened. */
         turn   (dancers(ELDREDA, LINDVERNE, DRACAENE), HEAD, frames(0, 300), about(OWN_LEFT, -14), goes(45));
         fingers(DRACAENE,  LEFT_HAND,  frames(0, 374),     bent(four_fingers(85, 92), thumb(18, 36, 30, 50)), goes(14));
         fingers(DRACAENE,  RIGHT_HAND, frames(0, 363),     bent(four_fingers(65, 45, 8), thumb(24, 44, 22, 24)), goes(12));
         palm   (DRACAENE,  LEFT_HAND,  frames(0, 366),     looks(OWN_RIGHT), point(UP, UP, UP, OWN_FRONT), goes(18));
         palm   (DRACAENE,  RIGHT_HAND, frames(0, 394),     looks(OWN_LEFT), point(UP, UP, UP, OWN_FRONT), goes(18));
    /* As it leaves the clasp the right hand stays upright and presses down, the heel of the hand first: the palm to the front and the fingers up, then ever more across to her left, until the hand lies level */
    /* over the floor and the fingers fold from the little one on. Read, it rolled on to its edge there and back again. Above the brow its palm looks straight at the audience. */
         palm   (DRACAENE,  RIGHT_HAND, frames(348, 448),   looks(OWN_FRONT, OWN_LEFT, DOWN), point(UP, OWN_LEFT), ease(16, 26));
         palm   (DRACAENE,  RIGHT_HAND, frames(394, 486),   looks(OWN_FRONT, DOWN), point(OWN_LEFT, OWN_LEFT, OWN_FRONT, UP), ease(26, 24));
         palm   (DRACAENE,  RIGHT_HAND, frames(432, 520),   looks(DOWN, DOWN, OWN_FRONT), point(OWN_LEFT, OWN_LEFT, OWN_FRONT), ease(24, 29));
         palm   (DRACAENE,  RIGHT_HAND, frames(687, 746),   looks(FRONT), point(OWN_LEFT, OWN_LEFT, UP), ease(13, 16));
         fingers(DRACAENE,  HANDS,      frames(1113, 1166), bent(thumb(53, 46, 60, 66, 65)), ease(9, 8));
    done(fingers(DRACAENE,  HANDS,      frames(1189, 1246), bent(thumb(53, 46, 60, 66, 65)), ease(9, 8)));
    done(fingers(DRACAENE,  HANDS,      frames(1448, 1666), bent(thumb(53, 46, 60, 66, 65)), ease(14, 8)));
         fingers(DRACAENE,  HANDS,      frames(1831, 1924), bent(thumb(53, 46, 60, 66, 65)), ease(9, 8));
    /* The heart: the bent fingers of both hands meet above, the thumbs below. It leans over with the shoulders near 1410. Then the right hand goes off to the side before the */
    /* fingers close. The line meet below the lines life keeps the hands together. */
         place  (DRACAENE,  ARMS,       frames(1356, 1456), to(UP, 0.025), ease(18, 14));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(1444, 1464), to(LEFT, 0.045), ease(9, 11)));
         palm   (DRACAENE,  RIGHT_HAND, frames(1356, 1456), looks(RIGHT, RIGHT, DOWN), point(UP, RIGHT), ease(16, 10));
         palm   (DRACAENE,  LEFT_HAND,  frames(1356, 1456), looks(LEFT, LEFT, DOWN), point(UP, LEFT), ease(16, 10));
         turn   (DRACAENE,  HANDS,      frames(1390, 1426), about(FRONT, -14), ease(14, 14));
         fingers(DRACAENE,  HANDS,      frames(1356, 1458), bent(four_fingers(34, 57, 38), thumb(10, 90, 15, 10)), ease(16, 14));
    /* As the arms swing at her sides, and in the pose near 1300, the dancer's hands are flat with the palms to the floor, bent up at the wrist; Dracaene's hung straight on. */
         palm   (DRACAENE,  RIGHT_HAND, frames(842, 1111),  looks(DOWN), point(OWN_RIGHT), by(0.85), ease(22, 18));
         palm   (DRACAENE,  LEFT_HAND,  frames(842, 1111),  looks(DOWN), point(OWN_LEFT), by(0.85), ease(22, 18));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(1278, 1348), looks(DOWN), point(OWN_RIGHT), by(0.85), ease(14, 20)));
    /* On that beat both hands droop from the wrists. */
         bend   (DRACAENE,  HANDS,      frames(1108, 1127), wrist(PALM, 58), ease(9, 8));
         fingers(DRACAENE,  HANDS,      frames(1108, 1126), bent(four_fingers(22, 18), thumb(30, 8, 6, 6)), ease(8, 7));
    /* A finger gun: the forefinger aims, the thumb is up, the right hand holds the arm below it. After the shot it kicks up and lands before her mouth, the back of the hand to the audience, and she looks over it. */
         fingers(DRACAENE,  LEFT_HAND,  frames(1904, 2032), bent(index_finger(0, 2, 0), middle_finger(84, 96), ring_finger(88, 96), little_finger(90, 96), thumb(64, 0, 2, 2)), ease(9, 8));
         palm   (DRACAENE,  LEFT_HAND,  frames(1906, 2002), looks(BACK), point(LEFT, LEFT, LEFT, LEFT, UP), ease(12, 10));
         palm   (DRACAENE,  LEFT_HAND,  frames(1991, 2013), looks(BACK, RIGHT), point(UP, UP, LEFT), ease(9, 9));
         palm   (DRACAENE,  LEFT_HAND,  frames(2001, 2032), looks(BACK), point(RIGHT, RIGHT, RIGHT, UP), ease(9, 9));
    /* Both hands point to the same side, first at Eldreda and then at Lindverne, each as a finger gun: the thumb up along with the index finger, the other three folded in. */
    /* In the long line at the end the hands hang softly from the wrists. */
         fingers(DRACAENE,  HANDS,      frames(1147, 1208), bent(index_finger(0, 2, 0), middle_finger(84, 96), ring_finger(88, 96), little_finger(90, 96), thumb(64, 0, 2, 2)), ease(9, 8));
    done(fingers(DRACAENE,  HANDS,      frames(1227, 1286), bent(index_finger(0, 2, 0), middle_finger(84, 96), ring_finger(88, 96), little_finger(90, 96), thumb(64, 0, 2, 2)), ease(9, 8)));
         palm   (DRACAENE,  RIGHT_HAND, frames(1138, 1202), looks(FRONT), point(LEFT, LEFT, LEFT, UP, UP), ease(16, 16));
         palm   (DRACAENE,  LEFT_HAND,  frames(1138, 1202), looks(BACK), point(LEFT, LEFT, LEFT, UP), ease(16, 16));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(1218, 1284), looks(BACK), point(RIGHT, RIGHT, RIGHT, RIGHT, UP), ease(18, 18)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(1218, 1284), looks(FRONT), point(RIGHT, RIGHT, RIGHT, UP), ease(18, 18)));
    /* Over her head, as she jumps from side to side, both index fingers point outward from bent wrists. */
    done(palm   (DRACAENE,  RIGHT_HAND, frames(1650, 1846), looks(FRONT), point(LEFT, LEFT, UP), by(0.85), ease(18, 20)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(1650, 1846), looks(FRONT), point(RIGHT, RIGHT, UP), by(0.85), ease(18, 20)));
    done(bend   (DRACAENE,  LEFT_HAND,  frames(2224, 2262), wrist(PALM, 35), ease(14, 14)));
    done(bend   (DRACAENE,  RIGHT_HAND, frames(2224, 2262), wrist(PALM, 20), ease(14, 8)));
    done(hand   (ELDREDA,   ARMS,       frames(1143, 1478), clip_at("MC_TurnAround_L", 67), as_its(RIGHT_HAND), ease(9, 14)));
    done(hand   (ELDREDA,   ARMS,       frames(1458, 1660), clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), ease(14, 8)));
    done(hand   (ELDREDA,   ARMS,       frames(1643, 1906), clip_at("MC_TurnAround_L", 67), as_its(RIGHT_HAND), ease(8, 8)));
         hand   (ELDREDA,   ARMS,       frames(1887, 1943), clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), ease(11, 12));
         hand   (ELDREDA,   ARMS,       frames(1931, 2090), clip_at("Dancing01_Loop", 95), as_its(RIGHT_HAND), ease(20, 8));
    done(hand   (ELDREDA,   LEFT_ARM,   frames(2071, 2220), clip_at("MC_Stand_Photo", 595), as_its(RIGHT_HAND), ease(9, 8)));
         hand   (ELDREDA,   RIGHT_ARM,  frames(2071, 2116), clip_at("Dancing01_Loop", 95), as_its(RIGHT_HAND), ease(9, 8));
         hand   (ELDREDA,   RIGHT_ARM,  frames(2097, 2170), clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), ease(9, 8));
    done(hand   (ELDREDA,   RIGHT_ARM,  frames(2151, 2220), clip_at("MC_AFK", 243), as_its(RIGHT_HAND), ease(9, 8)));
    done(hand   (ELDREDA,   ARMS,       frames(2201, 2262), clip_at("MC_TurnAround_L", 67), as_its(RIGHT_HAND), ease(9, 10)));
    done(hand   (LINDVERNE, ARMS,       frames(1245, 1290), clip_at("MC_TurnAround_L", 54), as_its(LEFT_HAND), ease(9, 8)));
    done(hand   (LINDVERNE, ARMS,       frames(1271, 1312), clip_at("Dancing01_Loop", 95), as_its(RIGHT_HAND), ease(9, 8)));
    done(hand   (LINDVERNE, ARMS,       frames(1293, 1372), clip_at("MC_TurnAround_L", 54), as_its(LEFT_HAND), ease(9, 8)));
         hand   (LINDVERNE, ARMS,       frames(1353, 1396), clip_at("Dancing01_Loop", 95), as_its(RIGHT_HAND), ease(9, 8));
    done(hand   (LINDVERNE, ARMS,       frames(1377, 1486), clip_at("MC_TurnAround_L", 54), as_its(LEFT_HAND), ease(9, 8)));
    done(hand   (LINDVERNE, ARMS,       frames(1467, 1656), clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), ease(14, 8)));
         hand   (LINDVERNE, ARMS,       frames(1867, 1952), clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), ease(9, 12));
         hand   (LINDVERNE, ARMS,       frames(1938, 2082), clip_at("Dancing01_Loop", 95), as_its(RIGHT_HAND), ease(12, 8));
    done(hand   (LINDVERNE, RIGHT_ARM,  frames(2063, 2220), clip_at("MC_AFK", 207), as_its(RIGHT_HAND), ease(9, 8)));
    done(hand   (LINDVERNE, ARMS,       frames(2201, 2262), clip_at("MC_TurnAround_L", 54), as_its(LEFT_HAND), ease(9, 10)));
    /* The clasp of the two at the sides. Later their fists get the thumb laid over the fingers too, which that clip has beside them. */
         fingers(ELDREDA,   LEFT_HAND,  frames(0, 1165),    bent(four_fingers(80, 95), thumb(15, 40, 40, 65)), goes(16));
         fingers(ELDREDA,   LEFT_HAND,  frames(0, 374),     bent(four_fingers(85, 92), thumb(18, 36, 30, 50)), goes(14));
         fingers(ELDREDA,   RIGHT_HAND, frames(0, 380),     bent(four_fingers(65, 45, 8), thumb(24, 44, 22, 24)), goes(9));
         palm   (ELDREDA,   LEFT_HAND,  frames(0, 376),     looks(OWN_RIGHT), point(UP, UP, UP, UP, UP, UP, OWN_FRONT, OWN_FRONT, OWN_LEFT), goes(18));
         palm   (ELDREDA,   RIGHT_HAND, frames(0, 398),     looks(OWN_LEFT), point(UP, UP, UP, UP, UP, UP, OWN_FRONT, OWN_FRONT, OWN_RIGHT), goes(18));
    done(fingers(LINDVERNE, RIGHT_HAND, frames(0, 1255),    bent(four_fingers(80, 95), thumb(15, 40, 40, 65)), goes(16)));
         fingers(LINDVERNE, RIGHT_HAND, frames(0, 370),     bent(four_fingers(85, 92), thumb(18, 36, 30, 50)), goes(14));
         fingers(LINDVERNE, LEFT_HAND,  frames(0, 372),     bent(four_fingers(65, 45, 8), thumb(24, 44, 22, 24)), goes(9));
         palm   (LINDVERNE, RIGHT_HAND, frames(0, 370),     looks(OWN_LEFT), point(UP, UP, UP, OWN_FRONT), goes(18));
         palm   (LINDVERNE, LEFT_HAND,  frames(0, 366),     looks(OWN_RIGHT), point(UP, UP, UP, OWN_FRONT), goes(18));
    done(fingers(ELDREDA,   HANDS,      frames(1458, 1652), bent(four_fingers(80, 95), thumb(15, 40, 40, 65)), ease(14, 8)));
         fingers(ELDREDA,   HANDS,      frames(1887, 1942), bent(four_fingers(80, 95), thumb(15, 40, 40, 65)), ease(11, 12));
    done(fingers(LINDVERNE, HANDS,      frames(1467, 1656), bent(four_fingers(80, 95), thumb(15, 40, 40, 65)), ease(14, 8)));
    /* Lindverne's fists burst open into two stars, one on each side of the face; no clip has such a spread hand. Later the left hand is offered open, and it closes in the dip and stays a loose fist until the bow is over. */
    done(fingers(LINDVERNE, HANDS,      frames(1643, 1886), bent(four_fingers(-6, 4), spread(18), thumb(52, 6, 0, 0)), ease(8, 8)));
    /* The fingers of these stars flutter until the arms stand still: each bends and stretches in its turn, the little one first, some three times a second. */
         fingers(LINDVERNE, HANDS,      frames(1655, 1668), bent(index_finger(4, 8), middle_finger(6, 8), ring_finger(32, 20), little_finger(46, 26), spread(18)), ease(7, 6));
         fingers(LINDVERNE, HANDS,      frames(1662, 1674), bent(index_finger(22, 16), middle_finger(44, 26), ring_finger(38, 22), little_finger(12, 10), spread(18)), ease(6, 6));
         fingers(LINDVERNE, HANDS,      frames(1668, 1680), bent(index_finger(44, 26), middle_finger(22, 16), ring_finger(4, 8), little_finger(12, 10), spread(18)), ease(6, 6));
         fingers(LINDVERNE, HANDS,      frames(1674, 1686), bent(index_finger(4, 8), middle_finger(6, 8), ring_finger(32, 20), little_finger(46, 26), spread(18)), ease(6, 6));
         fingers(LINDVERNE, HANDS,      frames(1680, 1691), bent(index_finger(22, 16), middle_finger(44, 26), ring_finger(38, 22), little_finger(12, 10), spread(18)), ease(6, 5));
         fingers(LINDVERNE, HANDS,      frames(1686, 1697), bent(index_finger(44, 26), middle_finger(22, 16), ring_finger(4, 8), little_finger(12, 10), spread(18)), ease(5, 6));
         fingers(LINDVERNE, HANDS,      frames(1691, 1702), bent(index_finger(4, 8), middle_finger(6, 8), ring_finger(32, 20), little_finger(46, 26), spread(18)), ease(6, 5));
         fingers(LINDVERNE, HANDS,      frames(1697, 1708), bent(index_finger(22, 16), middle_finger(44, 26), ring_finger(38, 22), little_finger(12, 10), spread(18)), ease(5, 6));
         fingers(LINDVERNE, HANDS,      frames(1702, 1713), bent(index_finger(44, 26), middle_finger(22, 16), ring_finger(4, 8), little_finger(12, 10), spread(18)), ease(6, 5));
         fingers(LINDVERNE, HANDS,      frames(1708, 1719), bent(index_finger(4, 8), middle_finger(6, 8), ring_finger(32, 20), little_finger(46, 26), spread(18)), ease(5, 6));
         fingers(LINDVERNE, HANDS,      frames(1713, 1724), bent(index_finger(22, 16), middle_finger(44, 26), ring_finger(38, 22), little_finger(12, 10), spread(18)), ease(6, 5));
         fingers(LINDVERNE, HANDS,      frames(1719, 1730), bent(index_finger(44, 26), middle_finger(22, 16), ring_finger(4, 8), little_finger(12, 10), spread(18)), ease(5, 6));
         fingers(LINDVERNE, HANDS,      frames(1724, 1736), bent(index_finger(4, 8), middle_finger(6, 8), ring_finger(32, 20), little_finger(46, 26), spread(18)), ease(6, 6));
         fingers(LINDVERNE, HANDS,      frames(1730, 1743), bent(index_finger(22, 16), middle_finger(44, 26), ring_finger(38, 22), little_finger(12, 10), spread(18)), ease(6, 7));
         fingers(LINDVERNE, HANDS,      frames(1736, 1749), bent(index_finger(44, 26), middle_finger(22, 16), ring_finger(4, 8), little_finger(12, 10), spread(18)), ease(7, 6));
         fingers(LINDVERNE, HANDS,      frames(1743, 1755), bent(index_finger(4, 8), middle_finger(6, 8), ring_finger(32, 20), little_finger(46, 26), spread(18)), ease(6, 6));
         fingers(LINDVERNE, HANDS,      frames(1749, 1761), bent(index_finger(22, 16), middle_finger(44, 26), ring_finger(38, 22), little_finger(12, 10), spread(18)), ease(6, 6));
         fingers(LINDVERNE, HANDS,      frames(1755, 1767), bent(index_finger(44, 26), middle_finger(22, 16), ring_finger(4, 8), little_finger(12, 10), spread(18)), ease(6, 6));
         fingers(LINDVERNE, HANDS,      frames(1761, 1774), bent(index_finger(4, 8), middle_finger(6, 8), ring_finger(32, 20), little_finger(46, 26), spread(18)), ease(6, 7));
         fingers(LINDVERNE, HANDS,      frames(1767, 1780), bent(index_finger(22, 16), middle_finger(44, 26), ring_finger(38, 22), little_finger(12, 10), spread(18)), ease(7, 6));
         fingers(LINDVERNE, HANDS,      frames(1774, 1787), bent(index_finger(44, 26), middle_finger(22, 16), ring_finger(4, 8), little_finger(12, 10), spread(18)), ease(6, 7));
         fingers(LINDVERNE, HANDS,      frames(1780, 1794), bent(index_finger(4, 8), middle_finger(6, 8), ring_finger(32, 20), little_finger(46, 26), spread(18)), ease(7, 7));
         fingers(LINDVERNE, HANDS,      frames(1787, 1800), bent(index_finger(22, 16), middle_finger(44, 26), ring_finger(38, 22), little_finger(12, 10), spread(18)), ease(7, 6));
         fingers(LINDVERNE, HANDS,      frames(1794, 1807), bent(index_finger(44, 26), middle_finger(22, 16), ring_finger(4, 8), little_finger(12, 10), spread(18)), ease(6, 7));
         fingers(LINDVERNE, HANDS,      frames(1800, 1813), bent(index_finger(4, 8), middle_finger(6, 8), ring_finger(32, 20), little_finger(46, 26), spread(18)), ease(7, 6));
         fingers(LINDVERNE, HANDS,      frames(1807, 1819), bent(index_finger(22, 16), middle_finger(44, 26), ring_finger(38, 22), little_finger(12, 10), spread(18)), ease(6, 6));
         fingers(LINDVERNE, HANDS,      frames(1813, 1825), bent(index_finger(44, 26), middle_finger(22, 16), ring_finger(4, 8), little_finger(12, 10), spread(18)), ease(6, 6));
         fingers(LINDVERNE, LEFT_HAND,  frames(1867, 1951), bent(four_fingers(80, 95), thumb(15, 40, 40, 65)), ease(9, 10));
         fingers(LINDVERNE, RIGHT_HAND, frames(1867, 1951), bent(four_fingers(80, 95), thumb(15, 40, 40, 65)), ease(9, 10));
         fingers(LINDVERNE, LEFT_HAND,  frames(1938, 2094), bent(four_fingers(2, 12), spread(9), thumb(45, 10, 10, 10)), ease(12, 12));
         fingers(LINDVERNE, RIGHT_HAND, frames(1938, 2060), bent(four_fingers(2, 12), spread(9), thumb(45, 10, 10, 10)), ease(12, 14));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(2080, 2210), bent(four_fingers(68, 80), thumb(15, 40, 35, 50)), ease(10, 10)));
    done(fingers(LINDVERNE, HANDS,      frames(2202, 2234), bent(four_fingers(14, 24), spread(5), thumb(38, 14, 10, 12)), ease(10, 12)));
         life   (ELDREDA,   BODY,       frames(0, 310),     clip_at("MC_Idle_Loop", 0), elbows(3), goes(40));
         life   (LINDVERNE, BODY,       frames(0, 310),     clip_at("MC_Idle_Loop", 80), elbows(3), goes(40));
         life   (DRACAENE,  BODY,       frames(0, 310),     clip_at("MC_Idle_Loop", 160), elbows(2), goes(40));
    /* As the stop is pushed ahead in the Intro the hand is seen edge on: the palm looks where she faces, the fingers are up and close together. */
         palm   (ELDREDA,   RIGHT_HAND, frames(361, 420),   looks(OWN_FRONT, OWN_FRONT, DOWN), point(UP, UP, OWN_FRONT), ease(20, 20));
         fingers(ELDREDA,   RIGHT_HAND, frames(371, 470),   bent(four_fingers(6, 8), spread(3)), ease(9, 20));
    /* Over the head the palms push up and outward and the fingers point to the middle: forearms turned in, wrists bent back. While both arms sink to her sides the wrists stay bent back, so that the palms press outward and then down; read, the hands hung. */
    done(bend   (ELDREDA,   HANDS,      frames(1164, 1280), wrist(BACK, 55, IN, 80), ease(12, 12)));
         bend   (ELDREDA,   HANDS,      frames(1140, 1192), wrist(BACK, 80, IN, 92, THUMB, 0), ease(20, 20));
    done(fingers(ELDREDA,   HANDS,      frames(1150, 1284), bent(four_fingers(4, 8), spread(3)), ease(10, 10)));
    /* As the arms sink the two hands stay flat, as if they pressed down on something: palms to the floor, fingers out to the sides. */
    done(palm   (ELDREDA,   RIGHT_HAND, frames(1206, 1282), looks(DOWN, DOWN, DOWN, LEFT), point(LEFT, LEFT, LEFT, DOWN), ease(16, 14)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(1206, 1280), looks(DOWN, DOWN, DOWN, RIGHT), point(RIGHT, RIGHT, RIGHT, DOWN), ease(16, 14)));
    /* With both arms she and Lindverne present Dracaene, who leads the dance: all four palms are turned up, open and offering, as one shows somebody to an audience. The arms turn about their length for it, as the wrists alone cannot, and the hands stay where they were. */
    done(turn   (ELDREDA,   LEFT_ARM,   frames(1276, 1350), about(LEFT, -42), ease(24, 16)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(1284, 1340), to(FRONT, 0.09), ease(20, 16)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(1278, 1348), looks(UP, UP, UP, FRONT), point(RIGHT, RIGHT, RIGHT, UP), ease(22, 16)));
    /* The lower arm reaches across to her left hip, its elbow bent and well ahead of her ribs, as the dancer's does; read, it hung at her side, behind her chest. */
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(1236, 1284), about(OWN_FRONT, 7), ease(14, 14)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(1266, 1352), about(OWN_FRONT, 50), ease(34, 20)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(1266, 1352), to(OWN_FRONT, 0.12, OWN_LEFT, 0.24, UP, 0.16), ease(34, 20)));
    /* On its way there the hand passes close before her waist and the elbow swings out wide, so that the upper arm goes round her chest and not through it. */
    done(place  (ELDREDA,   RIGHT_ARM,  frames(1284, 1308), to(OWN_RIGHT, 0.12, OWN_FRONT, 0.04), ease(12, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(1290, 1350), about(LEFT, 35), ease(14, 16)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(1290, 1350), to(FRONT, 0.165, UP, 0.12), ease(14, 16)));
    done(palm   (ELDREDA,   RIGHT_HAND, frames(1278, 1348), looks(UP, UP, RIGHT), point(RIGHT, RIGHT, DOWN), ease(22, 16)));
    /* Her half of the big heart: the upper hand lies flat over the head like a roof, its palm down, and the lower one is open, its palm up and to the audience. */
         palm   (ELDREDA,   RIGHT_HAND, frames(1354, 1458), looks(DOWN, DOWN, DOWN, FRONT), point(RIGHT, RIGHT, RIGHT, RIGHT, DOWN), ease(20, 16));
         fingers(ELDREDA,   RIGHT_HAND, frames(1354, 1458), bent(four_fingers(6, 8), spread(2), thumb(14, 26, 8, 8)), ease(18, 14));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(1362, 1462), looks(UP, FRONT), point(RIGHT, RIGHT, RIGHT, DOWN, DOWN), ease(22, 18)));
    /* From above the head the right hand comes down past the face, its wrist first and clear of the eyes; the fingers fold there. The fists beside the cheeks are soft paws: folded fingers and inner wrists to the audience. */
    done(palm   (ELDREDA,   RIGHT_HAND, frames(1446, 1474), looks(OWN_FRONT, DOWN), point(OWN_LEFT, OWN_LEFT, UP), ease(14, 14)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(1446, 1466), to(OWN_FRONT, 0.05, UP, 0.03), ease(9, 9)));
    done(bend   (ELDREDA,   HANDS,      frames(1462, 1652), wrist(PALM, 28, IN, 60), ease(12, 8)));
    /* In the lunge both hands are flung open towards Dracaene: the palms are hers to see, and a little the audience's, the fingers hang and are spread. */
         palm   (ELDREDA,   RIGHT_HAND, frames(1933, 2062), looks(FRONT, FRONT, LEFT, UP), point(LEFT, DOWN), ease(9, 18));
         palm   (ELDREDA,   LEFT_HAND,  frames(1933, 2050), looks(LEFT, LEFT, LEFT, FRONT, FRONT), point(DOWN, DOWN, FRONT), ease(9, 14));
         fingers(ELDREDA,   HANDS,      frames(1931, 2040), bent(four_fingers(2, 10), spread(15)), ease(20, 16));
    /* Her arms wave in Verse 1 and the wrists lead: on each second beat the back of the hand is on top and the fingers hang, on the beat between the heel of the hand goes ahead and the palm looks out. */
    /* As read both hands went on flat in the line of the forearm. At the end of the wave they hang on until she leaps. Before it she pushes two open palms out to her right. */
    done(palm   (ELDREDA,   HANDS,      frames(1643, 1667), looks(LEFT, LEFT, FRONT), point(UP), ease(10, 10)));
         bend   (ELDREDA,   HANDS,      frames(1656, 1896), wrist(PALM, 32, IN, 75), ease(12, 14));
         bend   (ELDREDA,   HANDS,      frames(1667, 1693), wrist(BACK, 45, IN, 75), ease(13, 12));
         bend   (ELDREDA,   HANDS,      frames(1688, 1717), wrist(BACK, 45, IN, 75), ease(13, 13));
         bend   (ELDREDA,   HANDS,      frames(1712, 1741), wrist(BACK, 45, IN, 75), ease(13, 13));
         bend   (ELDREDA,   HANDS,      frames(1736, 1765), wrist(BACK, 45, IN, 75), ease(13, 12));
         bend   (ELDREDA,   HANDS,      frames(1760, 1789), wrist(BACK, 45, IN, 75), ease(13, 13));
         bend   (ELDREDA,   HANDS,      frames(1784, 1811), wrist(BACK, 45, IN, 75), ease(13, 12));
         bend   (ELDREDA,   HANDS,      frames(1808, 1837), wrist(BACK, 45, IN, 75), ease(13, 12));
    /* Where the left hand goes up beside her head it is upright over an upright arm, and drops over at the top of the reach. */
         palm   (ELDREDA,   LEFT_HAND,  frames(1710, 1741), looks(FRONT), point(UP, UP, LEFT), ease(15, 15));
         palm   (ELDREDA,   LEFT_HAND,  frames(1724, 1755), looks(DOWN), point(RIGHT, RIGHT, RIGHT, DOWN), ease(15, 15));
         turn   (ELDREDA,   RIGHT_HAND, frames(1662, 1896), about(PALM, 14), ease(10, 14));
    /* At the end of the waves the right hand hangs from its wrist, its back up, while the left one is raised. */
         palm   (ELDREDA,   RIGHT_HAND, frames(1834, 1890), looks(DOWN, DOWN, RIGHT), point(LEFT, DOWN), ease(9, 12));
         fingers(ELDREDA,   RIGHT_HAND, frames(1834, 1890), bent(four_fingers(6, 10), spread(11), thumb(45, 10, 6, 6)), ease(9, 9));
    /* Whoever waits breathes on, as the two at the sides do while they hold the hand high. Whoever dances does not: a dancer's arms and shoulders go where they are to be, and there they are held. */
         life   (ELDREDA,   ARMS,       frames(270, 745),   clip_at("MC_Idle_Loop", 0), elbows(3), ease(40, 40));
         life   (ELDREDA,   ARMS,       frames(705, 1190),  clip("MC_Idle_Loop"), ease(40, 30));
         life   (LINDVERNE, ARMS,       frames(270, 1180),  clip_at("MC_Idle_Loop", 80), elbows(3), ease(40, 40));
    done(life   (LINDVERNE, ARMS,       frames(1140, 1270), clip_at("MC_Idle_Loop", 80), ease(40, 30)));
         life   (DRACAENE,  parts(HEAD, ARMS), frames(270, 770), clip_at("MC_Idle_Loop", 160), by(0.6), ease(40, 40));
         meet   (ELDREDA,   ARMS,       frames(0, 372),     left_at(WRIST), right_at(WRIST), apart(OWN_RIGHT, 0.034, UP, 0.01), goes(12));
         meet   (LINDVERNE, ARMS,       frames(0, 366),     left_at(WRIST), right_at(WRIST), apart(OWN_RIGHT, 0.05, DOWN, 0.01), goes(12));
         meet   (DRACAENE,  ARMS,       frames(0, 366),     left_at(WRIST), right_at(WRIST), apart(OWN_RIGHT, 0.044, UP, 0.01), goes(12));
         life   (ELDREDA,   parts(HIPS, CHEST, HEAD), frames(570, 1165), clip("MC_Idle_Loop"), by(0.7), ease(40, 30));
    done(life   (LINDVERNE, parts(HIPS, CHEST, HEAD), frames(570, 1255), clip_at("MC_Idle_Loop", 80), by(0.7), ease(40, 30)));

    /* Lindverne's left arm goes up clear of her eyes, and the forearm leans over the head as the hand opens; it was read with the elbow bent and pushed out to the side. */
    /* While Lindverne stands turned, her hips hung to her left, so that the knee nearest to the audience was bent as if she were about to sit. They are level now and further back over her feet, and the chest stays as it was. */
    done(turn   (LINDVERNE, HIPS,       frames(340, 1228),  about(OWN_FRONT, -5), ease(30, 24)));
    done(turn   (LINDVERNE, CHEST,      frames(340, 1228),  about(OWN_FRONT, 5), ease(30, 24)));
    done(place  (LINDVERNE, HIPS,       frames(556, 1228),  to(OWN_BACK, 0.03, UP, 0.012), ease(40, 24)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(548, 1240),  to(UP, 0.085, OWN_FRONT, 0.01), ease(26, 18)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(655, 1240),  to(OWN_RIGHT, 0.08, DOWN, 0.02), ease(42, 18)));
    /* It reaches higher as the hand opens, some 27 degrees off the upright. */
    done(turn   (LINDVERNE, LEFT_ARM,   frames(604, 1240),  about(OWN_LEFT, 10), ease(88, 18)));
    done(turn   (LINDVERNE, LEFT_ARM,   frames(604, 1240),  about(OWN_FRONT, 9), ease(88, 18)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(604, 1240),  to(OWN_RIGHT, 0.022, DOWN, 0.009, OWN_BACK, 0.007), ease(88, 18)));
    /* Her half of the big heart: the elbow out to her left and the hand over the crown. It was read before the face. */
    done(turn   (LINDVERNE, LEFT_ARM,   frames(1349, 1474), about(OWN_UP, -50), ease(25, 20)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(1362, 1474), to(OWN_RIGHT, 0.14, OWN_BACK, 0.05, UP, 0.015), ease(15, 20)));
    /* On its way there the arm is one long line up beside the head first; only then the hand goes over the crown. */
         place  (LINDVERNE, LEFT_ARM,   frames(1351, 1373), to(OWN_RIGHT, 0.035, UP, 0.06), ease(9, 11));
    done(place  (LINDVERNE, LEFT_ARM,   frames(1458, 1496), to(OWN_LEFT, 0.13), ease(13, 22)));
    /* Her fists are at chin and cheek in the small sways, and not before the breast. */
    done(place  (LINDVERNE, ARMS,       frames(1480, 1660), to(UP, 0.065, OWN_BACK, 0.05), ease(20, 16)));
    /* As the left foot hangs in the air her hips go right out over the right one. */
    done(place  (LINDVERNE, HIPS,       frames(1554, 1584), to(LEFT, 0.03), ease(12, 12)));
    /* Whenever she sways to her right the left fist lies beside the neck and leaves chin and throat free. Both fists tip forward from the wrist, like a cat's paws, their palms half to the audience. */
    done(place  (LINDVERNE, LEFT_ARM,   frames(1508, 1550), to(OWN_LEFT, 0.08, UP, 0.015), ease(12, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(1553, 1586), to(OWN_LEFT, 0.09, UP, 0.02), ease(11, 11)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(1597, 1633), to(OWN_LEFT, 0.065, UP, 0.015), ease(11, 11)));
    done(turn   (LINDVERNE, HANDS,      frames(1484, 1650), about(IN, 30), ease(16, 10)));
    done(turn   (LINDVERNE, HANDS,      frames(1484, 1650), about(PALM, 36), ease(16, 10)));

    /* Her hands, as the video shows them: opened across above the brow, as Dracaene's does, but with the left hand and so to her right; over the head with the palms up and outward and the fingers to the middle, then, as the arms open, with the palms to the audience; with both palms up to present Dracaene; flat over the crown for the heart, its palm down, and the lower hand open. In the lunge both are offered to Dracaene. */
    done(palm   (LINDVERNE, LEFT_HAND,  frames(686, 1240),  looks(OWN_FRONT, OWN_FRONT, OWN_LEFT), point(OWN_RIGHT, OWN_RIGHT, OWN_RIGHT, OWN_FRONT, UP), ease(15, 20)));
    done(bend   (LINDVERNE, HANDS,      frames(1230, 1286), wrist(BACK, 80, IN, 92, THUMB, 0), ease(22, 18)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(1258, 1306), looks(OWN_FRONT, OWN_FRONT, UP), point(UP, UP, OWN_LEFT), ease(18, 18)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(1258, 1300), looks(OWN_FRONT, OWN_FRONT, UP), point(UP, UP, OWN_RIGHT), ease(18, 18)));
    done(turn   (LINDVERNE, RIGHT_ARM,  frames(1288, 1350), about(LEFT, -50), ease(15, 14)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(1288, 1350), to(UP, 0.13, FRONT, 0.03), ease(15, 14)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(1290, 1350), looks(UP, UP, UP, FRONT), point(LEFT, LEFT, LEFT, LEFT, DOWN), ease(14, 14)));
    done(turn   (LINDVERNE, LEFT_ARM,   frames(1288, 1350), about(LEFT, 34), ease(16, 14)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(1288, 1350), to(FRONT, 0.195, UP, 0.035), ease(16, 14)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(1290, 1348), looks(UP, UP, LEFT), point(LEFT, LEFT, DOWN), ease(14, 14)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(1354, 1470), looks(DOWN, DOWN, DOWN, FRONT), point(LEFT, LEFT, LEFT, LEFT, DOWN), ease(20, 20)));
    done(fingers(LINDVERNE, LEFT_HAND,  frames(1354, 1470), bent(four_fingers(6, 8), spread(2), thumb(14, 26, 8, 8)), ease(18, 16)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(1352, 1466), looks(FRONT, FRONT, UP), point(LEFT, DOWN, DOWN), ease(16, 16)));
    done(fingers(LINDVERNE, RIGHT_HAND, frames(1352, 1466), bent(four_fingers(8, 10), spread(4), thumb(55, 6, 4, 4)), ease(14, 14)));
    /* Beside the face she shows the backs of two spread hands, the palms to herself. The arms turn in for it, as the wrists alone cannot, and the hands stay beside the face. */
    done(turn   (LINDVERNE, RIGHT_ARM,  frames(1636, 1882), about(UP, -20), ease(14, 14)));
    done(turn   (LINDVERNE, LEFT_ARM,   frames(1636, 1882), about(UP, 40), ease(14, 14)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(1636, 1882), to(LEFT, 0.073), ease(14, 14)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(1636, 1882), to(RIGHT, 0.13), ease(14, 14)));
         turn   (LINDVERNE, LEFT_ARM,   frames(1812, 1882), about(UP, 28), ease(20, 14));
         place  (LINDVERNE, LEFT_ARM,   frames(1812, 1882), to(LEFT, 0.022, BACK, 0.17), ease(20, 14));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(1640, 1878), looks(BACK, BACK, BACK, RIGHT, UP), point(UP, UP, UP, UP, LEFT), by(0.88), ease(12, 12)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(1640, 1878), looks(BACK, BACK, BACK, LEFT), point(UP, UP, UP, FRONT), by(0.88), ease(12, 12)));
         palm   (LINDVERNE, LEFT_HAND,  frames(1941, 2058), looks(LEFT, FRONT), point(DOWN, DOWN, FRONT), ease(10, 16));
         palm   (LINDVERNE, RIGHT_HAND, frames(1941, 2058), looks(FRONT, FRONT, LEFT, UP), point(LEFT, DOWN, DOWN), ease(10, 16));

    /* Where a hanging arm swings past the skirt it goes a little further out, as it went through the skirt and what hangs on it. */
         place  (LINDVERNE, RIGHT_ARM,  frames(1346, 1382), to(OWN_RIGHT, 0.09), ease(14, 16));
         place  (LINDVERNE, LEFT_ARM,   frames(1940, 1980), to(OWN_LEFT, 0.08), ease(14, 16));
    /* In the lunge the left arm is turned outward about its own length, by the three lines together, so that the open palm looks to the front; the wrist alone cannot. The hand is kept clear of the skirt on its way over and back. */
         turn   (LINDVERNE, LEFT_ARM,   frames(1948, 2048), about(OWN_UP, -41), ease(28, 26));
         turn   (LINDVERNE, LEFT_ARM,   frames(1948, 2048), about(OWN_FRONT, 47), ease(28, 26));
         turn   (LINDVERNE, LEFT_ARM,   frames(1948, 2048), about(OWN_LEFT, 14), ease(28, 26));
         place  (LINDVERNE, LEFT_ARM,   frames(1946, 1982), to(FRONT, 0.07, LEFT, 0.03), ease(15, 18));
         place  (LINDVERNE, LEFT_ARM,   frames(2018, 2048), to(FRONT, 0.06, LEFT, 0.02), ease(14, 13));
         place  (LINDVERNE, RIGHT_ARM,  frames(1942, 1976), to(OWN_RIGHT, 0.06), ease(14, 14));

    /* The bow of Verse 1, hand in hand. The AI model saw it from the front alone and made her sit down for it. The dancer gives in the knees and folds at the hips, both by some 45 degrees, */
    /* and looks up to the audience meanwhile. With straighter legs and the back far over the face went down with it. In the dip before it she gives in the knees and leans over her feet. The hands stay where the one beside her holds hers. */
         place  (LINDVERNE, HIPS,       frames(2060, 2112), to(UP, 0.04, FRONT, 0.01), ease(16, 16));
         turn   (LINDVERNE, HIPS,       frames(2060, 2112), about(OWN_LEFT, -5), ease(16, 16));
         turn   (LINDVERNE, CHEST,      frames(2060, 2112), about(OWN_LEFT, -3), ease(16, 16));
         turn   (LINDVERNE, LEFT_ARM,   frames(2060, 2112), about(OWN_LEFT, 8), ease(16, 16));
    done(place  (LINDVERNE, HIPS,       frames(2152, 2212), to(UP, 0.03, FRONT, 0.01, OWN_RIGHT, 0.01), ease(22, 16)));
    done(turn   (LINDVERNE, HIPS,       frames(2148, 2230), about(OWN_LEFT, -9), ease(24, 32)));
    done(turn   (LINDVERNE, CHEST,      frames(2150, 2232), about(OWN_LEFT, -4), ease(24, 32)));
    done(turn   (LINDVERNE, LEFT_ARM,   frames(2150, 2214), about(OWN_LEFT, 12), ease(24, 20)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2202, 2230), to(UP, 0.13), ease(9, 9)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2202, 2230), to(UP, 0.13, FRONT, 0.06), ease(9, 9)));
    done(held   (LINDVERNE, RIGHT_ARM,  frames(2060, 2208), ease(14, 16)));
    /* Dracaene is small, so the joined hands meet too near to her shoulders: in the raised arms they go up a little more, in the dip and in the bow they hang lower. */
         place  (ELDREDA,   LEFT_ARM,   frames(2070, 2102), to(DOWN, 0.07), ease(10, 8));
         place  (DRACAENE,  RIGHT_ARM,  frames(2070, 2102), to(DOWN, 0.07), ease(10, 8));
         place  (DRACAENE,  LEFT_ARM,   frames(2070, 2102), to(DOWN, 0.04), ease(10, 8));
         place  (LINDVERNE, RIGHT_ARM,  frames(2070, 2102), to(DOWN, 0.04), ease(10, 8));
         place  (ELDREDA,   LEFT_ARM,   frames(2100, 2154), to(UP, 0.05), ease(10, 12));
         place  (DRACAENE,  ARMS,       frames(2100, 2154), to(UP, 0.05), ease(10, 12));
         place  (LINDVERNE, RIGHT_ARM,  frames(2100, 2154), to(UP, 0.05), ease(10, 12));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2154, 2206), to(DOWN, 0.08), ease(12, 14)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(2154, 2206), to(DOWN, 0.08), ease(12, 14)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(2154, 2206), to(DOWN, 0.05), ease(12, 14)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2154, 2206), to(DOWN, 0.05), ease(12, 14)));
    /* In the deep lunge to the side Lindverne's stretched leg lies on the inner edge of the shoe, the toes turned out; read, the ankle folded over the flat shoe. */
         roll   (LINDVERNE, LEFT_FOOT,  frames(1970, 2038), over(INNER, 35, TOES_OUT, 50, HEEL_UP, 10), ease(22, 16));
    /* That was more than an ankle can: her toes pointed 95 degrees away from where her knee does. So they are turned back in, and the shoe lies on its edge a little less. */
         roll   (LINDVERNE, LEFT_FOOT,  frames(1970, 2038), over(OUTER, 5, TOES_IN, 36), ease(22, 16));
    /* In the lunge Eldreda's knees lean in to each other, closer than her feet, as her dancer's; her left foot points where it did. */
    /* That leg turns only once its foot has landed, at 1971: begun in the air, the knee dipped and stretched again. */
         turn   (ELDREDA,   LEFT_LEG,   frames(1971, 2038), about(UP, 14), ease(24, 18));
         turn   (ELDREDA,   RIGHT_LEG,  frames(1956, 2040), about(UP, -13), ease(30, 18));
         roll   (ELDREDA,   LEFT_FOOT,  frames(1971, 2036), over(TOES_OUT, 13), ease(24, 16));
    /* Before the lunge all three stand tall over the leg that carries them while the other foot is drawn in; only then they sink. Read, they sat there already. */
         place  (LINDVERNE, HIPS,       frames(1950, 1996), to(UP, 0.07), ease(14, 14));
         place  (ELDREDA,   HIPS,       frames(1944, 1994), to(UP, 0.04, LEFT, 0.01), ease(14, 14));
         place  (DRACAENE,  HIPS,       frames(1950, 1990), to(UP, 0.02), ease(14, 14));
    /* In the wide stance before it that foot points well outwards too. */
    done(roll   (LINDVERNE, LEFT_FOOT,  frames(1642, 1894), over(TOES_OUT, 32), ease(18, 18)));
    /* Two turns on the heel were read as steps; the foot goes round on its heel, its toes a few centimetres up. The small step at 1558 hangs low in the air until 1570, and at 1627 the right foot only rolls on to its inner edge. */
    /* As the Intro's turn begins the right heel comes up first, over the toe. */
         roll   (LINDVERNE, RIGHT_FOOT, frames(291, 303),   over(HEEL_UP, 18), ease(6, 6));
         place  (LINDVERNE, LEFT_LEG,   frames(320, 336),   to(DOWN, 0.014), ease(5, 5));
         place  (LINDVERNE, LEFT_LEG,   frames(328, 335),   to(DOWN, 0.011), ease(4, 3));
         roll   (LINDVERNE, LEFT_FOOT,  frames(317, 335),   over(TOES_UP, 20), ease(6, 6));
    done(place  (LINDVERNE, LEFT_LEG,   frames(1558, 1571), to(DOWN, 0.026), ease(5, 6)));
    done(roll   (LINDVERNE, RIGHT_FOOT, frames(1248, 1265), over(TOES_UP, 14), ease(5, 7)));
    done(roll   (LINDVERNE, RIGHT_FOOT, frames(1627, 1643), over(INNER, 14), ease(6, 6)));
    /* In the small steps of bars 17 and 18 the heel leaves the floor first and the toes hang. */
    done(roll   (LINDVERNE, LEFT_FOOT,  frames(1510, 1527), over(HEEL_UP, 26), ease(7, 8)));
    done(roll   (LINDVERNE, RIGHT_FOOT, frames(1531, 1548), over(HEEL_UP, 28), ease(6, 8)));
    done(roll   (LINDVERNE, LEFT_FOOT,  frames(1555, 1576), over(HEEL_UP, 26), ease(7, 9)));
    done(roll   (LINDVERNE, RIGHT_FOOT, frames(1578, 1593), over(HEEL_UP, 30), ease(6, 7)));
    done(roll   (LINDVERNE, LEFT_FOOT,  frames(1600, 1620), over(HEEL_UP, 26), ease(7, 9)));
    done(roll   (LINDVERNE, RIGHT_FOOT, frames(1627, 1643), over(HEEL_UP, 16), ease(6, 6)));
    /* Out of the bow Eldreda steps far back and to the right, into the gap between the other two, and Lindverne to the left; the stored movement they join at 2263 stands elsewhere. */
    /* So they are taken over by steps: each shift ends as the foot lifts that stood in it. Both stretch as they arrive; read, they stayed low in the knees with the hips too far forward. */
    done(place  (ELDREDA,   BODY,       frames(2202, 2350), to(RIGHT, 0.21, BACK, 0.1), ease(32, 54)));
    done(place  (ELDREDA,   BODY,       frames(2202, 2560), to(RIGHT, 0.15, BACK, 0.1), ease(32, 120)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(2228, 2294), to(RIGHT, 0.09, BACK, 0.16), ease(14, 12)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(2226, 2250), to(DOWN, 0.06), ease(8, 8)));
    done(place  (ELDREDA,   HIPS,       frames(2220, 2304), to(UP, 0.12, RIGHT, 0.05, BACK, 0.07), ease(26, 34)));
    done(place  (LINDVERNE, BODY,       frames(2205, 2356), to(LEFT, 0.18), ease(18, 60)));
    done(roll   (LINDVERNE, LEFT_FOOT,  frames(2228, 2300), over(HEEL_UP, 18, TOES_OUT, 20), ease(16, 14)));
    done(place  (LINDVERNE, HIPS,       frames(2222, 2310), to(UP, 0.09, RIGHT, 0.08), ease(36, 40)));
    /* Coming up from the bow all three sink into their knees and gather, before they open into the next pose: Dracaene both palms before the chest, the fingers up, Lindverne */
    /* the wrists crossed before the breast, the palms turned out, Eldreda one hand over the other before the belly. Read, they stood nearly upright there with hanging hands. */
    done(place  (ELDREDA,   HIPS,       frames(2198, 2218), to(DOWN, 0.02), ease(8, 8)));
    done(place  (DRACAENE,  HIPS,       frames(2198, 2230), to(DOWN, 0.04), ease(11, 14)));
    done(place  (ELDREDA,   ARMS,       frames(2200, 2224), to(UP, 0.06), ease(9, 9)));
    done(place  (DRACAENE,  ARMS,       frames(2200, 2222), to(UP, 0.04), ease(8, 8)));
    /* Dracaene's palms part one after the other: the left one sinks first, the right one waits before her chest and then sweeps out. */
    done(place  (DRACAENE,  RIGHT_ARM,  frames(2208, 2230), to(OWN_LEFT, 0.12, OWN_FRONT, 0.05), ease(9, 12)));
    done(palm   (DRACAENE,  RIGHT_HAND, frames(2195, 2227), looks(OWN_LEFT, OWN_FRONT), point(UP, UP, OWN_LEFT), ease(15, 13)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(2195, 2223), looks(OWN_RIGHT, OWN_FRONT), point(UP, UP, OWN_RIGHT), ease(15, 13)));
    done(palm   (LINDVERNE, RIGHT_HAND, frames(2198, 2234), looks(OWN_FRONT, OWN_FRONT, OWN_LEFT, OWN_LEFT, DOWN), point(UP, UP, OWN_LEFT), ease(19, 16)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(2198, 2234), looks(OWN_FRONT, OWN_FRONT, OWN_RIGHT, OWN_RIGHT, DOWN), point(UP, UP, OWN_RIGHT), ease(16, 16)));
    /* The timing of the game's animators, laid over all of the above. As the hips sway the chest answers them, and it turns further on them, as the animators have it. How far it tilts against the hips, or */
    /* below 0 along with them, as on a wide base, and how far it leans besides, is fitted phrase by phrase to the line of the dancers' shoulders, seen through the video's own camera. */
    done(counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(1205, 1302), sway(TILT, -0.7, CHEST_TURNS, 1.6, LEAN, 3.5), ease(20, 16)));
    done(counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(1286, 1356), sway(TILT, -0.5, CHEST_TURNS, 1.5, LEAN, -0.4), ease(16, 14)));
    done(counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(1342, 1470), sway(CHEST_TURNS, 1.5, LEAN, 2), ease(14, 16)));
    done(counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(1478, 1646), sway(TILT, 0.4, CHEST_TURNS, 1.8), ease(14, 12)));
    done(counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(1634, 1862), sway(TILT, -0.4, CHEST_TURNS, 1.8, LEAN, -3), ease(12, 16)));
         counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(1846, 1948), sway(TILT, 0.8, CHEST_TURNS, 1.4), ease(16, 16));
         counter(LINDVERNE, parts(CHEST, HEAD, ARMS), frames(1932, 2050), sway(LEAN, 4.7), ease(16, 20));
    done(counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(1130, 1292), sway(CHEST_TURNS, 1.6, LEAN, -1.2), ease(24, 12)));
    done(counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(1280, 1348), sway(CHEST_TURNS, 1.4, LEAN, -7.5), ease(12, 14)));
         counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(1334, 1400), sway(TILT, 0.1, CHEST_TURNS, 1.4, LEAN, -2.5), ease(14, 16));
    done(counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(1440, 1488), sway(LEAN, -9.5), ease(26, 14)));
    done(counter(ELDREDA,   parts(HIPS, CHEST, HEAD, ARMS), frames(1482, 1620), sway(HIPS_TILT, 1.5, TILT, 0.3, CHEST_TURNS, 2, LEAN, -9), ease(24, 14)));
    done(counter(ELDREDA,   parts(HIPS, CHEST, HEAD, ARMS), frames(1606, 1654), sway(HIPS_TILT, 1.5, TILT, 0.1, CHEST_TURNS, 2, LEAN, -4.5), ease(14, 14)));
    done(counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(1640, 1712), sway(CHEST_TURNS, 1.3, LEAN, 1.4), ease(14, 14)));
         counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(1698, 1862), sway(CHEST_TURNS, 1.3, LEAN, -2.3), ease(14, 16));
         counter(ELDREDA,   parts(CHEST, HEAD, ARMS), frames(1884, 1948), sway(LEAN, -5.5), ease(16, 16));
         counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(1122, 1166), sway(CHEST_TURNS, 1.6, LEAN, 4), ease(14, 14));
         counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(1152, 1200), sway(TILT, 0.9, CHEST_TURNS, 1.4, LEAN, -4.5), ease(14, 14));
    done(counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(1186, 1286), sway(TILT, 0.9, CHEST_TURNS, 1.4, LEAN, 3), ease(14, 24)));
    done(counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(1262, 1350), sway(TILT, 0, CHEST_TURNS, 1.6, LEAN, -10), ease(24, 18)));
         counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(1384, 1432), sway(LEAN, -3.5), ease(12, 16));
    done(counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(1442, 1496), sway(LEAN, 9), ease(30, 14)));
    done(counter(DRACAENE,  parts(HIPS, CHEST, HEAD, ARMS), frames(1482, 1614), sway(HIPS_TILT, 1.5, TILT, 0.2, CHEST_TURNS, 1.8, LEAN, 3), ease(14, 14)));
    done(counter(DRACAENE,  parts(HIPS, CHEST, HEAD, ARMS), frames(1600, 1660), sway(HIPS_TILT, 1.5, TILT, 0, CHEST_TURNS, 1.8), ease(14, 12)));
    done(counter(DRACAENE,  parts(CHEST, HEAD, ARMS), frames(1648, 1850), sway(TILT, -0.8, CHEST_TURNS, 1.7, LEAN, 0.8), ease(12, 14)));
    /* Whoever stands at the edge of the video's picture seems to lean outward, as the camera is near and low, and the reading took that for her: Dracaene by 3 degrees at one side, Eldreda by 2 at the other. */
    /* They stand upright on the whole; what they sway and jump goes on. */
    done(stand  (DRACAENE,  parts(HIPS, CHEST, HEAD), frames(1512, 1664), clip("MC_Idle_Loop"), standing_in(frames(1530, 1640)), sideways(), ease(24, 18)));
    done(stand  (DRACAENE,  parts(HIPS, CHEST, HEAD), frames(1640, 1856), clip("MC_Idle_Loop"), standing_in(frames(1666, 1840)), sideways(), ease(18, 14)));
    /* She draws herself up over both feet, and then her hips swing from side to side, one side to a beat, while she sinks and rises. The hip that goes out comes forward and up; the chest stays where it is, turned to the front, and head and arms hardly move. For each beat: hips to the side, up at that side, forward at that side, and the chest back twice. */
    done(place  (DRACAENE,  HIPS,       frames(1630, 1660), to(LEFT, 0.045), ease(9, 11)));
         place  (DRACAENE,  HIPS,       frames(1654, 1678), to(RIGHT, 0.052), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1654, 1678), about(OWN_FRONT, -1.5), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1654, 1678), about(UP, 7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1654, 1678), about(UP, -7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1654, 1678), about(OWN_FRONT, -3), ease(12, 12));
         place  (DRACAENE,  HIPS,       frames(1677, 1701), to(LEFT, 0.052), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1677, 1701), about(OWN_FRONT, 1.5), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1677, 1701), about(UP, -7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1677, 1701), about(UP, 7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1677, 1701), about(OWN_FRONT, 2.5), ease(12, 12));
         place  (DRACAENE,  HIPS,       frames(1700, 1724), to(RIGHT, 0.052), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1700, 1724), about(OWN_FRONT, -1.5), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1700, 1724), about(UP, 7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1700, 1724), about(UP, -7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1700, 1724), about(OWN_FRONT, -3), ease(12, 12));
         place  (DRACAENE,  HIPS,       frames(1723, 1747), to(LEFT, 0.052), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1723, 1747), about(OWN_FRONT, 1.5), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1723, 1747), about(UP, -7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1723, 1747), about(UP, 7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1723, 1747), about(OWN_FRONT, 2.5), ease(12, 12));
         place  (DRACAENE,  HIPS,       frames(1746, 1770), to(RIGHT, 0.052), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1746, 1770), about(OWN_FRONT, -1.5), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1746, 1770), about(UP, 7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1746, 1770), about(UP, -7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1746, 1770), about(OWN_FRONT, -3), ease(12, 12));
         place  (DRACAENE,  HIPS,       frames(1769, 1793), to(LEFT, 0.052), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1769, 1793), about(OWN_FRONT, 1.5), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1769, 1793), about(UP, -7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1769, 1793), about(UP, 7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1769, 1793), about(OWN_FRONT, 2.5), ease(12, 12));
         place  (DRACAENE,  HIPS,       frames(1792, 1816), to(RIGHT, 0.052), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1792, 1816), about(OWN_FRONT, -1.5), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1792, 1816), about(UP, 7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1792, 1816), about(UP, -7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1792, 1816), about(OWN_FRONT, -3), ease(12, 12));
         place  (DRACAENE,  HIPS,       frames(1815, 1839), to(LEFT, 0.052), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1815, 1839), about(OWN_FRONT, 1.5), ease(12, 12));
         turn   (DRACAENE,  HIPS,       frames(1815, 1839), about(UP, -7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1815, 1839), about(UP, 7), ease(12, 12));
         turn   (DRACAENE,  CHEST,      frames(1815, 1839), about(OWN_FRONT, 2.5), ease(12, 12));
    done(turn   (DRACAENE,  CHEST,      frames(1646, 1852), about(OWN_FRONT, -1.8), ease(14, 14)));
    done(place  (ELDREDA,   HIPS,       frames(1476, 1668), to(LEFT, 0.045), ease(24, 16)));
         place  (ELDREDA,   HIPS,       frames(1744, 1950), to(LEFT, 0.03), ease(24, 20));
    /* No pose stands still: where one is held, hips and chest go on the way on which they came, until the next move takes them. */
    done(turn   (LINDVERNE, CHEST,      frames(1322, 1488), about(UP, -3), ease(136, 28)));
    done(turn   (LINDVERNE, HIPS,       frames(1322, 1488), about(UP, -2), ease(136, 28)));
         turn   (ELDREDA,   CHEST,      frames(1818, 1892), about(UP, 3), ease(52, 20));
         turn   (ELDREDA,   HIPS,       frames(1816, 1888), about(UP, 3), ease(52, 18));
         turn   (DRACAENE,  CHEST,      frames(1374, 1450), about(LEFT, 6), ease(52, 16));
    /* Heads tilt as far to the side as the dancers' do; they were carried over at the right moments, but smaller. */
    done(turn   (LINDVERNE, HEAD,       frames(1286, 1352), about(OWN_FRONT, -8), ease(14, 16)));
    done(turn   (LINDVERNE, HEAD,       frames(1392, 1468), about(OWN_FRONT, -6), ease(14, 16)));
    done(turn   (LINDVERNE, HEAD,       frames(1472, 1614), about(OWN_FRONT, -7), ease(14, 20)));
         turn   (LINDVERNE, HEAD,       frames(1884, 1942), about(OWN_FRONT, -8), ease(14, 18));
         turn   (LINDVERNE, HEAD,       frames(1974, 2052), about(OWN_FRONT, -6), ease(18, 18));
    done(turn   (ELDREDA,   HEAD,       frames(1288, 1346), about(OWN_FRONT, 5), ease(14, 14)));
         turn   (DRACAENE,  HEAD,       frames(1396, 1426), about(OWN_FRONT, -7), ease(12, 12));
    /* The hands hang back as an arm sets off and fold over as it lands, Lindverne's most and Dracaene's least; not where hands touch, are held or point. */
    done(drag   (LINDVERNE, HANDS,      frames(1236, 1360), 12, ease(12, 12)));
    done(drag   (LINDVERNE, HANDS,      frames(1484, 1640), 9, ease(12, 10)));
    done(drag   (LINDVERNE, HANDS,      frames(1640, 1886), 12, ease(10, 10)));
         drag   (LINDVERNE, HANDS,      frames(1960, 2050), 11, ease(16, 14));
    done(drag   (ELDREDA,   HANDS,      frames(1164, 1360), 9, ease(14, 12)));
    done(drag   (ELDREDA,   HANDS,      frames(1484, 1650), 7, ease(12, 10)));
    done(drag   (ELDREDA,   HANDS,      frames(1650, 1890), 7, ease(12, 10)));
         drag   (ELDREDA,   HANDS,      frames(1950, 2050), 8, ease(16, 14));
    done(drag   (DRACAENE,  HANDS,      frames(1200, 1236), 6, ease(10, 10)));
    done(drag   (DRACAENE,  HANDS,      frames(1274, 1350), 6, ease(10, 10)));
    done(drag   (DRACAENE,  HANDS,      frames(1480, 1640), 5, ease(10, 10)));
    /* As the dancers do in the video, all three look at the audience nearly all the time, wherever hips and chest go; not in the bows of Eldreda and Dracaene, and not while */
    /* the two at the sides look up past the hand that they hold high. The rehearsal was filmed from low down, so whoever looked into the lens would look at the floor before the audience. */
    /* The long lines have them look there; the short ones on top say where the face points elsewhere, or the chin goes up, while the eyes stay on the audience as far as they can. */
    /* They stand below all lines that move the body, as they go by how hips and chest are then. */
    /* Once Eldreda and Lindverne have turned to each other their eyes meet, until the bow takes them down, and once more under the raised arms before both look up. */
         look   (ELDREDA,   HEAD,       frames(293, 366),   AUDIENCE, face_beside(UP, 4), by(0.8), ease(23, 22));
         look   (ELDREDA,   HEAD,       frames(306, 414),   LINDVERNE, ease(34, 28));
         look   (ELDREDA,   HEAD,       frames(548, 612),   LINDVERNE, ease(20, 21));
    done(look   (ELDREDA,   HEAD,       frames(1146, 2156), AUDIENCE, face_beside(UP, 4), ease(26, 14)));
    done(look   (ELDREDA,   HEAD,       frames(1490, 1620), AUDIENCE, face_beside(UP, 8)));
         look   (ELDREDA,   HEAD,       frames(1688, 1720), AUDIENCE, face_beside(UP, 14), ease(10, 10));
         look   (ELDREDA,   HEAD,       frames(1720, 1758), AUDIENCE, face_beside(RIGHT, 25, UP, 12), ease(12, 20));
         look   (ELDREDA,   HEAD,       frames(1772, 1912), AUDIENCE, face_beside(LEFT, 32, UP, 10), ease(24, 24));
         look   (ELDREDA,   HEAD,       frames(1922, 2000), AUDIENCE, face_beside(LEFT, 18, UP, 4), ease(22, 24));
         look   (ELDREDA,   HEAD,       frames(2010, 2058), THE_FLOOR, by(0.7), ease(18, 18));
         look   (ELDREDA,   HEAD,       frames(2090, 2146), AUDIENCE, face_beside(UP, 13), goes(12));
    done(look   (ELDREDA,   HEAD,       frames(2206, 2262), AUDIENCE, face_beside(RIGHT, 45, UP, 12), comes(20)));
         look   (LINDVERNE, HEAD,       frames(298, 366),   AUDIENCE, face_beside(UP, 4), by(0.8), ease(18, 22));
         look   (LINDVERNE, HEAD,       frames(312, 414),   ELDREDA, ease(26, 28));
         look   (LINDVERNE, HEAD,       frames(548, 612),   ELDREDA, ease(20, 21));
    done(look   (LINDVERNE, HEAD,       frames(1230, 2262), AUDIENCE, face_beside(UP, 4), comes(32)));
    /* Lindverne looks to the floor as she gathers, and up to the ceiling as the hands burst open; she throws the chin up for the jump, and lifts it as the three come together. */
    done(look   (LINDVERNE, HEAD,       frames(1626, 1664), THE_FLOOR, by(0.55), ease(13, 6)));
    done(look   (LINDVERNE, HEAD,       frames(1642, 1686), AUDIENCE, face_beside(UP, 25), ease(12, 18)));
         look   (LINDVERNE, HEAD,       frames(1692, 1760), AUDIENCE, face_beside(RIGHT, 24), ease(22, 18));
         look   (LINDVERNE, HEAD,       frames(1864, 1908), AUDIENCE, face_beside(UP, 18), ease(14, 20));
         look   (LINDVERNE, HEAD,       frames(2026, 2070), AUDIENCE, face_beside(LEFT, 12, UP, 4));
         look   (LINDVERNE, HEAD,       frames(2022, 2064), DRACAENE, by(0.55), ease(16, 18));
         look   (LINDVERNE, HEAD,       frames(2044, 2088), AUDIENCE, face_beside(UP, 17), ease(16, 14));
         look   (LINDVERNE, HEAD,       frames(2096, 2150), AUDIENCE, face_beside(UP, 13));
         look   (DRACAENE,  HEAD,       frames(286, 400),   AUDIENCE, face_beside(UP, 4), by(0.85), ease(36, 24));
         look   (DRACAENE,  HEAD,       frames(586, 632),   AUDIENCE, face_beside(UP, 4), by(0.7), ease(22, 24));
         look   (DRACAENE,  HEAD,       frames(688, 756),   AUDIENCE, face_beside(UP, 4), by(0.8), ease(18, 18));
    done(look   (DRACAENE,  HEAD,       frames(808, 2170),  AUDIENCE, face_beside(UP, 4), ease(24, 24)));
         look   (DRACAENE,  HEAD,       frames(848, 944),   AUDIENCE, face_beside(RIGHT, 14, UP, 4), ease(16, 16));
         look   (DRACAENE,  HEAD,       frames(998, 1046),  AUDIENCE, face_beside(RIGHT, 15, UP, 4), ease(12, 12));
         look   (DRACAENE,  HEAD,       frames(1120, 1204), AUDIENCE, face_beside(LEFT, 24, UP, 4), ease(16, 14));
    done(look   (DRACAENE,  HEAD,       frames(1222, 1294), AUDIENCE, face_beside(RIGHT, 34, UP, 6), ease(18, 18)));
    /* As the other two present her she plays the innocent, as if she did not know what they mean: the head goes away and to the side, and the eyes come back to the audience. The same behind her hand after the shot. */
    done(look   (DRACAENE,  HEAD,       frames(1268, 1350), AUDIENCE, face_beside(RIGHT, 28, UP, 4), ease(10, 16)));
    done(turn   (DRACAENE,  HEAD,       frames(1272, 1352), about(OWN_FRONT, -9), ease(14, 14)));
    done(look   (DRACAENE,  HEAD,       frames(1464, 1530), AUDIENCE, face_beside(LEFT, 16, UP, 4), ease(14, 16)));
         look   (DRACAENE,  HEAD,       frames(1842, 1912), AUDIENCE, face_beside(LEFT, 26, UP, 8), ease(18, 14));
         look   (DRACAENE,  HEAD,       frames(1890, 2004), AUDIENCE, face_beside(LEFT, 42, UP, 8), ease(16, 10));
         look   (DRACAENE,  HEAD,       frames(1996, 2068), AUDIENCE, face_beside(LEFT, 20, UP, 2), ease(10, 26));
         turn   (DRACAENE,  HEAD,       frames(1998, 2064), about(OWN_FRONT, 7), ease(12, 22));
         look   (DRACAENE,  HEAD,       frames(2096, 2150), AUDIENCE, face_beside(UP, 13));
    done(look   (DRACAENE,  HEAD,       frames(2196, 2262), AUDIENCE, face_beside(UP, 13), comes(24)));

    /* ---- Alive ---- */
    /* A dancer is no statue. Her hands go in bows and not along a ruler, by about as much as the arms of the game animators' own dance do. */
    done(curve  (DRACAENE,  ARMS,       frames(372, 2060),  0.2, ease(8, 16)));
    done(curve  (ELDREDA,   LEFT_ARM,   frames(372, 2060),  0.2, ease(8, 16)));
         curve  (ELDREDA,   RIGHT_ARM,  frames(372, 512),   0.2, ease(8, 16));
    done(curve  (ELDREDA,   RIGHT_ARM,  frames(584, 2060),  0.2, ease(16, 16)));
         curve  (LINDVERNE, LEFT_ARM,   frames(372, 516),   0.2, ease(8, 16));
    done(curve  (LINDVERNE, LEFT_ARM,   frames(588, 2060),  0.2, ease(16, 16)));
    done(curve  (LINDVERNE, RIGHT_ARM,  frames(372, 2060),  0.2, ease(8, 16)));
    /* The rise to the raised hands is an S: at arm's length first, then the elbow goes up ahead and the fist is drawn in close to the face before it swings over the head. So the lines above leave it out. */
    /* Eldreda's hand goes a little higher there, over her chest: clearing would push it ahead otherwise, and her arm, almost straight, would snap. */
         place  (ELDREDA,   RIGHT_ARM,  frames(504, 568),   to(UP, 0.07), ease(26, 26));
         curve  (ELDREDA,   RIGHT_ARM,  frames(534, 596),   0.13, toward(OWN_BACK), ease(14, 12));
         curve  (LINDVERNE, LEFT_ARM,   frames(530, 596),   0.14, toward(OWN_BACK), ease(14, 12));
    /* Up to the raised hands she winds up and swings back: the chest turns away from where the arm goes, then goes with it, and sinks a little with the hips before they rise. */
         turn   (ELDREDA,   CHEST,      frames(360, 486),   about(UP, -7), ease(26, 56));
         turn   (LINDVERNE, CHEST,      frames(360, 486),   about(UP, 7), ease(26, 56));
         turn   (DRACAENE,  CHEST,      frames(352, 480),   about(UP, -6), ease(26, 56));
         turn   (ELDREDA,   CHEST,      frames(520, 660),   about(UP, 7), ease(40, 56));
         turn   (LINDVERNE, CHEST,      frames(520, 660),   about(UP, -7), ease(40, 56));
         turn   (DRACAENE,  CHEST,      frames(500, 650),   about(UP, 7), ease(40, 56));
         place  (ALL,       HIPS,       frames(668, 704),   to(DOWN, 0.014), ease(16, 12));
         later  (ELDREDA,   CHEST,      frames(476, 660),   3, at(frame(540)));
         later  (LINDVERNE, CHEST,      frames(480, 664),   3, at(frame(544)));
    /* What hangs at the end of an arm comes last. In the rise the elbow leads, and the fist hangs from the wrist until it is up. */
         drag   (ELDREDA,   HANDS,      frames(364, 700),   8, ease(8, 14));
         drag   (ELDREDA,   RIGHT_HAND, frames(504, 612),   24, ease(14, 14));
         bend   (ELDREDA,   RIGHT_HAND, frames(508, 590),   wrist(PALM, 38), by(0.75), ease(30, 26));
         bend   (LINDVERNE, LEFT_HAND,  frames(508, 592),   wrist(PALM, 38), by(0.75), ease(30, 26));
         drag   (LINDVERNE, LEFT_HAND,  frames(506, 616),   24, ease(14, 14));
         drag   (DRACAENE,  RIGHT_HAND, frames(486, 600),   16, ease(14, 14));
         drag   (LINDVERNE, HANDS,      frames(364, 700),   10, ease(8, 14));
         drag   (DRACAENE,  HANDS,      frames(356, 700),   8, ease(8, 14));
         drag   (DRACAENE,  HANDS,      frames(726, 1190),  8, ease(14, 10));
         drag   (ELDREDA,   HANDS,      frames(1120, 1164), 9, ease(14, 6));

    /* ---- Hold it tight ---- */
    /* Seasoned dancers: from one pose to the next each goes one smooth way, and once she is there and has settled nothing moves any more. The reading of the video left ripples of 1 to 2 cm on nearly every way. */
    /* These lines take them out, and so come after all that moves her. */
    done(steady (ELDREDA,   parts(HIPS, CHEST, HEAD, ARMS), frames(376, 2068), within(0.01, 2), ease(20, 20)));
    done(steady (LINDVERNE, parts(HIPS, CHEST, HEAD, ARMS), frames(376, 2068), within(0.015, 3), ease(20, 20)));
    done(steady (DRACAENE,  parts(HIPS, CHEST, HEAD, ARMS), frames(376, 2068), within(0.015, 3), ease(20, 20)));
    /* Here they hold hands, and each is steadied by herself: so by less, or their hands would come apart. */
    done(steady (ALL,       parts(HIPS, CHEST, HEAD, ARMS), frames(2048, 2262), within(0.005, 1), comes(20)));
    /* Tight, but not frozen, and so below the lines that steady: breath through the calm clip of the game. No more than that: while Dracaene dances alone the two at the sides hold still and look up */
    /* past the hand that is high, as the dancers do, from the Intro's end until each of them opens her arms. The owner wants no glances and no shifting of weight there. */
         life   (ELDREDA,   parts(HIPS, CHEST, HEAD, ARMS), frames(376, 1160), clip_at("MC_Idle_Loop", 0), elbows(2), ease(40, 30));
    done(life   (LINDVERNE, parts(HIPS, CHEST, HEAD, ARMS), frames(376, 1255), clip_at("MC_Idle_Loop", 80), elbows(2), ease(40, 30)));
         life   (DRACAENE,  parts(HIPS, CHEST, HEAD, ARMS), frames(376, 770), clip_at("MC_Idle_Loop", 160), elbows(2), by(0.8), ease(40, 30));
    /* Their legs are as steady, now that the hips have come to where they will be: knees do not swing in and out, feet do not turn and tilt to and fro. Lifts of a heel, steps and jumps stay as they are. */
    done(steady (ALL,       LEGS,       frames(0, 2262),    within(0, 3), goes(20)));
    /* And below them only what touches, as that has to be exact. */
    /* The fingertips of the left hand rest lightly on the front of her left shoulder: the elbow at her side, the wrist high. */
    done(turn   (DRACAENE,  LEFT_ARM,   frames(1278, 1346), about(OWN_FRONT, -5), ease(16, 14)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(1278, 1346), to(OWN_LEFT, 0.039, UP, 0.008, OWN_BACK, 0.04), ease(16, 14)));
    done(palm   (DRACAENE,  LEFT_HAND,  frames(1278, 1346), looks(DOWN, DOWN, OWN_BACK), point(OWN_RIGHT, OWN_RIGHT, DOWN, OWN_BACK), ease(14, 14)));
    done(fingers(DRACAENE,  LEFT_HAND,  frames(1282, 1344), bent(four_fingers(22, 12, 8), spread(5), thumb(30, 10, 10, 10)), ease(12, 12)));
         meet   (DRACAENE,  ARMS,       frames(1366, 1451), left_at(MIDDLE_TIP), right_at(MIDDLE_TIP), apart(OWN_RIGHT, 0.008), ease(12, 7));
}
