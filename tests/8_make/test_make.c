/* test_make.c: has sections of a made-up dance made anew, with steps that only say what they were asked for, and looks at which came after which, and at what is left.
 * In:     build/make.exe. This program itself plays the steps: it lies beside a second make.exe under their names
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#include <windows.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HERE "build\\tests\\make"
#define DATA HERE "\\data"
#define DANCE_TEXT DATA "\\dance.txt"
#define INTO DATA "\\8_carried_over\\"

/* ---- What plays a step ---- */

static const char *option_of(int count, char **word, const char *name) { for (int i = 1; i + 1 < count; i++) if (!strcmp(word[i], name)) return word[i + 1]; return NULL; }
static int is_said(int count, char **word, const char *name) { for (int i = 1; i < count; i++) if (!strcmp(word[i], name)) return 1; return 0; }
static void read_all(const char *path, char *to, size_t room)
{
    FILE *file = fopen(path, "rb");
    to[file ? fread(to, 1, room - 1, file) : 0] = 0;
    if (file) fclose(file);
}

/* What the steps say that somebody has to know. The fourth and all after it would else be left out as usual. */
static const char *const MATTERS[] = {
    "STILL TOO DEEP: an arm", "at frame 1 NOTHING is joined", "their faces stay as they are", "right to right, but for up to 2.0 cm", "they come in 5 frames later than the section begins",
    "they go out 5 frames before it ends", "the face was another one after these frames", "HER LEFT HAND FALLS SHORT by up to 4 cm", "HER LEFT FOOT SLIDES by up to 9 cm",
};

/* Adds what it was asked for to the list of all steps, and its name to the text that it hands on. */
static int play(const char *name, int count, char **word)
{
    static char text[1 << 16];
    char fails[32], path[MAX_PATH];
    const char *into = option_of(count, word, "--into"), *dance = option_of(count, word, "--dance"), *frames = option_of(count, word, "--frames"), *reading = option_of(count, word, "--reading");
    FILE *list = fopen(HERE "\\list.txt", "ab");
    fprintf(list, "%s%s%s%s%s%s%s%s [%s]%s\n", name, frames ? " " : "", frames ? frames : "", is_said(count, word, "--chest") ? " chest" : "", is_said(count, word, "--inside") ? " inside" : "", is_said(count, word, "--earlier") ? " earlier" : "",
            reading ? " by " : "", reading && strrchr(reading, '\\') ? strrchr(reading, '\\') + 1 : "", word[count - 1], getenv("DANCE_IS_PASSED_ON") ? "" : " kept");
    fclose(list);
    read_all(HERE "\\fails.txt", fails, sizeof fails);
    printf("%s: frames %s\n  what %s did\n  and more\n  and more\n  and more\n", word[count - 1], !strcmp(name, "carry") ? "110 to 230" : "0 to 0", name);
    for (int i = 0; i < _countof(MATTERS); i++) printf("  %s\n", MATTERS[i]);
    if (!strcmp(name, "check")) { printf("ok            Soles\n    the most is 0\n2 FAULTS      Jumps\n    at frame 7\nThere are faults: look at these places.\n"); if (!strcmp(fails, "press and check")) printf("the eyes are shut.\n"); return strstr(fails, name) ? 3 : 1; }
    if (!strcmp(name, "press") && !strncmp(fails, name, strlen(name))) { printf("the flesh is on fire.\n"); return 1; }
    if (!into) return 0;
    const char *nth = strrchr(into, '\\') + 1;
    sprintf_s(path, sizeof path, "%.*s%d", (int)(nth - into), into, atoi(nth) - 2);    /* what the one before the last made */
    if (atoi(nth) > 2 && GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) { printf("too much lies on the way.\n"); return 1; }
    CreateDirectoryA(!strcmp(fails, name) ? strcat(strcpy(path, into), ".part") : into, NULL);
    if (!strcmp(fails, name)) { printf("the clothes are on fire.\n"); return 1; }
    read_all(dance, text, sizeof text);
    sprintf_s(path, sizeof path, "%s\\%s", into, strrchr(dance, '\\') + 1);
    FILE *file = fopen(path, "wb");
    if (!file) { printf("cannot write %s\n", path); return 1; }
    fprintf(file, "%s# %s\n", text, name);
    fclose(file);
    return 0;
}

/* ---- The tests ---- */

