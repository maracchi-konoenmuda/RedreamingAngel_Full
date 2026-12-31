/* test_faces.c: gives made-up dancers faces by made-up texts, and looks at which face they have when.
 * In:     build/tools/join.exe; made-up dancers with clips of a few faces, and a movement with words in it
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#define OWN_FOLDER "faces"
#define PROGRAM "join"
#define MORE_SHAPES "Fac_Mth_L_Up", "Fac_Mth_L_Out", "Fac_Ebr_L_Angry", "Fac_Ebr_L_Up", "Fac_Eye_Close", "Fac_Eye_L_Wink", "Fac_Eye_R_Wink", "Fac_Eye_L_Lowlid", "Fac_Mth_Aa"
#include "with_sections.h"
#include "../shared/compiled_code.h"

enum { SMILES, UP, WIDE, ANGRY, BROWS_UP, CLOSED, WINK_L, WINK_R, LOWLID, AA, SHAPE_COUNT };

/* ---- Their clips ---- */

struct made_clip { const char *name; int frames; double (*shape)(int shape, double f); };
static double happy(int s, double f) { double here = f == 3 ? 1 : 0.5; return s == UP ? 0.8 * here : s == WIDE ? 0.4 * here : s == ANGRY ? 0.3 : s == BROWS_UP ? -0.2 : s == CLOSED ? 0.5 : 0; }
static double shy(int s, double f) { (void)f; return s == UP ? 0.2 : s == ANGRY ? 0.6 : s == BROWS_UP ? 0.1 : s == LOWLID ? 0.7 : 0; }
static double blinks(int s, double f) { return s == CLOSED ? 1 - fabs(f - 5) / 5 : 0; }
static double shuts(int s, double f) { return s == WINK_L || s == WINK_R || s == LOWLID ? min(f / 10, 1) : 0; }
static double shut(int s, double f) { (void)f; return shuts(s, 10); }
static double opens(int s, double f) { return shuts(s, 10 - f); }
static double goes_round(int s, double f) { return s == UP ? 0.01 * f * (20 - f) : 0; }
static const struct made_clip FACES[] = { { "Her_Happy", 5, happy }, { "Her_Shy", 2, shy }, { "Her_Blink", 11, blinks }, { "Her_Shuts_Start", 11, shuts }, { "Her_Shuts", 2, shut }, { "Her_Shuts_End", 11, opens }, { "Her_Loop", 21, goes_round } };
static uint32_t clips_of_faces(int put)
{
    for (int i = 0; put && i < _countof(FACES); i++) {
        put_clip(FACES[i].name, 5, 0, UINT32_MAX, FACES[i].frames, SHAPE_COUNT, 0);
        for (int s = 0; s < SHAPE_COUNT; s++) { put_track(3, s, FACES[i].frames); for (int f = 0; f < FACES[i].frames; f++) put_float(FACES[i].shape(s, f)); }
    }
    return _countof(FACES);
}
/* Before they had faces, and in the movement, whose words are in frames 300 to 319. */
static double was(int who, int s, int f) { (void)who; return s == AA ? (f >= 300 && f < 320) * 0.5 : s == CLOSED ? 0.25 : s == UP ? 0.05 : 0; }

/* ---- A text, and what comes of it ---- */

/* The timeline is 30 frames ahead of the dance. All goes on in one part, but for what a test says. */
#define GLOBAL "before 6_characters_and_dance\nwords-from movement 30\nvowels Fac_Mth_Aa\ncorners-left 0.6\nblink-by Blink\nsmile-by Shuts_Start Shuts Shuts_End\n"
#define OTHERS "dancer Lindverne\nface 0 Shy\ndancer Dracaene\nface 0 Shy\n"
static struct result as_it_was, now;
static int put_faces(const char *text, const char *options, const char *into)
{
    write_file(HERE, L"dance.faces", text, strlen(text));
    int code = run_on("dance.txt", "", options, into);
    free_result(&now);
    now = carried(into);
    return code;
}
static double at(int who, int shape, int timeline)
{
    const float *k = track_at(&now.dances[who][0], 3, shape, timeline - 30);
    return k ? *k : 0;
}
static int is(int who, int timeline, int shape, double wanted)
{
    double there = at(who, shape, timeline);
    if (fabs(there - wanted) < 1e-6) return 1;
    printf("  %s at %d: %s is %.6f instead of %.6f\n", MADE_UP[who].name, timeline, SHAPES[shape], there, wanted);
    return 0;
}
#define ALL_OF_IT "--only faces --frames 30-749 One"

