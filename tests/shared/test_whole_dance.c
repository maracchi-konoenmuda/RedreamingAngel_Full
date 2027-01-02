/* test_whole_dance.c: a dance that is code altogether: into_code.exe writes it from a text, and every program gets the same of both, in each field; what is wrong the compiler refuses, or the program with file and line; and the record beside a made dance.
 * In:     build/tools/into_code.exe; build/obj/code.txt, in which build.cmd says how such code is compiled; made-up dances
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HERE "build\\tests\\whole_dance\\"
#define TEXT_FILE HERE "polka.txt"
#define FOLDER HERE "polka"
#define TOOL "build\\tools\\into_code.exe "
#define SAME TOOL "--same-dance " FOLDER " --dance " TEXT_FILE
enum { ROOM = 1 << 17 };

static int passed, failed;
static char said[ROOM];

static void check(int right, const char *what)
{
    if (right) { passed++; return; }
    failed++;
    printf("FAILED: %s\n  %.700s\n", what, said);
}
static void put_file(const char *path, const char *words)
{
    FILE *file = fopen(path, "wb");
    if (file) { fwrite(words, 1, strlen(words), file); fclose(file); }
}
static void read_file(const char *path, char *to)
{
    FILE *file = fopen(path, "rb");
    to[file ? fread(to, 1, ROOM - 1, file) : 0] = 0;
    if (file) fclose(file);
}
static int run(const char *command)                          /* what it ended with; what it said is in said */
{
    static char whole[4096];
    sprintf_s(whole, sizeof whole, "\"%s >" HERE "said.txt 2>&1\"", command);
    const int code = system(whole);
    read_file(HERE "said.txt", said);
    return code;
}

/* As build.cmd compiles code, and in an instant: programs start the compiler behind all else that the computer does. */
static char compiler[MAX_PATH], compiles[1024], links[1024];
static void find_compiler(void)
{
    char *const TO[] = { compiler, compiles, links };
    static const int LONG[] = { sizeof compiler, sizeof compiles, sizeof links };
    FILE *file = fopen("build\\obj\\code.txt", "r");
    for (int i = 0; file && i < _countof(TO); i++) if (fgets(TO[i], LONG[i], file)) TO[i][strcspn(TO[i], "\r\n")] = 0;
    if (file) fclose(file);
    check(links[0] != 0, "build.cmd says how code is compiled");
}
static int compile(const char *source, const char *library)
{
    static char command[4096];
    sprintf_s(command, sizeof command, "\"%s\" %s /Fo\"" HERE "o.obj\" /Fe\"%s\" \"%s\" %s", compiler, compiles, library, source, links);
    return run(command);
}

