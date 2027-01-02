/* test_dance_code.c: wishes for a dance that stand in code: into_code.exe writes them from the lines of a text, and every program that reads the text gets the same from both; what is wrong the compiler refuses.
 * In:     build/tools/into_code.exe; build/obj/code.txt, in which build.cmd says how such code is compiled; made-up lines
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HERE "build\\tests\\dance_code\\"
#define CODE "made_up_lines"                                 /* its library lies beside the real ones, as every program looks for it there */
enum { ROOM = 1 << 18 };

static int passed, failed;
static char said[ROOM], compiler[MAX_PATH], compiles[1024], links[1024];

static void check(int right, const char *what)
{
    if (right) { passed++; return; }
    failed++;
    printf("FAILED: %s\n  %.900s\n", what, said);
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
    static char whole[8192];
    sprintf_s(whole, sizeof whole, "\"%s >" HERE "said.txt 2>&1\"", command);
    const int code = system(whole);
    read_file(HERE "said.txt", said);
    return code;
}

/* ---- Made-up dances ---- */

static const char BEGINS[] = "name Made up\nsong a.wav\nvideo a.mp4\ntempo 156\nbeats 4\nfirst-bar 0.1095\nbegins 0\nsection 1-60 open One\nmove 600-623 hips Step to the side\nmove 640-700 arms Up, and on 2\nmove 700-750 arms Down again\nmoving-hold 760\n";
static const char SHAPES[] = "shape fist fingers 80 95 thumb 15 40 40 65\nshape 2nd-one index -4 0 0.5 little 020 7.50 spread 3 thumb 1 2 3 4\n";
#define SHAPE_LINES 2
static const char ENDS[] = "dancer Ada\nmark 0 0\nfile a.character\ndance a.dance\ndancer Bea\nmark 1 0\nfile b.character\ndance b.dance\ndancer C-9\nmark 2 0\nfile c.character\ndance c.dance\n";

/* What a text may say of each kind, in all its forms, and some lines that only stand between them; each is wrong in no way that is seen before it is carried out. */
static const char LINES[] =
    "# What the owner said: \"higher\", in 100 % of /* all */ cases; C:\\x\n"
    "change 100-200 Ada right-arm turn 14 left comes 15 goes 29\n"
    "\n"
    "  # done: change 100-200 Ada body turn 1\n"
    "# done: change\t\"Step to the side\" Ada,Bea\tleft-hand fingers 2nd-one comes 010 goes 7\n"
    "# done: change 200-100 Ada body turn 1\n"             /* over before it begins: today's programs refuse it */
    "# done: change 100-200 Nobody body turn 1\n"
    "# done: change 100-200 Ada body fly 5\n"
    "# done: a remark that only begins so\n"
    "change\t100-200   Ada,C-9\thead   turn   -7.50 own-front by 0\n"
    "change 100-200 all chest,head turn 15\n"
    "change 33.1-34.2.5 Bea body turn 0.1 up goes 7\n"
    "change 33.4.9-35.1 Bea body turn 20 about 34.3.7 by 1.3\n"
    "change 600-57.3 all body turn 20 about 640\n"
    "change \"Step to the side\" all body turn 15 about key\n"
    "change \"Step to the side\" all body turn 15 own-up about before by 0.333333333333333333\n"
    "change 100-200 Bea body turn audience by 0.5\n"
    "change 100-200 Bea chest turn tilts 3_x/tables/tilts-Bea.txt comes 010 goes 012\n"
    "change 100-200 all hands turn 20 back\n"
    "change 100-200 all left-hand,right-hand turn -20 palm\n"
    "change 100-200 all left-hand turn 5 thumb comes 3\n"
    "change 100-200 all left-hand turn 5 little\n"
    "change 100-200 all left-hand turn 5 in\n"
    "change 100-200 all left-hand turn .5 out\n"
    "change 100-200 all legs place left 0.1\n"
    "change 100-200 all arms place left 0.1 down -0.05 comes 12 by 2 goes 30\n"
    "change 100-200 all hips place along 0.3 beside -1e-3 up 0.07 own-back 0.02 own-left 0.0123456789012345678\n"
    "change 100-200 Ada,Bea,C-9 left-arm,right-leg place right 0.10 comes 9 front 0.20\n"    /* an option amid the kind's own words */
    "change \"Up, and on 2\" all body later 6\n"
    "change 100-200 all chest,arms later 6 at 57.2.5\n"
    "change 100-200 Bea left-leg,left-foot,right-arm,right-hand later 4 at 120-130 by 0.5\n"
    "change 100-200 all arms earlier 012 at 33.1-33.2.5\n"
    "change \"Down again\" all body moving-hold -3\n"
    "change 100-200 all body time 120-130 to 118-134\n"
    "change 100-200 all body time 29.3-29.4 to 29.3.2-29.4 comes 9\n"
    "change 100-200 all body time 620 to 626\n"
    "change 100-200 all hands bend back 65\n"
    "change 100-200 Ada left-hand bend palm 20 thumb -10 in 30 by 0.8\n"
    "change 100-200 Ada right-hand bend out 5 little 6\n"
    "change 100-200 Ada right-hand palm up fingers own-back\n"
    "change 100-200 Ada hands palm own-front+own-front+up fingers left+left+left+down+own-left comes 3\n"
    "change \"Step to the side\" all chest,head size 1.3 about before\n"
    "change 100-200 Ada left-arm size 0 about 120 goes 4\n"
    "change 100-200 all body steps 1.1\n"
    "change 100-200 all hips,legs steps 0.9 about 33.1\n"
    "change 100-200 all arms arc 1.3\n"
    "change 100-200 all arms curve 0.2\n"
    "change 100-200 all left-arm curve 0.17 own-front up\n"
    "change 100-200 all arms round-elbows 0.09\n"
    "change 100-200 Ada left-leg round-knees 0.1 by 0.5\n"
    "change 100-200 all arms tame 0.4 0.05\n"
    "change 100-200 Ada right-arm tsume 1.45 by 0.5\n"
    "change 100-200 Ada body mirror\n"
    "change 100-200 Ada legs,chest mirror about 150 by 1\n"
    "change 100-200 all hands hand Dancing01_Loop 405 left comes 8\n"
    "change 100-200 all arms hand MC_Idle 0\n"
    "change 100-200 all right-hand hand MC_Idle 7 right\n"
    "change 100-200 all hands fingers fist by 0.7\n"
    "change 100-200 all left-hand fingers 2nd-one\n"
    "change 100-200 all left-hand fingers fingers 2 010 index 80 95 0 spread -3 thumb 15 40 40 65\n"
    "change 100-200 all arms fingers middle 1 2 ring 3.5 4 little 5 6 thumb 1 2 3 4\n"
    "change 100-200 all hands read-fingers by 0.8\n"
    "change 100-200 Ada arms meet index thumb\n"
    "change 100-200 Ada left-arm,right-arm,head meet wrist knuckles own-right 0.01 up 0.02 goes 3\n"
    "change 100-200 Ada arms meet palm back\n"
    "change 100-200 Ada arms meet middle little\n"
    "change 100-200 Ada arms meet ring ring\n"
    "change 100-200 Ada body life MC_Idle_Loop\n"
    "change 100-200 Ada body life MC_Idle_Loop 80 goes 9\n"
    "change 100-200 Ada arms life MC_Idle_Loop elbows 3\n"
    "change 100-200 Ada arms,hips life MC_Idle_Loop 80 elbows 2.5\n"
    "change 100-200 Ada hips bounce 1.6\n"
    "change 100-200 Ada hips,legs bounce 2 hop 0.9 comes 14\n"
    "change 100-200 all legs soft-knees 4.5\n"
    "change 100-200 all legs sure-feet 0.015\n"
    "change 100-200 all chest,head,arms counter tilt 0.3 turn 1.6 lean -3\n"
    "change 100-200 all hips,chest,head,arms counter hips 1.4 tilt -0.5\n"
    "change 100-200 all arms wave 7 5\n"
    "change 100-200 all hips,legs hops 0.09 60 138\n"
    "change 100-200 all hands drag 10\n"
    "change 100-200 all hands soft-hands 11\n"
    "change 100-200 all arms soft-elbows 16\n"
    "change 100-200 all hips,chest,head,arms steady 0.01 2\n"
    "change 100-200 all hips steady 0.05 0 level by 1\n"
    "change 100-200 Ada body stand MC_Idle_Loop at 10-280\n"
    "change 100-200 Ada head stand MC_Idle_Loop at \"Step to the side\" sideways goes 30\n"
    "change 100-200 Ada hips,chest stand MC_Idle_Loop at 640\n"
    "change 100-200 Ada right-leg step 120-141 up 0.03 left 0.02\n"
    "change 100-200 Ada left-leg step 33.1-33.2.5 beside 0.03\n"
    "change 100-200 Ada left-leg planted 162 comes 4\n"
    "change 100-200 Ada left-foot roll inner 35 out 50 heel 10\n"
    "change 100-200 Ada right-foot,left-foot roll outer 3 in 5 toes 7\n"
    "change 100-200 Ada right-foot roll heel 7 goes 2\n"
    "change 100-200 Ada right-arm held\n"
    "change 100-200 Ada chest held\n"
    "change 100-200 all head look audience\n"
    "change 100-200 Ada chest,head look C-9 left 20 up 5 comes 12\n"
    "change 100-200 Ada head look left-hand right 2 down 3\n"
    "change 100-200 Ada head look right-hand\n"
    "change 100-200 Ada head look down\n"
    "change 100-200 Ada head look read by 0.4\n"
    "change 100-200 all body take 260-360\n"
    "change 100-200 Ada body take \"Down again\" from Bea comes 40\n"
    "change 100-200 Ada body take from C-9\n"
    "change 100-200 Ada left-arm poke -0.0158 0.0658 0.0354 index -0.33 -0.43 -0.84 thumb -0.97 -0.23 0.12 elbow -0.90 -0.42 0.130 comes 7\n"
    "change 100-200 Ada left-arm through 18_x/tables/arms-Ada-left.txt goes 4\n"
    "change 100-200 Ada body footwork 18_x/tables/footwork-Ada.txt\n";
