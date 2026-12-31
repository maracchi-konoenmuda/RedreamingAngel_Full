/* faces.c: the faces of this dance: who has which when, who blinks, smiles and sings.
 * In:     the words of src/shared/faces_words.h; what each says is told by src/4_join/README.md
 * Out:    these calls from top to bottom; build\tools\join.exe puts them into the dance
 * Test:   tests/shared/test_text_code.c
 *
 * To change something, change a call or add one, and run build.cmd. A name that is not declared here is refused by the compiler: a new one gets its line among the names.
 */
#include "faces_words.h"

/* The dancers, as the dance calls them. */
static const struct who ELDREDA = { "Eldreda" };
static const struct who LINDVERNE = { "Lindverne" };
static const struct who DRACAENE = { "Dracaene" };

/* Clips of the game, by how their names end. */
static const struct face FACIAL_BLINK_HAPPY = { "Facial_Blink_Happy" };
static const struct face FACIAL_HAPPY_EYESSHUT_START = { "Facial_Happy_EyesShut_Start" };
static const struct face FACIAL_HAPPY_EYESSHUT = { "Facial_Happy_EyesShut" };
static const struct face FACIAL_HAPPY_EYESSHUT_END = { "Facial_Happy_EyesShut_End" };
static const struct face IDLE_AFK = { "Idle_AFK" };
static const struct face QUESTSTART = { "QuestStart" };
static const struct face FACIAL_SHY = { "Facial_Shy" };
static const struct face FACIAL_HAPPY = { "Facial_Happy" };
static const struct face FACIAL_SURPRISE = { "Facial_Surprise" };
static const struct face STREETCHASEPOSE = { "StreetChasePose" };
static const struct face FACIAL_IDLE = { "Facial_Idle" };
static const struct face UI_MAINPAGE_01 = { "UI_MainPage_01" };
static const struct face SQUAREMUSICPOSE = { "SquareMusicPose" };
static const struct face UI_CHARSEL_START = { "UI_CharSel_Start" };
static const struct face MC_STAND_PHOTO = { "MC_Stand_Photo" };
static const struct face CAMPUSPLAYPOSE = { "CampusPlayPose" };
static const struct face GAL_SHY_LOOP = { "Gal_Shy_Loop" };
static const struct face MOONLIT_ANI_MC_AFK = { "Moonlit_Ani_MC_AFK" };
static const struct face GAL_SPECIAL_LOOP = { "Gal_Special_Loop" };
static const struct face GAL_HAPPY_LOOP = { "Gal_Happy_Loop" };
static const struct face MC_IDLE_LOOP = { "MC_Idle_Loop" };
static const struct face FACIAL_THINK = { "Facial_Think" };

/* Faces that are put together below. */
static const struct face BASHFUL = { "bashful" };
static const struct face BRIGHT = { "bright" };
static const struct face LAUGH = { "laugh" };
static const struct face WINK = { "wink" };
static const struct face TENDER = { "tender" };
static const struct face CALM = { "calm" };
static const struct face SOFT = { "soft" };
static const struct face WARM = { "warm" };
static const struct face KEEN = { "keen" };
static const struct face PROUD = { "proud" };
static const struct face CURIOUS = { "curious" };
static const struct face SWEET = { "sweet" };
static const struct face SWEETER = { "sweeter" };
static const struct face KNOWING = { "knowing" };
static const struct face INNOCENT = { "innocent" };
static const struct face WHO_ME = { "who-me" };
static const struct face NOT_ME = { "not-me" };
static const struct face STERN = { "stern" };
static const struct face RESOLVED = { "resolved" };
static const struct face UPRIGHT = { "upright" };
static const struct face NOBLE = { "noble" };
static const struct face GLOWS = { "glows" };
static const struct face SOARS = { "soars" };
static const struct face MOVED = { "moved" };
static const struct face SONGFUL = { "songful" };
static const struct face MARVELS = { "marvels" };
static const struct face PLEADS = { "pleads" };
static const struct face DAINTY = { "dainty" };
static const struct face MOTHERLY = { "motherly" };
static const struct face RADIANT = { "radiant" };
static const struct face BLOOMS = { "blooms" };
static const struct face PRIDES = { "prides" };
static const struct face YIELDS = { "yields" };
static const struct face HAUGHTY = { "haughty" };
static const struct face BEGS = { "begs" };
static const struct face POUTS = { "pouts" };
static const struct face WONDERS = { "wonders" };
static const struct face PLEASED = { "pleased" };
static const struct face PHOTO = { "photo" };
static const struct face DOE = { "doe" };
static const struct face PLAYFUL = { "playful" };
static const struct face COOS = { "coos" };

/* Single shapes of a face, as the game calls them. */
static const struct shape_of_face FAC_MTH_AATALK = { "Fac_Mth_AaTalk" };
static const struct shape_of_face FAC_MTH_II = { "Fac_Mth_Ii" };
static const struct shape_of_face FAC_MTH_UU = { "Fac_Mth_Uu" };
static const struct shape_of_face FAC_MTH_EE = { "Fac_Mth_Ee" };
static const struct shape_of_face FAC_MTH_UUOO = { "Fac_Mth_UuOo" };
static const struct shape_of_face FAC_MTH_L_UP = { "Fac_Mth_L_Up" };
static const struct shape_of_face FAC_MTH_R_UP = { "Fac_Mth_R_Up" };
static const struct shape_of_face FAC_EYE_HALFCLOSE = { "Fac_Eye_HalfClose" };
static const struct shape_of_face FAC_EBR_L_RELAX = { "Fac_Ebr_L_Relax" };
static const struct shape_of_face FAC_EBR_R_RELAX = { "Fac_Ebr_R_Relax" };
static const struct shape_of_face FAC_EYE_LOWLIDUP = { "Fac_Eye_LowlidUp" };
static const struct shape_of_face FAC_MTH_L_OUT = { "Fac_Mth_L_Out" };
static const struct shape_of_face FAC_MTH_R_OUT = { "Fac_Mth_R_Out" };
static const struct shape_of_face FAC_EBR_L_UP = { "Fac_Ebr_L_Up" };
static const struct shape_of_face FAC_EBR_R_UP = { "Fac_Ebr_R_Up" };
static const struct shape_of_face FAC_EBR_L_ANGRY = { "Fac_Ebr_L_Angry" };
static const struct shape_of_face FAC_EBR_R_ANGRY = { "Fac_Ebr_R_Angry" };
static const struct shape_of_face FAC_EYE_L_OPEN = { "Fac_Eye_L_Open" };
static const struct shape_of_face FAC_EYE_R_OPEN = { "Fac_Eye_R_Open" };
static const struct shape_of_face FAC_MTH_DOWN = { "Fac_Mth_Down" };
static const struct shape_of_face FAC_MTH_L_IN = { "Fac_Mth_L_In" };
static const struct shape_of_face FAC_MTH_R_IN = { "Fac_Mth_R_In" };
static const struct shape_of_face FAC_MTH_AA1 = { "Fac_Mth_Aa1" };
static const struct shape_of_face FAC_EBR_L_SAD = { "Fac_Ebr_L_Sad" };
static const struct shape_of_face FAC_EBR_R_SAD = { "Fac_Ebr_R_Sad" };
static const struct shape_of_face FAC_EYE_SAD = { "Fac_Eye_Sad" };
static const struct shape_of_face FAC_MTH_L_DOWN = { "Fac_Mth_L_Down" };
static const struct shape_of_face FAC_MTH_R_DOWN = { "Fac_Mth_R_Down" };
static const struct shape_of_face FAC_EBR_L_DOWN = { "Fac_Ebr_L_Down" };
static const struct shape_of_face FAC_EBR_R_DOWN = { "Fac_Ebr_R_Down" };
static const struct shape_of_face FAC_MTH_LAUGH = { "Fac_Mth_Laugh" };
static const struct shape_of_face FAC_EYE_CLOSE = { "Fac_Eye_Close" };
static const struct shape_of_face FAC_EYE_L_WINK = { "Fac_Eye_L_Wink" };
static const struct shape_of_face FAC_EYE_R_WINK = { "Fac_Eye_R_Wink" };
static const struct shape_of_face FAC_MTH_UP = { "Fac_Mth_Up" };
static const struct shape_of_face FAC_EYE_MIDUP = { "Fac_Eye_MidUp" };
static const struct shape_of_face FAC_EYE_MIDDOWN = { "Fac_Eye_MidDown" };

