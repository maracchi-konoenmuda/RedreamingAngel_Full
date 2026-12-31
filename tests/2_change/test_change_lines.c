/* test_change_lines.c: the lines "change" of a dance's text: how they name frames, dancers and parts, what is said of a wrong one, and what the other steps do with them.
 * In:     build/tools/change.exe, build/tools/carry.exe and build/tools/clear.exe, and made-up dancers
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "change_lines"
#define MOST_POINTS 128
#define MORE_PARTS { "Long skirt", SKIRT, 0 }, { "Left sleeve", FOREARM, 0 }, { "Left glove", HAND, 0 }, { "Right sleeve", FOREARM + RIGHT, 0 }, { "Right glove", HAND + RIGHT, 0 }    /* without these clear.exe has nothing to do */
#include "made_up_moves.h"

static void hang_clothes(void)
{
    for (int part = FACE + 1, k; part <= FACE + 5; part++) for (k = 0; k < (part == FACE + 1 ? MOST_POINTS : 48); k++) {
        struct hung *on = &PARTS[part];
        double round = k * PI / 4, along = (double)(k / 8) / (part == FACE + 1 ? 15 : 5), wide = part == FACE + 1 ? 0.2 : 0.03;
        struct place middle = part == FACE + 1 ? (struct place){ 0, 0.6 + 0.6 * along, 0 } : sum(BODY[on->bone >= OF_LEFT ? on->bone - RIGHT : on->bone].at, by((struct place){ -0.8, -0.6, 0 }, 0.12 * along));
        if (on->bone >= OF_LEFT && part > FACE + 1 && on->bone != SKIRT) middle.x = -middle.x;
        on->at[on->count++] = sum(middle, (struct place){ wide * sin(round), 0, wide * cos(round) });
    }
}

static int come_to_the_same(const char *lines, const char *others)
{
    struct result a = changed(lines, "one"), b = changed(others, "other");
    int same = same_dances(&a, &b) && !same_dances(&a, &as_it_was);
    free_result(&a);
    free_result(&b);
    return same;
}

static void when_and_who(void)
{
    /* At 120 beats a minute a beat takes 30 frames, and bar 1 begins at frame 30. */
    check(come_to_the_same("change 3.2-4.4.5 all chest turn 10\n", "change 300-495 all chest turn 10\n"), "bars, beats and tenths of a beat stand for frames");
    check(come_to_the_same("change 300-480 Eldreda,Dracaene chest,head turn 10\n", "change 300-480 Eldreda chest,head turn 10\nchange 300-480 Dracaene chest,head turn 10\n"), "names with a comma between them stand for each of them");
    check(come_to_the_same("change 300-480 all arms place up 0.03\n", "change 300-480 all left-arm,right-arm place up 0.03\n"), "arms stand for both arms");
    check(come_to_the_same("change 290-480 all body time 330-390 to 336-396\n", "change 290-480 all body time 3.3-4.1 to 3.3.2-4.1.2\n"), "time understands bars and beats, tenths of a beat too");
    check(come_to_the_same("change 290-480 all body later 6 at 330\nchange 290-480 all arms earlier 4 at 360-390\n", "change 290-480 all body later 6 at 3.3\nchange 290-480 all arms earlier 4 at 3.4-4.1\n"), "and so do later and earlier");
    check(come_to_the_same("change 300-480 all chest turn 10 by 0.5 comes 30\n", "change   300-480\tall  chest turn 10 comes 30 by 0.5\n"), "it does not matter where the options stand, or how many blanks");
}

/* At 156 beats a minute a beat takes 23.08 frames, so hardly any begins with one. The nearest frame counts. */
static void beats_between_frames(void)
{
    tempo = "156";
    check(come_to_the_same("change 3.2-4.4.5 all chest turn 10\n", "change 238-388 all chest turn 10\n"), "a beat within a frame stands for the nearest: 237.7 and 387.7");
    check(come_to_the_same("change 3.1-5.1 all chest turn 10\n", "change 215-399 all chest turn 10\n"), "and the beginnings of bars too: 214.6 and 399.2");
    tempo = "120";
}