#define IN_ALL "99"                                           /* lines "change" above */

static void put_text(const char *path, const char *lines)
{
    static char text[ROOM];
    sprintf_s(text, sizeof text, "%s%s%s%s", BEGINS, strstr(lines, "code ") ? "" : SHAPES, lines, ENDS);    /* what stands in code has its shapes there */
    put_file(path, text);
}

/* How build.cmd compiles a stretch of a dance; object and library get this name. */
static int compile(const char *source, const char *library)
{
    char command[4096];
    sprintf_s(command, sizeof command, "\"%s\" %s /Fo\"" HERE "o.obj\" /Fe\"%s\" \"%s\" %s", compiler, compiles, library, source, links);
    return run(command);
}

/* The line that names the code as the made-up one lies, and not in dances/. */
static void name_it_here(const char *path)
{
    static char text[ROOM], other[ROOM];
    read_file(path, text);
    char *at = strstr(text, "dances/" CODE);
    check(at != NULL, "the text names the file with the code");
    if (!at) return;
    *at = 0;
    sprintf_s(other, sizeof other, "%sbuild/tests/dance_code/%s", text, at + strlen("dances/"));
    put_file(path, other);
}

#define THE_TEXT HERE "dance.txt"
#define THE_TEXT_IN_CODE HERE "in_code.txt"
#define SOURCE HERE CODE ".c"
#define LIBRARY "build\\dances\\" CODE ".dll"
#define SAME "build\\tools\\into_code.exe --dance " THE_TEXT " --same " THE_TEXT_IN_CODE

static void begin(void)
{
    CreateDirectoryA("build\\tests\\dance_code", NULL);
    CreateDirectoryA("build\\dances", NULL);
    static const char *const OLD[] = { THE_TEXT_IN_CODE, SOURCE, LIBRARY, HERE "dance.h" };
    for (int i = 0; i < _countof(OLD); i++) DeleteFileA(OLD[i]);
    FILE *file = fopen("build\\obj\\code.txt", "r");
    char *const TO[] = { compiler, compiles, links };
    static const int LONG[] = { sizeof compiler, sizeof compiles, sizeof links };
    for (int i = 0; file && i < _countof(TO); i++) if (fgets(TO[i], LONG[i], file)) TO[i][strcspn(TO[i], "\r\n")] = 0;
    if (file) fclose(file);
    check(compiler[0] && compiles[0] && links[0], "build.cmd says how code is compiled");
}

