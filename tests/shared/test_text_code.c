/* test_text_code.c: faces, look, sheet and clothes that stand in code: into_code.exe writes them from a text, and what is read from both is the same; what is wrong the compiler refuses, or the reader with line and call.
 * In:     build/tools/into_code.exe; build/obj/code.txt, in which build.cmd says how such code is compiled; made-up texts, and what lies in dances/ and outfits/
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#include <windows.h>
#include "compiled_code.h"

#define HERE "build\\tests\\text_code"
enum { ROOM = 1 << 16 };

static int passed, failed;
static char said[ROOM];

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
    sprintf_s(whole, sizeof whole, "\"%s >" HERE "\\said.txt 2>&1\"", command);
    const int code = system(whole);
    read_file(HERE "\\said.txt", said);
    return code;
}

/* ---- Made-up texts, as odd as their readers let them be ---- */

static const char DANCE[] = "name Made up\nsong a.wav\nvideo a.mp4\ntempo 156\nbeats 4\nfirst-bar 0.1095\nbegins 0\nsection 1-60 open One\n"
                            "dancer Ada\nmark 0 0\nfile a.character\ndance a.dance\ndancer Bea\nmark 1 0\nfile b.character\ndance b.dance\ndancer C-9\nmark 2 0\nfile c.character\ndance c.dance\n";

#define TEN_BLINKS(a) " " a "01 " a "02 " a "03 " a "04 " a "05 @" a "06 " a "07 " a "08 " a "09 " a "09.5"
static const char FACES[] =
    "# What the owner said: \"softer\", in 100 % of /* all */ cases; C:\\x\n#   blink   with its columns\n#\n"
    "before 9_before\nwords-from 4_movement/faces-of 2886\nvowels Aa Ii Uu Ee Oo Aa Aa Aa\ncorners-left .6\nsmile-by Shuts_Start Shuts Shuts_End\nblink-by from\n"
    "clip C-9 Her_Face 5_characters/a-b.character\nclip\tAda   Her-Face  x.character\n"
    "  # a name that looks like another one, one that begins with a digit, and one that is a word of the code\n"
    "made Her.Face Her_Face mouth Her-Face eyes 3rd brows from never-angry\nmade all Her_Face shape Aa 1 shape A 0 shape B 0.1 shape C 0.2 shape D 0.3 shape E 0.123456789012345678 shape F 1e-3 shape G 0.6 shape H 0.7 shape I 0.8 shape J 0.9 shape K 1\n"
    "made late later\nmade later Her_Face\n"
    "\npart 0-11443\ncounts frames\nlids 0.12\ndancer Ada\n"
    "  blink" TEN_BLINKS("1") TEN_BLINKS("2") TEN_BLINKS("3") TEN_BLINKS("4") TEN_BLINKS("5") TEN_BLINKS("6") TEN_BLINKS("7") TEN_BLINKS("8") TEN_BLINKS("9") "\n"
    "  in-turn 2 0.6 late from all 3rd Her_Face Her-Face Her.Face later\n  face 0 late\n  face 0 all\n  comes 012\n  face @20.25 from\n"
    "over 0-5724 20\nover 8499-9514 1\nagain 8499-9514 3330\n"
    "part 100-300\ncounts beats 100\nlives Loop 0\nunder Loop -5\nfrom-before 27\naround 0\nwords\ngame @200 30\n"
    "dancer Bea\nwords 0.5\nface -1 from\nface 1.5 all\nface @150 3rd\nsmile 0-2\nwink @120-@130\nsmile 1-@140\nshut 2-2 1 10 9.5\nshut-left @150-3.5 0 1 2\nshut-calm -0.5-1 .25 3 4\nsings 1-2 1\nsings @110-@111.5 0.05\neyes-as-before\n"
    "dancer C-9\nwords -0\neyes-aside 1-2.5 0.5 1 -5 -0 1 -0.25 Skn_L_Eye Skn_R_Eye\n"
    "part 400-500\ncounts seconds 2886\ninto-after 22\ngame 37.88 30.5\ndancer Ada\nface 36.6 Her_Face";    /* and no end to the last line */