/* ---- The tests ---- */

static void one_face_after_another(void)
{
    int code = put_faces(GLOBAL "made proud Shy mouth Happy eyes Happy\nmade kind Happy brows Shy never-angry\npart 0-749\ndancer Eldreda\ncomes 20\nface 0 Shy\nface 200 Happy\nface 300 proud\nface 400 kind\n"
                         "dancer Lindverne\nface 0 Shy\ndancer Dracaene\nface 0 Happy\n", ALL_OF_IT, "faces");
    check(code == 0 && strstr(said, "their faces go by"), "the faces of the text beside the dance's own are taken");
    check(is(ELDREDA, 200, UP, 0.2) && is(ELDREDA, 200, ANGRY, 0.6), "until its moment a face is the one before");
    check(is(ELDREDA, 210, UP, 0.5) && is(ELDREDA, 210, WIDE, 0.2), "halfway through the frames in which it comes there is half of both");
    check(is(ELDREDA, 220, UP, 0.8) && is(ELDREDA, 220, WIDE, 0.4) && is(ELDREDA, 220, CLOSED, 0.5), "and then the face of the clip where the corners of the mouth are widest");
    check(is(ELDREDA, 330, UP, 0.8) && is(ELDREDA, 330, CLOSED, 0.5) && is(ELDREDA, 330, LOWLID, 0) && is(ELDREDA, 330, ANGRY, 0.6), "a face can be put together of others");
    check(is(ELDREDA, 430, ANGRY, 0) && is(ELDREDA, 430, BROWS_UP, 0.1) && is(ELDREDA, 430, UP, 0.8), "and never be angry");
    check(is(LINDVERNE, 220, UP, 0.2) && is(DRACAENE, 220, UP, 0.8), "each dancer has her own");
    code = put_faces(GLOBAL "made calls Happy never-angry shape Fac_Mth_Aa 0.4 shape Fac_Ebr_L_Up 0.9\npart 0-749\ndancer Eldreda\nface 0 calls\n" OTHERS, ALL_OF_IT, "single");
    check(code == 0 && is(ELDREDA, 230, AA, 0.4) && is(ELDREDA, 230, BROWS_UP, 0.9) && is(ELDREDA, 230, UP, 0.8) && is(ELDREDA, 230, ANGRY, 0), "single shapes of a face go over what its clips have there");
    check(is(ELDREDA, 500, SMILES, 0), "and what no face has is gone");
    put_faces(GLOBAL "part 0-749\ndancer Eldreda\ncomes 20\nface 0 Shy\nface 200 Happy\ncomes 40\nface 300 Shy\nface 400 Happy\n" OTHERS, ALL_OF_IT, "faster");
    check(is(ELDREDA, 210, UP, 0.5) && is(ELDREDA, 220, UP, 0.8) && is(ELDREDA, 320, UP, 0.5) && is(ELDREDA, 420, UP, 0.5), "how fast a face comes holds for those below it, until it is said anew");
}