static void written_as_code(void)
{
    static char code[ROOM], names[ROOM], command[1024];
    int last_line = SHAPE_LINES;
    put_text(THE_TEXT, LINES);
    int first_line = 1;
    for (const char *at = BEGINS; *at; at++) first_line += *at == '\n';
    for (const char *at = LINES; *at; at++) last_line += *at == '\n';
    last_line += first_line - 1;                             /* the shapes stand right before the lines, and are taken along */
    check(run("build\\tools\\into_code.exe --names --dance " THE_TEXT " --into " HERE "dance.h") == 0, "the names are written");
    sprintf_s(command, sizeof command, "build\\tools\\into_code.exe --dance " THE_TEXT " --lines %d-%d --into " SOURCE " --text " THE_TEXT_IN_CODE, first_line, last_line);
    check(run(command) == 0 && strstr(said, IN_ALL " lines are calls now, and 2 shapes of hands are named\r\n"), "every line becomes a call");
    check(strstr(said, "2 wishes that are in the dance already stand in done( )\r\n") != NULL, "and so does what is done already, but for what nobody could carry out");
    check(run(command) == 1 && strstr(said, "nothing is written over"), "a file with code is never written over");
    read_file(HERE "dance.h", names);
    strcpy_s(said, sizeof said, names);
    static const char *const NAMES[] = {
        "static const struct dancer C_9 = { \"C-9\" };", "MOVE(STEP_TO_THE_SIDE, \"Step to the side\");", "MOVE(UP_AND_ON_2, \"Up, and on 2\");",
        "SHAPE(FIST, \"fist\", four_fingers(80, 95), thumb(15, 40, 40, 65));", "SHAPE(_2ND_ONE, \"2nd-one\", index_finger(-4, 0, 0.5), little_finger(20, 7.5), spread(3), thumb(1, 2, 3, 4));",
    };
    for (int i = 0; i < _countof(NAMES); i++) check(strstr(names, NAMES[i]) != NULL, NAMES[i]);
    read_file(SOURCE, code);
    strcpy_s(said, sizeof said, code);
    static const char *const HAS[] = {
        "turn(ADA, RIGHT_ARM, frames(100, 200), about(LEFT, 14), ease(15, 29));", "turn(dancers(ADA, C_9), HEAD, frames(100, 200), about(OWN_FRONT, -7.5), by(0));", "between(beat(33, 1), beat(34, 2.5))", "between(frame(600), beat(57, 3))",
        "path_round(beat(34, 3.7))", "turn(ALL, BODY, STEP_TO_THE_SIDE,", "path_round(KEY_POSE)", "TO_AUDIENCE, by(0.5)", "ease(10, 12)", "to(LEFT, 0.1, DOWN, -0.05), by(2), ease(12, 30)", "parts(LEFT_ARM, RIGHT_LEG)", "turn(ALL, HANDS, frames(100, 200), about(PALM, -20))",
        "to(RIGHT, 0.1, FRONT, 0.2), comes(9));", "later(ALL, BODY, UP_AND_ON_2, 6);", "later(ALL, parts(CHEST, ARMS), frames(100, 200), 6, at(beat(57, 2.5)));", "later(BEA, parts(RIGHT_ARM, LEFT_LEG), frames(100, 200), 4, at(frames(120, 130)), by(0.5));",
        "earlier(ALL, ARMS, frames(100, 200), 12, at(between(beat(33, 1), beat(33, 2.5))));", "moving_hold(ALL, BODY, DOWN_AGAIN, -3);", "seen_in(frames(120, 130)), comes_in(frames(118, 134)));", "wrist(PALM, 20, THUMB, -10, IN, 30), by(0.8)", "looks(OWN_FRONT, OWN_FRONT, UP), point(LEFT, LEFT, LEFT, DOWN, OWN_LEFT), comes(3)",
        "size(ALL, parts(CHEST, HEAD), STEP_TO_THE_SIDE, 1.3, stays(POSE_BEFORE));", "0.9, stays(beat(33, 1)));", "0.17, toward(OWN_FRONT, UP));", "mirror(ADA, BODY, frames(100, 200));", "clip_at(\"Dancing01_Loop\", 405), as_its(LEFT_HAND), comes(8)", "fingers(ALL, HANDS, frames(100, 200), FIST, by(0.7));",
        "fingers(ALL, LEFT_HAND, frames(100, 200), _2ND_ONE);", "bent(four_fingers(2, 10), index_finger(80, 95, 0), spread(-3), thumb(15, 40, 40, 65))", "left_at(WRIST), right_at(KNUCKLES), apart(OWN_RIGHT, 0.01, UP, 0.02), goes(3)", "clip(\"MC_Idle_Loop\"), elbows(3)", "clip_at(\"MC_Idle_Loop\", 80), elbows(2.5)",
        "2, hop(0.9), comes(14)", "sway(TILT, 0.3, CHEST_TURNS, 1.6, LEAN, -3)", "within(0.05, 0), level(), by(1)", "standing_in(STEP_TO_THE_SIDE), sideways(), goes(30)", "frames(120, 141), halfway(UP, 0.03, LEFT, 0.02)", "planted(ADA, LEFT_LEG, frames(100, 200), frame(162), comes(4));", "over(INNER, 35, TOES_OUT, 50, HEEL_UP, 10)",
        "roll(ADA, FEET,", "look(ADA, parts(CHEST, HEAD), frames(100, 200), C_9, face_beside(LEFT, 20, UP, 5), comes(12));", "done_in(DOWN_AGAIN), done_by(BEA), comes(40)", "take(ADA, BODY, frames(100, 200), done_by(C_9));", "elbow_hangs(-0.9, -0.42, 0.13), comes(7)", "table(\"18_x/tables/footwork-Ada.txt\")",
        "place(ALL, LEGS, frames(100, 200), to(LEFT, 0.1));", "time(ALL, BODY, frames(100, 200), seen_in(frame(620)), comes_in(frame(626)));", "bend(ALL, HANDS, frames(100, 200), wrist(BACK, 65));", "palm(ADA, RIGHT_HAND, frames(100, 200), looks(UP), point(OWN_BACK));",
        "steps(ALL, BODY, frames(100, 200), 1.1);", "arc(ALL, ARMS, frames(100, 200), 1.3);", "curve(ALL, ARMS, frames(100, 200), 0.2);", "hand(ALL, ARMS, frames(100, 200), clip_at(\"MC_Idle\", 0));", "read_fingers(ALL, HANDS, frames(100, 200), by(0.8));",
        "meet(ADA, ARMS, frames(100, 200), left_at(IN_PALM), right_at(ON_BACK));", "life(ADA, BODY, frames(100, 200), clip(\"MC_Idle_Loop\"));", "bounce(ADA, HIPS, frames(100, 200), 1.6);", "soft_knees(ALL, LEGS, frames(100, 200), 4.5);", "sure_feet(ALL, LEGS, frames(100, 200), 0.015);", "counter(ALL, parts(HIPS, CHEST, HEAD, ARMS), frames(100, 200), sway(HIPS_TILT, 1.4, TILT, -0.5));", "wave(ALL, ARMS, frames(100, 200), 7, 5);", "hops(ALL, parts(HIPS, LEGS), frames(100, 200), 0.09, 60, 138);",
        "round_elbows(ALL, ARMS, frames(100, 200), 0.09);", "round_knees(ADA, LEFT_LEG, frames(100, 200), 0.1, by(0.5));", "tame(ALL, ARMS, frames(100, 200), 0.4, 0.05);", "tsume(ADA, RIGHT_ARM, frames(100, 200), 1.45, by(0.5));",
        "drag(ALL, HANDS, frames(100, 200), 10);", "soft_hands(ALL, HANDS, frames(100, 200), 11);", "soft_elbows(ALL, ARMS, frames(100, 200), 16);", "steady(ALL, parts(HIPS, CHEST, HEAD, ARMS), frames(100, 200), within(0.01, 2));", "stand(ADA, BODY, frames(100, 200), clip(\"MC_Idle_Loop\"), standing_in(frames(10, 280)));", "step(ADA, LEFT_LEG, frames(100, 200), between(beat(33, 1), beat(33, 2.5)), halfway(BESIDE, 0.03));",
        "held(ADA, RIGHT_ARM, frames(100, 200));", "held(ADA, CHEST, frames(100, 200));", "look(ADA, HEAD, frames(100, 200), AS_BEFORE, by(0.4));", "poke(ADA, LEFT_ARM, frames(100, 200), spot(-0.0158, 0.0658, 0.0354), index_points(-0.33, -0.43, -0.84),", "through(ADA, LEFT_ARM, frames(100, 200), table(\"18_x/tables/arms-Ada-left.txt\"), goes(4));", "footwork(ADA, BODY, frames(100, 200), table(",
        "/* What the owner said: \"higher\", in 100 % of / * all * / cases; C:\\x */\n    turn(ADA,", "\n\n    done(turn(ADA, BODY, frames(100, 200), about(UP, 1)));\n    done(fingers(dancers(ADA, BEA), LEFT_HAND, STEP_TO_THE_SIDE, _2ND_ONE, ease(10, 7)));\n",
        "/* done: change 200-100 Ada body turn 1 */", "/* done: change 100-200 Nobody body turn 1 */", "/* done: change 100-200 Ada body fly 5 */", "/* done: a remark that only begins so */", "/* Here stood the shapes FIST, _2ND_ONE: they are in dance.h. */",
    };
    for (int i = 0; i < _countof(HAS); i++) check(strstr(code, HAS[i]) != NULL, HAS[i]);
}