static const char LOOK[] =
    "# made up\ntexture Body_D\nleave piece 1268 751  worn \"round\" the hips\nleave all  why??! not\nleave 1 2 3 4\ta\ttab  and two blanks  \n"
    "texture body_D\nmend along 160 1792 192 192  stairs along an edge\nmend even all C:\\x\npainted 640 896 512 512 12_painted/denim a finer weave\n  # the end \\\ntexture all\nleave all all\n";

static const char SHEET[] =
    "# made up\ntitle One & <Two>\n\noutfit default\nabout As they are, \"so\"\n"
    "dancer C-9\nheight with her hair\ncolor colors 1 1 upper  left\ncolor Colors 6 6 lower right\npoint 0.25 1 a side\npoint -0.1 0.4 her skirt\npoint 0.00 1e-1 \\\n"
    "dancer Ada\ncolor default 1 1 red\noutfit MOONLIT\nabout x\ndancer Ada\nheight y\n";

static const char CLOTHES[] =
    "# made up\noutfit Dusk and dawn\ncharacter Ada.character\nfolder mod/a b\ninto Ada.Dusk.outfit\n\ninstead-of Body\nleaves-off Cloak\nleaves-off Cloak 2  \n"
    "places places.buf\nweights weights.buf\nuvs uvs.buf\ntriangles triangles.ib\ncolors colors.dds\nnormals normals.bmp\nmade-of made-of.dds\nfinish finish.dds\n"
    "piece 6 3 a sleeve\npiece 0 3 the front, \"all\" of it\npiece 4294967292 4294967295 what is hardly there\n";

enum { FACES_IN_CODE, LOOK_IN_CODE, SHEET_IN_CODE, CLOTHES_IN_CODE, FOUR };
static const struct { const char *name, *text, *option; } ALL_FOUR[FOUR] = {
    { "faces", FACES, "--faces" }, { "look", LOOK, "--look" }, { "sheet", SHEET, "--sheet" }, { "clothes", CLOTHES, "--clothes" },
};

#define WITH_DANCE " --dance " HERE "\\dance.txt"
static int into_code(int which, const char *more)            /* of the text that lies in a folder of its own */
{
    char command[1024];
    sprintf_s(command, sizeof command, "build\\tools\\into_code.exe %s " HERE "\\%s.%s %s" WITH_DANCE, ALL_FOUR[which].option, ALL_FOUR[which].name, ALL_FOUR[which].name, more);
    return run(command);
}
static const char *path_of(int which, const char *ending)
{
    static char path[4][256];
    static int nth;
    sprintf_s(path[nth = (nth + 1) % 4], 256, HERE "\\%s%s", ALL_FOUR[which].name, ending);
    return path[nth];
}
static int same(int which)
{
    char more[256];
    sprintf_s(more, sizeof more, "--same " HERE "\\%s\\%s.c", ALL_FOUR[which].name, ALL_FOUR[which].name);
    return into_code(which, more);
}

static void begin(void)
{
    system("rmdir /s /q " HERE " 2>nul");
    CreateDirectoryA("build\\tests", NULL);
    CreateDirectoryA(HERE, NULL);
    char ending[16];
    for (int i = 0; i < FOUR; i++) {
        CreateDirectoryA(path_of(i, ""), NULL);
        sprintf_s(ending, sizeof ending, ".%s", ALL_FOUR[i].name);
        put_file(path_of(i, ending), ALL_FOUR[i].text);
    }
    put_file(HERE "\\dance.txt", DANCE);
}

/* ---- The same from both ---- */

