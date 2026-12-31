/* test_wish_in_code.c: wish.exe stays open, and a wish that is written into a file with code, or that is only tried as a call, shows at the next call, without build.cmd; it makes of it what it makes of the same line in the text.
 * In:     build/tools/wish.exe; build/obj/code.txt, in which build.cmd says how code is compiled; three made-up dancers
 * Out:    ends with 0 if all is as it has to be */
#define OWN_FOLDER "wish_in_code"
#define PROGRAM "change"
#include "../2_change/made_up_moves.h"
#include "open_wish.h"

#define CODE_LINE "code build/tests/wish_in_code/stretch.c\n"
#define ARM "change 330-400 Lindverne left-arm turn "

static void put_file(const char *name, const char *words)
{
    FILE *file = fopen(name, "wb");
    if (!file) return;
    fputs(words, file);
    fclose(file);
}
static void put_code(const char *calls)
{
    char words[2048];
    sprintf_s(words, sizeof words, "#include \"names.h\"\n\n\nTHE_DANCE\n{\n%s}\n", calls);
    put_file(HERE_NARROW "\\stretch.c", words);
}
static int same_as_with(const char *tried, const char *lines)    /* what is written now in the code, with what is tried besides, and the same dance with these lines in the text */
{
    char words[1024];
    forget("coded"); forget("lined");
    sprintf_s(words, sizeof words, "%s --into " HERE_NARROW "\\out\\coded", tried);
    int right = wish(words) == 0;
    put_text(lines, "work.txt");
    right &= wish("--into " HERE_NARROW "\\out\\lined") == 0 && strstr(said, "nothing goes otherwise") != NULL;
    put_text(CODE_LINE, "work.txt");
    struct result a = carried("coded"), b = carried("lined");
    right &= same_dances(&a, &b) && !same_dances(&a, &as_it_was);
    free_result(&a);
    free_result(&b);
    return right;
}
static int left_over(const char *name)                       /* libraries and tried calls that nobody needs any more */
{
    WIN32_FIND_DATAA found;
    HANDLE search = FindFirstFileA(name, &found);
    int count = 0;
    for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = FindNextFileA(search, &found)) count++;
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    return count;
}

int main(void)
{
    make_them_move();
    put_file(HERE_NARROW "\\names.h", "#pragma once\n#include \"dance_words.h\"\nstatic const struct dancer LINDVERNE = { \"Lindverne\" }, ELDREDA = { \"Eldreda\" };\nSHAPE(FIST, \"fist\", four_fingers(80, 95), thumb(15, 40, 40, 65));\n");
    put_text(CODE_LINE, "work.txt");
    put_text("", "dance.txt");
    put_code("    turn(LINDVERNE, LEFT_ARM, frames(330, 400), about(LEFT, 10), ease(16, 14));\n");
    check(open_it(""), "it opens, and compiles what no build.cmd has compiled");
    put_code("    turn(LINDVERNE, LEFT_ARM, frames(330, 400), about(LEFT, 20), ease(16, 14));\n");
    check(wish("") == 0 && strstr(said, "compiling what stands in code took") && strstr(said, "by the lines: 33"), "a number that becomes another one in the code shows at the next call");
    check(wish("") == 0 && !strstr(said, "compiling") && strstr(said, "nothing goes otherwise"), "and is compiled only once");
    check(same_as_with("", ARM "20 left comes 16 goes 14\n"), "it is what the line in the text makes, to the last bit");
    put_code("    turn(LINDVERNE, LEFT_ARM, frames(330, 400), about(LEFFT, 20), ease(16, 14));\n");
    check(wish("") == 1 && strstr(said, "stretch.c(6)") && strstr(said, "LEFFT"), "what is wrong is said in the compiler's words, with its line");
    put_code("    turn(LINDVERNE, LEFT_ARM, frames(330, 400), about(LEFT, 170), ease(1, 1));\n");
    check(wish("") == 1 && strstr(said, "line 6 of stretch.c") && strstr(said, "too fast"), "a wish that cannot be is named by its file and line");
    put_code("    for (int i = 0; i < 2; i++) turn(LINDVERNE, LEFT_ARM, frames(330 + 40 * i, 370 + 40 * i), about(LEFT, 8 - 2 * i), ease(12, 12));\n");
    check(wish("") == 0 && same_as_with("", "change 330-370 Lindverne left-arm turn 8 left comes 12 goes 12\nchange 370-410 Lindverne left-arm turn 6 left comes 12 goes 12\n"), "code may count and calculate");
    put_code("    turn(LINDVERNE, LEFT_ARM, frames(330, 400), about(LEFT, 20), ease(16, 14));\n");
    check(wish("--line \"place(ELDREDA, HIPS, frames(330, 400), to(DOWN, 0.02), ease(16, 14)); turn(LINDVERNE, HEAD, frames(330, 400), about(UP, 9))\" --line \"turn(ELDREDA, HEAD, frames(330, 400), about(UP, 5));\"") == 0 && strstr(said, "compiling"), "calls are tried behind all others");
    check(wish("") == 0 && strstr(said, "frames that go otherwise"), "for this one time");
    check(same_as_with("--line \"turn(LINDVERNE, HEAD, frames(330, 400), about(UP, 9));\"", ARM "20 left comes 16 goes 14\nchange 330-400 Lindverne head turn 9\n"), "and are what the same line makes, to the last bit");
    check(wish("--line \"turn(LINDVERNE, HEAD, frames(330, 400), abuot(UP, 9));\"") == 1 && strstr(said, "tried_") && strstr(said, "abuot"), "what is wrong in one that is tried is said in the compiler's words");
    check(wish("--line \"stand(LINDVERNE, HEAD, frames(330, 400), clip('Nobody_Knows'), standing_in(frames(330, 340)));\"") == 1 && strstr(said, "Nobody_Knows"), "a ' does for a \", which a shell would keep");
    check(wish("--line \"turn(LINDVERNE, HEAD, frames(330, 400), about(UP, ?));\"") == 1 && strstr(said, "only behind --solve"), "a ? is for --solve alone");
    check(wish("--line \"turn(LINDVERNE, HEAD, frames(330, 400), about(UP, 9));\" --line \"change 330-400 Lindverne head turn 9\"") == 1 && strstr(said, "all as calls"), "calls and lines of the text are not mixed");
    put_text("", "work.txt");
    check(wish("--line \"turn(LINDVERNE, HEAD, frames(330, 400), about(UP, 9));\"") == 1 && strstr(said, "names no file with code"), "a text without any code has no names for a call");
    check(wish("--line \"change 330-400 Lindverne head turn 9\"") == 0, "and takes a line of its own");
    close_it();
    check(left_over("build\\dances\\wished\\stretch*") == 0 && left_over("build\\dances\\wished\\tried_*") == 0, "nothing of what was compiled is left behind");
    printf("%d right, %d wrong\n", passed, failed);
    return failed > 0;
}