static void wrong_lines(void)
{
    static const struct { const char *line, *says; } WRONG[] = {
        { "change 300-480 Nobody body turn 10\n", "no dancer" }, { "change 300-480 all wings turn 10\n", "the part has to be" }, { "change 480-300 all body turn 10\n", "change needs when" },
        { "change \"Fly away\" all body turn 10\n", "no move that is called so" }, { "change 300-480 all body turn 10 by 7\n", "by needs" }, { "change 300-480 all body turn 10 comes soon\n", "comes and goes need" },
        { "change 300-480 all body turn 10 about here\n", "about needs" }, { "change 300-480 all body\n", "change needs when" }, { "change 300-480 all body turn 10 comes 100 goes 100\n", "longer to come and to go" },
        { "change 300-480 all body size 1.2 about key\n", "need a written move" }, { "change 3.7-4.1 all body turn 10\n", "change needs when" }, { "change 290-480 all body place left 0.1 about 335\n", "line 23: place does not go by a pose, so that about says nothing here" },
        { "change 290-480 all arms arc 1.2 about 335\n", "arc does not" }, { "change 290-480 all body later 6 at 335 about 340\n", "later does not" }, { "change 290-480 all body place left 0.1 about key\n", "place does not" },
        { "change \"Step to the side\" all body place left 0.1 about key\n", "place does not" }, { "change 290-480 Eldreda body take 300-490 about 335\n", "take does not" }, { "changed 300-480 by hand\n", "written by change.exe alone" },
    };
    for (int i = 0; i < _countof(WRONG); i++) check(refused(WRONG[i].line, WRONG[i].says) && strstr(said, "line 23"), WRONG[i].line);
}

/* A dance of three dancers has many: the first six sections of ReDreaming Angel asked for more than 1024. */
static void many_lines(void)
{
    enum { MOST = 4096, LETTERS = 64 };
    static const char ONE[] = "change 300-480 Eldreda head turn 0.01\n";
    static char lines[(MOST + 1) * LETTERS];
    size_t end = 0;
    for (int i = 0; i < MOST; i++) end += (size_t)sprintf_s(lines + end, sizeof lines - end, "%s", ONE);
    check(come_to_the_same(lines, "change 300-480 Eldreda head turn 40.96\n"), "a dance may have 4096 changes, and every one of them counts");
    sprintf_s(lines + end, sizeof lines - end, "%s", ONE);
    check(refused(lines, "4096 are the most"), "and one more is said to be too many");
}

/* ---- What the other steps do with them ---- */

static int run_program(const char *program, const char *dance, const char *options, const char *into)
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"(if exist " HERE_NARROW "\\out\\%s rd /s /q " HERE_NARROW "\\out\\%s) & build\\tools\\%s.exe --data " HERE_NARROW " --dance " HERE_NARROW "\\%s --into " HERE_NARROW "\\out\\%s %s >" HERE_NARROW "\\said.txt 2>&1\"", into, into, program, dance, into, options);
    int code = system(command);
    FILE *file = fopen(HERE_NARROW "\\said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}
static int text_has(const char *into, const char *line)
{
    char folder[64];
    sprintf_s(folder, sizeof folder, "out\\%s", into);
    struct bytes text = read_bytes(folder, "dance.txt");
    int has = text.at && strstr((char *)text.at, line) != NULL;
    free(text.at);
    return has;
}

static void other_steps(void)
{
    static const char LINE[] = "change 300-480 all chest turn 10\n";
    struct result r = changed(LINE, "changed");
    free_result(&r);
    check(run_program("clear", "out\\changed\\dance.txt", "Two", "cleared") == 0 && text_has("cleared", LINE) && text_has("cleared", "changed    270-509 ") && text_has("cleared", "changed-by 300-480 all chest turn 10"), "clearing hands on what is asked for, and what is in the dance");
    check(run_program("change", "out\\cleared\\dance.txt", "Two", "again") == 0 && strstr(said, "taken out first"), "a dance that was cleared after a change can be changed again");
    struct result again = carried("again"), once = carried("changed");
    check(same_dances(&again, &once), "and that too is worked out from the dance before any change");
    free_result(&again);
    free_result(&once);
    check(run_program("carry", "out\\changed\\dance.txt", "Two", "carried") == 0 && text_has("carried", LINE), "carrying over hands on what is asked for");
    check(!text_has("carried", "changed "), "but frames that are carried over anew hold no change any more, and the text says so");
    check(run_program("carry", "out\\changed\\dance.txt", "--frames 270-400 Two", "half") == 0 && text_has("half", "changed    401-509 ") && text_has("half", "changed-by 401-480 all chest turn 10") && !text_has("half", " 270-509 "), "and of those that stay it still says what is in them");
}

int main(void)
{
    hang_clothes();
    make_them_move();
    when_and_who();
    beats_between_frames();
    wrong_lines();
    many_lines();
    other_steps();
    printf("%d right, %d wrong\n", passed, failed);
    return failed != 0;
}