static void written_as_code(void)
{
    static const struct { int which; const char *has; } HAS[] = {
        { FACES_IN_CODE, "    /* What the owner said: \"softer\", in 100 % of / * all * / cases; C:\\x\n     *   blink   with its columns\n     * */\n    before(\"9_before\");\n" },
        { FACES_IN_CODE, "static const struct who C_9 = { \"C-9\" };" }, { FACES_IN_CODE, "static const struct face _3RD = { \"3rd\" };" }, { FACES_IN_CODE, "static const struct face FROM_ = { \"from\" };" },
        { FACES_IN_CODE, "made(HER_FACE__, HER_FACE, mouth(HER_FACE_), eyes(_3RD), brows(FROM_), NEVER_ANGRY);" }, { FACES_IN_CODE, "shape(E, 0.12345678901234568)" }, { FACES_IN_CODE, "\n\n    part(0, 11443);\n    counts(IN_FRAMES);" },
        { FACES_IN_CODE, "        face(timeline(20.25), FROM_);" }, { FACES_IN_CODE, "    counts(IN_BEATS, 100);" }, { FACES_IN_CODE, "words();" }, { FACES_IN_CODE, "smile(1, timeline(140));" }, { FACES_IN_CODE, "shut_calm(-0.5, 1, early(0.25), ease(3, 4));" },
        { FACES_IN_CODE, "eyes_aside(1, 2.5, ease(0.5, 1), -5, about(-0.0, 1, -0.25), SKN_L_EYE, SKN_R_EYE);" }, { FACES_IN_CODE, "words(-0.0);" }, { FACES_IN_CODE, "        comes(12);" },
        { LOOK_IN_CODE, "leave(piece(1268, 751), \"worn \\\"round\\\" the hips\");" }, { LOOK_IN_CODE, "leave(ALL, \"why\\?\\?! not\");" }, { LOOK_IN_CODE, "leave(area(1, 2, 3, 4), \"a\\ttab  and two blanks\");" }, { LOOK_IN_CODE, "texture(BODY_D_);" },
        { LOOK_IN_CODE, "painted(area(640, 896, 512, 512), \"12_painted/denim\", \"a finer weave\");" }, { LOOK_IN_CODE, "mend(EVEN, ALL, \"C:\\\\x\");" }, { SHEET_IN_CODE, "outfit(MOONLIT);" }, { SHEET_IN_CODE, "color(COLORS, 1, 1, \"upper  left\");" },
        { SHEET_IN_CODE, "point(0, 0.1, \"\\\\\");" }, { CLOTHES_IN_CODE, "piece(4294967292, 4294967295, \"what is hardly there\");" }, { CLOTHES_IN_CODE, "leaves_off(\"Cloak 2\");" },
    };
    static char code[FOUR][ROOM];
    char more[256];
    for (int i = 0; i < FOUR; i++) {
        sprintf_s(more, sizeof more, "--into " HERE "\\%s\\%s.c", ALL_FOUR[i].name, ALL_FOUR[i].name);
        check(into_code(i, more) == 0 && strstr(said, "calls, by"), "a text is written as code");
        check(into_code(i, more) == 1 && strstr(said, "nothing is written over"), "and never over what is there");
        sprintf_s(more, sizeof more, HERE "\\%s\\%s.c", ALL_FOUR[i].name, ALL_FOUR[i].name);
        read_file(more, code[i]);
    }
    for (int i = 0; i < _countof(HAS); i++) {
        const char *has = HAS[i].has;
        strcpy_s(said, sizeof said, has);
        check(strstr(code[HAS[i].which], has) != NULL, "a line becomes the call that it should");
    }
}

static void the_same(void)
{
    for (int i = 0; i < FOUR; i++) {
        check(same(i) == 1 && strstr(said, "was not compiled yet"), "code that nobody compiled is refused");
        check(compile_folder(path_of(i, "")) == 0, "it compiles");
        read_file(path_of(i, "\\compiler.txt"), said);
        check(same(i) == 0 && strstr(said, "The same ") && strstr(said, "bytes of what both say are alike"), "text and code say the same, byte by byte of all that is read");
    }
}

