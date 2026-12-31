/* test_wish_in_code.c: wish.exe stays open, and a wish that is written into a file with code shows at the next call, without build.cmd; it makes of it what it makes of the same line in the text.
 * In:     build/tools/wish.exe; build/obj/code.txt, in which build.cmd says how code is compiled; three made-up dancers
 * Out:    ends with 0 if all is as it has to be */
#define OWN_FOLDER "wish_in_code"
#define PROGRAM "change"
#include "../2_change/made_up_moves.h"
#include "open_wish.h"

#define CODE_LINE "code build/tests/wish_in_code/stretch.c\n"
#define ARM "change 330-400 Lindverne left-arm turn "

static void put_code(const char *calls)
{
    FILE *file = fopen(HERE_NARROW "\\stretch.c", "wb");
    if (!file) return;
    fprintf(file, "#include \"dance_words.h\"\nstatic const struct who LINDVERNE = { \"Lindverne\" };\nTHE_DANCE\n{\n%s}\n", calls);
    fclose(file);
}
static int same_as_with(const char *lines)                   /* what is written now in the code, and the same dance with these lines in the text */
{
    forget("coded"); forget("lined");
    int right = wish("--into " HERE_NARROW "\\out\\coded") == 0;
    put_text(lines, "work.txt");
    right &= wish("--into " HERE_NARROW "\\out\\lined") == 0 && strstr(said, "nothing goes otherwise") != NULL;
    put_text(CODE_LINE, "work.txt");
    struct result a = carried("coded"), b = carried("lined");
    right &= same_dances(&a, &b) && !same_dances(&a, &as_it_was);
    free_result(&a);
    free_result(&b);
    return right;
}
static int left_over(void)                                   /* libraries that nobody needs any more */
{
    static const char *const OURS[] = { "build\\dances\\wished\\stretch*", "build\\dances\\wished\\whole*" };
    int count = 0;
    for (int i = 0; i < _countof(OURS); i++) {
        WIN32_FIND_DATAA found;
        HANDLE search = FindFirstFileA(OURS[i], &found);
        for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = FindNextFileA(search, &found)) count++;
        if (search != INVALID_HANDLE_VALUE) FindClose(search);
    }
    return count;
}

/* The same of a dance that is code altogether: somebody writes in one file of its folder. */
static void put_arm(int degrees, const char *axis)
{
    FILE *file = fopen(HERE_NARROW "\\whole\\arm.c", "wb");
    if (!file) return;
    fprintf(file, "#include \"names.h\"\nWISHES(arm)\n{\n    turn(LINDVERNE, LEFT_ARM, frames(330, 400), about(%s, %d), ease(16, 14));\n}\n", axis, degrees);
    fclose(file);
}
static void in_its_folder(void)
{
    static char code[1 << 16];
    put_text("", "dance.txt");
    system("if exist " HERE_NARROW "\\whole rd /s /q " HERE_NARROW "\\whole");
    check(run("build\\tools\\into_code.exe --whole --into " HERE_NARROW "\\whole --dance " HERE_NARROW "\\dance.txt") == 0, "the made-up dance becomes code");
    FILE *file = fopen(HERE_NARROW "\\whole\\names.h", "ab");
    if (file) { fputs("void wishes_of_arm(struct dance_asks *asks);\n", file); fclose(file); }
    file = fopen(HERE_NARROW "\\whole\\the_dance.c", "rb");
    code[file ? fread(code, 1, sizeof code - 1, file) : 0] = 0;
    if (file) fclose(file);
    char *dancer = strstr(code, "    dancer(");
    check(dancer != NULL, "with its dancers");
    if (dancer && (file = fopen(HERE_NARROW "\\whole\\the_dance.c", "wb")) != NULL) { fprintf(file, "%.*s    wishes(arm);\n%s", (int)(dancer - code), code, dancer); fclose(file); }
    put_arm(10, "LEFT");
    work_text = "whole";
    check(open_it(""), "a whole dance in code opens too, beside one that was carried over by a text");
    put_arm(20, "LEFT");
    check(wish("") == 0 && strstr(said, "compiling what stands in code took") && strstr(said, "by the lines: 33"), "a number in one of its files shows at the next call");
    check(wish("--into " HERE_NARROW "\\out\\whole") == 0, "and can be kept");
    struct result whole = carried("whole"), twenty = carried("twenty");
    check(same_dances(&whole, &twenty), "it is what the same line in a text makes, to the last bit");
    free_result(&whole);
    free_result(&twenty);
    check(wish("--line \"change 330-400 Lindverne left-arm turn 5 left comes 16 goes 14\"") == 0 && strstr(said, "by the lines: 33"), "a line can be tried behind all that the code wishes");
    check(wish("--line \"tempo 90\"") == 1 && strstr(said, "none that begins with"), "but nothing else");
    put_arm(20, "LEFFT");
    check(wish("") == 1 && strstr(said, "arm.c(4)") && strstr(said, "LEFFT"), "what is wrong is said with its file and line");
    put_arm(20, "LEFT");
    check(wish("") == 0, "and once it is right, it goes on");
    close_it();
    work_text = "work.txt";
}

int main(void)
{
    make_them_move();
    put_text(CODE_LINE, "work.txt");
    put_text("", "dance.txt");
    put_code("    turn(LINDVERNE, LEFT_ARM, frames(330, 400), about(LEFT, 10), ease(16, 14));\n");
    check(open_it(""), "it opens, and compiles what no build.cmd has compiled");
    put_code("    turn(LINDVERNE, LEFT_ARM, frames(330, 400), about(LEFT, 20), ease(16, 14));\n");
    check(wish("") == 0 && strstr(said, "compiling what stands in code took") && strstr(said, "by the lines: 33"), "a number that becomes another one in the code shows at the next call");
    check(wish("") == 0 && !strstr(said, "compiling") && strstr(said, "nothing goes otherwise"), "and is compiled only once");
    check(same_as_with(ARM "20 left comes 16 goes 14\n"), "it is what the line in the text makes, to the last bit");
    forget("twenty"); forget("whole");
    check(MoveFileA(HERE_NARROW "\\out\\lined", HERE_NARROW "\\out\\twenty"), "which is kept for later");
    put_code("    turn(LINDVERNE, LEFT_ARM, frames(330, 400), about(LEFFT, 20), ease(16, 14));\n");
    check(wish("") == 1 && strstr(said, "stretch.c(5)") && strstr(said, "LEFFT"), "what is wrong is said in the compiler's words, with its line");
    put_code("    turn(LINDVERNE, LEFT_ARM, frames(330, 400), about(LEFT, 170), ease(1, 1));\n");
    check(wish("") == 1 && strstr(said, "line 5 of stretch.c") && strstr(said, "too fast"), "a wish that cannot be is named by its file and line");
    put_code("    for (int i = 0; i < 2; i++) turn(LINDVERNE, LEFT_ARM, frames(330 + 40 * i, 370 + 40 * i), about(LEFT, 8 - 2 * i), ease(12, 12));\n");
    check(wish("") == 0 && same_as_with("change 330-370 Lindverne left-arm turn 8 left comes 12 goes 12\nchange 370-410 Lindverne left-arm turn 6 left comes 12 goes 12\n"), "code may count and calculate");
    close_it();
    in_its_folder();
    check(left_over() == 0, "nothing of what was compiled is left behind");
    printf("%d right, %d wrong\n", passed, failed);
    return failed > 0;
}
