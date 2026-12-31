/* test_tidy.c: into_code.exe --tidy lays the wishes of a file in columns, leaves all else as it is to the last byte, and with --check only says what is not tidy.
 * In:     build/tools/into_code.exe; made-up files
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HERE "build\\tests\\tidy\\"
#define TIDY "build\\tools\\into_code.exe --tidy "
enum { ROOM = 1 << 16 };

static int passed, failed;
static char said[ROOM];

static void check(int right, const char *what)
{
    if (right) { passed++; return; }
    failed++;
    printf("FAILED: %s\n  %.4000s\n", what, said);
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
    char whole[1024];
    sprintf_s(whole, sizeof whole, "\"%s >" HERE "said.txt 2>&1\"", command);
    const int code = system(whole);
    read_file(HERE "said.txt", said);
    return code;
}

/* Lines that stay as they are, as somebody may have written them. */
#define ABOVE \
    "/* wishes.c:   a remark   with  blanks, and turn(ADA,  HEAD, frames(1, 2)); in it */\n" \
    "#include \"dance.h\"\n" \
    "#define TWICE(who_) \\\n" \
    "    turn(who_, HEAD, frames(1, 2), about(UP,  5));\n" \
    "SHAPE(FIST,  \"fist\",  thumb(1, 2, 3, 4),  spread(3));\n" \
    "\n"
#define AMONG \
    "    /* What stands in a remark:\n" \
    "    turn(ADA, HEAD, frames(1, 2), about(UP,  5));\n" \
    "       ends here */\n" \
    "\n" \
    "    place(ADA,  HIPS, frames(100, 200),\n" \
    "        to(LEFT, 0.1, UP,  2), by(1));\n" \
    "    for (int i = 0, j = 1, k = 2; i < 4; i++)\n" \
    "    int  many = 3; many++;\n" \
    "    turn(ADA,  HEAD, frames(1, 2), about(UP, 5)); turn(ADA,  HEAD, frames(1, 2), about(UP, 5));\n" \
    "    turn(ADA,  /* why */ HEAD, frames(1, 2), about(UP, 5));\n" \
    "    turn(ADA,  HEAD, frames(1, 2), about(UP, 5));   /* a remark that\n" \
    "       goes on */\n" \
    "#define BOTH(who_) \\\n" \
    "    turn(who_,  HEAD, frames(1, 2), about(UP, 5)); \\\n" \
    "    turn(who_,  HEAD, frames(1, 2), about(UP, 5));\n" \
    "    a_name_that_is_longer_than_any(ADA,  HEAD);\n" \
    "    done(a remark,  and  no, call);\n" \
    "    done(done(turn(ADA,  HEAD, frames(1, 2), about(UP, 5))));\n"

static const char AS_WRITTEN[] = ABOVE
    "WISHES(one)\n{\n"
    "    turn(ADA, HEAD, frames(2896, 2913), about(LEFT, -4), ease(6, 11));\n"
    AMONG
    "    fingers( ALL ,RIGHT_HAND,frames(2940, 3038),ELL,ease(10, 12) );   /* the  owner:  \"flat\", */\n"
    "    fingers(dancers(ADA, BEATRICE), HANDS, frames(3285, 3318), FIST, ease(12, 13)); // so,  too\n"
    "    turn(ADA, parts(CHEST, HEAD, ARMS), frames(1, 2), about(LEFT, 14));\n"
    "    turn(ADA, HEAD, between(beat(33, 1), beat(34, 2.5)), about(LEFT, 14),   by(1));\n"
    "\tsoft_knees\t(ALL, LEGS,\tframes(2961, 3349), 4.5);\n"
    "    moving_hold(BEATRICE, BODY, 12);\n"
    "    later(ADA, HEAD, 7, 3);\n"
    "    turn(ADA, HEAD, A_MOVE_WITH_A_LONG_NAME, about(UP, 5));\n"
    "    through(ADA, LEFT_ARM, frames(1, 90), table(\"a,  b)  \\\"(;.txt\"),  goes(4));\n"
    "    done(place(ADA, BODY, frames(3200, 3329), to(FRONT, 0.05), ease(60, 30)));\n"
    "    done (  place(BEATRICE,BODY,frames(3200, 3329),to(FRONT, 0.05)) );  /* and this */\n"
    "    held(ADA, LEFT_ARM, frames(1, 90));\n"
    "    if (many) {\n"
    "        turn(ADA, HEAD, frames(1, 90), about(UP, many * (2 + 1)));\n"
    "    }\n"
    "}\n";