/* That a difference would be seen at all, wherever it is: each of these stands in the text instead of what is in the code. */
static void not_the_same(void)
{
    static const struct { int which; const char *was, *is, *differs; } OTHERS[] = {
        { FACES_IN_CODE, "9_before", "9_befort", "\"before\"" }, { FACES_IN_CODE, "faces-of", "faces-if", "\"words\"" }, { FACES_IN_CODE, "2886\nvowels", "2887\nvowels", "\"words_from\"" }, { FACES_IN_CODE, "Aa Ii", "Aa Il", "\"vowels\", number 2" }, { FACES_IN_CODE, "left .6", "left .61", "\"sings\"" },
        { FACES_IN_CODE, "Shuts Shuts_End", "Shutt Shuts_End", "\"smile\", number 2" }, { FACES_IN_CODE, "blink-by from", "blink-by form", "\"blink\"" }, { FACES_IN_CODE, "a-b.character", "a-c.character", "\"clips\", number 1" }, { FACES_IN_CODE, "0.123456789012345678", "0.123456789012345", "\"made\", number 2" },
        { FACES_IN_CODE, " never-angry", "", "\"made\", number 1" }, { FACES_IN_CODE, "9514 3330", "9514 3331", "\"again\", number 1" }, { FACES_IN_CODE, "9514 1\n", "9514 2\n", "\"over\", number 2" }, { FACES_IN_CODE, " 909.5", " 909.25", "\"parts\", number 1" }, { FACES_IN_CODE, "@20.25", "20.5", "\"parts\", number 1" },
        { FACES_IN_CODE, "comes 012", "comes 13", "\"parts\", number 1" }, { FACES_IN_CODE, "words 0.5", "words 0.51", "\"parts\", number 2" }, { FACES_IN_CODE, "\nwords\n", "\n", "\"parts\", number 2" }, { FACES_IN_CODE, "-0.25 Skn", "-0.2 Skn", "\"parts\", number 2" }, { FACES_IN_CODE, "9.5\nshut-left", "9\nshut-left", "\"parts\", number 2" },
        { FACES_IN_CODE, "eyes-as-before\n", "", "\"parts\", number 2" }, { FACES_IN_CODE, "beats 100", "beats 101", "\"parts\", number 2" }, { FACES_IN_CODE, "seconds 2886", "frames", "\"parts\", number 3" }, { FACES_IN_CODE, "later\n  face", "all\n  face", "\"parts\", number 1" },
        { LOOK_IN_CODE, "leave piece 1268", "leave piece 1269", "\"lines\", number 1" }, { LOOK_IN_CODE, "mend even", "mend along", "\"lines\", number 5" }, { LOOK_IN_CODE, "a finer weave", "a finer weaves", "\"lines\", number 6" }, { LOOK_IN_CODE, "painted/denim", "painted/denin", "\"lines\", number 6" },
        { LOOK_IN_CODE, "leave all all\n", "", "\"lines\", number 7" }, { SHEET_IN_CODE, "title One", "title Two", "\"title\"" }, { SHEET_IN_CODE, "-0.1 0.4", "-0.1 0.41", "\"outfits\", number 1" }, { SHEET_IN_CODE, "height y", "height z", "\"outfits\", number 2" },
        { CLOTHES_IN_CODE, "outfit Dusk and", "outfit Dusk or", "\"outfit\"" }, { CLOTHES_IN_CODE, "finish finish", "finish finis", "\"files\", number 8" }, { CLOTHES_IN_CODE, "piece 6 3", "piece 6 6", "\"pieces\", number 1" }, { CLOTHES_IN_CODE, "Cloak 2", "Cloak 3", "\"leaves_off\", number 2" },
    };
    static char other[ROOM];
    for (int i = 0; i < _countof(OTHERS); i++) {
        const int k = OTHERS[i].which;
        const char *text = ALL_FOUR[k].text, *at = strstr(text, OTHERS[i].was);
        char named[64];
        if (!at) { check(0, OTHERS[i].was); continue; }
        sprintf_s(other, sizeof other, "%.*s%s%s", (int)(at - text), text, OTHERS[i].is, at + strlen(OTHERS[i].was));
        sprintf_s(named, sizeof named, ".%s", ALL_FOUR[k].name);
        put_file(path_of(k, named), other);
        check(same(k) == 1 && strstr(said, "They do not say the same") && strstr(said, OTHERS[i].differs), OTHERS[i].is);
        put_file(path_of(k, named), text);
    }
}