/* All that a text may say, and each in its awkward ways: names with commas, quotes, dashes and a letter that is no English one; numbers with a sign, zeros in front and no whole float; the same names twice; lines of one kind apart from each other; remarks that would end a comment. */
static const char DANCE[] =
    "\xEF\xBB\xBF# A dance that nobody dances: \"polka\", 100 % of /* all */ words\n"
    "#   with a second line, C:\\x\\\n"
    "\n"
    "name       A \"Polka\", K\xC3\xB6ln \\ 1\n"
    "song\t1_source/so ng.wav\n"
    "video      1_source/a.mp4  \n"
    "tempo      156.25\nbeats      04\nfirst-bar  0.1095\nbegins     .011\n"
    "section    1-8      accepted      Intro\n"
    "section    9-16     way-out-open  Head\n"
    "  # between two sections\n"
    "section    17-17    okayish       Verse 2, second half\n"
    "section    18-1000  open          Verse 2\n"
    "open-again 100-100\nopen-again 7-90\n"
    "move       600-623 hips Step, to the side\n"
    "moving-hold 641\n"
    "tells      says \"no\"\n"
    "move       600-650 feet open\n"
    "tells      open\n"
    "move       650-700 arms Step, back\n"
    "# the one above comes again\n"
    "like       Arms up\n"
    "move       700-720 head Arms up\n"
    "like       Step, to the side\n"
    "tells      up\n"
    "move       700-721 chest -2nd turn\n"
    "move       700-722 hands open\n"
    "shape      claw  fingers 80 90 thumb 20 40 30 40\n"
    "# the owner: higher\n"
    "change     100-200  Ada  right-arm turn 14.50 left comes 15 goes 029\n"
    "hands-read 7/hands.hands\n"
    "change     \"Arms up\" all chest,head turn 15\n"
    "studio     3/camera.json\n"
    "reading    0-745        0      7/Verse 2, second half   dancers.outlines\n"
    "reading    746-746   11.41667 7/b outlines-sam2.npz\n"
    "better-than-read 5-6\nhold-hands 2060-2200\nhold-hands 0-0\n"
    "owner-asked 100-200 all  arms,left-hand  straight, \"as before\"  and /* so */ on\nmaps       7/ma ps.txt\nowner-asked 5.1-6.2.5 Ada,C-9 right-foot,head x\nowner-asked \"Arms up\" C-9 left-hand up\n"
    "stored-on  5/s.character\nmovement   19_x\nstretches  4/stretches.txt\nstudio-floor 1.262 -0.12 0003.53\nclean-colors 11\nbig-screen 16/a b.png\ncrowd-jumps 2-3\ncrowd-jumps 5-5\n"
    "dancer     Ada\n"
    "mark       1 -0.85\noutline    03\ndance      19_x/Ada.dance\nfile       6/Ada.character\n"
    "takes-off  *Cape_? x\nfurther-outfit 13/Ada.Black.outfit\noutfit     6/Ada.Moonlit.outfit\noutfit-dance 19_x/Ada.Moonlit.dance\nclips 5/a\noutfit-clips 5/b\nshoulders  -3.1\nchest-gives 0.05\n"
    "lost       10-20\nlost 5-9\nfoot       1172-1284 left drags\nfoot 1-2 right stands\nfoot 1-2 left air\nfoot 1-2 left lifted 0.0125\n"
    "reach      2078-2192 left hand right Bea B\nreach 1-9 right cheek\nreach 1-9 left hip\n"
    "elsewhere  1640-1890 right 0.09 back 0.1\nelsewhere 1-2 front 1\nelsewhere 1-2 back 0.1 left 0.3\n"
    "hangs      Her_Skirt ring 15 0.95 0.3 21 0.012\nhangs H* strand 200 0 0 0 0\nhangs L long 12.3 1 200 100 0.2\nhangs T tight 1e-3 .5 0 1 0\nhangs O on-her 20.910002 0.8 0.4 10 0.012\n"
    "hangs-too  *_R_* H* Her_Skirt\nhangs-too *_S L\n"
    "turns-with A_01 B_01\n"
    "kept-off   H* Bip*?L?Hand  0.000 -0.000 -0.000  -0.075 -0.007 1  0.036 0.040\n"
    "goes-together H* 8\nturns-at-most *_C_0? 45\nturns-at-most * 180\n"
    "sways      Idle 0 0-330 by 0.75 comes 0 goes 60\nsways Idle 80 570-570 by 1 comes 600 goes 0\n"
    "lies-on    *_Chest*  *Spine*\nlies-on-back-of Skn_?_Cape_C_*\n"
    "\n"
    "dancer     Bea B\n"
    "mark       -0 0\nfile       6/Bea.character\ndance      19_x/Bea.dance\nhangs L long 1 1 1 1 0.1\nturns-with A_01 C\n"
    "dancer     C-9\n"
    "mark       100 -100\nfile c\ndance d\n"
    "# the end\n";

static void put_with(const char *path, const char *from, const char *was, const char *is)    /* the first place where it stands */
{
    static char other[ROOM];
    const char *at = strstr(from, was);
    check(at != NULL, was);
    if (!at) return;
    sprintf_s(other, sizeof other, "%.*s%s%s", (int)(at - from), from, is, at + strlen(was));
    put_file(path, other);
}

static void begin(void)
{
    system("if exist build\\tests\\whole_dance rd /s /q build\\tests\\whole_dance");
    CreateDirectoryA("build\\tests\\whole_dance", NULL);
    put_file(TEXT_FILE, DANCE);
    find_compiler();
}