static void eyes(void)
{
    put_faces(GLOBAL "part 0-749\ndancer Eldreda\nface 0 Shy\nblink 100 200\nsmile 300-340\nwink 400-440\nshut 500-520 5 10 20\nshut-left 600-620 0 10 10\n" OTHERS, ALL_OF_IT, "eyes");
    check(is(ELDREDA, 100, CLOSED, 1) && is(ELDREDA, 200, CLOSED, 1) && is(ELDREDA, 100, UP, 0.2), "a blink has the eyes shut in its frame, and leaves the mouth alone");
    check(is(ELDREDA, 95, CLOSED, 0) && is(ELDREDA, 105, CLOSED, 0) && is(ELDREDA, 98, CLOSED, 0.45), "and comes and goes as in the clip, laid softly over the face");
    check(at(ELDREDA, WINK_L, 300) > 0.89 && at(ELDREDA, WINK_L, 340) > 0.89 && is(ELDREDA, 294, WINK_L, 0.4) && is(ELDREDA, 320, WINK_L, 1) && is(ELDREDA, 320, WINK_R, 1), "in a smile both eyes are shut from its first to its last frame, and shut as in the clip");
    check(is(ELDREDA, 280, WINK_L, 0) && is(ELDREDA, 360, WINK_L, 0) && is(ELDREDA, 280, LOWLID, 0.7), "and not long before or after");
    check(is(ELDREDA, 420, WINK_L, 1) && is(ELDREDA, 420, WINK_R, 0) && is(ELDREDA, 420, LOWLID, 0.7), "a wink is of the left eye alone, without its lower lid");
    check(is(ELDREDA, 495, WINK_R, 0) && is(ELDREDA, 500, WINK_R, 0.5) && is(ELDREDA, 505, WINK_R, 1) && is(ELDREDA, 520, WINK_R, 1) && is(ELDREDA, 530, WINK_R, 0.5) && is(ELDREDA, 540, WINK_R, 0),
          "eyes that are shut slowly begin earlier, and go as softly as is said");
    check(is(ELDREDA, 615, WINK_L, 1) && is(ELDREDA, 615, WINK_R, 0) && is(ELDREDA, 615, LOWLID, 0.7), "and so does one eye alone");
    put_faces(GLOBAL "part 0-749\nlids 0.12\ndancer Eldreda\nface 0 Shy\nshut-calm 30-200 10 10 20\nshut 400-420 0 10 10\n" OTHERS, ALL_OF_IT, "calm");
    check(is(ELDREDA, 30, CLOSED, 1) && is(ELDREDA, 120, CLOSED, 1) && is(ELDREDA, 200, CLOSED, 1), "eyes can be shut calmly for a while, as they are in a blink, and from the first frame on");
    check(is(ELDREDA, 120, WINK_L, 0) && is(ELDREDA, 120, WINK_R, 0) && is(ELDREDA, 415, WINK_L, 1) && is(ELDREDA, 415, CLOSED, 0), "and not as in a smile, for which there is the other word");
    check(is(ELDREDA, 210, CLOSED, 0.5) && is(ELDREDA, 220, CLOSED, 0) && is(ELDREDA, 120, UP, 0.2), "they open as softly as is said, and the mouth is left alone");
    put_faces(GLOBAL "part 0-749\naround 4\ndancer Eldreda\nface 0 Happy\nblink 100\n" OTHERS, ALL_OF_IT, "around");
    check(is(ELDREDA, 95, CLOSED, 0) && is(ELDREDA, 93, CLOSED, 0.25) && is(ELDREDA, 91, CLOSED, 0.5), "the eyes may go over around a blink instead of within it");
}

static void words_and_lids(void)
{
    put_faces(GLOBAL "part 0-749\nwords\nlids 0.12\ndancer Eldreda\nface 0 Happy\n" OTHERS, ALL_OF_IT, "words");
    check(is(ELDREDA, 335, AA, 0.5) && is(ELDREDA, 325, AA, 0), "the mouth forms the words of the movement, in their frames");
    check(is(ELDREDA, 335, UP, 0.64) && is(ELDREDA, 325, UP, 0.8), "and of the smile's corners so much is left as is said, by how wide it is open");
    check(is(ELDREDA, 200, CLOSED, 0.12), "no face shuts the eyes further than is said");
    int code = put_faces(GLOBAL "part 0-749\nwords 0.5\ndancer Eldreda\nface 0 Happy\ndancer Lindverne\nwords 0.25\nface 0 Happy\ndancer Dracaene\nwords 1\nface 0 Happy\n", ALL_OF_IT, "softly");
    check(code == 0 && is(ELDREDA, 335, AA, 0.25) && is(ELDREDA, 335, UP, 0.72), "all of a part can sing with smaller mouths, and more is left of their smiles");
    check(is(LINDVERNE, 335, AA, 0.125) && is(LINDVERNE, 335, UP, 0.76) && is(DRACAENE, 335, AA, 0.5) && is(DRACAENE, 335, UP, 0.64), "and each dancer as much as is said below her");
    put_faces(GLOBAL "part 0-749\ndancer Eldreda\nwords\nface 0 Happy\n" OTHERS, ALL_OF_IT, "sings_alone");
    check(is(ELDREDA, 335, AA, 0.5) && is(LINDVERNE, 335, AA, 0), "one can sing alone");
    code = put_faces(GLOBAL "part 0-749\ndancer Eldreda\nsings 330-340 1\nface 0 Happy\ndancer Lindverne\nsings 400-410 1\nface 0 Happy\ndancer Dracaene\nwords 0.5\nsings 330-340 1\nface 0 Happy\n", ALL_OF_IT, "sings_for_a_while");
    check(code == 0 && is(ELDREDA, 335, AA, 0.5) && is(LINDVERNE, 335, AA, 0) && is(LINDVERNE, 335, UP, 0.8), "or for a while, and her lips stay closed for the rest");
    check(is(DRACAENE, 335, AA, 0.5), "and in it as much as is said there, not as the part says");
}