/* ---- What is wrong ---- */

static void put_code(int which, const char *call)            /* one call in a file of its own */
{
    static const char *const BEGINS[FOUR] = {
        "#include \"faces_words.h\"\nstatic const struct who ADA = { \"Ada\" }; static const struct face HAPPY = { \"Happy\" }; static const struct shape_of_face UP = { \"Up\" }; static const struct bone EYE = { \"Eye\" };\nTHE_FACES",
        "#include \"look_words.h\"\nstatic const struct texture CLOTH = { \"cloth\" };\nTHE_LOOK",
        "#include \"sheet_words.h\"\nstatic const struct who ADA = { \"Ada\" }; static const struct texture CLOTH = { \"cloth\" };\nTHE_SHEET",
        "#include \"clothes_words.h\"\n\nTHE_CLOTHES",
    };
    static char code[ROOM], path[256];
    sprintf_s(code, sizeof code, "%s\n{\n    %s\n}\n", BEGINS[which], call);
    sprintf_s(path, sizeof path, HERE "\\one\\%s.c", ALL_FOUR[which].name);
    system("if exist " HERE "\\one rmdir /s /q " HERE "\\one");
    CreateDirectoryA(HERE "\\one", NULL);
    put_file(path, code);
}

static void the_compiler_refuses(void)
{
    static const struct { int which; const char *call; } RIGHT[] = {
        { FACES_IN_CODE, "part(0, 9); dancer(ADA); face(0, HAPPY); face(timeline(5), HAPPY); blink(1, 2.5, timeline(3)); shut(1, timeline(2), early(1), ease(1, 2)); words(); words(0.5); counts(IN_FRAMES); counts(IN_BEATS, 5); made(HAPPY, HAPPY); made(HAPPY, HAPPY, mouth(HAPPY), NEVER_ANGRY, shape(UP, 1)); in_turn(1, 0, HAPPY);" },
        { LOOK_IN_CODE, "texture(CLOTH); leave(ALL, \"x\"); leave(piece(1, 2), \"x\"); leave(area(1, 2, 3, 4), \"x\"); mend(EVEN, ALL, \"x\"); painted(area(1, 2, 3, 4), \"a\", \"x\");" },
        { SHEET_IN_CODE, "title(\"x\"); outfit(MOONLIT); dancer(ADA); color(CLOTH, 1, 2, \"x\"); point(0.1, 1, \"x\");" }, { CLOTHES_IN_CODE, "outfit(\"x\"); piece(0, 3, \"x\");" },
    }, WRONG[] = {
        /* a wrong name */
        { FACES_IN_CODE, "face(0, HAPY);" }, { FACES_IN_CODE, "dancer(ADDA);" }, { FACES_IN_CODE, "fase(0, HAPPY);" }, { FACES_IN_CODE, "counts(IN_BARS);" }, { LOOK_IN_CODE, "texture(CLOTHS);" }, { LOOK_IN_CODE, "mend(ALLONG, ALL, \"x\");" }, { SHEET_IN_CODE, "outfit(SUMMER);" }, { CLOTHES_IN_CODE, "outfits(\"x\");" },
        /* a wrong kind of thing */
        { FACES_IN_CODE, "face(0, ADA);" }, { FACES_IN_CODE, "dancer(HAPPY);" }, { FACES_IN_CODE, "face(HAPPY, 0);" }, { FACES_IN_CODE, "face(0, \"Happy\");" }, { FACES_IN_CODE, "face(0, UP);" }, { FACES_IN_CODE, "blink(1, HAPPY);" }, { FACES_IN_CODE, "blink(1, \"2\");" }, { FACES_IN_CODE, "made(HAPPY, HAPPY, HAPPY);" },
        { FACES_IN_CODE, "made(HAPPY, HAPPY, mouth(UP));" }, { FACES_IN_CODE, "made(HAPPY, HAPPY, shape(HAPPY, 1));" }, { FACES_IN_CODE, "shut(1, 2, 10, 10, 9);" }, { FACES_IN_CODE, "shut(1, 2, ease(10, 9), early(10));" }, { FACES_IN_CODE, "shut(1, 2, early(10));" }, { FACES_IN_CODE, "comes(2.5);" }, { FACES_IN_CODE, "part(0.5, 9);" },
        { FACES_IN_CODE, "lives(UP, 0);" }, { FACES_IN_CODE, "vowels(HAPPY);" }, { FACES_IN_CODE, "eyes_aside(1, 2, ease(1, 1), 5, about(0, 1, 0), HAPPY, EYE);" }, { FACES_IN_CODE, "lids(HAPPY);" }, { FACES_IN_CODE, "words(0.5, 1);" }, { FACES_IN_CODE, "counts(IN_FRAMES, 1, 2);" }, { FACES_IN_CODE, "blink_by(UP);" }, { FACES_IN_CODE, "smile(1);" }, { FACES_IN_CODE, "clip(HAPPY, ADA, \"x\");" }, { FACES_IN_CODE, "before(5);" },
        { FACES_IN_CODE, "dancer(ADA)" }, { FACES_IN_CODE, "blink(1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40,41,42,43,44,45,46,47,48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63,64,65);" },
        { LOOK_IN_CODE, "mend(ALONG, piece(1, 2), \"x\");" }, { LOOK_IN_CODE, "mend(ALONG, area(1, 2, 3), \"x\");" }, { LOOK_IN_CODE, "mend(ALL, ALONG, \"x\");" }, { LOOK_IN_CODE, "mend(CLOTH, ALL, \"x\");" }, { LOOK_IN_CODE, "leave(ALL);" }, { LOOK_IN_CODE, "texture(\"cloth\");" }, { LOOK_IN_CODE, "leave(area(1.5, 2, 3, 4), \"x\");" }, { LOOK_IN_CODE, "leave(ALONG, \"x\");" },
        { SHEET_IN_CODE, "dancer(CLOTH);" }, { SHEET_IN_CODE, "color(ADA, 1, 2, \"x\");" }, { SHEET_IN_CODE, "color(CLOTH, 1.5, 2, \"x\");" }, { SHEET_IN_CODE, "point(\"x\", 1, 2);" }, { SHEET_IN_CODE, "title(5);" }, { SHEET_IN_CODE, "outfit(ADA);" }, { CLOTHES_IN_CODE, "piece(\"x\", 3, \"x\");" }, { CLOTHES_IN_CODE, "piece(0, 3);" }, { CLOTHES_IN_CODE, "piece(0.5, 3, \"x\");" }, { CLOTHES_IN_CODE, "colors(7);" },
    };
    for (int i = 0; i < _countof(RIGHT); i++) { put_code(RIGHT[i].which, RIGHT[i].call); check(compile_folder(HERE "\\one") == 0, RIGHT[i].call); }
    for (int i = 0; i < _countof(WRONG); i++) {
        put_code(WRONG[i].which, WRONG[i].call);
        const int code = compile_folder(HERE "\\one");
        read_file(HERE "\\one\\compiler.txt", said);
        check(code != 0 && (strstr(said, ".c(5)") || strstr(said, ".c(6)")), WRONG[i].call);    /* where only a ; is missing it sees that in the next line */
    }
}