/* The longest are moving_hold, BEATRICE, RIGHT_HAND and frames(2896, 2913). Two wishes are done, so the others stand as far right as those do behind done(, and a wish begins four blanks in for each brace that it stands in. */
static const char AS_TABLE[] = ABOVE
    "WISHES(one)\n{\n"
    "         turn       (ADA,      HEAD,       frames(2896, 2913), about(LEFT, -4), ease(6, 11));\n"
    AMONG
    "         fingers    (ALL,      RIGHT_HAND, frames(2940, 3038), ELL, ease(10, 12));   /* the  owner:  \"flat\", */\n"
    "         fingers    (dancers(ADA, BEATRICE), HANDS, frames(3285, 3318), FIST, ease(12, 13)); // so,  too\n"
    "         turn       (ADA,      parts(CHEST, HEAD, ARMS), frames(1, 2), about(LEFT, 14));\n"
    "         turn       (ADA,      HEAD,       between(beat(33, 1), beat(34, 2.5)), about(LEFT, 14), by(1));\n"
    "         soft_knees (ALL,      LEGS,       frames(2961, 3349), 4.5);\n"
    "         moving_hold(BEATRICE, BODY,       12);\n"
    "         later      (ADA,      HEAD,       7,                  3);\n"
    "         turn       (ADA,      HEAD,       A_MOVE_WITH_A_LONG_NAME, about(UP, 5));\n"
    "         through    (ADA,      LEFT_ARM,   frames(1, 90),      table(\"a,  b)  \\\"(;.txt\"), goes(4));\n"
    "    done(place      (ADA,      BODY,       frames(3200, 3329), to(FRONT, 0.05), ease(60, 30)));\n"
    "    done(place      (BEATRICE, BODY,       frames(3200, 3329), to(FRONT, 0.05)));  /* and this */\n"
    "         held       (ADA,      LEFT_ARM,   frames(1, 90));\n"
    "    if (many) {\n"
    "             turn       (ADA,      HEAD,       frames(1, 90),      about(UP, many * (2 + 1)));\n"
    "    }\n"
    "}\n";
static const char NO_WISHES[] = "/* WISHES(two) */\nTHE_WHOLE_DANCE\n{\n    mark(ADA,  1, -0.85);\n    foot(ADA, LEFT_FOOT,  frames(1, 2), STANDS);\n}\n";
static const char TIDY_ALREADY[] = "THE_DANCE\n{\n    turn(ADA, HEAD, frames(1, 90), about(UP, 5));\n    held(ADA, ARMS, frames(1, 9));\n}\n";    /* none is done: no room is kept for done( */

/* Without blanks, but for those in quotes and remarks, which are the same in both and stand in the same order. */
static void no_blanks(const char *from, char *to)
{
    for (; *from; from++) if (*from != ' ' && *from != '\t') *to++ = *from;
    *to = 0;
}

static void begin(void)
{
    CreateDirectoryA("build\\tests\\tidy", NULL);
    CreateDirectoryA("build\\tests\\tidy\\folder", NULL);
    put_file(HERE "folder\\1.c", AS_WRITTEN);
    put_file(HERE "folder\\2.c", TIDY_ALREADY);
    put_file(HERE "folder\\the_dance.c", NO_WISHES);
    put_file(HERE "folder\\names.h", "THE_DANCE { turn(ADA,  HEAD, 1, 2); }\n");
}

static void only_looked_at(void)
{
    static char now[ROOM];
    check(run(TIDY "--check " HERE "folder") == 1 && strstr(said, "folder\\1.c is not tidy") && !strstr(said, "2.c") && !strstr(said, "the_dance.c"), "--check ends with 1 and names what is not tidy, and that alone");
    read_file(HERE "folder\\1.c", now);
    check(!strcmp(now, AS_WRITTEN), "and writes nothing");
    check(run(TIDY "--check " HERE "folder\\2.c") == 0, "a file that is tidy already passes");
}

static void laid_in_columns(void)
{
    static char now[ROOM], one[ROOM], other[ROOM];
    FILETIME before = { 0 }, after = { 0 };
    HANDLE file = CreateFileA(HERE "folder\\2.c", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    GetFileTime(file, NULL, NULL, &before);
    CloseHandle(file);
    const int ended = run(TIDY HERE "folder");
    check(ended == 0 && strstr(said, "folder\\1.c is tidy now"), "a folder is laid in columns");
    read_file(HERE "folder\\1.c", now);
    strcpy_s(said, sizeof said, now);
    check(!strcmp(now, AS_TABLE), "every wish stands in the columns, and all else as it stood");
    no_blanks(AS_WRITTEN, one);
    no_blanks(now, other);
    check(!strcmp(one, other), "only blanks are others");
    read_file(HERE "folder\\the_dance.c", now);
    check(!strcmp(now, NO_WISHES), "a file without wishes stays as it is");
    read_file(HERE "folder\\2.c", now);
    check(!strcmp(now, TIDY_ALREADY), "and so does one that is tidy");
    file = CreateFileA(HERE "folder\\2.c", GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, 0, NULL);
    GetFileTime(file, NULL, NULL, &after);
    CloseHandle(file);
    check(!CompareFileTime(&before, &after), "which is not even written, so that its library is not older than it");
    check(run(TIDY "--check " HERE "folder") == 0, "what was laid in columns is tidy");
    run(TIDY HERE "folder\\1.c");
    read_file(HERE "folder\\1.c", now);
    check(!strcmp(now, AS_TABLE), "tidy twice is tidy once");
}

static void refused(void)
{
    check(run(TIDY HERE "nobody.c") == 1 && strstr(said, "is not there"), "a file that is not there");
    check(run(TIDY HERE "folder\\the_dance.c") == 1 && strstr(said, "no wishes"), "a file without wishes, if it is asked for by itself");
    check(run(TIDY) == 1 && strstr(said, "--tidy <"), "without a file it says how it is called");
    check(run(TIDY "--chekc " HERE "folder") == 1 && strstr(said, "--tidy <"), "and so with a word that it does not know");
}

int main(void)
{
    begin();
    only_looked_at();
    laid_in_columns();
    refused();
    printf("%d right, %d wrong\n", passed, failed);
    return failed > 0;
}