static void written_as_code(void)
{
    static char code[ROOM];
    check(run(TOOL "--whole --into " FOLDER " --dance " TEXT_FILE) == 0 && strstr(said, "2 with lines \"change\""), "the whole text becomes code, and what is no code yet lies beside it");
    check(run(TOOL "--whole --into " FOLDER " --dance " TEXT_FILE) == 1 && strstr(said, "nothing is written over"), "nothing is written over");
    read_file(FOLDER "\\the_dance.c", code);
    strcpy_s(said, sizeof said, code);
    static const char *const HAS[] = {
        "name(\"A \\\"Polka\\\", K\xC3\xB6ln \\\\ 1\");", "section(INTRO, bars(1, 8), ACCEPTED);", "section(HEAD_2, bars(9, 16), WAY_OUT_OPEN);", "section(VERSE_2, bars(17, 17), OKAYISH);", "section(VERSE_2_2, bars(18, 1000), OPEN);",
        "written_move(STEP, frames(600, 623), LED_BY_HIPS, tells(\"says \\\"no\\\"\"), held_until(641));", "written_move(NOT_YET_SAID, frames(600, 650), LED_BY_FEET, tells(\"open\"));", "written_move(STEP_BACK, frames(650, 700), LED_BY_ARMS, goes_like(ARMS_UP));", "written_move(_2ND_TURN,",
        "reading(frames(0, 745), from_second(0), folder(\"7/Verse 2, second half\"), outlines(\"dancers.outlines\"));", "studio_floor(1.262, -0.12, 3.53);", "dancer(BEA_B);\n    mark(BEA_B, -0.0, 0);", "foot(ADA, LEFT_FOOT, frames(1, 2), lifted(0.0125));",
        "reach(ADA, LEFT_HAND, frames(2078, 2192), hand_of(BEA_B, RIGHT_HAND));", "elsewhere(ADA, frames(1640, 1890), moved(RIGHT, 0.09, BACK, 0.1));", "hangs(ADA, settings(\"O\"), ON_HER, back(20.910002), calmed(0.8), air(0.4), down(10), off(0.012));",
        "hangs_too(ADA, bones(\"*_R_*\"), settings(\"H*\"), kept_out_of(settings(\"Her_Skirt\")));", "sways(ADA, clip(\"Idle\"), in_frame(80), frames(570, 570), by(1), ease(600, 0));", "from(0, -0.0, -0.0), to(-0.075, -0.007, 1), thick(0.036, 0.04));", "lies_on_back_of(ADA, bones(\"Skn_?_Cape_C_*\"));",
        "/* A dance that nobody dances: \"polka\", 100 % of / * all * / words\n     *   with a second line, C:\\x\\ */", "maps(\"7/ma ps.txt\");", "big_screen(\"16/a b.png\");", "crowd_jumps(bars(2, 3));", "owner_asked(ALL, ARMS, frames(100, 200), \"straight, \\\"as before\\\"  and /* so */ on\");", "owner_asked(dancers(ADA, C_9), parts(HEAD, RIGHT_FOOT), frames(", "owner_asked(C_9, LEFT_HAND, frames(700, 720), \"up\");",
        "    /* between two sections */\n    section(VERSE_2,", "    /* the end */\n}", "still_as_text(\"still_as_text_1.txt\");\n    hands_read(",
    };
    for (int i = 0; i < _countof(HAS); i++) check(strstr(code, HAS[i]) != NULL, HAS[i]);
    read_file(FOLDER "\\still_as_text_1.txt", said);
    check(strstr(said, "# the owner: higher\nchange     100-200  Ada") != NULL, "a remark goes where the line below it goes");
}

static void the_same(void)
{
    check(run(SAME) == 1 && strstr(said, "was not compiled yet"), "code that nobody compiled is refused");
    check(run(TOOL "--compile " FOLDER) == 0, "it compiles without a warning");
    check(run(SAME) == 0 && strstr(said, "The same dance") && strstr(said, "4 sections, 3 dancers, 6 moves, 2 readings, 12 lines on what was looked up, 18 on what hangs, 2 changes, 1 shapes, 3 places that the owner asked for"), "both say the same, field by field");
    check(run(TOOL "--same-dance " FOLDER "\\the_dance.c --dance " TEXT_FILE) == 0, "a dance may be named by the file in its folder, too");
}