/* What only the reader can see is said with the line and the call, in the same words as of a text. */
static void refused_when_read(void)
{
    static const struct { int which; const char *call, *says; } WRONG[] = {
        { FACES_IN_CODE, "face(0, HAPPY);", "line 5: face(0, HAPPY): \"face\" is no word that is known there" }, { FACES_IN_CODE, "part(0, 9); dancer(((struct who){ \"Nobody\" }));", "what stands behind \"dancer\"" }, { FACES_IN_CODE, "part(0, 9);\n dancer(ADA);\n face(5, HAPPY);\n face(4, HAPPY);", "line 8: face(4, HAPPY): what stands behind" },
        { FACES_IN_CODE, "part(0, 9); lids(0.5); words(1.5);", "words(1.5): what stands behind" }, { FACES_IN_CODE, "lids(0.5);", "lids(0.5)" }, { FACES_IN_CODE, "before(\"a b\");", "before(\"a b\"): a name without a blank is needed there" }, { FACES_IN_CODE, "before(\"\");", "a name without a blank" }, { FACES_IN_CODE, "corners_left(1);", "it has no line \"part\"" },
        { FACES_IN_CODE, "vowels(UP, UP, UP, UP, UP, UP, UP, UP, UP);", "what stands behind \"vowels\"" }, { LOOK_IN_CODE, "leave(ALL, \"x\");", "line 5: leave(ALL, \"x\"): a line \"texture\" has to come before" }, { LOOK_IN_CODE, "texture(CLOTH); mend(EVEN, area(1, 2, 0, 4), \"x\");", "it has to say where" }, { LOOK_IN_CODE, "texture(CLOTH); leave(ALL, \"\");", "a line of words is needed" },
        { LOOK_IN_CODE, "texture(CLOTH); leave(ALL, \"a\\nmend\");", "a line of words is needed" }, { SHEET_IN_CODE, "dancer(ADA);", "line 5: dancer(ADA): a line \"outfit\" has to come before" }, { SHEET_IN_CODE, "outfit(DEFAULT); dancer(((struct who){ \"Nobody\" }));", "no dancer of this name" },
        { SHEET_IN_CODE, "outfit(DEFAULT); dancer(ADA); point(5, 1, \"x\");", "point(5, 1, \"x\"): this is beyond her place" }, { CLOTHES_IN_CODE, "piece(0, 4, \"x\");", "line 5: piece(0, 4, \"x\"): a piece has three numbers" }, { CLOTHES_IN_CODE, "outfit(\"x\"); outfit(\"y\");", "outfit(\"y\"): \"outfit\" stands here a second time" },
        { CLOTHES_IN_CODE, "outfit(\"x\");", "a line \"character\" is missing" },
    };
    char command[1024];
    for (int i = 0; i < _countof(WRONG); i++) {
        const char *name = ALL_FOUR[WRONG[i].which].name;
        put_code(WRONG[i].which, WRONG[i].call);
        check(compile_folder(HERE "\\one") == 0, WRONG[i].call);
        sprintf_s(command, sizeof command, "build\\tools\\into_code.exe --%s " HERE "\\one\\%s.c --same " HERE "\\one\\%s.c" WITH_DANCE, name, name, name);
        check(run(command) == 1 && strstr(said, WRONG[i].says), WRONG[i].says);
    }
    put_code(LOOK_IN_CODE, "texture(CLOTH); for (int i = 0; i < 1024; i++) leave(area(i, 0, 1, 1), \"x\");");
    check(compile_folder(HERE "\\one") == 0 && run("build\\tools\\into_code.exe --look " HERE "\\one\\look.c --same " HERE "\\one\\look.c") == 0, "code may count,");
    put_code(LOOK_IN_CODE, "texture(CLOTH); for (int i = 0; i < 1025; i++) leave(area(i, 0, 1, 1), \"x\");");
    check(compile_folder(HERE "\\one") == 0 && run("build\\tools\\into_code.exe --look " HERE "\\one\\look.c --same " HERE "\\one\\look.c") == 1 && strstr(said, "1024 are the most"), "but not to more than there may be");
    check(run("copy /y " HERE "\\one\\look.c " HERE "\\one\\sheet.c >nul & build\\tools\\into_code.exe --sheet " HERE "\\one\\sheet.c --same " HERE "\\one\\sheet.c" WITH_DANCE) == 1 && strstr(said, "has no \"the_sheet_says\""), "a look is not taken for a sheet");
    Sleep(20);                                               /* a moment later than the library, as somebody's change would be */
    put_file(HERE "\\one\\look.c", "x");
    check(run("build\\tools\\into_code.exe --look " HERE "\\one\\look.c --same " HERE "\\one\\look.c") == 1 && strstr(said, "changed after it was compiled"), "a file that was changed since is not taken as it was before");
}