static int passed, failed;
static char said[1 << 16], list[1 << 16];
static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; the steps were:\n%s\nand it said:\n%s\n", what, list, said); }
}

static const char USUAL[] = "section 1-2 open One\nsection 3-4 okayish Two\nsection 5-6 accepted Three\nsection 7-8 way-out-open Four\nsection 9-10 open Five\n"    /* 240 frames each, from 0 on */
                            "reading 0-479 0 r o\nreading 900-959 0 r o\nreading 960-1100 0 r o\n";
static void write_text(const char *lines, const char *clips)
{
    FILE *file = fopen(DANCE_TEXT, "wb");
    fprintf(file, "name Made up\nsong s\nvideo v\ntempo 120\nbeats 4\nfirst-bar 0\nbegins 0\nstudio c\n%sdancer One\nmark 0 0\noutline 1\nfile a.character\ndance d/One.dance\n%s", lines, clips);
    fclose(file);
}
static int is_there(const char *path) { return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES; }
static void clear_results(void) { system("if exist " DATA "\\8_carried_over rd /s /q " DATA "\\8_carried_over"); }
static int make(const char *words)
{
    char command[1024];
    DeleteFileA(HERE "\\list.txt");
    sprintf_s(command, sizeof command, "\"" HERE "\\make.exe --data " DATA " --dance " DANCE_TEXT " %s >" HERE "\\said.txt 2>&1\"", words);
    int code = system(command);
    read_all(HERE "\\said.txt", said, sizeof said);
    read_all(HERE "\\list.txt", list, sizeof list);
    return code;
}
static int fails_at(const char *step) { FILE *file = fopen(HERE "\\fails.txt", "wb"); fputs(step, file); fclose(file); return 1; }
static int folders(void)    /* how many lie beside each other where the results go */
{
    WIN32_FIND_DATAA found;
    int count = 0;
    HANDLE search = FindFirstFileA(INTO "*", &found);
    if (search == INVALID_HANDLE_VALUE) return 0;
    do count += found.cFileName[0] != '.'; while (FindNextFileA(search, &found));
    FindClose(search);
    return count;
}

static void one_section(void)
{
    char text[1 << 13];
    write_text(USUAL, "clips c\n");
    clear_results();
    check(make("Two") == 0, "a section is made anew by one command");
    check(!strcmp(list, "carry earlier [Two]\nweigh 110-230 [Two]\nclear 110-230 chest [Two]\nswing [Two]\nclear [Two]\njoin inside [Two] kept\ncheck [Two] kept\n"),
          "step after step, by the readings that the text names; the chest once, and only where it was carried over; all but the result only passed on");
    read_all(INTO "Two, made anew\\dance.txt", text, sizeof text);
    check(strstr(text, "# carry\n# weigh\n# clear\n# swing\n# clear\n# join\n") != NULL, "each begins with what the one before it made");
    check(folders() == 1 && is_there(INTO "Two, made anew\\said.log"), "of all that was on the way nothing is left but what the steps said");
    check(strstr(said, "carries over ... ") && strstr(said, " s\r\n") && strstr(said, "what swing did") && strstr(said, "... and 1 more line"), "it says of each step what it did in short, and how long it took");
    for (int i = 0; i < _countof(MATTERS); i++) check(strstr(said, MATTERS[i]) != NULL, MATTERS[i]);    /* in the words of the steps themselves, from src/shared/said_words.h */
    const char *took = strstr(said, "How long each step took:");
    check(took && strstr(took, "has hair and clothes swing") && strstr(took, "the check") && strstr(took, " s, in 2 times"), "and at last how long all of a kind took together");
    check(strstr(said, "2 FAULTS") && strstr(said, "at frame 7") && !strstr(said, "Soles"), "and of the check what is beyond a limit");
    check(strstr(said, "Two, made anew\\dance.txt\"") != NULL, "and how to see it");
    check(make("Two") != 0 && strstr(said, "nothing is written over") && !list[0], "nothing is written over");
}