static void the_same(void)
{
    name_it_here(THE_TEXT_IN_CODE);
    check(run(SAME) == 1 && strstr(said, "was not compiled yet"), "code that nobody compiled is refused");
    check(run("build\\tools\\into_code.exe --compile " SOURCE) == 0 && strstr(said, CODE ".dll"), "it compiles");
    check(run(SAME) == 0 && strstr(said, "The same " IN_ALL " changes") && strstr(said, IN_ALL " of them stand in code"), "both texts ask for the same, change by change");
}

/* That a difference would be seen at all: each of these lines stands in the text instead of the one in code. */
static void not_the_same(void)
{
#define TOLD "what the kind is told"
    static const struct { const char *was, *is, *differs; } OTHERS[] = {
        { "turn 14 left", "turn 14 right", TOLD }, { "turn 14 left", "turn 14.000001 left", TOLD }, { "comes 15 goes 29", "comes 16 goes 29", "comes" }, { "33.4.9-35.1", "33.4.8-35.1", "when" },
        { "about 34.3.7", "about 34.3.6", "about" }, { "Ada,C-9", "Ada", "who" }, { "chest,head turn", "chest turn", "the part" }, { "by 0.5", "by 0.51", "by" }, { "legs place", "legs turn", "the kind" }, { "own-back 0.02", "own-back 0.2", TOLD },
        { "later 6 at 57.2.5", "later 6 at 57.2.6", TOLD }, { "120-130 to 118-134", "120-130 to 118-135", TOLD }, { "little 6", "little 7", TOLD }, { "own-front+own-front+up", "own-front+up", TOLD }, { "fingers fist", "fingers 2nd-one", TOLD }, { "sideways", "", TOLD }, { "from Bea", "from C-9", TOLD },
        { "read by 0.4", "read by 0.41", "by" }, { "elbow -0.90", "elbow -0.91", TOLD }, { "\"Down again\" all", "\"Step to the side\" all", "when" },
    };
    static char other[ROOM], text[128];
    for (int i = 0; i < _countof(OTHERS); i++) {
        const char *at = strstr(LINES, OTHERS[i].was);
        if (!at) { check(0, OTHERS[i].was); continue; }
        sprintf_s(other, sizeof other, "%.*s%s%s", (int)(at - LINES), LINES, OTHERS[i].is, at + strlen(OTHERS[i].was));
        put_text(THE_TEXT, other);
        sprintf_s(text, sizeof text, "differ in %s:", OTHERS[i].differs);
        check(run(SAME) == 1 && strstr(said, text), OTHERS[i].is);
    }
    static char shapes[ROOM];                                /* a shape that is called the same and lies otherwise */
    put_text(THE_TEXT, LINES);
    read_file(THE_TEXT, shapes);
    memcpy(strstr(shapes, "fingers 80 95"), "fingers 80 96", 13);
    put_file(THE_TEXT, shapes);
    check(run(SAME) == 1 && strstr(said, "differ in " TOLD) && strstr(said, "fingers fist"), "another shape of the same name");
}

/* A line that no program would carry out has no call, and nothing is written. */
static void no_call_for(void)
{
    static const char *const WRONG[] = {
        "turn left", "turn 5 sideways", "place left", "place up 0.1 0.2", "later 6 on 5", "later 1.5", "later 6 at \"Down again\"", "time 5-6", "bend up 5", "palm up", "palm up fingers in", "size 1.3", "arc 1 about 120", "curve 0.2 along", "round-elbows", "round-knees much", "tame 0.4", "tame 0.4 0.05 1", "tsume", "tsume fast", "mirror 5", "hand X", "hand X 5 both", "fingers index 5", "fingers spread 1 2", "read-fingers 5",
        "meet index", "life", "bounce 2 jump 1", "soft-knees", "sure-feet", "counter bow 5", "wave 7", "hops 0.09 60", "drag much", "soft-hands much", "soft-elbows much", "steady 0.01", "stand X", "step 120-130", "step 120 up 0.1", "planted 120-130", "roll inner", "held 5", "look audience front 5", "take 120-130 by", "poke 1 2 3", "through", "footwork a b", "fly 5",
    };
    char lines[256];
    for (int i = 0; i < _countof(WRONG); i++) {
        sprintf_s(lines, sizeof lines, "change 100-200 Ada body %s\n", WRONG[i]);
        put_text(THE_TEXT, lines);
        DeleteFileA(HERE "none.c");
        check(run("build\\tools\\into_code.exe --dance " THE_TEXT " --lines 1-30 --into " HERE "none.c") == 1 && (strstr(said, "no call for it") || strstr(said, "by needs")) && GetFileAttributesA(HERE "none.c") == INVALID_FILE_ATTRIBUTES, WRONG[i]);
    }
}