/* That a difference would be seen at all, of each kind of thing: so much stands otherwise in the text. */
static void not_the_same(void)
{
    static const struct { const char *was, *is, *differs; } OTHERS[] = {
        { "K\xC3\xB6ln", "Koln", "name: " }, { "tempo      156.25", "tempo      156.250001", "tempo: " }, { "beats      04", "beats      3", "beats: " }, { "so ng.wav", "song.wav", "files[0]: " }, { "19_x\nstretches", "19_y\nstretches", "movement: " }, { "0003.53", "3.54", "studio_z: " },
        { "17-17    okayish", "17-17    accepted", "sections[2].accepted: " }, { "9-16     way-out-open  Head", "9-16     way-out-open  Hand", "sections[1].name: " }, { "open-again 7-90", "open-again 7-91", "open_again[1].last: " }, { "hold-hands 0-0\n", "", "hold_count: " }, { "better-than-read 5-6", "better-than-read 4-6", "better[0].first: " },
        { "moving-hold 641", "moving-hold 642", "moves[0].held: " }, { "tells      up", "tells      down", "moves[3].tells: " }, { "like       Step, to the side", "like       Step, back", "moves[3].like: " }, { "720 head", "720 feet", "moves[3].lead: " },
        { "11.41667", "11.41668", "readings[1].begins: " }, { "outlines-sam2", "outlines-sam3", "readings[1].outlines: " }, { "80 90 thumb", "80 91 thumb", "shapes[0].words: " }, { "turn 14.50 left", "turn 14.51 left", "changes[0].words: " }, { "goes 029", "goes 28", "changes[0].goes: " },
        { "1 -0.85", "1 -0.86", "dancers[0].mark_z: " }, { "mark       -0 0", "mark       0 0", "dancers[1].mark_x: " }, { "outline    03", "outline    4", "dancers[0].outline: " }, { "Cape_? x", "Cape_? y", "dancers[0].takes_off: " }, { "clips 5/a", "clips 5/c", "dancers[0].clips[0]: " }, { "-3.1", "-3.2", "dancers[0].shoulders: " }, { "chest-gives 0.05", "chest-gives 0.06", "dancers[0].chest_gives: " },
        { "file c\ndance d", "dance d\nfile c", "dancers[2].file: " }, { "lost 5-9", "lost 5-8", "lost[1].frames.last: " }, { "lifted 0.0125", "lifted 0.0126", "feet[3].high: " }, { "left air", "left stands", "feet[2].is: " }, { "right cheek", "left cheek", "reaches[1].side: " }, { "left hand right Bea B", "left hand left Bea B", "reaches[0].other_side: " }, { "right Bea B", "right C-9", "reaches[0].other: " },
        { "back 0.1 left 0.3", "back 0.1 left 0.4", "elsewheres[2].x: " }, { "0.3 21 0.012", "0.3 22 0.012", "hangs[0].down: " }, { "O on-her", "O long", "hangs[4].lies: " }, { "*_R_* H* Her_Skirt", "*_R_* H*", "hangs_too[0].bodies: " }, { "A_01 B_01", "A_01 B_02", "turns_with[0].with: " }, { "0.000 -0.000 -0.000", "0.000 -0.000 0.000", "kept_off[0].from[2]: " },
        { "goes-together H* 8", "goes-together H* 9", "goes_together[0].shares: " }, { "0? 45", "0? 46", "turns_at_most[0].most: " }, { "by 0.75", "by 0.76", "sways[0].by: " }, { "sways Idle 80", "sways Idle 81", "sways[1].begins: " }, { "*_Chest*  *Spine*", "*_Chest* *Spine*", "lies_on[0].bones: " }, { "lies-on-back-of", "lies-on", "lies_on[1].only_behind: " },
        { "1 1 1 1 0.1", "1 1 1 1 0.2", "hangs[5].off: " },
        { "ma ps.txt", "maps.txt", "maps: " }, { "16/a b.png", "16/a c.png", "big_screen: " }, { "crowd-jumps 5-5", "crowd-jumps 5-6", "jumps[1].last: " }, { "crowd-jumps 5-5\n", "", "jump_count: " }, { "asked 100-200", "asked 100-201", "asked[0].frames.last: " }, { "5.1-6.2.5 Ada,C-9", "5.1-6.2.5 Ada", "asked[1].who: " }, { "right-foot,head x", "left-foot,head x", "asked[1].parts: " }, { "and /* so */ on", "and /* so */ off", "asked[0].what: " }, { "owner-asked \"Arms up\" C-9 left-hand up\n", "", "asked_count: " },
    };
    for (int i = 0; i < _countof(OTHERS); i++) {
        put_with(TEXT_FILE, DANCE, OTHERS[i].was, OTHERS[i].is);
        check(run(SAME) == 1 && strstr(said, OTHERS[i].differs), OTHERS[i].differs);
    }
    put_file(TEXT_FILE, DANCE);
}

/* ---- What is wrong ---- */

#define ONE HERE "one"
static char here_master[ROOM];
static void put_call(const char *call)                       /* behind all else that the dance says */
{
    static char code[ROOM];
    strcpy_s(code, sizeof code, here_master);
    char *end = strrchr(code, '}');
    sprintf_s(end, sizeof code - (end - code), "    %s\n}\n", call);
    put_file(ONE "\\the_dance.c", code);
}
static int line_of_call(void)    /* the line of the last } , in the place of which a call is put */
 { int n = 0; for (const char *at = here_master; *at; at++) n += *at == '\n'; return n; }