static void with_wishes(void)
{
    char text[1 << 14];
    sprintf_s(text, sizeof text, "%schange 300-400 all body turn 5\n", USUAL);
    write_text(text, "clips c\n");
    clear_results();
    check(make("Two") == 0 && !strncmp(list, "carry earlier [Two] kept\nchange [Two]\nweigh [Two]\nclear 110-230 chest [Two]\n", 72), "what is wished for a section is carried out before the clothes");
    check(folders() == 2 && is_there(INTO "Two, made anew, before the changes\\dance.txt") && strstr(said, "before the changes"), "the dance before the changes is kept, as they are always worked out from there");
    clear_results();
    check(make("One") == 0 && !strstr(list, "change"), "a wish for another section does nothing");
    write_text(USUAL, "");
    clear_results();
    check(make("One") == 0 && !strstr(list, "chest"), "without a dancer's own clips no chest goes along");
}

static void what_stays(void)
{
    write_text(USUAL, "clips c\n");
    clear_results();
    check(make("Three") != 0 && strstr(said, "accepted") && !list[0], "a section that is accepted is not made anew");
    check(make("Four") == 0 && !strncmp(list, "clear 900-959 [Four]\nswing 900-959 [Four]\nclear 900-959 [Four]\njoin 900-959 inside [Four]", 80), "of one whose way out alone is open only that is touched, and never its chest a second time");
    check(strstr(said, "720 to 899 are accepted, and stay") && strstr(said, "to carry something over takes 100 frames"), "and what stays is told, with the reason");
    clear_results();
    check(make("Five") == 0 && strstr(list, "clear 110-230 chest [Five]\nclear [Five]\nswing [Five]") && strstr(said, "from 1101 to 1199: no reading"), "where a part is not carried over its arms are looked after all the same");
    check(make("Six") != 0 && strstr(said, "Six"), "a section that is not there is refused");
}

static void all_of_them(void)
{
    static const char *const ORDER[] = { "carry earlier [One]", "join inside [One]\n", "carry earlier [Two]", "join inside [Two]\n", "clear 900-959 [Four]", "join 900-959 inside [Four]\n", "carry earlier [Five]", "join inside [Five]\n", "clear 0-479 [One]\nclear 900-1199 [Four] kept\n", "check [all]" };
    clear_results();
    check(make("all") == 0, "the whole dance can be made anew");
    const char *at = list;
    for (int i = 0; i < _countof(ORDER) && at; i++) at = strstr(at, ORDER[i]);
    check(at && !strstr(list, "[Three]") && strstr(said, "Three: all of it is accepted"), "section by section in the order of the song, but for what is accepted; and at last the arms across the borders");
    check(folders() == 1 && is_there(INTO "made anew\\dance.txt"), "with one result");
}

static void reading_anew(void)
{
    clear_results();
    check(make("--read Two") == 0 && !strncmp(list, "read [Two] kept\ncarry by Two, made anew, read again [Two]\n", 57), "the video is read anew if that is asked for, into a folder of its own, and what came of it is carried over");
    check(folders() == 2 && is_there(INTO "Two, made anew, read again") && strstr(said, "Two, made anew, read again"), "and the reading is kept, and it says where");
}

/* Frames that go better than their reading, as many tries by hand went into them. */
static void better_than_read(void)
{
    char text[1 << 13];
    sprintf_s(text, sizeof text, "%sbetter-than-read 240-600\n", USUAL);
    write_text(text, "clips c\n");
    clear_results();
    check(make("Two") == 0 && !strncmp(list, "clear [Two]\nswing [Two]\nclear [Two]\njoin inside [Two] kept\n", 58), "where the dance goes better than its reading nothing is carried over, and all else is done");
    check(strstr(said, "from 240 to 479") && strstr(said, "better than their reading") && strstr(said, "--by-reading"), "it says so, and by which option it is carried over all the same");
    clear_results();
    check(make("--by-reading Two") == 0 && !strncmp(list, "carry earlier [Two]\n", 20), "with that option it is");
    clear_results();
    check(make("--read Two") == 0 && strstr(list, "carry by"), "and so it is if the video is read anew");
    sprintf_s(text, sizeof text, "%sbetter-than-read 300-479\n", USUAL);
    write_text(text, "clips c\n");
    clear_results();
    check(make("Two") == 0 && !strstr(list, "carry") && strstr(said, "from 240 to 299") && strstr(said, "to carry something over takes 100 frames"), "what is left of the section beside them may be too short");
    sprintf_s(text, sizeof text, "%sbetter-than-read 400-479\n", USUAL);
    write_text(text, "clips c\n");
    clear_results();
    check(make("Two") == 0 && !strncmp(list, "carry 240-399 earlier [Two]\n", 28), "or is carried over by itself");
    sprintf_s(text, sizeof text, "%sbetter-than-read 400\n", USUAL);
    write_text(text, "clips c\n");
    check(make("Two") != 0 && strstr(said, "better-than-read needs"), "a line without its frames is refused");
    write_text(USUAL, "clips c\n");
}