/* One call in a file of its own. */
static void put_call(const char *path, const char *header, const char *call)
{
    static char code[4096];
    sprintf_s(code, sizeof code, "#include \"%s\"\n#define F frames(1, 90)\nTHE_DANCE\n{\n    %s\n}\n", header, call);
    put_file(path, code);
}

/* Each in a file of its own, as one that is wrong may have the compiler stumble over the next; the compiler takes all files at once. F: frames(1, 90). */
static void compile_each(const char *const *call, int count, const char *into)
{
    static char command[ROOM / 4];
    char name[MAX_PATH];
    sprintf_s(command, sizeof command, "\"%s\" %s /MP /c /Fo\"%s\\\\\"", compiler, compiles, into);
    CreateDirectoryA(into, NULL);
    for (int i = 0; i < count; i++) {
        sprintf_s(name, sizeof name, "%s\\n%d.c", into, i);
        put_call(name, "../dance.h", call[i]);
        strcat_s(command, sizeof command, " ");
        strcat_s(command, sizeof command, name);
    }
    run(command);
}
static int is_told(const char *name, int nth, int line)      /* whether the compiler found something there */
{
    char at[MAX_PATH];
    sprintf_s(at, sizeof at, "%s\\n%d.c(%d)", name, nth, line);
    return strstr(said, at) != NULL;
}