static void how_moments_are_counted(void)
{
    put_faces(GLOBAL "part 0-749\ncounts beats 100\ndancer Eldreda\nface 0 Shy\nface 2 Happy\nface @400 Shy\n" OTHERS, ALL_OF_IT, "beats");    /* 120 beats a minute: 30 frames each */
    check(is(ELDREDA, 160, UP, 0.2) && at(ELDREDA, UP, 161) > 0.2 && is(ELDREDA, 187, UP, 0.8), "moments may be beats since a frame");
    check(is(ELDREDA, 400, UP, 0.8) && at(ELDREDA, UP, 401) < 0.8, "or a frame of the timeline all the same");
    put_faces(GLOBAL "part 0-749\ncounts seconds 100\ndancer Eldreda\nblink 2.001\nface 0 Shy\nface 5 Happy\n" OTHERS, ALL_OF_IT, "seconds");
    check(is(ELDREDA, 220, CLOSED, 1) && is(ELDREDA, 400, UP, 0.2) && is(ELDREDA, 427, UP, 0.8), "or seconds, on whole frames");
    tempo = "60";
    write_text();
    put_faces(GLOBAL "part 0-749\ncounts beats 100\ndancer Eldreda\nface 0 Shy\nface 1.0125 Happy\n" OTHERS, ALL_OF_IT, "slow_beats");
    check(at(ELDREDA, UP, 161) > 0.2 && at(ELDREDA, UP, 161) < 0.2 + 0.6 * 0.0005, "beats are not on whole frames, also where a beat lasts a second");    /* the face comes from 160.75 on */
    tempo = "120";
    write_text();
    put_faces(GLOBAL "part 0-749\ndancer Eldreda\nin-turn 1 0 Happy Shy\n" OTHERS, ALL_OF_IT, "turn");    /* bar 1 begins at frame 30 of the timeline, and a bar has 120 */
    check(is(ELDREDA, 100, UP, 0.8) && is(ELDREDA, 149, UP, 0.8) && is(ELDREDA, 177, UP, 0.2) && is(ELDREDA, 269, UP, 0.2) && is(ELDREDA, 297, UP, 0.8), "faces can go round, so many bars each");
}