THE_FACES
{
    /* The faces of ReDreaming Angel: who has which face when, who blinks, smiles and sings. src/4_join puts them into the dance.
     *
     * TO CHANGE A FACE OR A BLINK, change or add one call below the dancer's name in the part of the song that is meant, and then make the
     * section again, or its faces alone:
     *     build\tools\into_code.exe --compile dances\redreaming-angel
     *     build\tools\join.exe --only faces "Chorus 1"
     * A moment is written as the part counts it (see "counts"), or as a frame of the timeline, wherever it stands: face(timeline(3000), BRIGHT).
     * The timeline of the review room shows that number. The calls of face for a dancer have to stand in the order of time.
     *
     *   face     when she begins to go over into which face. It stays until the next one
     *            Of a part without from_before the first face is there at once, so let it be the one with which the part before ends
     *   comes    in how many frames she goes over into the faces that stand below it; 27 if it is not said, 12 is quick
     *   blink    when her eyes are furthest shut, up to 64 in a call
     *   smile    from when until when she smiles with her eyes shut
     *   wink     the same with her left eye alone
     *   shut, shut_left   the same as smile and wink where they are slower: from-until, how much earlier it begins, and in how many frames
     *            the eyes shut and open again
     *   shut_calm   the same without a smile: the lids are down as in the middle of a blink. In a smile they are arched
     *   eyes_aside   both eyes turned a little: from-until, in how many beats, seconds or frames, as the part counts, it comes and goes, how many degrees,
     *            about which line as her head sees it, and the bones of the eyes
     *   eyes_as_before   her eyes are not those of the faces here, but as they were before the dance had these; a blink or a smile below
     *            her name still counts
     *
     * A face is a clip that the game made for that very character, by how its name ends, where the corners of her mouth are highest and
     * widest; or one of those that are put together below. What each of the three has:
     *   Lindverne   Facial_Think Facial_Happy Gal_Special_Loop Facial_Shy bright laugh wink, and no other: see below
     *   Eldreda     Facial_Think bashful Facial_Happy Gal_Shy_Loop Moonlit_Ani_MC_AFK Idle_AFK UI_MainPage_01
     *   Dracaene    Facial_Think Facial_Happy Gal_Happy_Loop UI_MainPage_01 Facial_Shy Gal_Special_Loop
     * Any other clip that Eldreda or Dracaene has goes as well. If there is none it is said, and nothing is made. */

    /* Private files, as they are named in the data folder. The dance as it was before it had faces: from there come the eyes of Eldreda and
     * Dracaene in the choruses, and the faces of the game's own clip in both drops. */
    before("9_before_faces_and_joins");
    /* The words that are sung, and the frame of the timeline in which that begins; and which shapes of a face are the five vowels. */
    words_from("4_movement/faces-of-kei", 2886);
    vowels(FAC_MTH_AATALK, FAC_MTH_II, FAC_MTH_UU, FAC_MTH_EE, FAC_MTH_UUOO);
    /* So much of a smile's corners is left while a word has the mouth wide open. */
    corners_left(0.6);
    /* In a part, words() has all three sing, and words(0.5) with their mouths half as wide, so that more of a smile stays. Below a dancer it goes for her alone.
     * sings, below a dancer: from when until when she sings, and how much, though the part has no words or fewer of them: sings(4769, 4860, 0.3)
     * The clips by which eyes blink, and by which they shut in a smile, are shut, and open again. */
    blink_by(FACIAL_BLINK_HAPPY);
    smile_by(FACIAL_HAPPY_EYESSHUT_START, FACIAL_HAPPY_EYESSHUT, FACIAL_HAPPY_EYESSHUT_END);
    /* Clips that lie in another file than the dancer's own. */
    clip(ELDREDA, IDLE_AFK, "5_characters/Eldreda.character");
    clip(ELDREDA, QUESTSTART, "5_characters/Eldreda.character");

    /* Faces that are put together: a whole one, and mouth, brows or eyes of another. NEVER_ANGRY takes all that frowns out of the brows. shape sets one single shape
     * of her face, as the game calls it, to so much of it, from 0 to 1; it comes last, whatever the clips say. */
    made(BASHFUL, FACIAL_SHY, mouth(FACIAL_HAPPY));
    /* With more in them, for when they are to be read from afar. How the players know the three: Eldreda composed and stern, a frown quicker than a smile, and her
     * smile small; Dracaene gentle, calm and knowing, and playing the innocent with large eyes; Lindverne quick to laugh. The first two keep their lips closed,
     * and what goes on is in their eyes, brows and the corners of the mouth.
     * LINDVERNE has whole faces of the clips that the game made for her, brows, eyes and mouth: glad (Facial_Happy), sure of herself and a little cheeky (Gal_Special_Loop), gentle (Facial_Shy),
     * and in thought as the song begins (Facial_Think). The owner turned down all faces that were made up for her here (31 December 2026, #28), and then asked for three back that they know from the
     * earlier viewer, to judge and to fine-tune: they are of nothing but her clips, as in its tools/trio_faces.py, and no single shape is set. Accepted by the owner on 31 December 2026.
     *   bright   the happy one, with the eyes of the surprised one and the brows of a scene of the story, without its frown
     *   laugh    the happy one, with the laughing mouth of that scene. It is a little open, higher at her left, with a row of teeth. The owner likes it so
     *   wink     the happy one, with mouth and brows of that scene; a call of wink shuts her left eye */
    made(BRIGHT, FACIAL_HAPPY, eyes(FACIAL_SURPRISE), brows(STREETCHASEPOSE), NEVER_ANGRY);
    made(LAUGH, FACIAL_HAPPY, mouth(STREETCHASEPOSE));
    made(WINK, FACIAL_HAPPY, mouth(STREETCHASEPOSE), brows(STREETCHASEPOSE));
    made(TENDER, FACIAL_SHY, NEVER_ANGRY, shape(FAC_MTH_L_UP, 0.7), shape(FAC_MTH_R_UP, 0.7), shape(FAC_EYE_HALFCLOSE, 0.3), shape(FAC_EBR_L_RELAX, 0.7), shape(FAC_EBR_R_RELAX, 0.7));
    /* Eldreda's; she and Dracaene wear tender above too */
    made(CALM, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_L_UP, 0.35), shape(FAC_MTH_R_UP, 0.35));
    made(SOFT, FACIAL_HAPPY, NEVER_ANGRY, shape(FAC_MTH_L_UP, 0.7), shape(FAC_MTH_R_UP, 0.7), shape(FAC_EBR_L_RELAX, 0.5), shape(FAC_EBR_R_RELAX, 0.5), shape(FAC_EYE_LOWLIDUP, 0.3));
    made(WARM, FACIAL_HAPPY, NEVER_ANGRY, shape(FAC_MTH_L_UP, 1), shape(FAC_MTH_R_UP, 1), shape(FAC_MTH_L_OUT, 0.5), shape(FAC_MTH_R_OUT, 0.5), shape(FAC_EBR_L_UP, 0.35), shape(FAC_EBR_R_UP, 0.35), shape(FAC_EYE_LOWLIDUP, 0.6));
    made(KEEN, FACIAL_IDLE, shape(FAC_MTH_L_UP, 0.2), shape(FAC_MTH_R_UP, 0.2), shape(FAC_EBR_L_ANGRY, 0.35), shape(FAC_EBR_R_ANGRY, 0.35), shape(FAC_EYE_HALFCLOSE, 0.1));
    made(PROUD, FACIAL_IDLE, shape(FAC_MTH_L_UP, 0.9), shape(FAC_MTH_L_OUT, 0.5), shape(FAC_MTH_R_UP, 0.25), shape(FAC_EBR_L_ANGRY, 0.2), shape(FAC_EBR_R_UP, 0.45), shape(FAC_EYE_HALFCLOSE, 0.12));
    made(CURIOUS, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_L_UP, 0.4), shape(FAC_MTH_R_UP, 0.4), shape(FAC_EBR_L_UP, 0.8), shape(FAC_EBR_R_UP, 0.8), shape(FAC_EYE_L_OPEN, 0.3), shape(FAC_EYE_R_OPEN, 0.3));
    /* Dracaene's */
    made(SWEET, FACIAL_HAPPY, NEVER_ANGRY, shape(FAC_MTH_L_UP, 1), shape(FAC_MTH_R_UP, 1), shape(FAC_MTH_L_OUT, 0.3), shape(FAC_MTH_R_OUT, 0.3), shape(FAC_EBR_L_UP, 0.8), shape(FAC_EBR_R_UP, 0.8), shape(FAC_EYE_L_OPEN, 0.5), shape(FAC_EYE_R_OPEN, 0.5));
    made(SWEETER, FACIAL_HAPPY, NEVER_ANGRY, shape(FAC_MTH_L_UP, 1), shape(FAC_MTH_R_UP, 1), shape(FAC_MTH_L_OUT, 1), shape(FAC_MTH_R_OUT, 1), shape(FAC_MTH_DOWN, 0.3), shape(FAC_EBR_L_UP, 0.8), shape(FAC_EBR_R_UP, 0.8), shape(FAC_EYE_LOWLIDUP, 1));
    made(KNOWING, FACIAL_HAPPY, NEVER_ANGRY, shape(FAC_MTH_L_UP, 1), shape(FAC_MTH_R_UP, 0.8), shape(FAC_MTH_L_OUT, 0.5), shape(FAC_MTH_R_OUT, 0.4), shape(FAC_EBR_L_RELAX, 0.8), shape(FAC_EBR_R_RELAX, 0.8), shape(FAC_EYE_HALFCLOSE, 0.4), shape(FAC_EYE_LOWLIDUP, 0.4));
    made(INNOCENT, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_L_UP, 0.5), shape(FAC_MTH_R_UP, 0.5), shape(FAC_MTH_L_IN, 0.5), shape(FAC_MTH_R_IN, 0.5), shape(FAC_EBR_L_UP, 0.9), shape(FAC_EBR_R_UP, 0.9), shape(FAC_EYE_L_OPEN, 0.7), shape(FAC_EYE_R_OPEN, 0.7));
    /* Her game: when it suits her she is a little girl who does not quite understand what is being said. The smile goes, the mouth is tiny, the brow worried, and
     * the eyes are earnest. It comes under a slow blink, with the head turned away and to the side and the eyes on the audience all the while. */
    made(WHO_ME, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_AA1, 0.2), shape(FAC_MTH_L_IN, 0.7), shape(FAC_MTH_R_IN, 0.7), shape(FAC_EBR_L_SAD, 0.95), shape(FAC_EBR_R_SAD, 0.95), shape(FAC_EYE_SAD, 0.5), shape(FAC_EYE_L_OPEN, 0.2), shape(FAC_EYE_R_OPEN, 0.2));
    made(NOT_ME, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_L_IN, 0.9), shape(FAC_MTH_R_IN, 0.9), shape(FAC_EBR_L_SAD, 0.9), shape(FAC_EBR_R_SAD, 0.9), shape(FAC_EBR_L_UP, 0.5), shape(FAC_EBR_R_UP, 0.5), shape(FAC_EYE_L_OPEN, 0.6), shape(FAC_EYE_R_OPEN, 0.6));

    /* For Build 1 to Post-chorus 1 and the choruses after them. The owner turned down a crooked grin and a grin with one eye half shut (2706, 3074): both sides of a mouth do the
     * same, no lid hangs, and nobody sneers, plots or growls. What there was of that kind is gone from here.
     * Eldreda is stern; resolved, with a hint of a smile; upright and proud, and with a trace of her frown (noble); glad in spite of herself (glows), and carried away by her own song, her lips
     * closed all the same (soars); moved, as in the story when a mission begins; and at her music, as in the
     * square. */
    made(STERN, FACIAL_IDLE, shape(FAC_MTH_L_DOWN, 0.2), shape(FAC_MTH_R_DOWN, 0.2), shape(FAC_EBR_L_ANGRY, 0.9), shape(FAC_EBR_R_ANGRY, 0.9), shape(FAC_EBR_L_DOWN, 0.4), shape(FAC_EBR_R_DOWN, 0.4), shape(FAC_EYE_L_OPEN, 0.2), shape(FAC_EYE_R_OPEN, 0.2));
    made(RESOLVED, FACIAL_IDLE, shape(FAC_MTH_L_UP, 0.35), shape(FAC_MTH_R_UP, 0.35), shape(FAC_EBR_L_ANGRY, 0.6), shape(FAC_EBR_R_ANGRY, 0.6), shape(FAC_EBR_L_DOWN, 0.2), shape(FAC_EBR_R_DOWN, 0.2), shape(FAC_EYE_L_OPEN, 0.5), shape(FAC_EYE_R_OPEN, 0.5));
    made(UPRIGHT, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_L_UP, 1), shape(FAC_MTH_R_UP, 1), shape(FAC_MTH_L_OUT, 0.7), shape(FAC_MTH_R_OUT, 0.7), shape(FAC_EBR_L_UP, 0.6), shape(FAC_EBR_R_UP, 0.6), shape(FAC_EYE_L_OPEN, 0.4), shape(FAC_EYE_R_OPEN, 0.4), shape(FAC_EYE_LOWLIDUP, 0.3));
    made(NOBLE, FACIAL_IDLE, mouth(UI_MAINPAGE_01), shape(FAC_MTH_L_IN, 0), shape(FAC_MTH_R_IN, 0), shape(FAC_MTH_L_OUT, 0.3), shape(FAC_MTH_R_OUT, 0.3), shape(FAC_EBR_L_ANGRY, 0.3), shape(FAC_EBR_R_ANGRY, 0.3), shape(FAC_EBR_L_UP, 0.3), shape(FAC_EBR_R_UP, 0.3), shape(FAC_EYE_L_OPEN, 0.5), shape(FAC_EYE_R_OPEN, 0.5));
    made(GLOWS, FACIAL_HAPPY, NEVER_ANGRY, shape(FAC_MTH_L_UP, 1), shape(FAC_MTH_R_UP, 1), shape(FAC_MTH_L_OUT, 0.9), shape(FAC_MTH_R_OUT, 0.9), shape(FAC_EBR_L_UP, 0.6), shape(FAC_EBR_R_UP, 0.6), shape(FAC_EYE_L_OPEN, 0.6), shape(FAC_EYE_R_OPEN, 0.6), shape(FAC_EYE_LOWLIDUP, 0.5));
    made(SOARS, FACIAL_HAPPY, mouth(UI_MAINPAGE_01), NEVER_ANGRY, shape(FAC_MTH_L_IN, 0), shape(FAC_MTH_R_IN, 0), shape(FAC_MTH_L_OUT, 1), shape(FAC_MTH_R_OUT, 1), shape(FAC_MTH_LAUGH, 0.3), shape(FAC_EBR_L_UP, 1), shape(FAC_EBR_R_UP, 1), shape(FAC_EBR_L_SAD, 0.5), shape(FAC_EBR_R_SAD, 0.5), shape(FAC_EYE_L_OPEN, 0.7), shape(FAC_EYE_R_OPEN, 0.7), shape(FAC_EYE_LOWLIDUP, 1));
    made(MOVED, QUESTSTART, NEVER_ANGRY, shape(FAC_MTH_L_UP, 0.5), shape(FAC_MTH_R_UP, 0.5), shape(FAC_EBR_L_SAD, 0.3), shape(FAC_EBR_R_SAD, 0.3), shape(FAC_EBR_L_RELAX, 0.5), shape(FAC_EBR_R_RELAX, 0.5), shape(FAC_EYE_L_OPEN, 0.5), shape(FAC_EYE_R_OPEN, 0.5), shape(FAC_EYE_LOWLIDUP, 0.2));
    made(SONGFUL, SQUAREMUSICPOSE, NEVER_ANGRY, shape(FAC_MTH_AATALK, 0), shape(FAC_MTH_LAUGH, 0), shape(FAC_MTH_L_UP, 0.6), shape(FAC_MTH_R_UP, 0.6), shape(FAC_MTH_L_OUT, 0.3), shape(FAC_MTH_R_OUT, 0.3), shape(FAC_EBR_L_RELAX, 0.6), shape(FAC_EBR_R_RELAX, 0.6), shape(FAC_EBR_L_UP, 0.3), shape(FAC_EBR_R_UP, 0.3), shape(FAC_EYE_L_OPEN, 0.4), shape(FAC_EYE_R_OPEN, 0.4));
    /* Dracaene marvels, pleads, and is dainty, all with a tiny closed mouth: her game of the little girl. Motherly and radiant are her own; blooms is her widest closed smile. */
    made(MARVELS, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_L_UP, 0.7), shape(FAC_MTH_R_UP, 0.7), shape(FAC_MTH_L_IN, 0.3), shape(FAC_MTH_R_IN, 0.3), shape(FAC_EBR_L_UP, 1), shape(FAC_EBR_R_UP, 1), shape(FAC_EYE_L_OPEN, 1), shape(FAC_EYE_R_OPEN, 1), shape(FAC_EYE_LOWLIDUP, 0));
    made(PLEADS, UI_CHARSEL_START, NEVER_ANGRY, shape(FAC_MTH_AATALK, 0), shape(FAC_EBR_L_SAD, 0.6), shape(FAC_EBR_R_SAD, 0.6), shape(FAC_EBR_L_UP, 0.8), shape(FAC_EBR_R_UP, 0.8), shape(FAC_EYE_L_OPEN, 0.9), shape(FAC_EYE_R_OPEN, 0.9), shape(FAC_EYE_CLOSE, 0), shape(FAC_MTH_L_UP, 0.6), shape(FAC_MTH_R_UP, 0.6), shape(FAC_MTH_L_IN, 0.4), shape(FAC_MTH_R_IN, 0.4));
    made(DAINTY, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_L_UP, 0.9), shape(FAC_MTH_R_UP, 0.9), shape(FAC_MTH_L_IN, 0.5), shape(FAC_MTH_R_IN, 0.5), shape(FAC_EBR_L_UP, 0.7), shape(FAC_EBR_R_UP, 0.7), shape(FAC_EYE_L_OPEN, 0.6), shape(FAC_EYE_R_OPEN, 0.6), shape(FAC_EYE_LOWLIDUP, 0.4));
    made(MOTHERLY, FACIAL_SHY, NEVER_ANGRY, shape(FAC_MTH_L_UP, 1), shape(FAC_MTH_R_UP, 1), shape(FAC_MTH_L_OUT, 0.6), shape(FAC_MTH_R_OUT, 0.6), shape(FAC_EBR_L_RELAX, 0.8), shape(FAC_EBR_R_RELAX, 0.8), shape(FAC_EBR_L_UP, 0.2), shape(FAC_EBR_R_UP, 0.2), shape(FAC_EYE_LOWLIDUP, 0.4), shape(FAC_EYE_L_OPEN, 0.4), shape(FAC_EYE_R_OPEN, 0.4));
    made(RADIANT, FACIAL_HAPPY, NEVER_ANGRY, shape(FAC_MTH_L_UP, 1), shape(FAC_MTH_R_UP, 1), shape(FAC_MTH_L_OUT, 0.8), shape(FAC_MTH_R_OUT, 0.8), shape(FAC_EBR_L_UP, 0.9), shape(FAC_EBR_R_UP, 0.9), shape(FAC_EYE_L_OPEN, 0.8), shape(FAC_EYE_R_OPEN, 0.8), shape(FAC_EYE_LOWLIDUP, 0.5));
    made(BLOOMS, FACIAL_HAPPY, mouth(MC_STAND_PHOTO), NEVER_ANGRY, shape(FAC_EBR_L_UP, 0.8), shape(FAC_EBR_R_UP, 0.8), shape(FAC_EYE_L_OPEN, 0.6), shape(FAC_EYE_R_OPEN, 0.6), shape(FAC_EYE_LOWLIDUP, 0.6));
    /* To be read from the seats: a closed mouth is a thin pale line there; so much of the vowel Uu and of a laugh that the lips stay all but shut darkens and
     * widens that line. With it go the lower lids.
     * Eldreda's small proud smile, the wider one she cannot help, and her look down through narrow lids (haughty). */
    made(PRIDES, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_LAUGH, 0.15), shape(FAC_MTH_UU, 0.3), shape(FAC_MTH_L_UP, 1), shape(FAC_MTH_R_UP, 1), shape(FAC_MTH_L_OUT, 1), shape(FAC_MTH_R_OUT, 1), shape(FAC_EBR_L_UP, 0.5), shape(FAC_EBR_R_UP, 0.5), shape(FAC_EYE_LOWLIDUP, 1), shape(FAC_EYE_HALFCLOSE, 0.35));
    made(YIELDS, FACIAL_HAPPY, mouth(UI_MAINPAGE_01), NEVER_ANGRY, shape(FAC_MTH_LAUGH, 0.2), shape(FAC_MTH_UU, 0.3), shape(FAC_MTH_L_OUT, 1), shape(FAC_MTH_R_OUT, 1), shape(FAC_EBR_L_UP, 0.8), shape(FAC_EBR_R_UP, 0.8), shape(FAC_EYE_LOWLIDUP, 1), shape(FAC_EYE_L_WINK, 0.25), shape(FAC_EYE_R_WINK, 0.25));
    made(HAUGHTY, FACIAL_IDLE, mouth(UI_MAINPAGE_01), shape(FAC_MTH_L_IN, 0), shape(FAC_MTH_R_IN, 0), shape(FAC_MTH_L_OUT, 0.6), shape(FAC_MTH_R_OUT, 0.6), shape(FAC_MTH_LAUGH, 0.15), shape(FAC_MTH_UU, 0.3), shape(FAC_EBR_L_UP, 0.7), shape(FAC_EBR_R_UP, 0.7), shape(FAC_EYE_LOWLIDUP, 0.7), shape(FAC_EYE_L_WINK, 0.36), shape(FAC_EYE_R_WINK, 0.36));
    /* Dracaene acts: begs with her brows drawn up and large eyes, pouts, wonders, and is pleased with what it got her. */
    made(BEGS, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_UU, 0.5), shape(FAC_MTH_L_IN, 0.5), shape(FAC_MTH_R_IN, 0.5), shape(FAC_EBR_L_UP, 0.7), shape(FAC_EBR_R_UP, 0.7), shape(FAC_EBR_L_SAD, 1), shape(FAC_EBR_R_SAD, 1), shape(FAC_EYE_L_OPEN, 1), shape(FAC_EYE_R_OPEN, 1), shape(FAC_EYE_LOWLIDUP, 0), shape(FAC_EYE_SAD, 0.8));
    made(POUTS, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_UU, 0.7), shape(FAC_MTH_UP, 0.6), shape(FAC_MTH_L_IN, 0.9), shape(FAC_MTH_R_IN, 0.9), shape(FAC_MTH_L_DOWN, 1), shape(FAC_MTH_R_DOWN, 1), shape(FAC_EBR_L_SAD, 0.7), shape(FAC_EBR_R_SAD, 0.7), shape(FAC_EBR_L_DOWN, 0.4), shape(FAC_EBR_R_DOWN, 0.4), shape(FAC_EYE_LOWLIDUP, 0.6), shape(FAC_EYE_HALFCLOSE, 0.7));
    made(WONDERS, FACIAL_IDLE, NEVER_ANGRY, shape(FAC_MTH_UU, 0.5), shape(FAC_MTH_L_UP, 0.8), shape(FAC_MTH_R_UP, 0.8), shape(FAC_MTH_L_IN, 0.3), shape(FAC_MTH_R_IN, 0.3), shape(FAC_EBR_L_UP, 1), shape(FAC_EBR_R_UP, 1), shape(FAC_EYE_L_OPEN, 1), shape(FAC_EYE_R_OPEN, 1), shape(FAC_EYE_LOWLIDUP, 0));
    made(PLEASED, FACIAL_HAPPY, mouth(MC_STAND_PHOTO), NEVER_ANGRY, shape(FAC_MTH_UU, 0.4), shape(FAC_MTH_EE, 0.35), shape(FAC_EBR_L_UP, 0.7), shape(FAC_EBR_R_UP, 0.7), shape(FAC_EYE_LOWLIDUP, 1), shape(FAC_EYE_L_WINK, 0.42), shape(FAC_EYE_R_WINK, 0.42));
    /* And of the game's own special moments: photo mode, a doe's eyes, at play, and touched. */
    made(PHOTO, MC_STAND_PHOTO, NEVER_ANGRY, shape(FAC_EYE_L_OPEN, 0.9), shape(FAC_EYE_R_OPEN, 0.9), shape(FAC_EBR_L_UP, 0.7), shape(FAC_EBR_R_UP, 0.7), shape(FAC_EYE_L_WINK, 0.12), shape(FAC_EYE_R_WINK, 0.12));
    made(DOE, UI_CHARSEL_START, NEVER_ANGRY, shape(FAC_MTH_AATALK, 0), shape(FAC_EYE_SAD, 0.9), shape(FAC_EYE_MIDUP, 0.6), shape(FAC_EYE_LOWLIDUP, 0.2), shape(FAC_MTH_L_UP, 0.5), shape(FAC_MTH_R_UP, 0.5), shape(FAC_EBR_L_SAD, 0.35), shape(FAC_EBR_R_SAD, 0.35), shape(FAC_EYE_L_OPEN, 0.6), shape(FAC_EYE_R_OPEN, 0.6), shape(FAC_EYE_CLOSE, 0.12));
    made(PLAYFUL, CAMPUSPLAYPOSE, NEVER_ANGRY, shape(FAC_MTH_AATALK, 0), shape(FAC_MTH_L_UP, 1), shape(FAC_MTH_R_UP, 1), shape(FAC_MTH_L_OUT, 0.4), shape(FAC_MTH_R_OUT, 0.4), shape(FAC_EBR_L_UP, 0.4), shape(FAC_EBR_R_UP, 0.4), shape(FAC_EYE_LOWLIDUP, 0.6), shape(FAC_EYE_MIDDOWN, 0.15), shape(FAC_EYE_R_OPEN, 0.25), shape(FAC_EYE_L_OPEN, 0.25));
    made(COOS, FACIAL_HAPPY, NEVER_ANGRY, shape(FAC_EBR_L_SAD, 1), shape(FAC_EBR_R_SAD, 1), shape(FAC_EBR_L_UP, 0.5), shape(FAC_EBR_R_UP, 0.5), shape(FAC_MTH_L_UP, 1), shape(FAC_MTH_R_UP, 1), shape(FAC_EYE_LOWLIDUP, 0.7), shape(FAC_EYE_L_OPEN, 0.6), shape(FAC_EYE_R_OPEN, 0.6));

    /* ---- All along: plain faces, so that nobody is without one. Everything below is laid over them ----
     * A part has its first and last frame. Its other words:
     *   counts   how moments are written in it: in frames, or in beats or seconds since a frame
     *   lids     no face shuts the eyes further than this, of 1
     *   under    a clip that goes round and round below the faces, and the frame in which it began
     *   around   the eyes go over in so many frames before and after a blink or a smile, and not within it
     *   game     from when on, and in how many frames, the face goes over into the one of the game's own clip
     *   in_turn  every so many bars the next of these faces, over and over; it begins so many bars after bar 1 */
    part(0, 11443);
    counts(IN_FRAMES);
    lids(0.12);
    dancer(ELDREDA);
        in_turn(2, 0.6, GAL_SHY_LOOP, FACIAL_HAPPY, MOONLIT_ANI_MC_AFK, FACIAL_HAPPY);
        blink(60, 260, 517, 668, 925, 1098, 1286, 1528, 1714, 1918, 2054, 2285, 2488, 2664, 2900);
        blink(3072, 3264, 3413, 3599, 3758, 3924, 4155, 4324, 4520, 4782, 5041, 5268, 5472, 5640, 5794);
        blink(6054, 6254, 6401, 6615, 6850, 7063, 7316, 7453, 7655, 7847, 7988, 8204, 8449, 8659, 8825);
        blink(9068, 9268, 9467, 9698, 9850, 10090, 10312, 10548, 10705, 10943, 11101, 11243);
    dancer(LINDVERNE);
        in_turn(2, 0, FACIAL_HAPPY, GAL_SPECIAL_LOOP, FACIAL_HAPPY, FACIAL_SHY);
        blink(60, 276, 444, 581, 715, 955, 1207, 1419, 1647, 1851, 2107, 2346, 2479, 2724, 2860);
        blink(3089, 3244, 3490, 3693, 3865, 4053, 4188, 4337, 4557, 4775, 4988, 5171, 5434, 5696, 5918);
        blink(6136, 6359, 6542, 6692, 6919, 7121, 7294, 7490, 7739, 7994, 8174, 8381, 8556, 8766, 8943);
        blink(9126, 9376, 9538, 9752, 9895, 10137, 10373, 10537, 10784, 10924, 11100, 11252);
    dancer(DRACAENE);
        in_turn(2, 1.2, FACIAL_HAPPY, GAL_HAPPY_LOOP, UI_MAINPAGE_01, FACIAL_HAPPY);
        blink(60, 227, 398, 637, 782, 993, 1221, 1378, 1517, 1685, 1904, 2110, 2262, 2451, 2672);
        blink(2859, 3075, 3335, 3557, 3741, 3897, 4075, 4274, 4524, 4758, 4932, 5186, 5381, 5604, 5750);
        blink(5896, 6055, 6303, 6525, 6769, 6986, 7172, 7372, 7583, 7828, 8018, 8268, 8481, 8722, 8920);
        blink(9144, 9320, 9521, 9682, 9827, 9964, 10189, 10381, 10632, 10874, 11057, 11317);

    /* Where the parts below lie over that, and in how many frames they come and go. */
    over(0, 5724, 20);
    over(8499, 9514, 20);
    over(10344, 10893, 20);
    /* What is danced again has the same faces again: these frames have those from another one on. */
    again(8499, 9514, 3330);
    again(10344, 10893, 5175);

    /* ---- Intro ----
     *   lives    a clip that goes round, and the frame in which it began: what mouth and brows do in it beside its middle face is laid on her faces
     * As the owner wants it. All three think with their eyes calmly shut, from the first frame on, while what little moves in each face as she stands goes on. As bar 3
     * is about to become bar 4 they open their eyes, one a moment after the other, and look shyly, while they turn to the audience. Then the moves say which face it is: happy
     * as a hand opens to the front, at bar 5; shy again as it closes and is drawn in; happy as it goes up. From there on one smile grows out of the
     * other, as the owner picked them: gentle, wider, a cheeky one, a laugh (Lindverne's). In frame 700, as the palms open, their eyes are shut in a smile, and they
     * open around 747, on the first beat of Verse 1. In Eldreda's own shy face the mouth is all but still, so she has the small smile
     * of her happy one with it. They blink about once in three seconds, never two at once, as in the game's clips in
     * which they stand; more of it looks like twinkling. */
    part(0, 745);
    lives(MC_IDLE_LOOP, 0);
    lids(0.35);
    dancer(ELDREDA);
        face(0, FACIAL_THINK);
        face(262, BASHFUL);
        face(328, TENDER);
        face(366, SOFT);
        face(436, TENDER);
        face(486, BASHFUL);
        face(560, TENDER);
        comes(20);
        face(586, CALM);
        comes(16);
        face(608, SOFT);
        face(634, WARM);
        face(658, CURIOUS);
        face(684, PROUD);
        shut_calm(0, 270, early(12), ease(12, 14));
        blink(390, 560);
        shut(700, 743, early(10), ease(10, 9));
    dancer(LINDVERNE);
        face(0, FACIAL_THINK);
        face(264, FACIAL_SHY);
        face(326, FACIAL_HAPPY);
        face(430, FACIAL_SHY);
        face(562, FACIAL_HAPPY);
        comes(16);
        face(602, GAL_SPECIAL_LOOP);
        comes(12);
        face(660, LAUGH);
        face(690, FACIAL_HAPPY);
        shut_calm(0, 272, early(12), ease(12, 14));
        blink(428, 590);
        shut(700, 745, early(10), ease(10, 9));
    dancer(DRACAENE);
        face(0, FACIAL_THINK);
        face(260, FACIAL_SHY);
        face(354, SWEET);
        face(420, KNOWING);
        face(474, FACIAL_SHY);
        face(566, INNOCENT);
        comes(16);
        face(598, SWEET);
        face(626, SWEETER);
        face(656, INNOCENT);
        face(684, SWEETER);
        shut_calm(0, 268, early(12), ease(12, 14));
        blink(352, 505);
        shut(700, 741, early(10), ease(10, 9));

    /* ---- Verse 1, and its second half up to the bow ----
     * Dracaene goes between a knowing smile and a played innocence through the solo. Behind the heart she shuts her eyes in a smile as her head goes over, and
     * peeks out of it with large ones. While the other two present her as the one who leads she looks as if she did not know why, and after her shot as if it had
     * not been her. Eldreda is composed, now keen, now a little proud, and her small smile comes and goes. Lindverne is glad, cheeky, gentle and bright by turns, and laughs. They blink as a move begins or the
     * head goes over. In the bow, with the heads down, Eldreda and Dracaene have their eyes shut; Lindverne looks at the audience.
     * The moments are those of the dancers in the video, the faces themselves are Claude's choice. */
    part(746, 2220);
    lives(MC_IDLE_LOOP, 0);
    lids(0.12);
    from_before(27);
    dancer(ELDREDA);
        comes(22);
        face(748, SOFT);
        face(786, CALM);
        face(856, PROUD);
        face(930, KEEN);
        face(1012, SOFT);
        face(1048, WARM);
        face(1112, PROUD);
        face(1146, CALM);
        face(1232, WARM);
        face(1290, KEEN);
        face(1372, TENDER);
        face(1462, SOFT);
        face(1540, WARM);
        face(1606, PROUD);
        face(1674, CURIOUS);
        face(1714, SOFT);
        face(1802, KEEN);
        face(1884, WARM);
        face(1942, PROUD);
        face(2004, CALM);
        face(2062, WARM);
        face(2136, TENDER);
        shut(700, 743, early(10), ease(10, 9));
        blink(968, 1146, 1384, 1582, 1768, 1937, 2101);
        shut(2160, 2190, early(8), ease(10, 14));
    dancer(LINDVERNE);
        comes(20);
        face(746, FACIAL_HAPPY);
        face(800, GAL_SPECIAL_LOOP);
        comes(12);
        face(834, BRIGHT);
        face(866, LAUGH);
        comes(20);
        face(936, GAL_SPECIAL_LOOP);
        face(1006, FACIAL_SHY);
        face(1060, FACIAL_HAPPY);
        face(1120, GAL_SPECIAL_LOOP);
        comes(12);
        face(1172, BRIGHT);
        comes(20);
        face(1330, GAL_SPECIAL_LOOP);
        comes(12);
        face(1380, LAUGH);
        comes(20);
        face(1468, FACIAL_SHY);
        face(1540, FACIAL_HAPPY);
        face(1598, GAL_SPECIAL_LOOP);
        face(1644, FACIAL_HAPPY);
        comes(12);
        face(1688, LAUGH);
        comes(20);
        face(1790, FACIAL_SHY);
        face(1866, FACIAL_HAPPY);
        face(1946, GAL_SPECIAL_LOOP);
        face(2002, FACIAL_HAPPY);
        comes(12);
        face(2060, LAUGH);
        comes(20);
        face(2150, FACIAL_SHY);
        shut(700, 745, early(10), ease(10, 9));
        blink(893, 1150, 1341, 1560, 1800, 1949, 2107);
    dancer(DRACAENE);
        comes(18);
        face(746, FACIAL_HAPPY);
        face(748, SWEET);
        face(800, INNOCENT);
        face(836, SWEET);
        face(905, SWEETER);
        face(978, KNOWING);
        face(1020, INNOCENT);
        face(1058, SWEETER);
        face(1112, INNOCENT);
        face(1148, SWEET);
        face(1232, KNOWING);
        comes(10);
        face(1274, WHO_ME);
        comes(18);
        face(1346, SWEETER);
        face(1428, INNOCENT);
        face(1466, SWEET);
        face(1540, INNOCENT);
        face(1600, SWEET);
        face(1650, SWEETER);
        face(1760, KNOWING);
        face(1836, SWEET);
        face(1908, INNOCENT);
        face(1952, KNOWING);
        comes(8);
        face(1998, NOT_ME);
        comes(18);
        face(2046, SWEETER);
        face(2146, TENDER);
        shut(700, 741, early(10), ease(10, 9));
        shut_calm(1276, 1288, early(6), ease(9, 13));
        shut(1398, 1430, early(8), ease(9, 9));
        shut(1694, 1722, early(7), ease(8, 9));
        blink(905, 1117, 1272, 1461, 1618, 1836, 1998);
        shut(2158, 2190, early(8), ease(10, 14));

    /* ---- Pre-chorus 1, in frames of the timeline ----
     *   from_before   in so many frames it comes out of the face before the part
     *   into_after    and goes into the one after it. Of two parts side by side only one can go over into the other's face
     * Up to 2262 the faces are those that were accepted with Verse 1. Then up out of the bow, apart, and Lindverne to the front; the arms fly out twice, two of them spin round, and all three point at their cheeks. */
    part(2221, 2591);
    counts(IN_FRAMES);
    under(MC_IDLE_LOOP, 2221);
    from_before(27);
    lids(0.12);
    dancer(ELDREDA);
        face(2240.2, FACIAL_HAPPY);
        comes(18);
        face(2264, SOFT);
        face(2288, CALM);
        face(2322, PROUD);
        face(2384, SOFT);
        face(2416, PROUD);
        face(2476, KEEN);
        face(2516, CALM);
        face(2550, WARM);
        blink(2254.1, 2302, 2388, 2484, 2544);
    dancer(LINDVERNE);
        face(2240.2, FACIAL_HAPPY);
        comes(18);
        face(2298, GAL_SPECIAL_LOOP);
        face(2330, FACIAL_SHY);
        face(2382, GAL_SPECIAL_LOOP);
        face(2412, FACIAL_HAPPY);
        comes(12);
        face(2480, BRIGHT);
        comes(18);
        face(2546, FACIAL_HAPPY);
        blink(2244.8, 2296, 2376, 2470, 2530);
    dancer(DRACAENE);
        face(2240.2, FACIAL_HAPPY);
        comes(18);
        face(2264, SWEET);
        face(2310, KNOWING);
        face(2384, INNOCENT);
        face(2420, SWEET);
        face(2476, INNOCENT);
        face(2546, SWEETER);
        blink(2242.54, 2292, 2380, 2492, 2548);

    /* ---- Build 1, in frames of the timeline ----
     * In the three parts from here to Drop 1 a face begins so many frames ("comes") before the accent of its move, is whole on it, and grows into the next one after it.
     * Eldreda's and Dracaene's mouths do not form the words ("words 0"), so that their smiles stay; Lindverne's does, where the chorus sets in.
     * Eldreda: walks in composed, is glad for a moment (2738) and hides it again, gathers herself (2838) and holds her head high under the raised arm (2888).
     * Lindverne: in high spirits from the start, laughs over the shaking shoulders (2676), glad with her eyes shut for a moment (2733), and bright once her arm is out (2937).
     * Dracaene: smiles at them both, plays the astonished child in the lean (2690), and beams as the arm comes down (2905). */
    part(2592, 2960);
    counts(IN_FRAMES);
    lives(MC_IDLE_LOOP, 0);
    lids(0.6);
    around(4);
    from_before(27);
    dancer(ELDREDA);
        words(0);
        comes(16);
        face(2592, WARM);
        face(2632, UPRIGHT);
        face(2678, SOFT);
        comes(12);
        face(2726, GLOWS);
        comes(16);
        face(2776, CALM);
        face(2838, RESOLVED);
        comes(12);
        face(2876, UPRIGHT);
        comes(16);
        face(2908, WARM);
        face(2944, RESOLVED);
        blink(2664, 2804, 2946);
    dancer(LINDVERNE);
        words(1);
        comes(14);
        face(2592, FACIAL_HAPPY);
        face(2634, GAL_SPECIAL_LOOP);
        comes(12);
        face(2664, LAUGH);
        face(2716, FACIAL_HAPPY);
        comes(14);
        face(2761, FACIAL_SHY);
        face(2838, GAL_SPECIAL_LOOP);
        comes(12);
        face(2866, FACIAL_HAPPY);
        face(2937, BRIGHT);
        blink(2654, 2846);
        shut(2733, 2742, early(7), ease(9, 10));
    dancer(DRACAENE);
        words(0);
        comes(15);
        face(2592, SWEETER);
        face(2636, PLAYFUL);
        comes(12);
        face(2676, MARVELS);
        comes(15);
        face(2716, DAINTY);
        face(2760, SWEET);
        face(2808, KNOWING);
        face(2846, INNOCENT);
        face(2890, RADIANT);
        face(2944, INNOCENT);
        blink(2674, 2782, 2828);
        shut(2930, 2935, early(5), ease(7, 9));
        shut(2744, 2753, early(7), ease(9, 12));

    /* ---- Chorus 1, in frames of the timeline ----
     * They aim over the hand (2961, 3700), finger guns beside the cheek (3054, 3792), one arm to the sky (3146, 3884), head back with a hand behind it (3238, 3977),
     * arms from low to high (3330 to 3440, 4069 to 4170), hands crossed on the chest (3561, 4300), hands folded under the chin (4346 on).
     * Each face goes by the dancer's own in that frame, and by who wears it. Eldreda's and Dracaene's lips stay closed.
     * Eldreda: takes the song as a duty, resolved as she aims (2961) and stern where the arms cross (3190); proud where one goes up (3144, 3884), with a small smile that comes and goes (3044, 3090, 3226, 3280); it moves her against her will, so that she is glad
     * under the raised arms (3408, 4134), warm at the finger guns (3100, 3790), soft with her hands at the chin (4378), and slowly proud over them (4402 to 4470). As her arms open she looks down through narrow lids (4104).
     * Lindverne: from 2937 to 5159 she has the faces of the earlier viewer's dance of three, at the same moments of the song, as she makes the same moves there: its tools/trio_faces.py, 0 s of which is
     * the frame 2886 here. So are her blinks, the smiles with her eyes shut, the winks (3768, 4794), and that she sings all of it, each face there within 12 frames.
     * Dracaene: the mother among them, who plays the little girl: she begs and pouts, and is pleased with it (3066 to 3480, 3862 to 4156), marvels at the raised arms (3394), pleads with her hands held out (3543, 4299), smiles with her eyes shut and then knowingly as she leads
     * (3638 to 3674, 3722), knows better at the finger guns (3057, 3791), and cradles her folded hands at the end (4331). There her fringe swings off the
     * eye that it always covers: she winks with that one (4334 to 4353), or it looks like another face for a moment. */
    part(2961, 4436);
    counts(IN_FRAMES);
    lives(MC_IDLE_LOOP, 0);
    lids(0.6);
    around(4);
    dancer(ELDREDA);
        words(0);
        comes(16);
        face(2961, RESOLVED);
        face(2998, NOBLE);
        face(3034, PRIDES);
        face(3062, NOBLE);
        face(3076, YIELDS);
        face(3110, NOBLE);
        face(3172, STERN);
        face(3200, RESOLVED);
        face(3214, PRIDES);
        face(3244, SONGFUL);
        face(3266, YIELDS);
        face(3296, NOBLE);
        face(3330, RESOLVED);
        face(3362, NOBLE);
        face(3392, GLOWS);
        face(3436, NOBLE);
        face(3472, SONGFUL);
        face(3544, MOVED);
        face(3594, KEEN);
        face(3652, NOBLE);
        face(3698, UPRIGHT);
        face(3772, WARM);
        face(3866, NOBLE);
        face(3912, RESOLVED);
        face(3936, UPRIGHT);
        face(3990, NOBLE);
        face(4026, SOFT);
        face(4052, RESOLVED);
        face(4086, NOBLE);
        face(4104, HAUGHTY);
        face(4126, GLOWS);
        face(4170, NOBLE);
        face(4206, SONGFUL);
        face(4276, SOFT);
        face(4318, RESOLVED);
        face(4362, SOFT);
        comes(30);
        face(4402, PRIDES);
        blink(3046, 3210, 3324, 3500, 3594, 3680, 3780, 3950, 4056, 4244, 4318, 4415);
        shut(3414, 3420, early(6), ease(7, 10));
    dancer(LINDVERNE);
        words(1);
        comes(12);
        face(2961, BRIGHT);
        face(3033, LAUGH);
        face(3108, BRIGHT);
        face(3180, GAL_SPECIAL_LOOP);
        face(3240, BRIGHT);
        face(3288, LAUGH);
        face(3339, FACIAL_HAPPY);
        face(3378, BRIGHT);
        face(3429, LAUGH);
        face(3504, GAL_SPECIAL_LOOP);
        face(3570, BRIGHT);
        face(3606, LAUGH);
        face(3684, GAL_SPECIAL_LOOP);
        face(3756, WINK);
        face(3813, BRIGHT);
        face(3858, LAUGH);
        face(3912, BRIGHT);
        face(3948, LAUGH);
        face(3984, BRIGHT);
        face(4068, LAUGH);
        face(4128, BRIGHT);
        face(4194, GAL_SPECIAL_LOOP);
        face(4260, LAUGH);
        face(4320, BRIGHT);
        face(4392, LAUGH);
        blink(3153, 3231, 3348, 4326);
        smile(3042, 3093);
        smile(3435, 3483);
        smile(3612, 3636);
        wink(3768, 3804);
        smile(3867, 3897);
        smile(3954, 3966);
        smile(4077, 4116);
    dancer(DRACAENE);
        words(0);
        comes(15);
        face(2961, INNOCENT);
        face(3000, PHOTO);
        face(3040, PLEASED);
        comes(13);
        face(3066, POUTS);
        face(3084, PLEASED);
        face(3110, WONDERS);
        comes(15);
        face(3138, SWEET);
        comes(13);
        face(3168, POUTS);
        face(3190, PLEASED);
        face(3224, WONDERS);
        face(3248, BEGS);
        face(3276, PLEASED);
        face(3304, BEGS);
        face(3330, POUTS);
        face(3356, BEGS);
        face(3384, MARVELS);
        face(3402, BEGS);
        face(3424, POUTS);
        face(3452, PLEASED);
        comes(15);
        face(3488, PLAYFUL);
        face(3528, PLEADS);
        face(3568, MOTHERLY);
        face(3606, SWEET);
        face(3646, PLEASED);
        face(3674, KNOWING);
        face(3698, PLAYFUL);
        face(3722, PLEASED);
        face(3776, KNOWING);
        face(3826, SWEETER);
        comes(13);
        face(3854, POUTS);
        face(3878, BEGS);
        face(3904, PLEASED);
        face(3928, BEGS);
        face(3954, PLEASED);
        face(3980, WONDERS);
        face(4006, BEGS);
        face(4024, PLEASED);
        face(4042, POUTS);
        face(4066, BEGS);
        face(4088, PLEASED);
        face(4108, WONDERS);
        face(4128, POUTS);
        face(4148, PLEASED);
        comes(15);
        face(4194, MOTHERLY);
        face(4238, PLAYFUL);
        face(4284, PLEADS);
        face(4316, MOTHERLY);
        face(4386, SWEETER);
        face(4422, INNOCENT);
        blink(3018, 3146, 3256, 3373);
        blink(3574, 3760, 3896, 4010, 4096, 4218, 4390);
        shut(4158, 4166, early(5), ease(7, 10));
        shut(4268, 4275, early(5), ease(7, 9));
        shut_left(4334, 4353, early(4), ease(7, 8));
        shut(3098, 3107, early(6), ease(9, 12));
        shut(3297, 3306, early(6), ease(9, 12));
        shut(3481, 3491, early(6), ease(9, 12));
        shut(3522, 3536, early(6), ease(9, 12));
        shut(3638, 3645, early(6), ease(8, 10));
        shut(3836, 3845, early(6), ease(9, 12));
        shut(4035, 4044, early(6), ease(9, 12));

    /* ---- Post-chorus 1, in frames of the timeline ----
     * Each has her moment in front: Dracaene with her face in her hands (4437 to 4510), Eldreda, who sings alone (4597 to 4688), Lindverne, who sings alone (4769 to 4860). Whoever is not in front looks on.
     * Eldreda: steps forward proudly, bows her head with her eyes shut (4608) and comes up into her own song, her closed smile growing as her arms open (4618 to 4694), proud and moved by eyes and brows; then watches her sisters warmly (4800), is earnest as she walks
     * (4906, 5044), and softens over the fists under her chin (5112).
     * Lindverne: as in Chorus 1, by the earlier viewer: cheeky (4488), bright and laughing behind the others (4602, 4656), winks as she sings alone (4794), gentle (4836), and laughs into Drop 1 (5082).
     * Dracaene: blooms in her flower (4477), then lets the others shine and looks up at them (4629, 4933), marvels as she comes to the middle herself (4971), and is touched at the end (5121). */
    part(4437, 5175);
    counts(IN_FRAMES);
    lives(MC_IDLE_LOOP, 0);
    lids(0.6);
    around(4);
    into_after(22);
    dancer(ELDREDA);
        words(0);
        comes(16);
        face(4438, PRIDES);
        comes(24);
        face(4470, NOBLE);
        comes(16);
        face(4506, GLOWS);
        face(4548, NOBLE);
        comes(14);
        face(4618, PRIDES);
        comes(30);
        face(4634, SOARS);
        comes(16);
        face(4698, WARM);
        face(4732, NOBLE);
        face(4784, WARM);
        face(4872, KEEN);
        face(4906, RESOLVED);
        face(4962, KEEN);
        face(4990, SOFT);
        face(5024, NOBLE);
        face(5044, RESOLVED);
        face(5096, SOFT);
        face(5128, NOBLE);
        face(5148, WARM);
        blink(4512, 4568, 4804, 4922, 4970, 5054, 5107);
        shut_calm(4608, 4615, early(8), ease(10, 12));
        shut(4697, 4705, early(7), ease(9, 11));
    dancer(LINDVERNE);
        words(1);
        comes(12);
        face(4437, LAUGH);
        face(4488, GAL_SPECIAL_LOOP);
        face(4602, BRIGHT);
        face(4656, LAUGH);
        face(4716, FACIAL_HAPPY);
        face(4761, BRIGHT);
        face(4785, WINK);
        face(4836, FACIAL_SHY);
        face(4884, LAUGH);
        face(4944, GAL_SPECIAL_LOOP);
        face(5016, BRIGHT);
        face(5082, LAUGH);
        blink(4500, 4596, 4923, 5010, 5109);
        smile(4737, 4758);
        wink(4794, 4830);
    dancer(DRACAENE);
        words(0);
        comes(15);
        face(4438, PHOTO);
        face(4462, BLOOMS);
        face(4508, SWEET);
        face(4552, KNOWING);
        face(4594, INNOCENT);
        face(4614, DOE);
        face(4680, PLAYFUL);
        face(4744, INNOCENT);
        face(4786, SWEET);
        face(4812, SWEETER);
        face(4876, INNOCENT);
        face(4918, MOTHERLY);
        face(4956, MARVELS);
        face(4988, SWEET);
        face(5030, INNOCENT);
        face(5058, PLAYFUL);
        face(5106, COOS);
        face(5142, SWEET);
        shut(4465, 4488, early(9), ease(11, 8));
        blink(4572, 4704, 4780, 4870, 4942, 5072);
        shut_calm(4978, 4987, early(7), ease(7, 8));
        shut(5134, 5139, early(5), ease(7, 9));

    /* ---- Drop 1: what was there before, only cut off at its beginning. Its faces are the same as before in every frame, but for Lindverne up to where the game's own begins ---- */
    part(5176, 5724);
    counts(IN_SECONDS, 2886);
    words();
    around(4);
    game(37.88, 30);
    dancer(ELDREDA);
        face(36.2, FACIAL_HAPPY);
        eyes_as_before();
    dancer(LINDVERNE);
        comes(12);
        face(36.6, LAUGH);
    dancer(DRACAENE);
        comes(21);
        face(36, FACIAL_HAPPY);
        eyes_as_before();
}