static void the_compiler_refuses(void)
{
#define F "frames(1, 90)"
    static const char *const RIGHT[] = { "foot(ADA, LEFT_FOOT, " F ", DRAGS);", "hangs(C_9, settings(\"x\"), LONG, off(0), back(1), down(2), air(3), calmed(0.5));", "for (int i = 0; i < 3; i++) lost(ADA, frames(10 * i, 10 * i + 5));",
        "owner_asked(dancers(ADA, BEA_B), parts(LEFT_HAND, RIGHT_FOOT, FEET, CHEST), " F ", \"x\");", "maps(\"x\");" };
    static const char *const WRONG[] = {
        "foot(ADDA, LEFT_FOOT, " F ", DRAGS);", "foott(ADA, LEFT_FOOT, " F ", DRAGS);", "foot(ADA, LEFT_HAND, " F ", DRAGS);", "foot(LEFT_FOOT, ADA, " F ", DRAGS);", "foot(ADA, LEFT, " F ", DRAGS);", "foot(ALL, LEFT_FOOT, " F ", DRAGS);", "foot(ADA, LEFT_FOOT, 90, DRAGS);", "foot(ADA, LEFT_FOOT, bars(1, 90), DRAGS);", "foot(ADA, LEFT_FOOT, " F ", LONG);",
        "foot(ADA, LEFT_FOOT, " F ");", "foot(\"Ada\", LEFT_FOOT, " F ", DRAGS);", "foot(ADA, LEFT_FOOT, frames(1.5, 90), DRAGS);", "reach(ADA, LEFT_HAND, " F ", hand_of(HEAD_2, LEFT_HAND));", "reach(ADA, LEFT_HAND, " F ", hand_of(C_9, LEFT_FOOT));", "reach(ADA, LEFT_HAND, " F ", DRAGS);",
        "elsewhere(ADA, " F ", moved(UP, 0.1));", "elsewhere(ADA, " F ", moved(LEFT, 0.1, BACK));", "elsewhere(ADA, " F ", moved(0.1, LEFT));", "section(INTROO, bars(1, 2), OPEN);", "section(INTRO, frames(1, 2), OPEN);", "section(INTRO, bars(1, 2), DRAGS);", "section(\"Intro\", bars(1, 2), OPEN);", "section(STEP, bars(1, 2), OPEN);",
        "written_move(STEPP, " F ", LED_BY_HIPS);", "written_move(STEP, " F ", HIPS);", "written_move(INTRO, " F ", LED_BY_HIPS);", "written_move(STEP, " F ", LED_BY_HIPS, goes_like(\"Arms up\"));", "written_move(STEP, " F ", LED_BY_HIPS, tells(5));", "written_move(STEP, " F ", LED_BY_HIPS, off(5));",
        "hangs(ADA, bones(\"x\"), LONG, back(1), calmed(1), air(1), down(1), off(0));", "hangs(ADA, \"x\", LONG, back(1), calmed(1), air(1), down(1), off(0));", "hangs(ADA, settings(\"x\"), DRAGS, back(1), calmed(1), air(1), down(1), off(0));", "hangs(ADA, settings(\"x\"), LONG, 1, 1, 1, 1, 0);",
        "hangs_too(ADA, bones(\"x\"), bones(\"H*\"));", "hangs_too(ADA, bones(\"x\"), settings(\"H*\"), kept_out_of(\"H*\"));", "turns_at_most(ADA, settings(\"x\"), 5);", "goes_together(ADA, bones(\"x\"), 5);", "sways(ADA, bones(\"x\"), in_frame(0), " F ", by(1), ease(1, 1));", "sways(ADA, clip(\"x\"), 0, " F ", by(1), ease(1, 1));", "sways(ADA, clip(\"x\"), in_frame(0), " F ", by(1), ease(1.5, 1), back(1));",
        "kept_off(ADA, settings(\"x\"), bones(\"y\"), to(0, 0, 0), from(0, 0, 0), thick(0.1, 0.1));", "kept_off(ADA, settings(\"x\"), bones(\"y\"), from(0, 0), to(0, 0, 0), thick(0.1, 0.1));", "reading(" F ", 5, folder(\"x\"), outlines(\"y\"));", "reading(" F ", from_second(5), outlines(\"y\"), folder(\"x\"));",
        "owner_asked(ADDA, BODY, " F ", \"x\");", "owner_asked(BODY, ADA, " F ", \"x\");", "owner_asked(ALL, LEFT, " F ", \"x\");", "owner_asked(ALL, parts(CHEST, LONG), " F ", \"x\");", "owner_asked(ALL, BODY, bars(1, 2), \"x\");", "owner_asked(ALL, BODY, " F ");", "owner_asked(ALL, BODY, " F ", 5);", "maps(5);",
        "foot(ADA, LEFT_FOOT, frames(90, 1), DRAGS);", "lost(ADA, frames(-1, 5));", "section(INTRO, bars(2, 1), OPEN);", "section(INTRO, bars(0, 1), OPEN);", "owner_asked(ALL, BODY, frames(90, 80), \"x\");", "crowd_jumps(bars(5, 2));", "crowd_jumps(frames(2, 5));", "big_screen(5);",
        "hangs(ADA, settings(\"x\"), LONG, back(1), calmed(1), air(1), down(1), off(0), back(2));", "hangs(ADA, settings(\"x\"), LONG, back(1), calmed(1), air(1), down(1), off(0), 0);", "sways(ADA, clip(\"x\"), in_frame(0), " F ", by(1), ease(1, 1), goes(2));", "hangs_too(ADA, bones(\"x\"), settings(\"H*\"), 0);",
        "written_move(STEP, " F ", LED_BY_HIPS, tells(\"a\"), tells(\"b\"));", "written_move(STEP, " F ", LED_BY_HIPS, 0);",
        "tempo(\"fast\");", "name(5);", "mark(ADA, 1);", "file(ADA, 5);", "wishes(verse_9);", "dancer(HEAD_2);",
    };
    static char code[ROOM], faults[ROOM];
    char where[64], other[64], *end;
    enum { AT_ONCE = 40 };                                   /* the compiler gives up after 100 errors */
    for (int wrong = 0; wrong < 2; wrong++) {                /* each on a line and in a function of its own, so that one says nothing of the next */
        const int count = wrong ? _countof(WRONG) : _countof(RIGHT), first = line_of_call() + 1;
        for (int from = 0; from < count; from += AT_ONCE) {
            const int to = min(from + AT_ONCE, count);
            strcpy_s(code, sizeof code, here_master);
            for (int i = from; i < to; i++) { end = code + strlen(code); sprintf_s(end, sizeof code - (end - code), "void one_%d(void) { %s } void one_%d_ends(void) { }\n", i, wrong ? WRONG[i] : RIGHT[i], i); }
            put_file(ONE "\\the_dance.c", code);
            const int ends = compile(ONE "\\the_dance.c", ONE "\\the_dance.dll");
            if (!wrong) { check(ends == 0, "right calls are taken"); continue; }
            check(ends != 0, "wrong ones are not");
            strcpy_s(faults, sizeof faults, said);
            for (int i = from; i < to; i++) {
                sprintf_s(where, sizeof where, "the_dance.c(%d): error", first + i - from);
                sprintf_s(other, sizeof other, "the_dance.c(%d): warning", first + i - from);    /* which counts as one */
                check(strstr(faults, where) || strstr(faults, other), WRONG[i]);
            }
        }
    }
}