static void one_part_and_the_next(void)
{
#define PLAIN GLOBAL "part 0-749\ndancer Eldreda\nface 0 Shy\n" OTHERS
    put_faces(PLAIN "over 200-499 20\npart 200-499\ndancer Eldreda\nface 0 Happy\n" OTHERS, ALL_OF_IT, "over");
    check(is(ELDREDA, 199, UP, 0.2) && is(ELDREDA, 209, UP, 0.5) && is(ELDREDA, 219, UP, 0.8) && is(ELDREDA, 480, UP, 0.8) && is(ELDREDA, 490, UP, 0.5) && is(ELDREDA, 500, UP, 0.2), "a part is laid softly over the plain faces");
    put_faces(PLAIN "over 200-399 1\npart 200-299\ndancer Eldreda\nface 0 Happy\n" OTHERS "part 300-399\nunder Loop 280\nfrom-before 20\ninto-after 10\ndancer Eldreda\ndancer Lindverne\ndancer Dracaene\n", ALL_OF_IT, "under");
    check(is(ELDREDA, 300, UP, 0.8) && is(ELDREDA, 310, UP, 0.9) && is(ELDREDA, 325, UP, 0.75) && is(ELDREDA, 345, UP, 0.75), "a clip can go round below the faces, and the part come out of the one before it");
    check(is(ELDREDA, 395, UP, 0.75 * 0.5 + 0.2 * 0.5), "and go into the one after it");
    put_faces(PLAIN "over 30-199 20\npart 30-199\ndancer Eldreda\nface 0 Happy\n" OTHERS, ALL_OF_IT, "from-the-first");
    check(is(ELDREDA, 30, UP, 0.8) && is(ELDREDA, 190, UP, 0.5), "a part that begins with the dance is there from its first frame on");
    put_faces(GLOBAL "part 0-749\nlives Loop 0\ndancer Eldreda\nface 0 Shy\nblink 300\n" OTHERS, ALL_OF_IT, "lives");    /* the middle of that clip is 0.665 */
    check(is(ELDREDA, 110, UP, 0.2 + 1 - 0.665) && is(ELDREDA, 116, UP, 0.2 + 0.64 - 0.665) && is(ELDREDA, 120, UP, 0), "what a clip does beside its middle face can be laid on a face that stays");
    check(is(ELDREDA, 110, ANGRY, 0.6) && is(ELDREDA, 300, CLOSED, 1), "and all else of the face is as it was");
    put_faces(PLAIN "over 200-299 1\nover 500-599 1\nagain 500-599 200\npart 200-299\ndancer Eldreda\nface 0 Happy\nblink 250\n" OTHERS, ALL_OF_IT, "again");
    check(is(ELDREDA, 550, CLOSED, 1) && is(ELDREDA, 560, UP, 0.8) && is(ELDREDA, 600, UP, 0.2), "what is danced again has the same faces again");
    put_faces(GLOBAL "part 0-749\ngame 400 20\ndancer Eldreda\nface 0 Happy\n" OTHERS, ALL_OF_IT, "game");
    check(is(ELDREDA, 400, UP, 0.8) && is(ELDREDA, 410, UP, 0.425) && is(ELDREDA, 420, UP, 0.05) && is(ELDREDA, 500, CLOSED, 0.25), "from a moment on the face can be the one that the dance had before");
    put_faces(GLOBAL "part 0-749\ndancer Eldreda\nface 0 Shy\neyes-as-before\nblink 300\n" OTHERS, ALL_OF_IT, "as_before");
    check(is(ELDREDA, 100, CLOSED, 0.25) && is(ELDREDA, 100, LOWLID, 0) && is(ELDREDA, 100, UP, 0.2) && is(ELDREDA, 300, CLOSED, 1), "or the eyes alone, with a blink more");
    put_faces(GLOBAL "clip Eldreda Dance stored.character\npart 0-749\ndancer Eldreda\nface 0 Happy\nface 100 Dance\n" OTHERS, ALL_OF_IT, "elsewhere");
    check(is(ELDREDA, 100, UP, 0.8) && is(ELDREDA, 200, UP, 0), "a clip can come from her file of the earlier project");
}

static double eye_turned(int f)    /* degrees, from how it was; about the line that the text says */
{
    const float *k = track_at(&now.dances[ELDREDA][0], 1, EYE, f - 30), *o = track_at(&as_it_was.dances[ELDREDA][0], 1, EYE, f - 30);
    if (!k || !o) return 1000;
    struct turn t = then((struct turn){ k[0], k[1], k[2], k[3] }, undone((struct turn){ o[0], o[1], o[2], o[3] }));
    return 2 * atan2(t.y, t.w) * 180 / 3.14159265358979;
}
static void eyes_aside(void)
{
#define ASIDE GLOBAL "part 0-749\ndancer Eldreda\nface 0 Shy\neyes-aside 300-360 20 10 5 0 1 0 Skn_L_Eye Skn_R_Eye\n" OTHERS
    put_faces(ASIDE, ALL_OF_IT, "aside");
    check(fabs(eye_turned(310) - 2.5) < 1e-3 && fabs(eye_turned(340) - 5) < 1e-3 && fabs(eye_turned(365) - 2.5) < 1e-3 && !eye_turned(300) && !eye_turned(370), "eyes look aside, softly there and back");
    write_file(HERE, L"out\\aside\\dance.faces", ASIDE, strlen(ASIDE));
    check(run_on("out\\aside\\dance.txt", "", ALL_OF_IT, "twice") == 0, "their faces can be made once more");
    struct result once = now;
    now = carried("twice");
    check(same_bytes(once.dances[ELDREDA][0], now.dances[ELDREDA][0]), "and the eyes are not turned twice");
    free_result(&once);
}