/* A line that reaches over a border can be carried out only if both sections are made anew together. */
static void tied_together(void)
{
    static const char TIED[] = "carry 0-479 earlier [One] kept\nchange 0-479 [One]\nweigh 0-479 [One]\nclear 110-230 chest [One]\nswing 0-479 [One]\nclear 0-479 [One]\njoin 0-479 inside [One] kept\ncheck [One] kept\ncheck [Two] kept\n";
    char text[1 << 14];
    sprintf_s(text, sizeof text, "%schange 200-300 all body turn 5\n", USUAL);
    write_text(text, "clips c\n");
    clear_results();
    check(make("Two") == 0 && !strcmp(list, TIED), "sections that a line ties together are made in one stretch, and each is checked");
    check(strstr(said, "One to Two") && strstr(said, "are made together") && is_there(INTO "Two, made anew\\dance.txt"), "it says so, and the result bears the name that was asked for");
    clear_results();
    check(make("One") == 0 && !strcmp(list, TIED), "whichever of them is asked for");
    clear_results();
    check(make("--read One") == 0 && strstr(list, "read [One] kept\ncarry by One, made anew, read again [One]\nread [Two] kept\ncarry by One, made anew, read again 2 [Two] kept\nchange 0-479 [One]\nweigh 0-479 [One]\nclear 110-230 chest [One]\n") == list, "the video is read anew for one after the other, and each is carried over before the change to all of them");
    clear_results();
    const char *once = make("all") == 0 ? strstr(list, "change") : NULL;
    check(once && !strncmp(list, TIED, 100) && !strstr(once + 1, "change") && strstr(list, "carry earlier [Five]"), "of the whole dance too, and only once");
    sprintf_s(text, sizeof text, "%schange 400-500 all body turn 5\nchange 60-239 all body turn 5\n", USUAL);
    write_text(text, "clips c\n");
    clear_results();
    check(make("Two") == 0 && !strstr(list, "[One]") && !strstr(list, "[Three]"), "one that is accepted is tied to nothing, and neither is one that a line only touches");
    write_text(USUAL, "clips c\n");
}

/* What lies there from another run, or belongs to one that is at work, is nobody's to delete. */
static void what_others_left(void)
{
    static const char *const LEFT[] = { "made anew.part", "made anew, before the changes 2", "made anew, before the changes 2.part", "made anew, on the way" };
    char text[1 << 14], path[MAX_PATH];
    sprintf_s(text, sizeof text, "%schange 100-200 all body turn 5\nchange 300-400 all body turn 5\n", USUAL);
    write_text(text, "clips c\n");
    for (int i = 0; i < _countof(LEFT); i++) {
        clear_results();
        CreateDirectoryA(DATA "\\8_carried_over", NULL);
        sprintf_s(path, sizeof path, INTO "%s", LEFT[i]);
        CreateDirectoryA(path, NULL);
        check(make("all") != 0 && strstr(said, LEFT[i]) && !list[0], "it begins only if every folder that it will need is free");
        check(is_there(path) && folders() == 1, "and deletes nothing that it has not made");
    }
    clear_results();
    write_text(USUAL, "clips c\n");
}