/* What only a program can see is said with the file, the line and the call. */
static void refused_when_read(void)
{
#define LETTERS_64 "0123456789012345678901234567890123456789012345678901234567890123"
    static const struct { const char *call, *says; } WRONG[] = {
        { "foot(ADA, LEFT_FOOT, frames(90, 90), DRAGS);", "foot needs its frames" }, { "foot(ADA, LEFT_FOOT, " F ", lifted(2.5));", "foot needs its frames" }, { "tempo(156);", "stands here a second time" }, { "dancer(ADA);", "one of the dancers already" },
        { "mark(ADA, 1, 1);", "has a mark already" }, { "elsewhere(ADA, " F ", moved(LEFT, 0.1, RIGHT, 0.1));", "elsewhere needs" }, { "elsewhere(ADA, " F ", moved(LEFT, -0.1));", "elsewhere needs" }, { "section(INTRO, bars(1, 2), OPEN);", "no gap" }, { "written_move(ARMS_UP, frames(900, 910), LED_BY_HIPS);", "called so already" },
        { "written_move(NOT_YET_SAID, frames(900, 910), LED_BY_HIPS, held_until(905));", "over before the key pose" }, { "hangs(ADA, settings(\"x\"), LONG, back(1), calmed(1), air(1), down(1));", "each once" }, { "sways(ADA, clip(\"x\"), in_frame(0), " F ", by(1), comes(1));", "each once" }, { "hangs(ADA, settings(\"x\"), LONG, back(1), calmed(2), air(1), down(1), off(0));", "hangs needs" },
        { "hangs_too(ADA, bones(\"x\"), settings(\"nobody\"));", "hangs-too needs" }, { "turns_at_most(ADA, bones(\"a b\"), 5);", "turns-at-most needs" }, { "outline(ADA, 1.5);", "outline" }, { "song(\"\");", "words are missing" }, { "still_as_text(\"nobody.txt\");", "cannot be opened" }, { "chest_gives(C_9, 0.07);", "chest-gives needs" },
        { "takes_off(C_9, \"" LETTERS_64 "\");", "too long" }, { "lies_on(ADA, bones(\"\"));", "words are missing" }, { "maps(\"x\");", "stands here a second time" }, { "owner_asked(ALL, BODY, " F ", \"\");", "words are missing" }, { "int late = 90; owner_asked(ALL, BODY, frames(late, 80), \"x\");", "owner_asked needs the first" },
        { "owner_asked(ALL, BODY, " F ", \"" LETTERS_64 LETTERS_64 "\");", "127 letters" },
    };
    char named[256];
    for (int i = 0; i < _countof(WRONG); i++) {
        put_call(WRONG[i].call);
        check(compile(ONE "\\the_dance.c", ONE "\\the_dance.dll") == 0, WRONG[i].call);
        const char *call = strstr(WRONG[i].call, "; ");      /* behind a number that the code works out, if there is one */
        call = call ? call + 2 : WRONG[i].call;
        sprintf_s(named, sizeof named, "line %d of the_dance.c: %.*s(", line_of_call(), (int)strcspn(call, "("), call);
        check(run(TOOL "--same-dance " ONE " --dance " TEXT_FILE) == 1 && strstr(said, named) && strstr(said, WRONG[i].says), WRONG[i].says);
    }
    put_call("reach(C_9, LEFT_HAND, " F ", hand_of(C_9, RIGHT_HAND));");
    check(compile(ONE "\\the_dance.c", ONE "\\the_dance.dll") == 0 && run(TOOL "--same-dance " ONE " --dance " TEXT_FILE) == 1 && strstr(said, "who is no other dancer"), "what can only be seen at the end is said, too");
    put_call("owner_asked(((one_dancer){ \"Nobody\" }), BODY, " F ", \"x\");");
    check(compile(ONE "\\the_dance.c", ONE "\\the_dance.dll") == 0 && run(TOOL "--same-dance " ONE " --dance " TEXT_FILE) == 1 && strstr(said, " of the_dance.c: owner-asked needs when"), "so is that the owner asked something for somebody who does not dance, with its file");
    Sleep(20);                                               /* a moment later than the library, as somebody's change would be */
    put_call("");
    check(run(TOOL "--same-dance " ONE " --dance " TEXT_FILE) == 1 && strstr(said, "changed after it was compiled"), "code that was changed since is not taken as it was before");
    put_file(ONE "\\the_dance.c", "#include \"names.h\"\nWISHES(one) { }\n");
    check(compile(ONE "\\the_dance.c", ONE "\\the_dance.dll") == 0 && run(TOOL "--same-dance " ONE " --dance " TEXT_FILE) == 1 && strstr(said, "needs THE_WHOLE_DANCE"), "a folder that says no dance is refused");
}