static int bones_same(const struct result *a, const struct result *b)
{
    for (int who = 0; who < THREE; who++) for (int bone = 0; bone < BONES; bone++) for (int moves = 0; moves < 2; moves++) {
        const float *one = track_at(&a->dances[who][0], moves, bone, 0), *other = track_at(&b->dances[who][0], moves, bone, 0);
        if (!one != !other) return 0;
        for (int f = 0; one && f < FRAMES; f++) if (memcmp(track_at(&a->dances[who][0], moves, bone, f), track_at(&b->dances[who][0], moves, bone, f), moves ? 16 : 12)) return 0;
    }
    return 1;
}
static void only_where_it_is_asked_for(void)
{
    put_faces(GLOBAL "part 0-749\ndancer Eldreda\nface 0 Happy\n" OTHERS, "--only faces Two", "section");    /* dance frames 240 to 479 */
    int same = 1;
    for (int f = 0; f < FRAMES; f++) if (f < FIRST || f > LAST) for (int s = 0; s < SHAPE_COUNT; s++) same = same && at(ELDREDA, s, f + 30) == (float)was(0, s, f);
    check(same, "outside the section every face is the same bit by bit");
    check(bones_same(&as_it_was, &now), "and so are all bones");
    check(strstr(said, "face of Eldreda was another one before") && fabs(at(ELDREDA, UP, FIRST + 30) - 0.05) < 0.02 && is(ELDREDA, FIRST + 60, UP, 0.8), "it goes over softly from another face around it, and that is said");
    struct bytes text = read_bytes("out\\section", "dance.faces");
    check(text.at && strstr((char *)text.at, "face 0 Happy"), "the text of the faces goes along with the dance");
    free(text.at);

    struct result once = now;
    now = (struct result){ 0 };
    run_on("dance.txt", "set OMP_NUM_THREADS=1&& ", "--only faces Two", "alone");
    now = carried("alone");
    check(same_bytes(once.dances[ELDREDA][0], now.dances[ELDREDA][0]) && same_bytes(once.dances[DRACAENE][0], now.dances[DRACAENE][0]), "one core gives the same bytes as all");
    free_result(&once);

    DeleteFileW(L"" HERE_NARROW "\\dance.faces");
    check(run_on("dance.txt", "", "--only faces Two", "none") == 0 && strstr(said, "their faces stay as they are"), "without a text of faces they stay, and it is said");
    free_result(&now);
    now = carried("none");
    check(is(ELDREDA, 300, UP, 0.05), "as they were");
}

/* The same faces as code in the dance's folder, as into_code.exe writes them. */
#define IN_CODE HERE_NARROW "\\dance"
static void as_code(void)
{
    const char *const TEXT = GLOBAL "made proud Shy mouth Happy eyes Happy\npart 0-749\nwords 0.5\ndancer Eldreda\ncomes 20\nface 0 Shy\nface @200 Happy\nface 300.5 proud\nblink 100 400\nshut 500-520 5 10 20\n" OTHERS;
    check(put_faces(TEXT, ALL_OF_IT, "as-text") == 0, "faces come from a text");
    struct result by_text = now;
    now = (struct result){ 0 };
    CreateDirectoryW(L"" HERE_NARROW "\\dance", NULL);
    check(system("build\\tools\\into_code.exe --faces " HERE_NARROW "\\dance.faces --into " IN_CODE "\\faces.c --dance " HERE_NARROW "\\dance.txt >nul") == 0 && compile_folder(IN_CODE) == 0, "and can be written as code");
    check(run_on("dance.txt", "", ALL_OF_IT, "both") != 0 && strstr(said, "are both there"), "with both there nobody can say which counts");
    DeleteFileW(L"" HERE_NARROW "\\dance.faces");
    check(run_on("dance.txt", "", ALL_OF_IT, "as-code") == 0 && strstr(said, "dance\\faces.c"), "then they come from the code");
    now = carried("as-code");
    for (int who = 0; who < THREE; who++) check(same_bytes(by_text.dances[who][0], now.dances[who][0]), "and are the same, byte by byte");
    free_result(&now);

    struct bytes code = read_bytes("out\\as-code\\dance", "faces.c"), library = read_bytes("out\\as-code\\dance", "the_dance.dll");
    check(code.at && library.at, "the code goes along with the dance, and so does its library");
    free(code.at); free(library.at);
    system("rmdir /s /q " IN_CODE);
    check(run_on("out\\as-code\\dance.txt", "", ALL_OF_IT, "again-as-code") == 0 && strstr(said, "as-code\\dance\\faces.c"), "so the faces of a made dance can be made again when the code is gone or another one");
    now = carried("again-as-code");
    check(same_bytes(by_text.dances[ELDREDA][0], now.dances[ELDREDA][0]), "and are the same once more");
    free_result(&by_text);
}

