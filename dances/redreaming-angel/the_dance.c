/* the_dance.c: all that this dance is, from top to bottom: song, sections, moves, wishes, dancers, and what swings.
 * In:     its names, names.h, and the words of src/shared/dance_master.h, which says of each what it takes
 * Out:    a library, together with the other files of this folder: every program that is given this dance reads it
 * Test:   tests/shared/test_whole_dance.c
 *
 * To change something, change a call or add one, and run build.cmd: what is misspelled the compiler names, with its line. */
#include "names.h"
#include "dance_master.h"

THE_WHOLE_DANCE
{
    /* ReDreaming Angel: everything that belongs to this dance alone. The review room reads it when it starts.
     * Each call says one thing, and they are taken from top to bottom. */

    name("ReDreaming Angel");

    /* Private files, as they are named in the data folder. */
    song("1_source/song.wav");
    video("1_source/rehearsal.mp4");

    /* Beats a minute, beats in a bar, and when bar 1 begins, in seconds of the song.
     * The sections' times follow from these and their bars; nothing is rounded. */
    tempo(156);
    beats(4);
    first_bar(0.1095);

    /* When the dancers' files of the dance begin, in seconds of the song. */
    begins(0.011);

    /* The sections without a gap: the name, first and last bar, and what the owner has accepted.
     *   OPEN           not accepted yet
     *   OKAYISH        good enough for now
     *   ACCEPTED       all of it
     *   WAY_OUT_OPEN   the game's clip is accepted, its way out into the next section is not */
    section(INTRO, bars(1, 8), ACCEPTED);
    section(VERSE_1, bars(9, 16), ACCEPTED);
    section(VERSE_1_SECOND_HALF, bars(17, 24), ACCEPTED);
    section(PRE_CHORUS_1, bars(25, 28), ACCEPTED);
    section(BUILD_1, bars(29, 32), ACCEPTED);
    section(CHORUS_1, bars(33, 48), OPEN);
    section(POST_CHORUS_1, bars(49, 56), OPEN);
    section(DROP_1, bars(57, 64), WAY_OUT_OPEN);
    section(VERSE_2, bars(65, 72), OPEN);
    section(VERSE_2_SECOND_HALF, bars(73, 80), OPEN);
    section(PRE_CHORUS_2, bars(81, 84), OPEN);
    section(BUILD_2, bars(85, 87), OPEN);
    section(BREAK, bars(88, 92), OPEN);
    section(CHORUS_2, bars(93, 104), OPEN);
    section(POST_CHORUS_2, bars(105, 112), OPEN);
    section(DROP_2, bars(113, 120), WAY_OUT_OPEN);
    section(ENDING, bars(121, 124), OPEN);
    open_again(frames(1214, 1310));
    open_again(frames(1462, 1650));
    open_again(frames(2896, 2960));

    /* The moves of the dance, as they are meant; they hold for all three. A move goes from one key pose to the next. Here stands only
     * what a person has to say; how it goes in the dance itself, src/7_flow measures, and it says where the two differ. They stand
     * in the order of the dance. Of each:
     *   its name     in a few words what she does, as names.h has it; from the frame of the key pose before it to that of its own, as the
     *                timeline counts them; and its lead: hips, chest, head, arms, hands or feet
     *   tells        what the key pose at its end tells
     *   held_until   until which frame she keeps that pose alive, if she does
     *   goes_like    if it is meant to go as another one, the name of that: the two are then held against each other
     * NOT_YET_SAID stands for what she does, and tells("open") for what the key pose tells, where nobody has filled it in yet:
     *   written_move(STEP_TO_THE_SIDE, frames(600, 623), LED_BY_HIPS, tells("open"), held_until(641));
     *
     * Drop 1 is the guide to how everything flows, but no proof: a move of another kind has numbers of its own. The game made
     * this dance and the owner fitted it to the three. What the key poses tell is Claude's reading of the pictures, and not the
     * owner's words. */
    written_move(RIGHT_KNEE_UP_OPEN_PALM_OUT, frames(5155, 5175), LED_BY_HIPS, tells("light and playful, on the beat"));
    written_move(RIGHT_FOOT_DOWN_ARMS_LOW, frames(5175, 5199), LED_BY_FEET, tells("gathers for the next"));
    written_move(LEFT_KNEE_UP_PALM_TO_THE_OTHER_SIDE, frames(5199, 5220), LED_BY_HIPS, tells("the answer to the first"), goes_like(RIGHT_KNEE_UP_OPEN_PALM_OUT));
    written_move(LEFT_FOOT_DOWN, frames(5220, 5242), LED_BY_FEET, tells("gathers"), goes_like(RIGHT_FOOT_DOWN_ARMS_LOW));
    written_move(RIGHT_KNEE_UP_AGAIN, frames(5242, 5264), LED_BY_CHEST, tells("the third in the row"), goes_like(RIGHT_KNEE_UP_OPEN_PALM_OUT));
    written_move(RIGHT_FOOT_DOWN_AGAIN, frames(5264, 5285), LED_BY_FEET, tells("gathers"), goes_like(RIGHT_FOOT_DOWN_ARMS_LOW));
    written_move(WEIGHT_SHIFT_TO_ONE_SIDE_FOREARMS_BEFORE_THE_CHEST, frames(5285, 5308), LED_BY_HIPS, tells("small and close to herself"));
    written_move(WEIGHT_SHIFT_BACK_HANDS_BEFORE_THE_CHEST, frames(5308, 5335), LED_BY_HIPS, tells("the calm before the turn"));
    written_move(TURN_TO_PROFILE_LEANING_FORWARD_HANDS_LOW, frames(5335, 5355), LED_BY_CHEST, tells("a silhouette, to be read from the side"), held_until(5373));
    written_move(ARMS_OVER_THE_HEAD_AND_ROUND_TO_THE_OTHER_PROFILE, frames(5373, 5430), LED_BY_HIPS, tells("opens wide and shows the other side; the largest move"));
    written_move(ONE_ARM_HIGH_THE_OTHER_LOW, frames(5430, 5452), LED_BY_ARMS, tells("waves, while the legs stay calm"));
    written_move(THE_ARMS_CHANGE, frames(5452, 5473), LED_BY_CHEST, tells("the same with the other arm"));
    written_move(THE_ARMS_CHANGE_AGAIN, frames(5473, 5494), LED_BY_CHEST, tells("the same once more"), goes_like(THE_ARMS_CHANGE));
    written_move(LEFT_FOOT_UP_BEHIND_HER, frames(5494, 5513), LED_BY_HIPS, tells("ends the waves"));
    written_move(LEFT_FOOT_DOWN_HANDS_TO_THE_CHEST, frames(5513, 5539), LED_BY_ARMS, tells("back to herself"));
    written_move(WEIGHT_SHIFT, frames(5539, 5562), LED_BY_FEET, tells("gathers"));
    written_move(STEP_THE_HANDS_GO_ALONG, frames(5562, 5596), LED_BY_HANDS, tells("gathers"));
    written_move(STEP_BEGINNING_TO_TURN_TO_THE_FRONT, frames(5596, 5633), LED_BY_FEET, tells("gathers for the last"));
    written_move(TO_THE_FRONT_ON_A_WIDE_BASE_KNEES_BENT_ONE_HAND_OPEN_BESIDE_THE_HEAD, frames(5633, 5659), LED_BY_HANDS, tells("the finishing pose: a silhouette, to be read as a still picture"));
    written_move(THE_HANDS_CHANGE_SIDES_OVER_THE_SAME_BASE, frames(5659, 5684), LED_BY_HANDS, tells("the same pose, kept alive"), held_until(5700));

    /* The wishes for the Intro, Verse 1, Pre-chorus 1 and Build 1 are kept to be read: they are accepted, so nobody carries them out again. Those that touch frame 2961 or a later one, where
     * Chorus 1 begins, stand in remarks that begin with "done:", and so do those that touched a section after the accepted ones while an earlier one was accepted. The dance in 19_build_1_by_the_dancers has
     * them all in it, with Chorus 1 and Post-chorus 1 as they are so far; as calls they would be refused, as they touch accepted frames too, or be laid on twice.
     * Wishes: what is to go otherwise than it does. src/2_change carries them out, from top to bottom, each on what those above it
     * made; its README lists all kinds, and how far each goes; src/9_into_code/README.md has the words of each call. The wishes stand in the files beside this one, as calls. A call says
     *   who      a name of names.h, dancers(ELDREDA, DRACAENE), or ALL
     *   part     BODY, HIPS, CHEST, HEAD, LEFT_ARM, RIGHT_ARM, ARMS, LEFT_HAND, RIGHT_HAND, HANDS, LEFT_LEG, RIGHT_LEG, LEGS, LEFT_FOOT, RIGHT_FOOT or FEET, or parts(CHEST, HEAD);
     *            an arm is always meant with its hand, and a leg with its foot
     *   when     frames(2620, 2800) of the timeline, bars and beats as in between(beat(29, 3), beat(31, 1)), or a move that is written above, by its name. The first and
     *            the last frame stay as they are, and between them it comes and goes softly
     *   what     and by how much. Behind it may stand by(0.5) for half of it, and ease(12, 30) for in how many frames it comes and goes
     * They look like this:
     *   later(ALL, BODY, frames(2620, 2800), 6, at(frame(2703)));
     *   later(ALL, parts(CHEST, HEAD, ARMS), frames(2620, 2800), 4, at(frame(2703)));
     *   time(ALL, BODY, frames(2670, 2730), seen_in(frames(2695, 2711)), comes_in(frames(2698, 2708)));
     *   moving_hold(ELDREDA, BODY, WEIGHT_SHIFT, 12);
     *   place(ALL, BODY, frames(2640, 2800), to(LEFT, 0.1));
     *   place(ELDREDA, HIPS, frames(2640, 2800), to(DOWN, 0.05));
     *   turn(LINDVERNE, BODY, frames(2640, 2800), about(UP, 15));
     *   turn(ALL, CHEST, frames(2640, 2800), TO_AUDIENCE, by(0.5));
     *   size(ALL, parts(CHEST, HEAD), WEIGHT_SHIFT, 1.3, stays(POSE_BEFORE));
     *   steps(ALL, BODY, frames(2620, 2860), 1.1);
     *   arc(ALL, ARMS, frames(2659, 2703), 1.3);
     *   mirror(LINDVERNE, BODY, frames(2655, 2745));
     *   take(DRACAENE, BODY, frames(2655, 2745), done_by(ELDREDA));
     * Three more kinds go by the clips that the game's animators made for her, which are named by how they end: a hand is shaped as in one frame
     * of a clip, as its left or its right one if that is said; and life makes a moving hold as in a clip in which she stands, from
     * that frame of it on as the dance begins. What begins with the dance's first frame is there at once:
     *   hand(ALL, LEFT_ARM, frames(2620, 2800), clip_at("Dancing01_Loop", 405), as_its(LEFT_HAND), ease(8, 20));
     *   life(ELDREDA, BODY, frames(2640, 2800), clip_at("MC_Idle_Loop", 80), by(0.7));
     * And she stands as upright as in such a clip, if she is compared with it in some frames in which she stands calmly; with sideways() behind
     * them only to her sides:
     *   stand(ELDREDA, BODY, frames(2600, 2960), clip("MC_Idle_Loop"), standing_in(frames(2640, 2800)));
     * And two set a single foot: step has it lift, go over by one low arc and land, whatever it did in between; planted keeps its ball where it is in that frame:
     *   step(ELDREDA, RIGHT_LEG, frames(2640, 2690), frames(2650, 2676), halfway(UP, 0.03, LEFT, 0.02));
     *   planted(ELDREDA, RIGHT_LEG, frames(2670, 2740), frame(2700));
     * And two set a hand on an arm that goes on as before: bend has it bent at the wrist by so many degrees, BACK or PALM, THUMB or LITTLE, IN or OUT; palm has the palm look
     * one way and the fingers point another, on the stage or, with OWN_, as she faces, with more than one word for what lies between these ways:
     *   bend(ELDREDA, RIGHT_HAND, frames(2640, 2800), wrist(BACK, 65));
     *   palm(ELDREDA, HANDS, frames(2640, 2800), looks(UP), point(OWN_BACK, UP));
     * A hand that somebody holds stays where it was before all wishes, however those above it move the rest of her:
     *   held(ELDREDA, RIGHT_ARM, frames(2640, 2800));
     * As her hips sway counter has the chest answer them, and as an arm sets off and brakes drag has its hand hang back and fold over; both go below what shapes the pose:
     *   counter(ELDREDA, parts(CHEST, HEAD, ARMS), frames(2640, 2800), sway(TILT, 0.3, CHEST_TURNS, 1.6));
     *   drag(ELDREDA, HANDS, frames(2640, 2800), 10);
     * And look says whom or what she looks at, her eyes first and then her head: AUDIENCE, HER_LEFT_HAND, HER_RIGHT_HAND, THE_FLOOR, another dancer, or AS_BEFORE, as it was read. Behind it may
     * stand how far her face points beside it, as the audience sees it, while her eyes stay on it:
     *   look(ELDREDA, HEAD, frames(2640, 2800), AUDIENCE, face_beside(LEFT, 20, UP, 5));
     * The shape of a hand that no clip has is said by numbers: how far each finger is bent at its root and further out, and how the thumb lies. What is used often stands once,
     * by SHAPE in names.h. And meet has both hands belong together, the tips of both index fingers for one; it goes below the calls of life:
     *   SHAPE(FIST, "fist", four_fingers(80, 95), thumb(15, 40, 40, 65));
     *   fingers(ELDREDA, HANDS, frames(2640, 2800), FIST);
     *   meet(ELDREDA, ARMS, frames(2640, 2800), left_at(INDEX_TIP), right_at(INDEX_TIP), apart(OWN_RIGHT, 0.01));
     * A foot rolls on to the inner or outer edge of its shoe, turns its toes out or in and lifts its heel, over the ball that it stands on:
     *   roll(ELDREDA, LEFT_FOOT, frames(2640, 2800), over(INNER, 35, TOES_OUT, 50, HEEL_UP, 10));
     * What is in a dance that came out of that the programs write into the record beside it, <name>.made; no hand writes there.
     * Each wishes(...) has the calls of one file carried out in its place, in this order. A remark there that begins with "done:" is a wish that is in the dance already, in the words
     * of the text that this was: change, when, who, part and what. The tables of "How a wish is written" in src/9_into_code/README.md have both side by side. */
    wishes(intro_and_verse_1);

    wishes(pre_chorus_1);

    wishes(build_1);

    wishes(chorus_1);

    wishes(post_chorus_1);

    wishes(bars_29_to_56);
    wishes(chorus_1_once_more);

    wishes(chorus_2);
    wishes(no_knee_snaps);
    wishes(lindverne_on_cue);

    /* What the rest of this file up to the dancers says is only for carrying over, src/2_carry, for clearing arms, src/3_clear, and for the check of faults,
     * src/6_check.
     *
     * The rehearsal video's camera, as it was measured. */
    hands_read("7_read_again/hands-2560-5210.hands");
    /* Where the depth and facing maps of the video lie, by which src/6_check tells where ours stands, reaches and faces otherwise than the dancers. */
    maps("7_read_again/maps.txt");
    studio("3_measures/camera.json");

    /* The stretches of the dance that were made from a reading of the video. Of each: its first and last frame, as the
     * timeline counts them; the second of the song that the reading's first picture shows; its folder; and the file with
     * the outlines that it was read by; dancers.outlines says that src/1_read made it, three ways. All other stretches do not go by the video:
     * hand in hand, both drops, and chorus 2, which repeats chorus 1. */
    reading(frames(0, 745), from_second(0), folder("7_read_again/Intro"), outlines("dancers.outlines"));
    reading(frames(746, 1465), from_second(11.41667), folder("7_read_again/Verse 1"), outlines("dancers.outlines"));
    reading(frames(1466, 2262), from_second(23.71667), folder("7_read_again/Verse 1, second half"), outlines("dancers.outlines"));
    reading(frames(2263, 2591), from_second(36.5), folder("2_readings/pre-chorus-1-and-build-1"), outlines("outlines-sam2.npz"));
    reading(frames(2592, 2960), from_second(42.18333), folder("7_read_again/Build 1"), outlines("dancers.outlines"));
    reading(frames(2961, 4437), from_second(48.33333), folder("7_read_again/Chorus 1"), outlines("dancers.outlines"));
    reading(frames(4438, 5175), from_second(72.95), folder("7_read_again/Post-chorus 1"), outlines("dancers.outlines"));
    reading(frames(5725, 5789), from_second(94.5), folder("2_readings/into-verse-2"), outlines("outlines-sam2.npz"));
    reading(frames(5790, 6569), from_second(96.5), folder("2_readings/verse-2-first"), outlines("outlines-sam2.npz"));
    reading(frames(6570, 7349), from_second(109.5), folder("2_readings/verse-2-second"), outlines("outlines-sam2.npz"));
    reading(frames(7350, 8129), from_second(122.5), folder("2_readings/pre-chorus-2"), outlines("outlines-sam2.npz"));
    reading(frames(8130, 8636), from_second(135.5), folder("2_readings/break"), outlines("outlines-sam2.npz"));
    reading(frames(9515, 10343), from_second(157.5), folder("2_readings/post-chorus-2"), outlines("outlines-sam2.npz"));
    reading(frames(10894, 11443), from_second(180.5), folder("2_readings/ending"), outlines("outlines-sam2.npz"));

    /* Frames whose movement is better than their reading: after they were read, many tries by hand went into them, and two who came into
     * each other were led apart. All wishes for Chorus 1 and Post-chorus 1 up to now are in them. There build\tools\make.exe leaves the bodies as they are, and makes only the rest anew; --by-reading has it
     * carry the reading over all the same. */
    better_than_read(frames(2961, 5175));

    /* Where ours is not to go as the video does, as the owner asked for something else: who, which part and when, as in a wish, and what was asked, in a few words. src/6_check tells what the maps
     * say of these places apart from the rest. */
    owner_asked(LINDVERNE, ARMS, frames(1229, 1306), "arms open to the end, once Dracaena points at her");
    owner_asked(LINDVERNE, HEAD, frames(1466, 1649), "the head tilts and recovers in a loop, like Eldreda's, but calmly");
    owner_asked(LINDVERNE, RIGHT_ARM, frames(2952, 3044), "straight, and keeps its direction through the L");
    owner_asked(DRACAENE, LEFT_ARM, frames(2816, 2837), "stretched stable like her right arm");
    owner_asked(LINDVERNE, LEFT_ARM, frames(2817, 2840), "stretched and still, the same as Dracaene's");
    owner_asked(ALL, LEFT_ARM, frames(2868, 2925), "make all three do the fist on the waist");
    owner_asked(ALL, LEFT_ARM, frames(2926, 3048), "a fist on the side of the waist, as in the earlier viewer");
    owner_asked(ALL, ARMS, frames(3174, 3234), "wrists cross as in the earlier viewer");
    owner_asked(DRACAENE, RIGHT_ARM, frames(3614, 3698), "finger gun beside the temple");
    owner_asked(ALL, LEFT_ARM, frames(3664, 3770), "a fist on the side of the waist, as at 3022");
    owner_asked(LINDVERNE, RIGHT_ARM, frames(3684, 3766), "straight at the audience");
    owner_asked(ALL, BODY, frames(5120, 5175), "the way into Drop 1: up on the toes, down into the knees with the hands closing in, and up with a hop, arms flung open");

    /* The frames in which they hold hands, so that arms touch because they are to. */
    hold_hands(frames(2060, 2200));

    /* Where a section is carried over to: the figure on whose skeleton the movement is stored; the folder with the movement
     * as it is now, one .motion for each dancer; and the stretches in which it goes from there onto each one's own bones. */
    stored_on("5_characters/skeleton-of-the-movement/Sunna.character");
    movement("19_build_1_by_the_dancers");
    stretches("4_movement/stretches.txt");

    /* How the studio's floor lies on our stage: so many times as large, as the three are taller than their dancers; and
     * where its middle lies there, in metres to the audience's left and towards the audience. */
    studio_floor(1.262, -0.12, 3.53);

    /* The clothes' colors as build\tools\clean.exe mended them, by the calls in look.c: a folder in data\. The key C shows the game's own beside them. */
    clean_colors("11_clean_colors");

    /* The picture on the big screen of the ray-traced stage, which F8 shows: a .png in data\, whatever its shape. Without this call the screen has the stage's own pattern. */
    big_screen("16_stage/Activity_LivehouseRhythm_Cover_9.png");

    /* The bars, first and last, in which the crowd on that stage jumps, a call for each stretch. In all others it is calm, and goes from side to side to the beat. */
    crowd_jumps(bars(29, 64));
    crowd_jumps(bars(85, 87));
    crowd_jumps(bars(93, 120));

    /* Each dancer, and below dancer() with her name all calls that are for her: her mark, in metres from the middle of the stage to the audience's left
     * and towards the audience; the file with her, and the one with her dance; and both once more for her Moonlit
     * outfit. They come out of src/0_separate. A new try at a section changes only her dance. The dances of all of them have to
     * lie in one folder, or nothing can be changed or made anew. For the check of faults, and for carrying over by the readings
     * above: which of the outlines in them is hers.
     *   takes_off  a part of her default outfit that she dances without, by its name in her file (* is any letters, ? is one). It stays in the
     *              file and its bones still move, but it is not drawn, and her arms and hair go where it would be. If she puts it on again, her
     *              long hair has to be worked out anew, or all dances have to be those in 6_characters_and_dance, where it lies on her cape
     *   further_outfit  one more outfit, to be chosen in the review room. It needs no dance: she dances in it as in her default outfit,
     *              and nothing that makes a dance looks at it. The review room has her chest give way in it too, and build\tools\check.exe looks at that
     * For carrying over, all in frames as the timeline counts them, and as many calls of each as are needed:
     *   shoulders  so many degrees higher they go than usual in the game's clips for an arm that is lifted so high, as on her
     *              they come out lower; where the dancer's go otherwise than usual, up to 12 degrees of that are added
     *   lost       from when until when she cannot be seen at all, so that how far from the camera she seems to be then does
     *              not count: that is taken from before and after. How she moves, and where in the picture she is, does
     *   elsewhere  from when until when she stands off the place that the studio's floor gives her, in metres as the audience sees
     *              it, where our three are built otherwise than the dancers: elsewhere(ELDREDA, frames(2600, 2650), moved(RIGHT, 0.2, BACK, 0.1)). She goes
     *              there and back by the steps before and after, and hands that reach are made for where she then is
     *   foot       from when until when a foot stands, is in the air, drags along the floor, or is lifted by so many metres, where
     *              the reading is wrong: foot(ELDREDA, LEFT_FOOT, frames(2600, 2620), STANDS), or in its place IN_AIR, DRAGS
     *              or lifted(0.08)
     *   reach      from when until when a hand is at her cheek, at her hip, or in the hand of another dancer; it is on its
     *              way for a third of a second before and after: reach(ELDREDA, LEFT_HAND, frames(2600, 2650), HER_CHEEK), or in its place HER_HIP
     *              or hand_of(DRACAENE, RIGHT_HAND). If the other has such a call too, both hands meet halfway.
     * For clearing arms, if her chest is to go along with the dance (clear --chest):
     *   clips      her file of the earlier project, which holds all clips the game's animators made for her; the one she wears
     *              Moonlit in is outfit_clips. In them it is seen how far her chest goes. Who has none is left as she is.
     * For hair and clothes that swing by the dance, src/3_swing, softer than by the game's settings, by which they hardly move:
     *   hangs      which of the game's settings name it (* is any letters, ? is one); how it lies: STRAND is short and light and goes on in the line of the piece above,
     *              LONG goes to how all of it hangs, RING is a skirt, which is kept out of her between its strips too,
     *              TIGHT is a short tight one that her thighs carry, as they do in the game's clips of her, ON_HER is long hair
     *              that lies on her and is kept off all that is drawn there; then how fast it is drawn back (1/s),
     *              how much of its swinging on is calmed (0 to 1), how much the air holds it (1/s), how it is drawn down as she leans (m/s2), and how much
     *              further than the settings say it keeps off a body (m). The numbers were found on the game's own clips of her.
     *   hangs_too  bones that no settings name, though the game's animators moved them: which, as what of the calls above they hang, and which settings name
     *              the bodies that they are kept out of, if any
     *   turns_with what lies on a strip of a tight skirt, and is lifted off her only as that is: which bone, on which
     *   lies_on    what hair that hangs ON_HER lies on: the bones that carry it. lies_on_back_of the same, but only what of it faces away from her
     *   sways      hair and clothes flow while she stands, as in a clip of hers that goes round: how its name ends, the frame of it that she is in as
     *              the dance begins, from when until when, by which share of what they do there (up to 1), and in how many frames of these it comes and
     *              goes, 0 for at once: sways(ELDREDA, clip("MC_Idle_Loop"), in_frame(80), frames(570, 1255), by(0.7), ease(40, 30)). All of these are needed. They hang by the calls above
     *              as ever, and are only drawn to where the clip has them. Calls that overlap follow one another
     *   kept_off   a round body that what hangs by these settings is kept out of too, such as an arm: the settings, one bone of hers, from where to where
     *              as that bone sees it, and how thick at each, all in metres: kept_off(ELDREDA, settings("Her_Hair"), bones("Bip*L?Forearm"), from(0, 0, 0), to(-0.2, 0, 0), thick(0.045, 0.03))
     *   goes_together  what hangs by these settings goes along with what hangs beside it: how fast it takes on the speed of that (1/s)
     *   turns_at_most  how many degrees a bone may turn from how it is drawn to hang; of the calls that name a bone the first counts
     * What no call names is small; it swings while the dance is shown.
     * At the end of Build 1 all three hop, and their left feet land just before the section ends. Without the two calls of foot
     * that say so each would count as standing there all the time, where it lands. */
    dancer(ELDREDA);
    mark(ELDREDA, 1, -0.85);
    outline(ELDREDA, 3);
    file(ELDREDA, "6_characters_and_dance/Eldreda.character");
    dance(ELDREDA, "19_build_1_by_the_dancers/Eldreda.dance");
    /* Her cape: it does not fit when she dances with it, says the owner. */
    takes_off(ELDREDA, "Sunbringer_Body_2");
    outfit(ELDREDA, "6_characters_and_dance/Eldreda.Moonlit.outfit");
    outfit_dance(ELDREDA, "19_build_1_by_the_dancers/Eldreda.Moonlit.dance");
    /* Black clothes from a mod of the game, made by build\tools\dress.exe from outfits\eldreda-black\clothes.c. */
    further_outfit(ELDREDA, "13_black_clothes/Eldreda.Black.outfit");
    foot(ELDREDA, LEFT_FOOT, frames(1172, 1284), DRAGS);
    elsewhere(ELDREDA, frames(1640, 1890), moved(RIGHT, 0.09, BACK, 0.09));
    elsewhere(ELDREDA, frames(1918, 1934), moved(RIGHT, 0.145, BACK, 0.16));
    /* She jumps on the spot, as the dancer does; only the step back and the drag after it bring her out there.
     * In the lunge the left foot is drawn in along the floor. From there to the bow the studio is too narrow for bodies of this size, so Eldreda and Lindverne stand further out than the dancers. */
    foot(ELDREDA, LEFT_FOOT, frames(1948, 1972), DRAGS);
    elsewhere(ELDREDA, frames(1974, 2045), moved(RIGHT, 0.28, BACK, 0.24));
    elsewhere(ELDREDA, frames(2060, 2200), moved(RIGHT, 0.34, BACK, 0.24));
    reach(ELDREDA, LEFT_HAND, frames(2078, 2192), hand_of(DRACAENE, RIGHT_HAND));
    /* Her chest gives way where her arms press on it, so build\tools\clear.exe leaves them up to 5 cm deep in her. How far it does then the review room works out when it starts. */
    chest_gives(ELDREDA, 0.05);
    clips(ELDREDA, "5_characters/Eldreda.character");
    outfit_clips(ELDREDA, "5_characters/Eldreda.Moonlit.outfit");
    shoulders(ELDREDA, 3);
    lost(ELDREDA, frames(6942, 7026));
    foot(ELDREDA, LEFT_FOOT, frames(2944, 2954), IN_AIR);
    foot(ELDREDA, LEFT_FOOT, frames(2955, 2960), STANDS);
    reach(ELDREDA, LEFT_HAND, frames(2560, 2638), HER_CHEEK);
    reach(ELDREDA, RIGHT_HAND, frames(2560, 2638), HER_CHEEK);
    reach(ELDREDA, LEFT_HAND, frames(2862, 2960), HER_HIP);
    hangs(ELDREDA, settings("Sunbringer_Cope"), LONG, back(13), calmed(0.7), air(0.7), down(21), off(0.01));
    hangs(ELDREDA, settings("Sunbringer_Cope2"), LONG, back(9), calmed(0.55), air(0.6), down(14), off(0.01));
    hangs(ELDREDA, settings("Sunbringer_StringB"), LONG, back(16), calmed(0.75), air(1.5), down(22), off(0));
    /* The two straps at the back of her waist have longer pieces: with less weight they stand up in the air as she bows. */
    hangs(ELDREDA, settings("Sunbringer_StringB2"), LONG, back(16), calmed(0.75), air(1.5), down(39), off(0));
    hangs(ELDREDA, settings("Sunbringer_CopeString"), LONG, back(16), calmed(0.75), air(1.5), down(22), off(0));
    hangs(ELDREDA, settings("Sunbringer_CopeF"), STRAND, back(28), calmed(0.65), air(2.7), down(25), off(0));
    hangs(ELDREDA, settings("Sunbringer_HairF"), STRAND, back(32), calmed(0.95), air(1.4), down(21), off(0));
    hangs(ELDREDA, settings("Sunbringer_HairSide*"), STRAND, back(32), calmed(0.95), air(1.4), down(21), off(0));
    hangs(ELDREDA, settings("Sunbringer_Ear"), STRAND, back(32), calmed(0.95), air(1.4), down(21), off(0));
    hangs(ELDREDA, settings("Sunbringer_Collar"), STRAND, back(28), calmed(0.95), air(1.7), down(19), off(0));
    hangs(ELDREDA, settings("Sunbringer_LegStar"), STRAND, back(28), calmed(0.95), air(1.7), down(19), off(0));
    hangs(ELDREDA, settings("SunbringerMoonlit_Skirt"), TIGHT, back(16), calmed(0.85), air(0.8), down(22), off(0.012));
    /* The belt over the front of that skirt. */
    turns_with(ELDREDA, bones("Skn_F_Mot_Skirt_A_01"), bones("Skn_F_Mot_Skirt_01"));
    hangs(ELDREDA, settings("Sunbringer*_HairB"), ON_HER, back(12.3), calmed(0.38), air(0.4), down(10), off(0.012));
    /* The lock down the middle has shorter pieces, which the same push throws further. So it is drawn back more firmly, and needs as much more weight, by back times itself: with 10 it stood up over her head like a hook in the bow of Verse 1. */
    hangs(ELDREDA, settings("Sunbringer*_HairB2"), ON_HER, back(20.910002), calmed(0.8), air(0.4), down(29), off(0.012));
    /* Her hair gives way softly to arms, shoulders and back, neighbouring locks move together, and the fringe stays on the forehead in the hops. */
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?L?UpperArm"), from(0, -0.0, -0.0), to(-0.25, 0, 0), thick(0.041, 0.039));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?L?Forearm"), from(0, -0.0, -0.0), to(-0.231, -0.0, -0.0), thick(0.044, 0.033));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?L?Hand"), from(0, 0, -0.0), to(-0.075, -0.007, -0.003), thick(0.036, 0.04));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?L?Finger2"), from(0, 0, -0.0), to(-0.03, -0.0, -0.0), thick(0.031, 0.031));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?L?Finger21"), from(0, 0, -0.0), to(-0.051, -0.0, -0.0), thick(0.031, 0.027));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?R?UpperArm"), from(0, -0.0, -0.0), to(-0.25, -0.0, 0), thick(0.041, 0.039));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?R?Forearm"), from(0, -0.0, -0.0), to(-0.231, -0.0, -0.0), thick(0.044, 0.033));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?R?Hand"), from(0, -0.0, 0), to(-0.075, -0.007, 0.003), thick(0.036, 0.04));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?R?Finger2"), from(0, -0.0, 0), to(-0.03, 0, 0), thick(0.031, 0.031));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?R?Finger21"), from(0, -0.0, 0), to(-0.051, -0.0, 0), thick(0.031, 0.027));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?L?Clavicle"), from(0, -0.0, 0), to(-0.083, 0, 0), thick(0.051, 0.048));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?R?Clavicle"), from(-0.0, -0.0, -0.0), to(-0.083, 0, 0), thick(0.051, 0.048));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?Pelvis"), from(-0.02, -0.026, 0.035), to(-0.02, -0.026, -0.035), thick(0.1, 0.1));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?Spine"), from(-0.055, -0.014, 0.029), to(-0.055, -0.014, -0.029), thick(0.084, 0.084));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?Spine1"), from(-0.055, -0.01, 0.005), to(-0.055, -0.01, -0.005), thick(0.072, 0.072));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?Spine2"), from(-0.053, 0.014, 0.005), to(-0.053, 0.014, -0.005), thick(0.114, 0.114));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?Spine2"), from(-0.152, -0.01, 0.015), to(-0.152, -0.01, -0.015), thick(0.092, 0.092));
    kept_off(ELDREDA, settings("Sunbringer_HairSide*"), bones("Bip*?Neck"), from(-0.0, 0, -0.0), to(-0.067, 0.003, 0), thick(0.035, 0.03));
    kept_off(ELDREDA, settings("Sunbringer_HairF"), bones("Bip*?L?UpperArm"), from(0, -0.0, -0.0), to(-0.25, 0, 0), thick(0.041, 0.039));
    kept_off(ELDREDA, settings("Sunbringer_HairF"), bones("Bip*?L?Forearm"), from(0, -0.0, -0.0), to(-0.231, -0.0, -0.0), thick(0.044, 0.033));
    kept_off(ELDREDA, settings("Sunbringer_HairF"), bones("Bip*?L?Hand"), from(0, 0, -0.0), to(-0.075, -0.007, -0.003), thick(0.036, 0.04));
    kept_off(ELDREDA, settings("Sunbringer_HairF"), bones("Bip*?L?Finger2"), from(0, 0, -0.0), to(-0.03, -0.0, -0.0), thick(0.031, 0.031));
    kept_off(ELDREDA, settings("Sunbringer_HairF"), bones("Bip*?L?Finger21"), from(0, 0, -0.0), to(-0.051, -0.0, -0.0), thick(0.031, 0.027));
    kept_off(ELDREDA, settings("Sunbringer_HairF"), bones("Bip*?R?UpperArm"), from(0, -0.0, -0.0), to(-0.25, -0.0, 0), thick(0.041, 0.039));
    kept_off(ELDREDA, settings("Sunbringer_HairF"), bones("Bip*?R?Forearm"), from(0, -0.0, -0.0), to(-0.231, -0.0, -0.0), thick(0.044, 0.033));
    kept_off(ELDREDA, settings("Sunbringer_HairF"), bones("Bip*?R?Hand"), from(0, -0.0, 0), to(-0.075, -0.007, 0.003), thick(0.036, 0.04));
    kept_off(ELDREDA, settings("Sunbringer_HairF"), bones("Bip*?R?Finger2"), from(0, -0.0, 0), to(-0.03, 0, 0), thick(0.031, 0.031));
    kept_off(ELDREDA, settings("Sunbringer_HairF"), bones("Bip*?R?Finger21"), from(0, -0.0, 0), to(-0.051, -0.0, 0), thick(0.031, 0.027));
    goes_together(ELDREDA, settings("Sunbringer*_HairB*"), 8);
    goes_together(ELDREDA, settings("Sunbringer_HairSide*"), 4);
    turns_at_most(ELDREDA, bones("Ctr_F_Hair_A_01"), 8);
    turns_at_most(ELDREDA, bones("Ctr_F_Hair_A_0?"), 9);
    turns_at_most(ELDREDA, bones("Ctr_F_Hair_?_01"), 10);
    turns_at_most(ELDREDA, bones("*_Hair_C_0?"), 45);
    turns_at_most(ELDREDA, bones("*_?_Hair_A_*"), 22);
    turns_at_most(ELDREDA, bones("*_?_Hair_B_*"), 22);
    /* While she stands still in the Intro and in Verse 1 her hair and ornaments flow as in the idle clip that the game has for her, and hang by the lines above again as she dances. */
    sways(ELDREDA, clip("MC_Idle_Loop"), in_frame(0), frames(0, 330), by(0.75), ease(0, 60));
    sways(ELDREDA, clip("MC_Idle_Loop"), in_frame(0), frames(570, 1165), by(0.7), ease(40, 40));
    lies_on(ELDREDA, bones("*_Chest* *Spine* *Neck *Pelvis* *Clavicle* *UpperArm* *ForeArm* *Forearm* *UpArm* *_Elbow_* *Hand *Finger* *_Mot_Skirt_0*"));
    /* Her cape in the default outfit, which she has taken off; Moonlit has none. */
    lies_on_back_of(ELDREDA, bones("Skn_?_Cape_C_* Skn_?_Cape_D_* ???_B_Cape_0*"));

    dancer(LINDVERNE);
    mark(LINDVERNE, -1, -0.85);
    outline(LINDVERNE, 2);
    file(LINDVERNE, "6_characters_and_dance/Lindverne.character");
    dance(LINDVERNE, "19_build_1_by_the_dancers/Lindverne.dance");
    outfit(LINDVERNE, "6_characters_and_dance/Lindverne.Moonlit.outfit");
    outfit_dance(LINDVERNE, "19_build_1_by_the_dancers/Lindverne.Moonlit.dance");
    foot(LINDVERNE, LEFT_FOOT, frames(1957, 1986), DRAGS);
    foot(LINDVERNE, LEFT_FOOT, frames(1987, 2054), STANDS);
    elsewhere(LINDVERNE, frames(1950, 2205), moved(LEFT, 0.25));
    reach(LINDVERNE, RIGHT_HAND, frames(2070, 2192), hand_of(DRACAENE, LEFT_HAND));
    /* In the Intro's turn the right foot stands until 294 and leaves softly; the left foot then goes round close to the floor, as the right one does at 1251, where the dancer turns on her heel. The small lifts of the other lines are too low for the reading. */
    foot(LINDVERNE, RIGHT_FOOT, frames(290, 294), STANDS);
    foot(LINDVERNE, LEFT_FOOT, frames(321, 333), DRAGS);
    foot(LINDVERNE, RIGHT_FOOT, frames(1251, 1265), DRAGS);
    foot(LINDVERNE, RIGHT_FOOT, frames(1350, 1354), lifted(0.012));
    foot(LINDVERNE, RIGHT_FOOT, frames(1533, 1545), lifted(0.045));
    foot(LINDVERNE, LEFT_FOOT, frames(1557, 1573), lifted(0.045));
    foot(LINDVERNE, RIGHT_FOOT, frames(1580, 1590), lifted(0.045));
    /* Her chest gives way where her arms press on it, so build\tools\clear.exe leaves them up to 5 cm deep in her. How far it does then the review room works out when it starts. */
    chest_gives(LINDVERNE, 0.05);
    clips(LINDVERNE, "5_characters/Lindverne.form");
    outfit_clips(LINDVERNE, "5_characters/Lindverne.Moonlit.outfit");
    shoulders(LINDVERNE, 3.1);
    foot(LINDVERNE, LEFT_FOOT, frames(2944, 2954), IN_AIR);
    foot(LINDVERNE, LEFT_FOOT, frames(2955, 2960), STANDS);
    reach(LINDVERNE, LEFT_HAND, frames(2560, 2614), HER_CHEEK);
    reach(LINDVERNE, RIGHT_HAND, frames(2560, 2614), HER_CHEEK);
    reach(LINDVERNE, LEFT_HAND, frames(2862, 2960), HER_HIP);
    hangs(LINDVERNE, settings("Lindverne_Skirt"), RING, back(16), calmed(0.85), air(0.8), down(22), off(0.032));
    hangs(LINDVERNE, settings("Lindverne_HairD"), LONG, back(15), calmed(0.6), air(0.6), down(24), off(0));
    hangs(LINDVERNE, settings("Lindverne_HairU"), LONG, back(13), calmed(0.75), air(1.5), down(14), off(0));
    hangs(LINDVERNE, settings("Lindverne_HairF"), STRAND, back(30), calmed(0.95), air(1.5), down(21), off(0));
    hangs(LINDVERNE, settings("Lindverne_HairT"), STRAND, back(30), calmed(0.95), air(1.5), down(21), off(0));
    hangs(LINDVERNE, settings("Lindverne_HairSide*"), STRAND, back(30), calmed(0.95), air(1.5), down(21), off(0));
    hangs(LINDVERNE, settings("Lindverne_*Flower"), STRAND, back(23), calmed(0.9), air(1.3), down(21), off(0));
    hangs(LINDVERNE, settings("Lindverne_FootBow"), STRAND, back(23), calmed(0.9), air(1.3), down(21), off(0));
    /* The long ends of the bow at her back. The game has no settings for them, and so no such name. */
    hangs(LINDVERNE, settings("Lindverne_Ribbon"), LONG, back(13), calmed(0.7), air(1.2), down(18), off(0.01));
    hangs_too(LINDVERNE, bones("*_Wis_F_Hair*"), settings("Lindverne_HairF"));
    hangs_too(LINDVERNE, bones("*_Wis_U?_Hair_01"), settings("Lindverne_HairF"));
    hangs_too(LINDVERNE, bones("*_Wis_?_Skirt_A_04"), settings("Lindverne_FootBow"));
    hangs_too(LINDVERNE, bones("*_Wis_B_String_*"), settings("Lindverne_Ribbon"), kept_out_of(settings("Lindverne_Skirt")));
    hangs_too(LINDVERNE, bones("*_Wis_?_String_C_*"), settings("Lindverne_Ribbon"), kept_out_of(settings("Lindverne_Skirt")));
    /* Her hair gives way softly to arms, shoulders and back, and neighbouring locks move together. */
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?L?UpperArm"), from(0, -0.0, -0.0), to(-0.23, -0.0, -0.0), thick(0.038, 0.047));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?L?Forearm"), from(0, -0.0, -0.0), to(-0.202, -0.0, -0.0), thick(0.044, 0.042));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?L?Hand"), from(0, 0, -0.0), to(-0.069, -0.007, -0.003), thick(0.041, 0.041));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?L?Finger2"), from(0, 0, -0.0), to(-0.032, 0, -0.0), thick(0.032, 0.032));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?L?Finger21"), from(0, -0.0, -0.0), to(-0.047, -0.0, -0.0), thick(0.032, 0.028));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?R?UpperArm"), from(0, -0.0, -0.0), to(-0.23, -0.0, 0), thick(0.039, 0.047));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?R?Forearm"), from(0, -0.0, -0.0), to(-0.202, 0, -0.0), thick(0.044, 0.042));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?R?Hand"), from(0, -0.0, 0), to(-0.069, -0.007, 0.003), thick(0.041, 0.041));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?R?Finger2"), from(0, -0.0, 0), to(-0.032, -0.0, 0), thick(0.032, 0.032));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?R?Finger21"), from(-0.0, -0.0, 0), to(-0.047, -0.0, -0.0), thick(0.032, 0.028));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?L?Clavicle"), from(0, -0.0, 0), to(-0.078, -0.0, 0), thick(0.063, 0.041));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?R?Clavicle"), from(-0.0, -0.0, -0.0), to(-0.078, 0, 0), thick(0.063, 0.041));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?Pelvis"), from(-0.02, -0.014, 0.038), to(-0.02, -0.014, -0.038), thick(0.088, 0.088));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?Spine"), from(-0.049, -0.006, 0.017), to(-0.049, -0.006, -0.017), thick(0.074, 0.074));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?Spine1"), from(-0.052, 0.001, 0.015), to(-0.052, 0.001, -0.015), thick(0.064, 0.064));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?Spine2"), from(-0.048, 0.018, 0.007), to(-0.048, 0.018, -0.007), thick(0.083, 0.083));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?Spine2"), from(-0.139, -0.018, 0.005), to(-0.139, -0.018, -0.005), thick(0.058, 0.058));
    kept_off(LINDVERNE, settings("Lindverne_Hair*"), bones("Bip*?Neck"), from(-0.0, 0, -0.0), to(-0.062, -0.0, -0.0), thick(0.048, 0.037));
    goes_together(LINDVERNE, settings("Lindverne_Hair*"), 4);
    turns_at_most(LINDVERNE, bones("*_Wis_L_Hair*"), 24);
    turns_at_most(LINDVERNE, bones("*_Wis_R_Hair*"), 24);
    /* One lock of the back rolled up over her left shoulder like a hook as she turned (3672-3688). */
    turns_at_most(LINDVERNE, bones("*_Wis_BL_Hair_10"), 20);
    turns_at_most(LINDVERNE, bones("*_Wis_BL_Hair_11"), 20);
    /* While she stands still in the Intro and in Verse 1 her hair and ornaments flow as in the idle clip that the game has for her, and hang by the lines above again as she dances. */
    sways(LINDVERNE, clip("MC_Idle_Loop"), in_frame(80), frames(0, 330), by(1), ease(0, 60));
    sways(LINDVERNE, clip("MC_Idle_Loop"), in_frame(80), frames(570, 1255), by(0.7), ease(40, 40));

    dancer(DRACAENE);
    mark(DRACAENE, 0, 0);
    outline(DRACAENE, 1);
    file(DRACAENE, "6_characters_and_dance/Dracaene.character");
    dance(DRACAENE, "19_build_1_by_the_dancers/Dracaene.dance");
    outfit(DRACAENE, "6_characters_and_dance/Dracaene.Moonlit.outfit");
    outfit_dance(DRACAENE, "19_build_1_by_the_dancers/Dracaene.Moonlit.dance");
    lost(DRACAENE, frames(6942, 7020));
    foot(DRACAENE, LEFT_FOOT, frames(262, 269), STANDS);
    foot(DRACAENE, LEFT_FOOT, frames(270, 285), IN_AIR);
    foot(DRACAENE, RIGHT_FOOT, frames(300, 317), STANDS);
    foot(DRACAENE, RIGHT_FOOT, frames(318, 338), IN_AIR);
    foot(DRACAENE, RIGHT_FOOT, frames(1500, 1517), lifted(0.05));
    foot(DRACAENE, LEFT_FOOT, frames(1840, 1851), STANDS);
    foot(DRACAENE, RIGHT_FOOT, frames(1840, 1851), STANDS);
    foot(DRACAENE, LEFT_FOOT, frames(1852, 1871), IN_AIR);
    foot(DRACAENE, RIGHT_FOOT, frames(1852, 1871), IN_AIR);
    foot(DRACAENE, LEFT_FOOT, frames(1872, 1879), STANDS);
    foot(DRACAENE, RIGHT_FOOT, frames(1872, 1879), STANDS);
    foot(DRACAENE, LEFT_FOOT, frames(2944, 2954), IN_AIR);
    foot(DRACAENE, LEFT_FOOT, frames(2955, 2960), STANDS);
    foot(DRACAENE, RIGHT_FOOT, frames(1950, 1967), DRAGS);
    foot(DRACAENE, LEFT_FOOT, frames(2233, 2262), DRAGS);
    elsewhere(DRACAENE, frames(1470, 1512), moved(BACK, 0.09));
    reach(DRACAENE, RIGHT_HAND, frames(2078, 2192), hand_of(ELDREDA, LEFT_HAND));
    reach(DRACAENE, LEFT_HAND, frames(2070, 2192), hand_of(LINDVERNE, RIGHT_HAND));
    reach(DRACAENE, LEFT_HAND, frames(2560, 2652), HER_CHEEK);
    reach(DRACAENE, RIGHT_HAND, frames(2560, 2652), HER_CHEEK);
    reach(DRACAENE, LEFT_HAND, frames(2852, 2960), HER_HIP);
    hangs(DRACAENE, settings("CampusLead_Skirt"), RING, back(15), calmed(0.95), air(0.3), down(21), off(0.012));
    /* Softer than fits her own clips best: what follows her arm so gently goes no further than there. */
    hangs(DRACAENE, settings("CampusLead_Wristband"), STRAND, back(25), calmed(0.45), air(0.5), down(14), off(0));
    hangs(DRACAENE, settings("CampusLead_HairB"), STRAND, back(32), calmed(0.95), air(1.4), down(21), off(0));
    hangs(DRACAENE, settings("CampusLead_HairF*"), STRAND, back(32), calmed(0.95), air(1.4), down(21), off(0));
    hangs(DRACAENE, settings("CampusLead_HairL"), STRAND, back(32), calmed(0.95), air(1.4), down(21), off(0));
    hangs(DRACAENE, settings("CampusLead_HairR*"), STRAND, back(32), calmed(0.95), air(1.4), down(21), off(0));
    hangs(DRACAENE, settings("CampusLead_HairT"), STRAND, back(32), calmed(0.95), air(1.4), down(21), off(0));
    hangs_too(DRACAENE, bones("*_Cpl_F_Hair*"), settings("CampusLead_HairF*"));
    /* Her hair gives way softly to arms, shoulders and back; the lines on the turn hold it at the head, the first that fits counts. */
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?L?UpperArm"), from(0, -0.0, -0.0), to(-0.196, -0.0, -0.0), thick(0.039, 0.036));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?L?Forearm"), from(0, -0.0, -0.0), to(-0.165, -0.0, -0.0), thick(0.047, 0.042));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?L?Hand"), from(0, 0, -0.0), to(-0.046, -0.009, -0.005), thick(0.032, 0.034));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?L?Finger2"), from(0, 0, -0.0), to(-0.031, -0.0, -0.0), thick(0.025, 0.025));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?L?Finger21"), from(0, 0, -0.0), to(-0.04, 0, 0), thick(0.025, 0.022));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?R?UpperArm"), from(0, -0.0, -0.0), to(-0.196, 0, -0.0), thick(0.039, 0.036));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?R?Forearm"), from(0, -0.0, -0.0), to(-0.165, -0.0, -0.0), thick(0.047, 0.044));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?R?Hand"), from(0, -0.0, 0), to(-0.046, -0.009, 0.005), thick(0.032, 0.034));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?R?Finger2"), from(0, -0.0, 0), to(-0.031, -0.0, 0), thick(0.025, 0.025));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?R?Finger21"), from(0, -0.0, 0), to(-0.04, 0, 0), thick(0.025, 0.022));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?L?Clavicle"), from(0, -0.0, 0), to(-0.074, 0, -0.0), thick(0.031, 0.043));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?R?Clavicle"), from(-0.0, -0.0, -0.0), to(-0.074, 0, -0.0), thick(0.031, 0.042));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?Pelvis"), from(-0.02, -0.011, 0.029), to(-0.02, -0.011, -0.029), thick(0.082, 0.082));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?Spine"), from(-0.041, 0.003, 0.017), to(-0.041, 0.003, -0.017), thick(0.068, 0.068));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?Spine1"), from(-0.042, -0.001, 0.029), to(-0.042, -0.001, -0.029), thick(0.055, 0.055));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?Spine2"), from(-0.032, 0.007, 0.005), to(-0.032, 0.007, -0.005), thick(0.074, 0.074));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?Spine2"), from(-0.107, -0.001, 0.005), to(-0.107, -0.001, -0.005), thick(0.06, 0.06));
    kept_off(DRACAENE, settings("CampusLead_Hair*"), bones("Bip*?Neck"), from(-0.0, 0, -0.0), to(-0.063, 0, 0), thick(0.03, 0.032));
    goes_together(DRACAENE, settings("CampusLead_Hair*"), 4);
    turns_at_most(DRACAENE, bones("*_HairE_04"), 40);
    turns_at_most(DRACAENE, bones("*_Cpl_?_HairF_*"), 40);
    turns_at_most(DRACAENE, bones("*_Cpl_?_HairG_*"), 40);
    turns_at_most(DRACAENE, bones("*_Cpl_?_HairH_*"), 40);
    turns_at_most(DRACAENE, bones("*_Cpl_R_HairD_03"), 36);
    turns_at_most(DRACAENE, bones("*_Cpl_F_Hair*"), 30);
    turns_at_most(DRACAENE, bones("*_Cpl_?_HairA_02"), 32);
    turns_at_most(DRACAENE, bones("*_Cpl_?_HairA_03"), 32);
    turns_at_most(DRACAENE, bones("*_Cpl_?_HairB_*"), 32);
    turns_at_most(DRACAENE, bones("*_Cpl_?_HairC_*"), 32);
    turns_at_most(DRACAENE, bones("*_Cpl_R_HairD_02"), 28);
    turns_at_most(DRACAENE, bones("*_Cpl_T_*"), 30);
    turns_at_most(DRACAENE, bones("*_Cpl_?_Hair*"), 18);
    /* While she stands still in the Intro and in Verse 1 her hair and ornaments flow as in the idle clip that the game has for her, and hang by the lines above again as she dances. */
    sways(DRACAENE, clip("MC_Idle_Loop"), in_frame(160), frames(0, 330), by(1), ease(0, 60));
    sways(DRACAENE, clip("MC_Idle_Loop"), in_frame(160), frames(570, 745), by(0.7), ease(40, 40));
}