/* ---- Wishes in files of their own ---- */

static void with_wishes(void)
{
    static char lines[ROOM], code[ROOM];
    system("if exist " HERE "waltz rd /s /q " HERE "waltz");
    put_file(HERE "part-1.c", "/* part-1.c: a stretch.\n * In:     the names of the dancers, waltz.h */\n#include \"waltz.h\"\n\nTHE_DANCE\n{\n    turn(ADA, HEAD, frames(300, 400), about(LEFT, 5.50), by(0.5));\n    turn(ADA, HEAD, frames(300, 400), about(UP, 6));\n}\n");
    put_with(HERE "waltz.txt", DANCE, "change     \"Arms up\" all chest,head turn 15\n", "code build/tests/whole_dance/part-1.c\nchange 5-9 all body place left 0.1\ncode build/tests/whole_dance/2_part.c\n");
    put_file(HERE "2_part.c", "#include \"waltz.h\"\nTHE_DANCE\n{\n    place(ALL, BODY, frames(20, 30), to(LEFT, 0.25));\n}\n");
    put_file(HERE "waltz.h", "#pragma once\n#include \"dance_words.h\"\nstatic const struct dancer ADA = { \"Ada\" };\nSHAPE(OPEN, \"open\", four_fingers(6, 10), thumb(40, 20, 8, 8));\n");
    CreateDirectoryA("build\\dances", NULL);
    static const char *const LIBRARIES[] = { "part-1", "2_part" };
    char source[MAX_PATH], library[MAX_PATH];
    for (int i = 0; i < _countof(LIBRARIES); i++) {
        sprintf_s(source, sizeof source, HERE "%s.c", LIBRARIES[i]);
        sprintf_s(library, sizeof library, "build\\dances\\%s.dll", LIBRARIES[i]);
        check(compile(source, library) == 0, "a stretch of a text compiles by itself, as before");
    }
    check(run(TOOL "--whole --into " HERE "waltz --dance " HERE "waltz.txt") == 0 && strstr(said, "2 files with wishes came along; 2 with lines"), "the files with wishes come into the folder");
    read_file(HERE "waltz\\the_dance.c", code);
    check(strstr(code, "still_as_text(\"still_as_text_1.txt\");\n    hands_read(\"7/hands.hands\");\n    wishes(part_1);\n    still_as_text(\"still_as_text_2.txt\");\n    wishes(part);\n") != NULL, "each in its place");
    read_file(HERE "waltz\\part-1.c", lines);
    check(strstr(lines, "WISHES(part_1)\n{") && strstr(lines, "#include \"names.h\"") && !strstr(lines, "waltz.h"), "and each is one stretch among others there");
    read_file(HERE "waltz\\names.h", lines);
    check(strstr(lines, "SHAPE(OPEN, ") && strstr(lines, "dancer ADA = ") && !strstr(lines, "one_dancer ADA = ") && strstr(lines, "one_dancer BEA_B = "), "the names that they went by come along, and each is there once");
    check(run(TOOL "--compile " HERE "waltz") == 0, "all of them become one library");
    read_file(HERE "waltz\\part-1.c", lines);
    check(run(TOOL "--same-dance " HERE "waltz --dance " HERE "waltz.txt") == 0 && strstr(said, "5 changes"), "both ask for the same, in the same order");
    check(run(TOOL "--same " HERE "waltz --dance " HERE "waltz.txt") == 0 && strstr(said, "The same 5 changes"), "also by the other way of looking");
    Sleep(20);
    put_with(HERE "waltz\\part-1.c", lines, "about(UP, 6)", "about(UP, 7)");
    check(run(TOOL "--compile " HERE "waltz") == 0 && run(TOOL "--same-dance " HERE "waltz --dance " HERE "waltz.txt") == 1 && strstr(said, "changes[2].words: \" 7 up\" and") == NULL && strstr(said, "changes[2].words: "), "a number that is another one is seen");
    for (int i = 0; i < _countof(LIBRARIES); i++) { sprintf_s(library, sizeof library, "build\\dances\\%s.dll", LIBRARIES[i]); DeleteFileA(library); }
}

/* ---- The record beside a made dance ---- */