static void the_compiler_refuses(void)
{
    static const char *const RIGHT[] = {
        "turn(ADA, HEAD, F, about(LEFT, 5));",
        "turn(dancers(ADA, BEA), parts(HEAD, LEFT_ARM), between(beat(33, 1), beat(34, 2.5)), about(PALM, 5), by(0.5), ease(3, 4), path_round(frame(5)));",
        "turn(ADA, HEAD, STEP_TO_THE_SIDE, TO_AUDIENCE); turn(ADA, HEAD, F, tilts(\"a/b.txt\"));", "place(ALL, HIPS, F, to(ALONG, 1, LEFT, 0.2), goes(3));",
        "later(ADA, ARMS, F, 3, at(frames(5, 6)), by(1)); earlier(ADA, ARMS, F, 3, at(beat(3, 2)));", "moving_hold(ADA, BODY, STEP_TO_THE_SIDE, -12);",
        "time(ALL, BODY, F, seen_in(frames(5, 6)), comes_in(frames(7, 8)));",
        "bend(ALL, HANDS, F, wrist(BACK, 65, IN, 3)); palm(ALL, HANDS, F, looks(OWN_FRONT, UP), point(UP, UP, LEFT), by(0.8));",
        "size(ALL, ARMS, F, 0, stays(frame(3)), goes(3)); steps(ALL, BODY, F, 1.2, stays(KEY_POSE)); arc(ALL, HIPS, F, 1.4);",
        "round_elbows(ALL, ARMS, F, 0.09); round_elbows(ADA, LEFT_ARM, F, 0.09, by(0.5)); round_knees(ALL, LEGS, F, 0.1, ease(3, 4));",
        "tame(ALL, ARMS, F, 0.4, 0.05); tame(ADA, LEFT_ARM, F, 0.4, 0.05, by(0.5)); tsume(ALL, ARMS, F, 1.45); tsume(ADA, RIGHT_ARM, F, 1.45, by(0.5));",
        "curve(ALL, ARMS, F, 0.2, toward(OWN_FRONT, UP)); mirror(ALL, BODY, F); mirror(ALL, BODY, F, path_round(frame(3)));",
        "hand(ALL, HANDS, F, clip_at(\"X_Loop\", 405), as_its(LEFT_HAND), comes(3)); fingers(ALL, HANDS, F, FIST, by(0.3)); fingers(ALL, HANDS, F, bent(index_finger(0, 3, 4), spread(3)));",
        "read_fingers(ALL, HANDS, F, by(0.8)); meet(ALL, ARMS, F, left_at(INDEX_TIP), right_at(WRIST), apart(OWN_RIGHT, 0.01));",
        "life(ALL, BODY, F, clip(\"X\"), elbows(3)); life(ALL, BODY, F, clip_at(\"X\", 80)); bounce(ALL, HIPS, F, 1.6); bounce(ALL, parts(HIPS, LEGS), F, 2, hop(0.9));",
        "soft_knees(ALL, LEGS, F, 4.5); sure_feet(ALL, LEGS, F, 0.015); counter(ALL, parts(CHEST, HEAD, ARMS), F, sway(TILT, 0.3, LEAN, -3)); wave(ALL, ARMS, F, 7, 5); hops(ALL, parts(HIPS, LEGS), F, 0.09, 60, 138); drag(ALL, HANDS, F, 10); soft_hands(ALL, HANDS, F, 11); soft_elbows(ALL, ARMS, F, 16);",
        "steady(ALL, HIPS, F, within(0.05, 0), level()); stand(ALL, BODY, F, clip(\"Idle\"), standing_in(frames(3, 5)), sideways(), goes(4));",
        "step(ADA, LEFT_LEG, F, frames(5, 9), halfway(UP, 0.03, LEFT, 0.02)); planted(ADA, LEFT_LEG, F, frame(3)); roll(ADA, LEFT_FOOT, F, over(INNER, 35, HEEL_UP, 10));",
        "held(ADA, LEFT_ARM, F); held(ADA, CHEST, F, ease(6, 6)); look(ADA, HEAD, F, AUDIENCE, face_beside(LEFT, 20, UP, 5)); look(ADA, HEAD, F, BEA);",
        "take(ADA, BODY, F, done_in(frames(5, 90)), done_by(BEA)); take(ADA, BODY, F, done_by(BEA), comes(40));",
        "poke(ADA, LEFT_ARM, F, spot(1, 2, -3), index_points(1, 2, 3), thumb_points(1, 2, 3), elbow_hangs(1, 2, 3));",
        "through(ADA, LEFT_ARM, F, table(\"a/b.txt\"), ease(4, 4)); footwork(ADA, BODY, F, table(\"a/b.txt\"));",
        "for (int i = 1; i < 4; i++) turn(ADA, HEAD, frames(90 * i, 90 * i + 60), about(UP, i / 2.0), by(i * 0.1), ease(i, 2 * i), path_round(frame(i)));",    /* what the code works out the compiler lets be */
        "turn(ADA, HEAD, F, about(UP, 2000000000), by(2000000001), ease(2000000002, 2000000003)); turn(ADA, HEAD, F, about(UP, 5), by(0), ease(1, 600)); turn(ADA, HEAD, F, about(UP, 5), by(3));",    /* the first as wish.exe has them for each ? */
        "done(turn(ADA, HEAD, F, about(LEFT, 5), ease(3, 4))); done(this is only read(by, a person));",
        "turn(ADA, LEFT_HAND, F, about(THUMB, 5)); turn(ADA, parts(HEAD, HANDS), F, about(THUMB, 5)); turn(ADA, LEFT_ARM, F, about(BACK, 5)); later(ADA, ARMS, F, 3, at(frames(5, 5)));",
    };
    static const char *const WRONG[] = {
        "turn(ADDA, HEAD, F, about(LEFT, 5));", "turn(ADA, HAED, F, about(LEFT, 5));", "turn(ADA, HEAD, F, about(LEFFT, 5));", "trun(ADA, HEAD, F, about(LEFT, 5));",
        "turn(HEAD, ADA, F, about(LEFT, 5));", "turn(ADA, LEFT, F, about(LEFT, 5));", "turn(ADA, HEAD, 90, about(LEFT, 5));", "turn(ADA, HEAD, frame(90), about(LEFT, 5));",
        "turn(ADA, HEAD, F, 5);", "turn(ADA, HEAD, F, LEFT);", "turn(\"Ada\", HEAD, F, about(LEFT, 5));", "turn(ADA, HEAD, F, about(5, LEFT));", "turn(ADA, HEAD, F, about(LEFT, \"5\"));",
        "turn(ADA, HEAD, F, about(ALONG, 5));", "turn(ADA, HEAD, F, to(LEFT, 5));", "turn(dancers(ADA, HEAD), HEAD, F, about(LEFT, 5));", "turn(ADA, parts(HEAD, ADA), F, about(LEFT, 5));",
        "turn(ADA, HEAD, frames(1.5, 90), about(LEFT, 5));", "turn(ADA, HEAD, between(1, 90), about(LEFT, 5));", "turn(ADA, HEAD, FLY_AWAY, about(LEFT, 5));", "turn(ADA, HEAD, F);",
        "turn(ADA, HEAD, F, about(LEFT));", "place(ADA, HIPS, F, about(LEFT, 5));", "place(ADA, HIPS, F, to(PALM, 0.1));", "place(ADA, HIPS, F, to(LEFT));",
        "place(ADA, HIPS, F, to(LEFT, 0.1, DOWN));", "place(ADA, HIPS, F, to(0.1, LEFT));", "place(ADA, HIPS, F, TO_AUDIENCE);", "place(ADA, HIPS, F, to(LEFT, 0.1), path_round(KEY_POSE));",
        "place(ADA, HIPS, F, to(LEFT, 0.1), hop(5));", "turn(ADA, HEAD, F, about(LEFT, 5), 7);", "turn(ADA, HEAD, F, about(LEFT, 5), ease(5));",
        "turn(ADA, HEAD, F, about(LEFT, 5), comes(2.5));", "turn(ADA, HEAD, F, about(LEFT, 5), by(\"much\"));", "turn(ADA, HEAD, F, about(LEFT, 5), path_round(5));",
        "turn(ADA, HEAD, F, about(LEFT, 5), about(UP, 5));", "turn(ADA, HEAD, F, about(LEFT, 5))",    /* and at least one for every other kind */
        "later(ADA, ARMS, F);", "later(ADA, ARMS, F, 2.5);", "later(ADA, ARMS, F, 3, at(STEP_TO_THE_SIDE));", "later(ADA, LEFT_FOOT, F, 3);", "earlier(ADA, ARMS, F, 3, at(3));",
        "moving_hold(ADA, BODY, F, 12);", "time(ALL, BODY, F, frames(5, 6), frames(7, 8));", "time(ALL, BODY, F, seen_in(frames(5, 6)));",
        "time(ALL, BODY, F, comes_in(frames(5, 6)), seen_in(frames(5, 6)));", "bend(ALL, ARMS, F, wrist(BACK, 65));", "bend(ALL, HANDS, F, wrist(LEFT, 65));",
        "bend(ALL, HANDS, F, wrist(BACK));", "palm(ALL, HANDS, F, looks(PALM), point(UP));", "palm(ALL, HANDS, F, looks(UP));", "palm(ALL, HANDS, F, point(UP), looks(UP));",
        "size(ALL, ARMS, F, 0);", "size(ALL, ARMS, F, 0, goes(3));", "size(ALL, ARMS, F, stays(KEY_POSE), 3);", "steps(ALL, ARMS, F, 1.2);", "arc(ALL, HEAD, F, 1.4);",
        "arc(ALL, HIPS, F, 1.4, path_round(KEY_POSE));", "curve(ALL, HIPS, F, 0.2);", "round_elbows(ALL, LEGS, F, 0.09);", "round_elbows(ALL, ARMS, F);", "round_elbows(ALL, ARMS, F, LEFT);", "round_knees(ALL, ARMS, F, 0.1);", "round_knees(ALL, HIPS, F, 0.1);", "tame(ALL, ARMS, F, 0.4);", "tame(ALL, LEGS, F, 0.4, 0.05);", "tame(ALL, HANDS, F, 0.4, 0.05);", "tsume(ALL, ARMS, F);", "tsume(ALL, BODY, F, 1.45);", "curve(ALL, ARMS, F, 0.2, toward(ALONG));", "mirror(ALL, BODY, F, 3);",
        "mirror(ALL, BODY, F, stays(KEY_POSE));", "hand(ALL, HANDS, F, clip(\"X_Loop\"));", "hand(ALL, HANDS, F, clip_at(\"X_Loop\", 405), as_its(HANDS));",
        "hand(ALL, HANDS, F, clip_at(\"X_Loop\"));", "fingers(ALL, HANDS, F, FISTT);", "fingers(ALL, HANDS, F, \"fist\");", "fingers(ALL, HANDS, F, bent(index_finger(5)));",
        "fingers(ALL, HANDS, F, bent(thumb(5, 6, 7)));", "fingers(ALL, HANDS, F, bent(index_finger(5, 6, 7, 8)));", "fingers(ALL, HANDS, F, bent(LEFT));",
        "fingers(ALL, HANDS, F, bent(5));", "fingers(ALL, HEAD, F, FIST);", "read_fingers(ALL, HANDS, F, FIST);", "meet(ALL, ARMS, F, left_at(INDEX_TIP));",
        "meet(ALL, ARMS, F, right_at(INDEX_TIP), left_at(INDEX_TIP));", "meet(ALL, LEFT_ARM, F, left_at(INDEX_TIP), right_at(INDEX_TIP));",
        "meet(ALL, ARMS, F, left_at(PALM), right_at(INDEX_TIP));", "life(ALL, BODY, F, \"X\");", "life(ALL, BODY, F, clip(\"X\"), hop(3));", "bounce(ALL, HEAD, F, 1.6);",
        "bounce(ALL, HIPS, F, 1.6, elbows(3));", "soft_knees(ALL, HIPS, F, 4.5);", "sure_feet(ALL, HIPS, F, 0.015);", "counter(ALL, CHEST, F, sway(LEFT, 0.3));", "counter(ALL, HIPS, F, sway(TILT, 0.3));",
        "counter(ALL, CHEST, F);", "wave(ALL, ARMS, F, 7);", "wave(ALL, HEAD, F, 7, 5);", "hops(ALL, LEGS, F, 0.09, 60, 138);", "hops(ALL, parts(HIPS, LEGS), F, 0.09, 60);", "drag(ALL, HANDS, F, LEFT);", "steady(ALL, HIPS, F, 0.05, 0);", "steady(ALL, HIPS, F, within(0.05));", "stand(ALL, BODY, F, clip(\"Idle\"));",
        "stand(ALL, ARMS, F, clip(\"Idle\"), standing_in(frames(3, 5)));", "stand(ALL, BODY, F, clip(\"Idle\"), standing_in(3));", "step(ADA, LEGS, F, frames(5, 9), halfway(UP, 0.03));",
        "step(ADA, LEFT_LEG, F, frames(5, 9));", "step(ADA, LEFT_LEG, F, frame(5), halfway(UP, 0.03));", "planted(ADA, LEFT_LEG, F, frames(3, 5));", "planted(ADA, LEFT_LEG, F, 3);",
        "roll(ADA, LEFT_LEG, F, over(INNER, 35));", "roll(ADA, LEFT_FOOT, F, over(OUT, 35));", "roll(ADA, LEFT_FOOT, F, over(INNER));", "held(ADA, LEFT_ARM, F, 3);", "held(ADA, HEAD, F);",
        "look(ADA, HEAD, F);", "look(ADA, HEAD, F, LEFT_HAND);", "look(ADA, CHEST, F, AUDIENCE);", "look(ADA, HEAD, F, ALL);", "look(ADA, HEAD, F, AUDIENCE, face_beside(FRONT, 3));",
        "take(ADA, BODY, F);", "take(ADA, BODY, F, frames(3, 4));", "take(ADA, BODY, F, done_by(ALL));", "take(ADA, BODY, F, done_in(frame(3)));",
        "poke(ADA, LEFT_ARM, F, spot(1, 2, 3), index_points(1, 2, 3), elbow_hangs(1, 2, 3), thumb_points(1, 2, 3));",
        "poke(ADA, LEFT_ARM, F, spot(1, 2), index_points(1, 2, 3), thumb_points(1, 2, 3), elbow_hangs(1, 2, 3));",
        "poke(ADA, ARMS, F, spot(1, 2, 3), index_points(1, 2, 3), thumb_points(1, 2, 3), elbow_hangs(1, 2, 3));", "through(ADA, ARMS, F, table(\"a\"));",
        "through(ADA, LEFT_ARM, F, \"a\");", "footwork(ADA, HIPS, F, table(\"a\"));", "place(ADA, HEAD, F, to(LEFT, 1));", "place(ADA, HANDS, F, to(LEFT, 1));",
        "place(ADA, BODY, F, halfway(LEFT, 1));", "place(ADA, BODY, F, to(LEFT, 1), by(1), stays(KEY_POSE));", "turn(ADA, FEET, F, about(LEFT, 1));", "turn(ADA, HEAD, F, tilts(5));",
        "turn(ALL, HEAD, F, about(LEFT, 1), sideways());", "drag(ALL, ARMS, F, 10);", "soft_hands(ALL, ARMS, F, 11);", "soft_elbows(ALL, HANDS, F, 16);",
        /* a part that the kind has no use for: once for each kind that has none above */
        "earlier(ADA, FEET, F, 3, at(frame(5)));", "moving_hold(ADA, FEET, STEP_TO_THE_SIDE, 12);", "time(ALL, FEET, F, seen_in(frame(5)), comes_in(frame(7)));", "palm(ALL, HEAD, F, looks(UP), point(LEFT));", "size(ALL, FEET, F, 0, stays(KEY_POSE));", "mirror(ALL, FEET, F);", "hand(ALL, HEAD, F, clip_at(\"X\", 5));",
        /* a number that cannot be right */
        "turn(ADA, HEAD, frames(3003, 2953), about(LEFT, 5));", "turn(ADA, HEAD, frames(-1, 90), about(LEFT, 5));", "later(ADA, ARMS, F, 3, at(frames(6, 5)));", "turn(ADA, HEAD, between(beat(0, 1), beat(3, 1)), about(LEFT, 5));", "turn(ADA, HEAD, between(beat(1, 0), beat(3, 1)), about(LEFT, 5));",
        "turn(ADA, HEAD, F, about(LEFT, 5), by(30));", "turn(ADA, HEAD, F, about(LEFT, 5), by(3.1));", "turn(ADA, HEAD, F, about(LEFT, 5), by(-0.5));", "turn(ADA, HEAD, F, about(LEFT, 5), comes(0));", "turn(ADA, HEAD, F, about(LEFT, 5), ease(5, 601));", "turn(ADA, HEAD, F, about(LEFT, 5), path_round(frame(-4)));",
        /* an option twice, and what is none */
        "turn(ADA, HEAD, F, about(LEFT, 5), by(0.5), by(0.7));", "turn(ADA, HEAD, F, about(LEFT, 5), comes(5), by(1), ease(5, 6));", "life(ALL, BODY, F, clip(\"X\"), elbows(3), goes(5), elbows(3));", "take(ADA, BODY, F, done_by(BEA), done_by(C_9));", "size(ALL, ARMS, F, 0, stays(KEY_POSE), stays(KEY_POSE));",
        "turn(ADA, HEAD, F, about(LEFT, 5), 0);", "turn(ADA, HEAD, F, about(LEFT, 5), by(0.5), 0);", "turn(ADA, HEAD, F, about(LEFT, 5), 0, by(0.5));", "turn(ADA, HEAD, F, about(LEFT, 5), (0));", "place(ADA, HIPS, F, to(LEFT, 0.1), by(0.5), 0, 0);", "held(ADA, LEFT_ARM, F, 0);", "take(ADA, BODY, F, done_by(BEA), 0);", "take(ADA, BODY, F, 0);", "size(ALL, ARMS, F, 1.3, 0);",
        /* a hand's own word for what is no hand */
        "turn(ADA, LEFT_ARM, F, about(THUMB, 14));", "turn(ADA, BODY, F, about(OUT, 14));",
        "read_fingers(ALL, LEGS, F);", "life(ALL, FEET, F, clip(\"X\"));", "steady(ALL, FEET, F, within(0.05, 0));", "take(ADA, FEET, F, done_by(BEA));", "planted(ADA, LEGS, F, frame(3));",
    };
    compile_each(RIGHT, _countof(RIGHT), HERE "right");
    for (int i = 0; i < _countof(RIGHT); i++) check(!is_told("right", i, 5) && !is_told("right", i, 6), RIGHT[i]);
    check(!strstr(said, "error"), "and nothing else is wrong in them");
    compile_each(WRONG, _countof(WRONG), HERE "wrong");
    for (int i = 0; i < _countof(WRONG); i++) check(is_told("wrong", i, 5) || is_told("wrong", i, 6), WRONG[i]);    /* where only a ; is missing it sees that in the next line */
}