/* Flesh that gives way lies beside the dance, and is worked out for all of it once the result is there. */
static void flesh_gives_way(void)
{
    char text[1 << 13];
    sprintf_s(text, sizeof text, "clips c\nchest-gives 0.06\ndancer Two\nmark 1 0\noutline 2\nfile b.character\ndance d/Two.dance\n");    /* the last one's does not, and that counts for her alone */
    write_text(USUAL, text);
    clear_results();
    check(make("Two") == 0 && strstr(list, "join inside [Two] kept\npress [all] kept\ncheck [Two] kept\n"), "where a dancer's text says so flesh gives way, in all of the dance, after the last step and before the check");
    const char *took = strstr(said, "How long each step took:");
    check(took && strstr(took, "has flesh give way") && strstr(said, "The dance has flesh give way ..."), "it says so, and how long it took");
    clear_results();
    check(make("all") == 0 && strstr(list, "press [all]") && !strstr(strstr(list, "press [all]") + 1, "press"), "and once only, however many sections are made");
    clear_results();
    fails_at("press");
    check(make("Two") != 0 && strstr(said, "the flesh is on fire") && strstr(list, "check [Two]") && is_there(INTO "Two, made anew\\dance.txt"), "if that fails it says why, but the dance is there, and is looked at");
    took = strstr(said, "How long each step took:");
    check(strstr(said, "The dance has flesh give way ... ") && strstr(said, " s\r\n    press failed at") && strstr(said, "\nThe check ... ") && took && strstr(took, "has flesh give way"), "it is said right below that step, and what comes next begins a line of its own; and how long it took is told too");
    clear_results();
    fails_at("press and check");
    const int code = make("Two");
    const char *last = strstr(said, "All that the steps said");
    check(code != 0 && last && strstr(last, "the flesh is on fire") && strstr(last, "the eyes are shut"), "if the check cannot look either, both reasons stand at the end");
    fails_at("");
    system("move " HERE "\\press.exe " HERE "\\away.exe >nul");
    clear_results();
    check(make("Two") != 0 && strstr(said, "it could not begin\r\n    press: a program cannot be started") && strstr(list, "check [Two]"), "if that program is not there it says so, and the dance is looked at");
    system("move " HERE "\\away.exe " HERE "\\press.exe >nul");
    write_text(USUAL, "clips c\n");
    clear_results();
}

static void if_a_step_fails(void)
{
    static const char *const STEPS[] = { "carry", "clear", "swing", "join" };
    clear_results();
    for (int i = 0; i < _countof(STEPS); i++) {
        fails_at(STEPS[i]);
        check(make("Two") != 0 && strstr(said, "the clothes are on fire") && strstr(said, STEPS[i]) && strstr(said, "as it was"), "if a step fails, it says which and why");
        const char *last = strrchr(list, '\n') ? list + strlen(list) - 1 : list;
        while (last > list && last[-1] != '\n') last--;
        check(!strncmp(last, STEPS[i], strlen(STEPS[i])), "and stops there");
        check(!folders(), "and nothing is left of it");
    }
    fails_at("");
    system("move " HERE "\\check.exe " HERE "\\away.exe >nul");
    check(make("Two") != 0 && strstr(said, "check: a program cannot be started") && is_there(INTO "Two, made anew\\dance.txt"), "a check that never ran is a failure, and it says why");
    system("move " HERE "\\away.exe " HERE "\\check.exe >nul");
    clear_results();
    fails_at("check");
    check(make("Two") != 0 && is_there(INTO "Two, made anew\\dance.txt"), "if only the check cannot look, the result is there all the same");
    fails_at("");
}

int main(int count, char **word)
{
    static const char *const STEPS[] = { "read", "carry", "change", "weigh", "clear", "swing", "join", "press", "check" };
    char own[MAX_PATH], path[MAX_PATH];
    uint32_t dance[11] = { 0, 0, 0, 0, 0, 0, 1200 };         /* only how many frames it has is looked at */
    GetModuleFileNameA(NULL, own, sizeof own);
    const char *name = strrchr(own, '\\') + 1;
    for (int i = 0; i < _countof(STEPS); i++) if (!strncmp(name, STEPS[i], strlen(STEPS[i]))) return play(STEPS[i], count, word);

    CreateDirectoryA(HERE, NULL);
    CreateDirectoryA(DATA, NULL);
    CreateDirectoryA(DATA "\\d", NULL);
    for (int i = 0; i < _countof(STEPS); i++) { sprintf_s(path, sizeof path, HERE "\\%s.exe", STEPS[i]); CopyFileA(own, path, FALSE); }
    CopyFileA("build\\make.exe", HERE "\\make.exe", FALSE);
    static const char *const DANCES[] = { DATA "\\d\\One.dance", DATA "\\d\\Two.dance" };
    for (int i = 0; i < _countof(DANCES); i++) { FILE *file = fopen(DANCES[i], "wb"); fwrite(dance, sizeof dance, 1, file); fclose(file); }
    fails_at("");
    one_section();
    with_wishes();
    what_stays();
    all_of_them();
    reading_anew();
    better_than_read();
    tied_together();
    what_others_left();
    flesh_gives_way();
    if_a_step_fails();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