/* ---- What lies in the project ---- */

static void of_each(const char *which, const char *format)    /* format: a command, with the file's path wherever there is a %s */
{
    char folder[MAX_PATH], command[2048], path[512];
    WIN32_FIND_DATAA found;
    strcpy_s(folder, sizeof folder, which);
    *(strrchr(folder, '\\') + 1) = 0;
    HANDLE search = FindFirstFileA(which, &found);
    for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = FindNextFileA(search, &found)) {
        if (found.cFileName[0] == '.') continue;
        sprintf_s(path, sizeof path, "%s%s", folder, found.cFileName);
        sprintf_s(command, sizeof command, format, path, path);
        const char *file = strstr(command, "dances\\"), *other = strstr(command, "outfits\\");
        sprintf_s(path, sizeof path, "%.*s", (int)strcspn(file ? file : other, " "), file ? file : other);
        if (GetFileAttributesA(path) == INVALID_FILE_ATTRIBUTES) continue;
        check(run(command) == 0 && strstr(said, "The same "), command);
    }
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
}

static void of_the_project(void)
{
    of_each("dances\\*", "build\\tools\\into_code.exe --faces %s\\faces.c --same %s\\faces.c");
    of_each("dances\\*", "build\\tools\\into_code.exe --look %s\\look.c --same %s\\look.c");
    of_each("dances\\*", "build\\tools\\into_code.exe --sheet %s\\sheet.c --same %s\\sheet.c");
    of_each("outfits\\*", "build\\tools\\into_code.exe --clothes %s\\clothes.c --same %s\\clothes.c");
    /* Faces that are still a text there: they become code that says the same. */
    system("rmdir /s /q " HERE "\\real 2>nul");
    CreateDirectoryA(HERE "\\real", NULL);
    WIN32_FIND_DATAA found;
    HANDLE search = FindFirstFileA("dances\\*.faces", &found);
    if (search == INVALID_HANDLE_VALUE) return;
    FindClose(search);
    char command[1024];
    sprintf_s(command, sizeof command, "build\\tools\\into_code.exe --faces dances\\%s --into " HERE "\\real\\faces.c", found.cFileName);
    check(run(command) == 0 && compile_folder(HERE "\\real") == 0, "the faces of the dance itself become code");
    sprintf_s(command, sizeof command, "build\\tools\\into_code.exe --faces dances\\%s --same " HERE "\\real\\faces.c", found.cFileName);
    check(run(command) == 0, "that says the same");
}

int main(void)
{
    begin();
    written_as_code();
    the_same();
    not_the_same();
    the_compiler_refuses();
    refused_when_read();
    of_the_project();
    printf("%d right, %d wrong\n", passed, failed);
    return failed > 0;
}