/* What only a program that knows the dance can see is said with the file, the line and the call. */
static void refused_when_read(void)
{
    static const struct { const char *call, *says; } WRONG[] = {
        { "turn(ADA, HEAD, between(beat(3, 5), beat(9, 1)), about(LEFT, 5));", "has no such beat" }, { "turn(ADA, HEAD, between(beat(3, 1.25), beat(9, 1)), about(LEFT, 5));", "no whole tenth" }, { "turn(ADA, HEAD, frames(90, 90), about(LEFT, 5));", "over before it begins" },
        { "MOVE(AWAY, \"Fly away\"); turn(ADA, HEAD, AWAY, about(LEFT, 5));", "no move that is called so" }, { "double much = 7; turn(ADA, HEAD, F, about(LEFT, 5), by(much));", "by needs" }, { "int none = 0; turn(ADA, HEAD, F, about(LEFT, 5), ease(none, 5));", "comes and goes need" },
        { "int early = -4; turn(ADA, HEAD, F, about(LEFT, 5), path_round(frame(early)));", "path_round and stays need" }, { "turn(((struct who){ \"Nobody\" }), HEAD, F, about(LEFT, 5));", "no dancer of this dance" }, { "turn(ADA, HEAD, frames(1, 90), about(LEFT, 5), by(2000000000));", "by needs" },
        { "later(ADA, HEAD, F, 3, at(beat(3, 9)));", "has no such beat" }, { "MOVE(AWAY, \"Fly away\"); take(ADA, BODY, F, done_in(AWAY));", "no move that is called so" }, { "int bar = 0; size(ADA, HEAD, F, 1.3, stays(beat(bar, 1)));", "path_round and stays need" },
        { "int first = 95; turn(ADA, HEAD, frames(first, 90), about(LEFT, 5));", "over before it begins" },
    };
    put_text(THE_TEXT, "change 100-200 Ada head turn 5\n");
    put_text(THE_TEXT_IN_CODE, "code build/tests/dance_code/" CODE ".c\n");
    for (int i = 0; i < _countof(WRONG); i++) {
        char named[512];
        put_call(SOURCE, "dance.h", WRONG[i].call);
        check(compile(SOURCE, LIBRARY) == 0, WRONG[i].call);
        sprintf_s(named, sizeof named, "line 5 of " CODE ".c: %s", strchr(WRONG[i].call, ';')[1] ? strchr(WRONG[i].call, ';') + 2 : WRONG[i].call);    /* behind what it needs, if there is something */
        named[strlen(named) - 1] = 0;                        /* the call itself, as it stands there, but for its ; */
        check(run(SAME) == 1 && strstr(said, named) && strstr(said, WRONG[i].says), WRONG[i].says);
    }
    put_call(SOURCE, "dance.h", "turn(ADA, HEAD, frames(100, 200), about(UP, 5));");
    check(compile(SOURCE, LIBRARY) == 0 && run(SAME) == 0, "and a right one is taken");
    put_call(SOURCE, "dance.h", "done(turn(ADA, HEAD, frames(100, 200), about(UP, 7))); turn(ADA, HEAD, frames(100, 200), about(UP, 5)); done(place(ADA, HIPS, F, to(UP, 1)));");
    check(compile(SOURCE, LIBRARY) == 0 && run(SAME) == 0, "what is done already is not carried out again");
    put_call(SOURCE, "dance.h", "SHAPE(OTHER, \"fist\", four_fingers(1, 2)); fingers(ADA, HANDS, F, FIST); fingers(ADA, HANDS, F, OTHER);");
    check(compile(SOURCE, LIBRARY) == 0 && run(SAME) == 1 && strstr(said, "the name of another one"), "two shapes of one name");
    put_call(SOURCE, "dance.h", "for (int i = 0; i < 4097; i++) turn(ADA, HEAD, frames(100, 200), about(UP, 5));");
    check(compile(SOURCE, LIBRARY) == 0 && run(SAME) == 1 && strstr(said, "4096 are the most"), "code may count, but not to more than a dance may have");
    Sleep(20);                                               /* a moment later than the library, as somebody's change would be */
    put_call(SOURCE, "dance.h", "turn(ADA, HEAD, frames(100, 200), about(UP, 6));");
    check(run(SAME) == 1 && strstr(said, "changed after it was compiled"), "a file that was changed since is not taken as it was before");
    put_text(THE_TEXT_IN_CODE, "code build/tests/dance_code/nobody.c\n");
    check(run(SAME) == 1 && strstr(said, "there is no such file"), "a file that is not there");
}

int main(void)
{
    begin();
    written_as_code();
    the_same();
    not_the_same();
    the_compiler_refuses();
    refused_when_read();
    DeleteFileA(LIBRARY);
    printf("%d right, %d wrong\n", passed, failed);
    return failed > 0;
}
