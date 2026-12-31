/* test_dance_code.c: wishes for a dance that stand in code: into_code.exe writes them from the lines of a text, and every program that reads the text gets the same from both; what is wrong the compiler refuses.
 * In:     build/tools/into_code.exe; build/obj/code.txt, in which build.cmd says how such code is compiled; made-up lines
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HERE "build\\tests\\dance_code\\"
#define CODE "made_up_lines"                                 /* its library lies beside the real ones, as every program looks for it there */
enum { ROOM = 1 << 16 };

static int passed, failed;
static char said[ROOM], compiler[MAX_PATH], compiles[1024], links[1024];

static void check(int right, const char *what)
{
    if (right) { passed++; return; }
    failed++;
    printf("FAILED: %s\n  %.600s\n", what, said);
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

static const char BEGINS[] = "name Made up\nsong a.wav\nvideo a.mp4\ntempo 156\nbeats 4\nfirst-bar 0.1095\nbegins 0\nsection 1-60 open One\nmove 600-623 hips Step to the side\nmove 640-700 arms Up, and \\ on\n";
static const char ENDS[] = "dancer Ada\nmark 0 0\nfile a.character\ndance a.dance\ndancer Bea\nmark 1 0\nfile b.character\ndance b.dance\ndancer C-9\nmark 2 0\nfile c.character\ndance c.dance\n";

/* What a text may say of turn and place, and some lines that only stand between them; each is wrong in no way. */
static const char LINES[] =
    "# What the owner said: \"higher\", in 100 % of /* all */ cases; C:\\x\n"
    "change 100-200 Ada right-arm turn 14 left comes 15 goes 29\n"
    "\n"
    "  # done: change 100-200 Ada body turn 1\n"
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
    "change 100-200 Ada,Bea,C-9 left-arm,right-leg place right 0.10 front 0.20\n"
    "change 100-200 all all-of-her look audience\n";    /* the part is put right below; see the_same() */

static void put_text(const char *path, const char *lines)
{
    static char text[ROOM];
    sprintf_s(text, sizeof text, "%s%s%s", BEGINS, lines, ENDS);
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

static int first_line, last_line;                            /* of LINES in the text */

static void written_as_code(void)
{
    static char code[ROOM], lines[ROOM], command[1024];
    strcpy_s(lines, sizeof lines, LINES);
    memcpy(strstr(lines, "all-of-her"), "head      ", 10);
    put_text(THE_TEXT, lines);
    for (const char *at = BEGINS; *at; at++) first_line += *at == '\n';
    last_line = first_line;
    for (const char *at = LINES; *at; at++) last_line += *at == '\n';
    first_line++;
    check(run("build\\tools\\into_code.exe --names --dance " THE_TEXT " --into " HERE "dance.h") == 0, "the names are written");
    sprintf_s(command, sizeof command, "build\\tools\\into_code.exe --dance " THE_TEXT " --lines %d-%d --into " SOURCE " --text " THE_TEXT_IN_CODE, first_line, last_line);
    check(run(command) == 0 && strstr(said, "20 lines are calls now, 1 are not translated yet"), "every line turn and place becomes a call, and only the other kind does not");
    check(run(command) == 1 && strstr(said, "nothing is written over"), "a file with code is never written over");
    read_file(SOURCE, code);
    strcpy_s(said, sizeof said, code);
    static const char *const HAS[] = {
        "turn(ADA, RIGHT_ARM, frames(100, 200), about(LEFT, 14), ease(15, 29));", "turn(dancers(ADA, C_9), HEAD, frames(100, 200), about(OWN_FRONT, -7.5), by(0));", "between(beat(33, 1), beat(34, 2.5))", "between(frame(600), beat(57, 3))",
        "path_round(beat(34, 3.7))", "move(\"Step to the side\")", "path_round(KEY_POSE)", "TO_AUDIENCE, by(0.5)", "ease(10, 12)", "to(LEFT, 0.1, DOWN, -0.05), by(2), ease(12, 30)", "parts(LEFT_ARM, RIGHT_LEG)", "not_yet_code(\"100-200 all head",
        "/* What the owner said: \"higher\", in 100 % of / * all * / cases; C:\\x */\n    turn(ADA,", "\n\n    /* done: change 100-200 Ada body turn 1 */",
    };
    for (int i = 0; i < _countof(HAS); i++) check(strstr(code, HAS[i]) != NULL, HAS[i]);
}

static void the_same(void)
{
    name_it_here(THE_TEXT_IN_CODE);
    check(run(SAME) == 1 && strstr(said, "was not compiled yet"), "code that nobody compiled is refused");
    check(compile(SOURCE, LIBRARY) == 0, "it compiles");
    check(run(SAME) == 0 && strstr(said, "The same 21 changes") && strstr(said, "21 of them stand in code"), "both texts ask for the same, change by change");
}

/* That a difference would be seen at all: each of these lines stands in the text instead of the one in code. */
static void not_the_same(void)
{
    static const struct { const char *was, *is, *differs; } OTHERS[] = {
        { "turn 14 left", "turn 14 right", "what the kind is told" }, { "turn 14 left", "turn 14.000001 left", "what the kind is told" }, { "comes 15 goes 29", "comes 16 goes 29", "comes" }, { "33.4.9-35.1", "33.4.8-35.1", "when" },
        { "about 34.3.7", "about 34.3.6", "about" }, { "Ada,C-9", "Ada", "who" }, { "chest,head turn", "chest turn", "the part" }, { "by 0.5", "by 0.51", "by" }, { "legs place", "legs turn", "the kind" }, { "own-back 0.02", "own-back 0.2", "what the kind is told" },
    };
    static char lines[ROOM], other[ROOM], text[128];
    for (int i = 0; i < _countof(OTHERS); i++) {
        strcpy_s(lines, sizeof lines, LINES);
        memcpy(strstr(lines, "all-of-her"), "head      ", 10);
        char *at = strstr(lines, OTHERS[i].was);
        if (!at) { check(0, OTHERS[i].was); continue; }
        *at = 0;
        sprintf_s(other, sizeof other, "%s%s%s", lines, OTHERS[i].is, at + strlen(OTHERS[i].was));
        put_text(THE_TEXT, other);
        sprintf_s(text, sizeof text, "differ in %s:", OTHERS[i].differs);
        check(run(SAME) == 1 && strstr(said, text), OTHERS[i].is);
    }
}

/* One call in a file of its own. */
static void put_call(const char *path, const char *call)
{
    static char code[4096];
    sprintf_s(code, sizeof code, "#include \"dance.h\"\nTHE_DANCE\n{\n    %s\n}\n", call);
    put_file(path, code);
}

static void the_compiler_refuses(void)
{
#define CALL_TURN(who, part, when, how) "turn(" who ", " part ", " when ", " how ");"
#define F "frames(1, 90)"
    static const char *const RIGHT[] = { "turn(ADA, HEAD, " F ", about(LEFT, 5));", "turn(ADA, HANDS, " F ", about(PALM, 5), by(0.5), comes(3), path_round(frame(5)));", "place(ALL, HIPS, " F ", to(ALONG, 1), goes(3));" };
    static const char *const WRONG[] = {
        "turn(ADDA, HEAD, " F ", about(LEFT, 5));", "turn(ADA, HAED, " F ", about(LEFT, 5));", "turn(ADA, HEAD, " F ", about(LEFFT, 5));", "trun(ADA, HEAD, " F ", about(LEFT, 5));",    /* a wrong name */
        "turn(HEAD, ADA, " F ", about(LEFT, 5));", "turn(ADA, LEFT, " F ", about(LEFT, 5));", "turn(ADA, HEAD, 90, about(LEFT, 5));", "turn(ADA, HEAD, frame(90), about(LEFT, 5));", "turn(ADA, HEAD, " F ", 5);", "turn(ADA, HEAD, " F ", LEFT);",    /* a wrong kind of argument */
        "turn(\"Ada\", HEAD, " F ", about(LEFT, 5));", "turn(ADA, HEAD, " F ", about(5, LEFT));", "turn(ADA, HEAD, " F ", about(LEFT, \"5\"));", "turn(ADA, HEAD, " F ", about(ALONG, 5));", "turn(ADA, HEAD, " F ", to(LEFT, 5));", "turn(dancers(ADA, HEAD), HEAD, " F ", about(LEFT, 5));",
        "turn(ADA, parts(HEAD, ADA), " F ", about(LEFT, 5));", "turn(ADA, HEAD, frames(1.5, 90), about(LEFT, 5));", "turn(ADA, HEAD, between(1, 90), about(LEFT, 5));", "turn(ADA, HEAD, move(5), about(LEFT, 5));", "turn(ADA, HEAD, " F ");", "turn(ADA, HEAD, " F ", about(LEFT));",
        "place(ADA, HIPS, " F ", about(LEFT, 5));", "place(ADA, HIPS, " F ", to(PALM, 0.1));", "place(ADA, HIPS, " F ", to(LEFT));", "place(ADA, HIPS, " F ", to(LEFT, 0.1, DOWN));", "place(ADA, HIPS, " F ", to(0.1, LEFT));", "place(ADA, HIPS, " F ", TO_AUDIENCE);",
        "place(ADA, HIPS, " F ", to(LEFT, 0.1), path_round(KEY_POSE));", "place(ADA, HIPS, " F ", to(LEFT, 0.1), hop(5));", "turn(ADA, HEAD, " F ", about(LEFT, 5), 7);", "turn(ADA, HEAD, " F ", about(LEFT, 5), ease(5));", "turn(ADA, HEAD, " F ", about(LEFT, 5), comes(2.5));",    /* an option that it does not have, or a wrong one */
        "turn(ADA, HEAD, " F ", about(LEFT, 5), by(\"much\"));", "turn(ADA, HEAD, " F ", about(LEFT, 5), path_round(5));", "turn(ADA, HEAD, " F ", about(LEFT, 5), about(UP, 5));", "not_yet_code(5);", "turn(ADA, HEAD, " F ", about(LEFT, 5))",
    };
    for (int i = 0; i < _countof(RIGHT); i++) { put_call(HERE "one.c", RIGHT[i]); check(compile(HERE "one.c", HERE "one.dll") == 0, RIGHT[i]); }
    for (int i = 0; i < _countof(WRONG); i++) {
        put_call(HERE "one.c", WRONG[i]);
        check(compile(HERE "one.c", HERE "one.dll") != 0 && (strstr(said, "one.c(4)") || strstr(said, "one.c(5)")), WRONG[i]);    /* where only a ; is missing it sees that in the next line */
    }
}

/* What only a program that knows the dance can see is said with the file, the line and the call. */
static void refused_when_read(void)
{
    static const struct { const char *call, *says; } WRONG[] = {
        { "turn(ADA, HEAD, between(beat(3, 5), beat(9, 1)), about(LEFT, 5));", "has no such beat" }, { "turn(ADA, HEAD, between(beat(3, 1.25), beat(9, 1)), about(LEFT, 5));", "no whole tenth" }, { "turn(ADA, HEAD, frames(90, 90), about(LEFT, 5));", "over before it begins" },
        { "turn(ADA, HEAD, move(\"Fly away\"), about(LEFT, 5));", "no move that is called so" }, { "turn(ADA, HEAD, " F ", about(LEFT, 5), by(7));", "by needs" }, { "turn(ADA, HEAD, " F ", about(LEFT, 5), ease(0, 5));", "comes and goes need" },
        { "turn(ADA, HEAD, " F ", about(LEFT, 5), path_round(frame(-4)));", "path_round needs" }, { "turn(((struct who){ \"Nobody\" }), HEAD, " F ", about(LEFT, 5));", "no dancer of this dance" }, { "not_yet_code(\"1-90 Ada wings look audience\");", "the part has to be" },
    };
    put_text(THE_TEXT, "change 100-200 Ada head turn 5\n");
    put_text(THE_TEXT_IN_CODE, "code build/tests/dance_code/" CODE ".c\n");
    for (int i = 0; i < _countof(WRONG); i++) {
        char named[512];
        put_call(SOURCE, WRONG[i].call);
        check(compile(SOURCE, LIBRARY) == 0, WRONG[i].call);
        sprintf_s(named, sizeof named, "line 4 of " CODE ".c: %.*s", (int)strcspn(WRONG[i].call, "(\""), WRONG[i].call[0] == 'n' ? "1-90" : WRONG[i].call);
        check(run(SAME) == 1 && strstr(said, named) && strstr(said, WRONG[i].says), WRONG[i].says);
    }
    put_call(SOURCE, "turn(ADA, HEAD, frames(100, 200), about(UP, 5));");
    check(compile(SOURCE, LIBRARY) == 0 && run(SAME) == 0, "and a right one is taken");
    put_call(SOURCE, "for (int i = 0; i < 4097; i++) turn(ADA, HEAD, frames(100, 200), about(UP, 5));");
    check(compile(SOURCE, LIBRARY) == 0 && run(SAME) == 1 && strstr(said, "4096 are the most"), "code may count, but not to more than a dance may have");
    Sleep(20);                                               /* a moment later than the library, as somebody's change would be */
    put_call(SOURCE, "turn(ADA, HEAD, frames(100, 200), about(UP, 6));");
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