static void the_record(void)
{
#define RECORD HERE "polka.made"
    static char text[ROOM];
    static const char LINES[] = "made 10-20 000000ff 18_x | 0123abcd 16 y\nchanged 10-15 1c3cfcbc 8/T27a, before the changes\nchanged-by 10-15 Ada head turn 5\nchest-done 5-9\nchest-done 11-12\n";
    char record[2048];
    /* The same as a text says it: its dances lie elsewhere, by the names that every step gives them. */
    put_with(HERE "a.txt", DANCE, "19_x/Ada.dance", "../r 1/Ada.dance");
    read_file(HERE "a.txt", text); put_with(HERE "a.txt", text, "19_x/Ada.Moonlit.dance", "../r 1/Ada.Moonlit.dance");
    read_file(HERE "a.txt", text); put_with(HERE "a.txt", text, "19_x/Bea.dance", "../r 1/Bea B.dance");
    read_file(HERE "a.txt", text); put_with(HERE "a.txt", text, "dance d\n", "dance ../r 1/C-9.dance\n");
    read_file(HERE "a.txt", text); put_with(HERE "a.txt", text, "movement   19_x", "movement   ../r 1");
    read_file(HERE "a.txt", text);
    char *dancer = strstr(text, "dancer     Ada");
    static char with[ROOM];
    sprintf_s(with, sizeof with, "%.*s%s%s", (int)(dancer - text), text, LINES, dancer);
    put_file(HERE "a.txt", with);
    sprintf_s(record, sizeof record, "# a record\ncode polka\nlies-in ../r 1\nmovement ../r 1\n%s", LINES);
    put_file(RECORD, record);
    check(run(TOOL "--same-dance " RECORD " --dance " HERE "a.txt") == 0, "a record says where its dances lie and what was done to them, and all else its code");
    check(run(TOOL "--same-dance build/tests/whole_dance/polka.made --dance " HERE "a.txt") == 0, "however its path is written");
    put_file(RECORD, "code polka\n");
    check(run(TOOL "--same-dance " RECORD " --dance " TEXT_FILE) == 0, "one that says nothing more is the dance as its code has it");
    static const struct { const char *lines, *says; } WRONG[] = {
        { "movement x\n", "no line \"code\"" }, { "code ../polka\n", "the name of a folder beside it" }, { "code nobody\n", "no code of a dance" }, { "code polka\ntempo 5\n", "line 2: this is no word of a record" }, { "code polka\nchest-done 9-5\n", "line 2: chest-done" }, { "code polka\nlies-in\n", "line 2: lies-in needs" },
    };
    for (int i = 0; i < _countof(WRONG); i++) { put_file(RECORD, WRONG[i].lines); check(run(TOOL "--same-dance " RECORD " --dance " TEXT_FILE) == 1 && strstr(said, WRONG[i].says), WRONG[i].says); }
    put_file(HERE "with.txt", with);
    check(run(TOOL "--whole --into " HERE "with --dance " HERE "with.txt") == 1 && strstr(said, "what the programs write themselves"), "what the programs wrote becomes no code");
}

/* Without --dance a program takes the one that lies in dances\ beside it. */
static void found_by_itself(void)
{
#define HOME HERE "home"
    system("mkdir " HOME "\\build\\tools " HOME "\\build\\dances " HOME "\\dances\\faces-only " HOME "\\dances\\polka & copy /y build\\tools\\into_code.exe " HOME "\\build\\tools >" HERE "said.txt & copy /y " FOLDER "\\*.* " HOME "\\dances\\polka >" HERE "said.txt & echo x>" HOME "\\dances\\faces-only\\faces.c");
    check(run(HOME "\\build\\tools\\into_code.exe --same-dance " TEXT_FILE) == 1 && strstr(said, "was not compiled yet"), "a folder in dances goes by the library that build.cmd makes, and not by one that lies in it");
    system("copy /y " FOLDER "\\the_dance.dll " HOME "\\build\\dances\\polka.dll >" HERE "said.txt");
    check(run(HOME "\\build\\tools\\into_code.exe --same-dance " TEXT_FILE) == 0, "a folder with the_dance.c is found, and one without it is no dance");
    put_file(HOME "\\dances\\other.txt", DANCE);
    check(run(HOME "\\build\\tools\\into_code.exe --same-dance " TEXT_FILE) == 1 && strstr(said, "There are 2 dances in "), "of a folder and a text none is chosen");
}

int main(void)
{
    begin();
    written_as_code();
    the_same();
    not_the_same();
    with_wishes();
    the_record();
    found_by_itself();
    CreateDirectoryA(ONE, NULL);
    system("copy /y " FOLDER "\\*.* " ONE " >" HERE "said.txt");
    read_file(ONE "\\the_dance.c", here_master);
    the_compiler_refuses();
    refused_when_read();
    printf("%d right, %d wrong\n", passed, failed);
    return failed > 0;
}