static void what_is_accepted_stays(void)
{
    write_text_with("section 1-2 open One\nsection 3-4 accepted Two\nsection 5-6 open Three\n", "");
    check(put_faces(GLOBAL "part 0-749\ndancer Eldreda\nface 0 Happy\n" OTHERS, ALL_OF_IT, "accepted") == 0, "faces can be made on both sides of a section that is accepted");
    int same = 1;
    for (int f = FIRST; f <= LAST; f++) for (int who = 0; who < THREE; who++) for (int s = 0; s < SHAPE_COUNT; s++) same = same && at(who, s, f + 30) == (float)was(who, s, f);
    check(same, "whose own faces stay bit by bit");
    check(is(ELDREDA, 30, UP, 0.8) && is(ELDREDA, 749, UP, 0.8) && is(ELDREDA, 200, UP, 0.8), "and all others are those of the text, from the first frame to the last");
    write_text();
}

static void what_is_refused(void)
{
    static const struct { const char *text, *says, *what; } WRONG[] = {
        { "part 0-749\ndancer Eldreda\nface soon Happy\n", "line 3", "a moment that is none is refused, with its line" },
        { "part 0-749\ndancer Eldreda\nfaces 3 Happy\n", "\"faces\"", "and so is a word that is not known" },
        { "part 0-749\ndancer Nobody\n", "line 2", "a dancer that is not there" },
        { "part 0-749\ndancer Eldreda\nface 200 Happy\nface 100 Shy\n", "line 4", "faces that do not stand in the order of time" },
        { "part 0-749\nwords 1.5\n", "line 2", "words that are larger than they are sung" },
        { "part 0-749\ndancer Eldreda\nsings 30-20 0.5\n", "line 3", "a while that ends before it begins" },
        { "part 0-749\ndancer Eldreda\nface 0 Furious\n" OTHERS, "\"Furious\"", "a face that she does not have" },
        { "part 0-749\ndancer Eldreda\nface 0 Happy\n", "Lindverne", "and a dancer without any" },
        { "part 0-749\ndancer Eldreda\nface 0 Shy\n" OTHERS "part 100-199\ninto-after 10\ndancer Eldreda\nface 0 Happy\n" OTHERS "part 200-299\nfrom-before 10\ndancer Eldreda\nface 0 Happy\n" OTHERS,
          "the parts 100-199 and 200-299", "two parts that each go over into the other's face" },
    };
    for (int i = 0; i < _countof(WRONG); i++) check(put_faces(WRONG[i].text, ALL_OF_IT, "wrong") != 0 && strstr(said, WRONG[i].says) && !now.dances[0][0].at, WRONG[i].what);
}

int main(void)
{
    more_clips = clips_of_faces;
    shaped = was;
    make_all();
    write_text();
    as_it_was = read_result("movement", "6_characters_and_dance");
    one_face_after_another();
    eyes();
    words_and_lids();
    how_moments_are_counted();
    one_part_and_the_next();
    eyes_aside();
    only_where_it_is_asked_for();
    as_code();
    what_is_accepted_stays();
    what_is_refused();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
