/* 2_pre_chorus_1.c: a stretch of the dance in code of which nothing is carried out any more: its wishes are in the dance already, and stand here in done( ), to be read.
 * In:     the dancers, moves and shapes of hands by name, names.h, and the words of src/shared/dance_words.h
 * Out:    nothing, until a call stands here outside of done( ) again: it would be carried out in the place where the_dance.c has wishes(pre_chorus_1)
 * Test:   tests/shared/test_whole_dance.c */
#include "names.h"

WISHES(pre_chorus_1)
{
    /* ---- Pre-chorus 1, bars 25 to 28 ---- */
    /* Up out of the bow and apart, and Lindverne comes to the front. Each stands where her dancer does: as read they stood too far to one side, and up to half a metre too far */
    /* back; only Eldreda first goes a little further back, behind the other two. The lines go on into Build 1, */
    /* up to where all three cross, or Lindverne would walk backwards at the border. Her right foot stands from 2224 to 2343 on a spot in accepted frames, and so stays there. */
    done(place  (LINDVERNE, BODY,       frames(2262, 2830), to(RIGHT, 0.16, FRONT, 0.2), ease(50, 60)));
    done(place  (LINDVERNE, BODY,       frames(2340, 2830), to(FRONT, 0.26), ease(60, 60)));
    /* They come and go slowly, inside of ways that the dancers go anyway: quick ones had the hips surge where the dancers glide. */
    done(place  (DRACAENE,  BODY,       frames(2284, 2468), to(RIGHT, 0.2), ease(24, 24)));
    done(place  (DRACAENE,  BODY,       frames(2280, 2820), to(FRONT, 0.18), ease(50, 50)));
    done(place  (DRACAENE,  BODY,       frames(2446, 2820), to(FRONT, 0.12), ease(60, 50)));
    done(place  (DRACAENE,  BODY,       frames(2444, 2502), to(RIGHT, 0.14), ease(20, 24)));
    done(place  (ELDREDA,   BODY,       frames(2262, 2350), to(LEFT, 0.11, BACK, 0.1), ease(30, 50)));
    done(place  (ELDREDA,   BODY,       frames(2350, 2510), to(RIGHT, 0.12), ease(60, 50)));
    done(place  (ELDREDA,   BODY,       frames(2440, 2840), to(FRONT, 0.15), ease(60, 50)));
    /* Lindverne's feet by the dancer's shoes, not by the hems of her wide black trousers: the left one slides in, lands across the right one, her weight over it; */
    /* the back toes stay down, heel up, until 2380; then the left one slides in along the floor again. */
    done(place  (LINDVERNE, HIPS,       frames(2262, 2470), to(LEFT, 0.12), ease(44, 60)));
    done(place  (LINDVERNE, RIGHT_LEG,  frames(2362, 2510), to(LEFT, 0.1, BACK, 0.09), ease(20, 14)));
    /* While all glide to the right the free foot stays on the floor and is drawn in slowly, up to the heel of the other one, and then crosses in the same one arc. */
    /* No foot is bent on its shin further than feet go: Lindverne's by 47 degrees at most, as at 2236, and Dracaene's as at 2238. A foot that lies turned out gets that from the hip too. */
    /* Lindverne's left foot is turned out before the glide begins, as her dancer's is from 2206 on, and stays so; it comes to right behind the right heel at 2284, and only then the heel lifts. */
    done(turn   (LINDVERNE, LEFT_LEG,   frames(2196, 2292), about(UP, -8), ease(12, 14)));
    done(roll   (LINDVERNE, LEFT_FOOT,  frames(2196, 2262), over(TOES_OUT, 30), ease(12, 24)));
    done(place  (LINDVERNE, LEFT_LEG,   frames(2262, 2470), to(LEFT, 0.22), ease(40, 50)));
    done(step   (LINDVERNE, LEFT_LEG,   frames(2256, 2300), frames(2258, 2298), halfway(UP, 0.04)));
    done(place  (LINDVERNE, LEFT_LEG,   frames(2264, 2302), to(LEFT, 0.13, BACK, 0.06, DOWN, 0.1), ease(16, 16)));
    done(roll   (LINDVERNE, LEFT_FOOT,  frames(2264, 2302), over(TOES_OUT, 16), ease(16, 16)));
    done(step   (LINDVERNE, LEFT_LEG,   frames(2228, 2286), frames(2230, 2283), halfway(UP, 0, LEFT, 0.03)));
    done(step   (LINDVERNE, LEFT_LEG,   frames(2274, 2306), frames(2276, 2304), halfway(UP, -0.04)));
    done(step   (LINDVERNE, RIGHT_LEG,  frames(2204, 2230), frames(2206, 2227), halfway(UP, 0.01)));
    done(place  (LINDVERNE, HIPS,       frames(2224, 2286), to(DOWN, 0.01), ease(14, 46)));
    /* Dracaene's left leg is one long curve that sags, the knee a little inwards of the line from hip to ankle, the shin leaning out. The foot stays some 15 cm behind the */
    /* right one, as her dancer's does; as read it came to lie before it. */
    /* Knees are as steady as the dancers': each foot goes one single way, `step`, and not three short ones that pull against each other. The foot is placed first, in towards the */
    /* other one and then back, and the hips go up over it after that: a leg that is asked for more than its length takes the hips down, and both knees buckle. */
    done(place  (DRACAENE,  HIPS,       frames(2226, 2292), to(LEFT, 0.04), ease(24, 16)));
    done(place  (DRACAENE,  HIPS,       frames(2234, 2296), to(UP, 0.045), ease(24, 16)));
    done(turn   (DRACAENE,  LEFT_LEG,   frames(2226, 2290), about(UP, 34), ease(14, 26)));
    done(roll   (DRACAENE,  LEFT_FOOT,  frames(2230, 2286), over(INNER, 12, TOES_OUT, 2), ease(12, 18)));
    done(place  (DRACAENE,  LEFT_LEG,   frames(2228, 2300), to(LEFT, 0.12, BACK, 0.28), ease(22, 22)));
    done(step   (DRACAENE,  LEFT_LEG,   frames(2233, 2281), frames(2235, 2277), halfway(UP, -0.02, LEFT, 0.04)));
    done(place  (DRACAENE,  LEFT_LEG,   frames(2242, 2292), to(DOWN, 0.02), ease(24, 12)));
    done(step   (DRACAENE,  LEFT_LEG,   frames(2273, 2294), frames(2275, 2292), halfway(UP, -0.02)));
    done(place  (DRACAENE,  HIPS,       frames(2232, 2306), to(UP, 0.12), ease(18, 26)));
    /* Eldreda goes the other way, so her right foot is the free one: it glides in on its toes, the heel up; as read it was lifted. */
    done(step   (ELDREDA,   RIGHT_LEG,  frames(2222, 2256), frames(2224, 2252), halfway(UP, 0)));
    /* Eldreda's goes on in the same slide, up to where it crosses. */
    done(place  (ELDREDA,   RIGHT_LEG,  frames(2264, 2314), to(DOWN, 0.1), ease(16, 26)));
    done(step   (ELDREDA,   RIGHT_LEG,  frames(2254, 2288), frames(2256, 2284), halfway(UP, 0)));
    /* Lindverne's next step ends as far from her other foot as her dancer's. */
    done(place  (LINDVERNE, LEFT_LEG,   frames(2412, 2488), to(LEFT, 0.09, BACK, 0.07), ease(25, 22)));
    done(place  (LINDVERNE, LEFT_LEG,   frames(2460, 2510), to(LEFT, 0.07), ease(14, 16)));
    done(step   (LINDVERNE, LEFT_LEG,   frames(2410, 2462), frames(2413, 2459), halfway(UP, -0.02, BACK, 0.06)));
    done(place  (LINDVERNE, HIPS,       frames(2404, 2510), to(LEFT, 0.03), ease(34, 30)));
    /* Her feet stand closer than her hips are wide, and her left knee leans in to the right one, as her dancer's. */
    done(turn   (LINDVERNE, LEFT_LEG,   frames(2424, 2502), about(UP, 10), ease(24, 18)));
    done(place  (LINDVERNE, HIPS,       frames(2346, 2440), to(BACK, 0.15), ease(30, 30)));
    /* One wave through Lindverne's whole body, as her dancer's: she gathers and sits back over her heels; the head shoots forward while the hips still wait; she drops into her knees; */
    /* and then hips, chest and lifted chin are pushed out and up together, over the balls of her feet. Two pushes, the first one held back, and no way back between them. */
    done(place  (LINDVERNE, HIPS,       frames(2412, 2500), to(BACK, 0.09), ease(34, 26)));
    done(place  (LINDVERNE, HIPS,       frames(2488, 2552), to(FRONT, 0.07), ease(30, 24)));
    done(turn   (LINDVERNE, parts(CHEST, HEAD), frames(2472, 2550), about(OWN_LEFT, -10), ease(16, 30)));
    /* The back leg comes up slowly, Lindverne's and Dracaene's alike, as the middle dancer's: the heel first, the toes on the floor until about 2354, and then the shin folds back */
    /* while the knee bends evenly. */
    done(place  (LINDVERNE, RIGHT_LEG,  frames(2350, 2412), to(DOWN, 0.1), ease(34, 20)));
    done(step   (LINDVERNE, RIGHT_LEG,  frames(2322, 2392), frames(2324, 2388), halfway(UP, -0.05)));
    done(step   (DRACAENE,  RIGHT_LEG,  frames(2332, 2382), frames(2334, 2378), halfway(UP, -0.05)));
    /* Eldreda's right foot lands further front; the left one stays behind on its toes, heel up, and is drawn in along the floor in one way. The reading lost it there, hidden behind Lindverne. */
    done(place  (ELDREDA,   RIGHT_LEG,  frames(2286, 2412), to(FRONT, 0.2), ease(22, 14)));
    done(step   (ELDREDA,   RIGHT_LEG,  frames(2280, 2316), frames(2282, 2314), halfway(UP, 0.04, LEFT, 0.06)));
    done(place  (ELDREDA,   HIPS,       frames(2286, 2412), to(FRONT, 0.1), ease(30, 40)));
    done(roll   (ELDREDA,   LEFT_FOOT,  frames(2320, 2382), over(HEEL_UP, 45), ease(14, 20)));
    done(place  (ELDREDA,   LEFT_LEG,   frames(2300, 2382), to(RIGHT, 0.37, BACK, 0.1, UP, 0.06), ease(28, 19)));
    done(place  (ELDREDA,   LEFT_LEG,   frames(2334, 2392), to(DOWN, 0.13), ease(24, 20)));
    done(step   (ELDREDA,   LEFT_LEG,   frames(2310, 2372), frames(2312, 2368), halfway(UP, 0)));
    /* Once a foot has landed the pelvis closes in over it, in one arc, and rises over it; as read it stayed 15 to 25 cm away from it. */
    done(place  (DRACAENE,  HIPS,       frames(2222, 2258), to(LEFT, 0.05), ease(18, 18)));
    done(place  (DRACAENE,  HIPS,       frames(2294, 2388), to(LEFT, 0.19), ease(34, 38)));
    done(place  (DRACAENE,  HIPS,       frames(2298, 2372), to(UP, 0.04), ease(22, 30)));
    done(place  (LINDVERNE, HIPS,       frames(2244, 2314), to(UP, 0.09), ease(46, 20)));
    done(place  (LINDVERNE, HIPS,       frames(2316, 2390), to(UP, 0.08), ease(30, 18)));
    done(place  (LINDVERNE, HIPS,       frames(2340, 2392), to(UP, 0.05), ease(22, 24)));
    done(place  (LINDVERNE, HIPS,       frames(2304, 2446), to(LEFT, 0.09), ease(36, 44)));
    done(place  (LINDVERNE, HIPS,       frames(2306, 2396), to(BACK, 0.05), ease(34, 22)));
    done(place  (ELDREDA,   HIPS,       frames(2302, 2372), to(RIGHT, 0.13), ease(34, 32)));
    done(place  (ELDREDA,   HIPS,       frames(2356, 2470), to(LEFT, 0.08), ease(26, 30)));
    /* Eldreda grows tall over a leg that stretches, as her dancer's: out of the lunge over the front leg, and in the big pose over the standing one. Before the turn she sits back. */
    done(place  (ELDREDA,   HIPS,       frames(2300, 2396), to(UP, 0.11), ease(40, 22)));
    done(place  (ELDREDA,   HIPS,       frames(2438, 2500), to(BACK, 0.08), ease(28, 24)));
    /* Feet that carry little lie turned out, and the free one glides: Eldreda's right one is drawn in along the floor from 2424 on, and Dracaene's left one goes out just above it */
    /* from 2441 to 2466; as read it hopped there by 18 cm. */
    done(roll   (LINDVERNE, RIGHT_FOOT, frames(2298, 2398), over(TOES_OUT, 14), ease(26, 16)));
    done(roll   (ELDREDA,   LEFT_FOOT,  frames(2402, 2470), over(TOES_OUT, 20), ease(12, 12)));
    done(roll   (ELDREDA,   RIGHT_FOOT, frames(2404, 2474), over(INNER, 10, TOES_OUT, 4), ease(20, 20)));
    done(step   (ELDREDA,   RIGHT_LEG,  frames(2388, 2424), frames(2390, 2420), halfway(UP, 0)));
    done(place  (ELDREDA,   RIGHT_LEG,  frames(2400, 2466), to(RIGHT, 0.05), ease(24, 30)));
    done(step   (ELDREDA,   RIGHT_LEG,  frames(2420, 2472), frames(2424, 2468), halfway(UP, -0.04)));
    done(place  (DRACAENE,  RIGHT_LEG,  frames(2386, 2484), to(RIGHT, 0.09), ease(14, 14)));
    done(step   (DRACAENE,  RIGHT_LEG,  frames(2460, 2484), frames(2463, 2481), halfway(UP, 0.1)));
    done(place  (DRACAENE,  LEFT_LEG,   frames(2438, 2486), to(RIGHT, 0.1), ease(24, 16)));
    done(step   (DRACAENE,  LEFT_LEG,   frames(2438, 2470), frames(2441, 2466), halfway(UP, 0.015)));
    /* Dracaene's left side is one long stretch from hip to armpit, her left shoulder pulled up. Her raised arm goes steeply up; as read it pointed half to the front. */
    /* As it comes down the forearm is upright, so the turn goes before that. The other arm stays level while the chest leans. */
    done(counter(DRACAENE,  parts(CHEST, HEAD), frames(2276, 2376), sway(LEAN, 12), ease(40, 22)));
    done(turn   (DRACAENE,  LEFT_ARM,   frames(2280, 2372), about(LEFT, -32), ease(36, 20)));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(2290, 2376), about(FRONT, 14), ease(26, 22)));
    /* Lindverne's hands come before her chest, first in the turn and not at her belly. */
    done(place  (LINDVERNE, ARMS,       frames(2282, 2332), to(UP, 0.08), ease(19, 24)));
    /* Then her palms come together under her chin, and leave her face free on the way. */
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2374, 2396), to(OWN_RIGHT, 0.09), ease(9, 8)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2374, 2396), to(OWN_LEFT, 0.09), ease(9, 8)));
    done(place  (LINDVERNE, ARMS,       frames(2380, 2405), to(UP, 0.06), ease(11, 8)));
    /* With the hands pressed down beside the hips the arms stand out a little: as read Eldreda's upper arms lay 13 mm deep in her chest. */
    done(turn   (ELDREDA,   LEFT_ARM,   frames(2452, 2558), about(OWN_FRONT, -10), ease(18, 22)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2452, 2558), about(OWN_FRONT, 10), ease(18, 22)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(2488, 2520), to(DOWN, 0.04), ease(12, 14)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2462, 2558), to(OWN_LEFT, 0.05), ease(18, 22)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2462, 2558), to(OWN_RIGHT, 0.05), ease(18, 22)));
    /* Both index fingers at the cheeks, thumbs up, backs of the hands to the front as read. The elbows go out to the side, and then */
    /* the hands are put so that the tips lie at the cheeks. Into Build 1, as long as each holds it. */
    /* Lindverne's right hand crept on to her cheek after her dancer's had stopped. */
    /* As she sits back over her heels the raised hand stays where her dancer's is. */
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2432, 2476), to(UP, 0.03), ease(14, 16)));
    done(earlier(LINDVERNE, RIGHT_ARM,  frames(2540, 2600), 6, at(frame(2563))));
    done(turn   (LINDVERNE, LEFT_ARM,   frames(2541, 2626), about(OWN_FRONT, -30), ease(17, 12)));
    done(turn   (LINDVERNE, RIGHT_ARM,  frames(2539, 2626), about(OWN_FRONT, 30), ease(17, 12)));
    done(place  (LINDVERNE, LEFT_ARM,   frames(2541, 2626), to(OWN_LEFT, 0.03, UP, 0.06, OWN_FRONT, 0.01), ease(17, 12)));
    done(place  (LINDVERNE, RIGHT_ARM,  frames(2539, 2626), to(OWN_RIGHT, 0.04, DOWN, 0.03, OWN_BACK, 0.01), ease(17, 12)));
    done(turn   (ELDREDA,   LEFT_ARM,   frames(2541, 2650), about(OWN_FRONT, -30), ease(17, 12)));
    done(turn   (ELDREDA,   RIGHT_ARM,  frames(2541, 2650), about(OWN_FRONT, 30), ease(17, 12)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2541, 2650), to(UP, 0.08, OWN_BACK, 0.01), ease(17, 12)));
    done(place  (ELDREDA,   RIGHT_ARM,  frames(2541, 2650), to(OWN_LEFT, 0.03, DOWN, 0.06, OWN_FRONT, 0.01), ease(17, 12)));
    done(turn   (DRACAENE,  LEFT_ARM,   frames(2541, 2664), about(OWN_FRONT, -30), ease(17, 12)));
    done(turn   (DRACAENE,  RIGHT_ARM,  frames(2541, 2664), about(OWN_FRONT, 30), ease(17, 12)));
    done(place  (DRACAENE,  LEFT_ARM,   frames(2541, 2664), to(OWN_LEFT, 0.05, UP, 0.04, OWN_BACK, 0.01), ease(17, 12)));
    done(place  (DRACAENE,  RIGHT_ARM,  frames(2541, 2664), to(OWN_RIGHT, 0.05, DOWN, 0.04), ease(17, 12)));
    /* Hands: open and soft in the big arms; the index finger points, thumb up, for the cheeks. */
    /* `wing`: long fingers with gaps between them, the thumb hanging down. `fan`: an open hand up to the sky. */
    done(fingers(ALL,       HANDS,      frames(2224, 2558), OPEN, ease(12, 10)));
    /* The wrist leads: it bends to the palm as an arm rises and back as it sinks, and pressed down it is bent back as far as the dancers'. */
    done(bend   (ALL,       HANDS,      frames(2226, 2288), wrist(PALM, 32), ease(12, 9)));
    done(bend   (ALL,       HANDS,      frames(2278, 2304), wrist(BACK, 35), ease(9, 9)));
    done(bend   (ALL,       HANDS,      frames(2312, 2368), wrist(PALM, 34), ease(11, 10)));
    done(bend   (ALL,       HANDS,      frames(2358, 2388), wrist(BACK, 32), ease(10, 10)));
    /* Dracaene's raised hand folds over the wrist, palm down, and the fingers reach out to the side. */
    done(palm   (DRACAENE,  LEFT_HAND,  frames(2304, 2364), looks(DOWN, DOWN, BACK), point(RIGHT, RIGHT, UP), ease(14, 12)));
    done(bend   (ALL,       HANDS,      frames(2404, 2456), wrist(PALM, 34), ease(11, 10)));
    done(bend   (ALL,       HANDS,      frames(2446, 2478), wrist(BACK, 35), ease(10, 10)));
    done(bend   (ALL,       HANDS,      frames(2476, 2550), wrist(BACK, 65, IN, 10, THUMB, 0), ease(12, 9)));
    /* Hands like wings in the big arms, as the song is about an angel: palm down and away, folded over the wrist, the fingers a fan. They close softly between two arms. */
    done(turn   (DRACAENE,  HANDS,      frames(2226, 2288), about(PALM, 14), ease(12, 10)));
    done(turn   (DRACAENE,  RIGHT_HAND, frames(2312, 2368), about(PALM, 14), ease(11, 10)));
    done(turn   (DRACAENE,  HANDS,      frames(2404, 2456), about(PALM, 14), ease(11, 10)));
    done(turn   (ALL,       HANDS,      frames(2226, 2292), about(IN, 22), ease(12, 12)));
    done(turn   (dancers(ELDREDA, LINDVERNE), HANDS, frames(2308, 2384), about(IN, 22), ease(12, 12)));
    done(turn   (DRACAENE,  RIGHT_HAND, frames(2308, 2384), about(IN, 22), ease(12, 12)));
    done(turn   (ALL,       HANDS,      frames(2402, 2472), about(IN, 22), ease(12, 12)));
    done(fingers(ALL,       HANDS,      frames(2226, 2292), WING, ease(12, 12)));
    done(fingers(ALL,       HANDS,      frames(2308, 2384), WING, ease(12, 12)));
    done(fingers(ALL,       HANDS,      frames(2402, 2474), WING, ease(12, 10)));
    /* Eldreda's left hand opens to the sky, its fingers stretched and spread. */
    done(palm   (ELDREDA,   LEFT_HAND,  frames(2228, 2290), looks(BACK, RIGHT), point(UP, UP, RIGHT), ease(14, 12)));
    done(palm   (ELDREDA,   LEFT_HAND,  frames(2404, 2460), looks(BACK, RIGHT), point(UP, UP, RIGHT), ease(14, 12)));
    done(fingers(ELDREDA,   LEFT_HAND,  frames(2228, 2290), FAN, ease(12, 12)));
    done(fingers(ELDREDA,   LEFT_HAND,  frames(2404, 2460), FAN, ease(12, 12)));
    /* Palm to palm, fingers up. */
    done(palm   (LINDVERNE, RIGHT_HAND, frames(2384, 2402), looks(OWN_LEFT), point(UP, UP, OWN_FRONT), ease(7, 7)));
    done(palm   (LINDVERNE, LEFT_HAND,  frames(2384, 2402), looks(OWN_RIGHT), point(UP, UP, OWN_FRONT), ease(7, 7)));
    /* The hands at the cheeks. */
    done(fingers(ELDREDA,   HANDS,      frames(2546, 2650), POINT, ease(12, 12)));
    done(fingers(DRACAENE,  HANDS,      frames(2546, 2664), POINT, ease(12, 12)));
    done(fingers(LINDVERNE, HANDS,      frames(2546, 2626), POINT, ease(12, 12)));
    /* The chest answers the hips and the hands drag behind. The ways of the hands are round by themselves, but for Eldreda's right one. */
    done(counter(ALL,       parts(CHEST, HEAD, ARMS), frames(2270, 2480), sway(CHEST_TURNS, 1.4), ease(20, 20)));
    done(curve  (ELDREDA,   RIGHT_ARM,  frames(2262, 2480), 0.17, ease(12, 12)));
    done(drag   (ELDREDA,   HANDS,      frames(2284, 2480), 9, ease(12, 10)));
    done(drag   (LINDVERNE, HANDS,      frames(2284, 2382), 11, ease(12, 8)));
    done(drag   (LINDVERNE, HANDS,      frames(2402, 2480), 11, ease(8, 10)));
    done(drag   (DRACAENE,  HANDS,      frames(2284, 2480), 6, ease(12, 10)));
    /* They look at the audience, and where the dancers' faces point beside it; Eldreda and Dracaene look away while they spin round, 2482 to 2512. */
    /* Eldreda's eyes go with her face, off to the side as her dancer's, until she has turned round; only then does she look at the audience. */
    /* Lindverne's go with her face too, up along her arm in the big pose; the reading misses that her dancer lifts the chin there. */
    done(look   (LINDVERNE, HEAD,       frames(2262, 2592), AUDIENCE, face_beside(UP, 4), ease(20, 20)));
    done(look   (ELDREDA,   HEAD,       frames(2262, 2488), AS_BEFORE, ease(20, 10)));
    done(look   (DRACAENE,  HEAD,       frames(2262, 2482), AUDIENCE, face_beside(UP, 4), ease(20, 16)));
    done(look   (dancers(ELDREDA, DRACAENE), HEAD, frames(2508, 2592), AUDIENCE, face_beside(UP, 4), ease(10, 20)));
    done(look   (LINDVERNE, HEAD,       frames(2278, 2394), AS_BEFORE, ease(24, 14)));
    done(turn   (LINDVERNE, HEAD,       frames(2298, 2378), about(OWN_LEFT, 16), ease(16, 16)));
    done(look   (LINDVERNE, HEAD,       frames(2490, 2552), AUDIENCE, face_beside(UP, 32), ease(18, 20)));
    done(look   (DRACAENE,  HEAD,       frames(2304, 2374), AUDIENCE, face_beside(LEFT, 24, UP, 8), ease(18, 18)));
    /* Where the dancers glide the hips glide too, and do not push off anew at each step; how they rise and sink stays, as the knees give at each landing. */
    /* Not where a dancer sets off and stops, or sways: that is danced. */
    done(steady (DRACAENE,  HIPS,       frames(2223, 2440), within(0.05, 0), level(), ease(22, 20)));
    done(steady (ELDREDA,   HIPS,       frames(2300, 2452), within(0.04, 0), level(), ease(20, 20)));
    done(steady (ALL,       HIPS,       frames(2520, 2640), within(0.03, 0), level(), ease(20, 20)));
    done(steady (LINDVERNE, HIPS,       frames(2223, 2300), within(0.04, 0), level(), ease(14, 20)));
    done(steady (ELDREDA,   HIPS,       frames(2223, 2300), within(0.03, 0), level(), ease(14, 20)));
    done(steady (DRACAENE,  HIPS,       frames(2230, 2292), within(0.02, 0), ease(12, 12)));
    done(steady (LINDVERNE, HIPS,       frames(2306, 2386), within(0.03, 0), ease(14, 12)));
    /* No small ripples; and below that, or it would be steadied away, breath in the moving holds. */
    done(steady (ALL,       parts(HIPS, CHEST, HEAD, ARMS), frames(2262, 2592), within(0.01, 2), ease(16, 16)));
    done(steady (ALL,       LEGS,       frames(2262, 2592), within(0, 3), ease(16, 16)));
    done(life   (ELDREDA,   parts(HIPS, CHEST, HEAD, ARMS), frames(2262, 2592), clip_at("MC_Idle_Loop", 0), elbows(2), by(0.8), ease(40, 30)));
    /* Her standing leg stays long through the big pose, as her dancer's; behind the lines that steady her hips, which would take them down again. */
    done(place  (ELDREDA,   HIPS,       frames(2390, 2480), to(UP, 0.09), ease(34, 36)));
    done(life   (LINDVERNE, parts(HIPS, CHEST, HEAD, ARMS), frames(2262, 2592), clip_at("MC_Idle_Loop", 80), elbows(2), by(0.8), ease(40, 30)));
    done(life   (DRACAENE,  parts(HIPS, CHEST, HEAD, ARMS), frames(2262, 2592), clip_at("MC_Idle_Loop", 160), elbows(2), by(0.8), ease(40, 30)));
    /* Below the breath, so that the palms stay together. */
    done(meet   (LINDVERNE, ARMS,       frames(2384, 2400), left_at(IN_PALM), right_at(IN_PALM), apart(OWN_RIGHT, 0.04), ease(7, 6)));
    /* Eldreda's left arm comes down to its next move in one smooth way, the elbow first, as her dancer's shadow on the wall shows it. */
    done(place  (ELDREDA,   LEFT_ARM,   frames(2321, 2343), to(RIGHT, 0.018, DOWN, 0.041), ease(11, 11)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2335, 2354), to(LEFT, 0.004, UP, 0.022), ease(9, 10)));
    done(steady (ELDREDA,   LEFT_ARM,   frames(2317, 2366), within(0.012, 2), ease(10, 10)));
    done(place  (ELDREDA,   LEFT_ARM,   frames(2359, 2387), to(LEFT, 0.155, DOWN, 0.043, BACK, 0.031), ease(20, 8)));
    done(turn   (ELDREDA,   LEFT_ARM,   frames(2350, 2390), about(LEFT, -86), ease(29, 11)));
    done(turn   (ELDREDA,   LEFT_ARM,   frames(2376, 2399), about(LEFT, 36), ease(16, 7)));
    done(turn   (ELDREDA,   LEFT_ARM,   frames(2355, 2395), about(FRONT, 76), ease(24, 16)));
    done(turn   (ELDREDA,   LEFT_ARM,   frames(2356, 2388), about(FRONT, -50), ease(18, 14)));
    done(turn   (ELDREDA,   LEFT_ARM,   frames(2352, 2391), about(UP, 32), ease(29, 10)));
    done(bend   (ELDREDA,   LEFT_HAND,  frames(2317, 2398), wrist(PALM, 29), ease(12, 14)));
    done(bend   (ELDREDA,   LEFT_HAND,  frames(2362, 2392), wrist(BACK, 10, THUMB, 4), ease(15, 15)));
    done(fingers(ELDREDA,   LEFT_HAND,  frames(2358, 2393), bent(index_finger(14, 8), middle_finger(23, 11), ring_finger(19, 11), little_finger(4, 8), spread(11), thumb(32, 30, 7, 7)), ease(17, 17)));
}
