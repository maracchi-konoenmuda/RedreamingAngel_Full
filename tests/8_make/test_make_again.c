/* test_make_again.c: makes a section of a made-up dance by the real programs, and again on top of what came out, and compares it with making it once.
 *         Also starts the steps one by one, and compares; makes the same dance from its code; and counts what is written to the disk.
 * In:     build/tools/make.exe and the steps beside it, build/tools/into_code.exe; made-up dancers who move, a reading of the video that has them go otherwise, lines "change"
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#define OWN_FOLDER "again"
#define MOST_POINTS 1200
#define MORE_SHAPES "Fac_Mth_L_Up", "Fac_Eye_Close"        /* the dances as they are have nothing for these */
#define PROGRAM "change"
#include "../3_clear/clothes.h"
#include "../2_change/made_up_moves.h"
#include "../shared/compiled_code.h"

#define MAKE "make"
#define TURNS "change 300-400 Eldreda chest turn 8\n"
#define TURNS_MORE "change 300-400 Eldreda chest turn 12\n"
#define LIFTS "change 420-480 Lindverne head turn 6\n"

/* A fringe on each of them, so that something swings. */
static uint32_t fringes(int who, int moonlit, int put)
{
    (void)moonlit;
    if (put) {
        put_cloth("Her_Fringe_UI", 2, 0, 0, 0, (double[]){ 1, 0.5, 0.5, 0.5 });
        for (int end = 0; end < 2; end++) put_node(HAIR, end - 1, (uint32_t)end, (double[]){ 0, end * -0.2 * LARGER[who], 0, 0, 0, 1, 0, 1, 1, 0.1, 0.5, 0.2, 0.2, 0.2, 1.5, 0.1 });
    }
    return 1;
}

/* Clips of two faces. In the text of their faces the one follows on the other, and they blink. */
static uint32_t clips_of_faces(int put)
{
    static const char *const NAMES[] = { "Her_Happy", "Her_Blink" };
    for (int i = 0; put && i < 2; i++) {
        put_clip(NAMES[i], 5, 0, UINT32_MAX, 11, _countof(SHAPES), 0);
        for (int s = 0; s < _countof(SHAPES); s++) { put_track(3, s, 11); for (int f = 0; f < 11; f++) put_float(s == 1 && !i ? 0.8 : s == 2 && i ? 1 - fabs(f - 5) / 5 : 0); }
    }
    return 2;
}
static const char FACES[] = "before 6_characters_and_dance\nblink-by Blink\npart 0-749\ndancer Eldreda\nface 0 Happy\nblink 330\ndancer Lindverne\nface 0 Happy\ndancer Dracaene\nface 0 Happy\nblink 350\n";

/* make.exe takes the same options as a step. */
static int make_on(const char *dance, const char *options, const char *into)
{
    char command[1024], from[64];
    static const char *const BESIDE[] = { "", ".part", ", before the changes", ", before the changes 2", ", on the way" };
    for (int i = 0; i < _countof(BESIDE); i++) {
        sprintf_s(command, sizeof command, "if exist \"" HERE_NARROW "\\out\\%s%s\" rd /s /q \"" HERE_NARROW "\\out\\%s%s\"", into, BESIDE[i], into, BESIDE[i]);
        system(command);
    }
    sprintf_s(from, sizeof from, "%s", dance);
    sprintf_s(command, sizeof command, "\"build\\tools\\" MAKE ".exe --data " HERE_NARROW " --dance " HERE_NARROW "\\%s --into " HERE_NARROW "\\out\\%s %s >" HERE_NARROW "\\said.txt 2>&1\"", from, into, options);
    int code = system(command);
    FILE *file = fopen(HERE_NARROW "\\said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}
static struct result once(const char *lines, const char *options, const char *into)
{
    more_text = lines;
    write_text();
    more_text = "";
    check(make_on("dance.txt", options, into) == 0, "a made-up section can be made");
    return carried(into);
}
static struct result again(const char *on, const char *options, const char *into)
{
    char dance[64];
    sprintf_s(dance, sizeof dance, "out\\%s\\dance.txt", on);
    check(make_on(dance, options, into) == 0, "and made again on top of what came out");
    return carried(into);
}
static int same_all(const struct result *a, const struct result *b)
{
    int same = same_dances(a, b);
    for (int who = 0; who < THREE; who++) if (!same_bytes(a->movements[who], b->movements[who])) { printf("  the movement of %s is another one\n", MADE_UP[who].name); same = 0; }
    return same;
}

/* ---- What is written to the disk ---- */

static long long size_in(const char *folder)    /* of all files there */
{
    char path[MAX_PATH];
    WIN32_FIND_DATAA found;
    long long size = 0;
    sprintf_s(path, sizeof path, HERE_NARROW "\\out\\%s\\*", folder);
    HANDLE search = FindFirstFileA(path, &found);
    if (search == INVALID_HANDLE_VALUE) return 0;
    do size += found.nFileSizeLow; while (FindNextFileA(search, &found));
    FindClose(search);
    return size;
}

static long long written_so_far(HANDLE job)    /* bytes, by us and by all that we started since we are in it */
{
    JOBOBJECT_BASIC_AND_IO_ACCOUNTING_INFORMATION all = { 0 };
    QueryInformationJobObject(job, JobObjectBasicAndIoAccountingInformation, &all, sizeof all, NULL);
    return (long long)all.IoInfo.WriteTransferCount;
}

static void nothing_adds_up(void)
{
    HANDLE job = CreateJobObjectW(NULL, NULL);
    check(AssignProcessToJobObject(job, GetCurrentProcess()), "what is written can be counted");
    long long before = written_so_far(job);
    struct result a = once("", "Two", "once");
    long long written = written_so_far(job) - before, size = size_in("once");
    if (written >= size * 3 / 2) printf("  %lld bytes were written for a result of %lld\n", written, size);
    check(size > 0 && written < size * 3 / 2, "the dance is written once, with the result, however many steps there are");
    struct result b = again("once", "Two", "twice"), c = again("twice", "Two", "thrice");
    check(!same_all(&a, &as_it_was), "the reading has them go otherwise than they did");
    check(same_all(&a, &b), "making a section again on top of its result gives what making it once gave, bit by bit");
    check(same_all(&a, &c), "and a third time too");
    free_result(&b); free_result(&c); free_result(&a);
}

/* What is wished for is altered in the text of a result, and the section made again there: as if it had been so from the beginning. */
static void with_wishes(void)
{
    struct result none = once("", "Two", "once"), turned = once(TURNS, "Two", "turned"), more = once(TURNS_MORE, "Two", "turned-more"), both = once(TURNS LIFTS, "Two", "both"), is;
    check(!same_all(&none, &turned) && !same_all(&turned, &more) && !same_all(&turned, &both), "the wishes do something");
    is = again("turned", "Two", "is");
    check(same_all(&is, &turned), "with a wish it is the same again");
    free_result(&is);
    put_line("out\\turned", "change 300-400", TURNS_MORE);
    is = again("turned", "Two", "is");
    check(same_all(&is, &more), "another number is the other number, and not both");
    free_result(&is);
    put_line("out\\turned", "change 300-400", TURNS LIFTS);
    is = again("turned", "Two", "is");
    check(same_all(&is, &both), "a wish can come to it");
    free_result(&is);
    put_line("out\\turned", "change 300-400", NULL);
    put_line("out\\turned", "change 420-480", NULL);
    is = again("turned", "Two", "is");
    check(same_all(&is, &none), "and one that is taken out is out");
    free_result(&is);
    free_result(&none); free_result(&turned); free_result(&more); free_result(&both);
}

/* Where nothing is carried over the first step already changes the dance; and what came before may be gone. */
static void where_bodies_stay(void)
{
    struct result none = once("better-than-read 0-900\n", "Two", "stays"), turned = once("better-than-read 0-900\n" TURNS, "Two", "stays-turned"), is;
    for (int who = 0; who < THREE; who++) check(same_bytes(none.movements[who], as_it_was.movements[who]), "where the dance is better than its reading the movement stays as it is stored");
    is = again("stays-turned", "Two", "is");
    check(same_all(&is, &turned), "with a wish it is the same again there");
    free_result(&is);
    put_line("out\\is", "change 300-400", NULL);
    is = again("is", "Two", "is-not");
    check(same_all(&is, &none), "and without it, as it would have been");
    free_result(&is); free_result(&none); free_result(&turned);

    MoveFileW(L"build\\tests\\again\\6_characters_and_dance\\Eldreda.dance", L"build\\tests\\again\\6_characters_and_dance\\Eldreda.away");
    check(make_on("out\\once\\dance.txt", "Two", "gone") != 0 && strstr(said, "6_characters_and_dance") && strstr(said, "is gone"), "if the dance before is gone it says so, and makes nothing");
    check(GetFileAttributesA(HERE_NARROW "\\out\\gone") == INVALID_FILE_ATTRIBUTES, "and leaves nothing");
    MoveFileW(L"build\\tests\\again\\6_characters_and_dance\\Eldreda.away", L"build\\tests\\again\\6_characters_and_dance\\Eldreda.dance");
}

/* The faces that join.exe gives have shapes that the dances had nothing for: taken back they are gone, and not nothing in every frame. */
static void with_faces(void)
{
    write_file(HERE, L"dance.faces", FACES, sizeof FACES - 1);
    struct result turned = once("better-than-read 0-900\n" TURNS, "Two", "faces"), is = again("faces", "Two", "faces-again");
    check(track_at(&turned.dances[ELDREDA][0], 3, 1, 300) && !track_at(&as_it_was.dances[ELDREDA][0], 3, 1, 300), "they have a face that they had not");
    check(same_all(&is, &turned), "with faces too it is the same again");
    free_result(&is);
    CreateDirectoryW(L"" HERE_NARROW "\\dance", NULL);
    check(system("build\\tools\\into_code.exe --faces " HERE_NARROW "\\dance.faces --into " HERE_NARROW "\\dance\\faces.c --dance " HERE_NARROW "\\dance.txt >nul") == 0 && compile_folder(HERE_NARROW "\\dance") == 0, "the faces can stand in code");
    DeleteFileW(L"build\\tests\\again\\dance.faces");
    is = once("better-than-read 0-900\n" TURNS, "Two", "faces-in-code");
    check(same_all(&is, &turned) && GetFileAttributesA(HERE_NARROW "\\out\\faces-in-code\\dance\\faces.c") != INVALID_FILE_ATTRIBUTES, "which goes through all steps, and gives the same");
    free_result(&is);
    is = again("faces-in-code", "Two", "faces-in-code-again");
    check(same_all(&is, &turned), "also from the dance that was made");
    free_result(&is);
    system("rmdir /s /q " HERE_NARROW "\\dance");
    put_line("out\\faces", "change 300-400", NULL);
    more_text = "";
    system("copy /y " HERE_NARROW "\\out\\faces\\dance.txt " HERE_NARROW "\\out\\faces\\back.txt >nul");
    check(run_on("out\\faces\\dance.txt", "", "Two", "taken-out") == 0, "change.exe by itself takes the change out");
    is = carried("taken-out");
    check(same_dances(&is, &as_it_was), "and what comes out has the tracks of the dance before, no more and no fewer");
    free_result(&is); free_result(&turned);
    DeleteFileW(L"build\\tests\\again\\dance.faces");
}

/* ---- The steps one by one ---- */

static int step(const char *program, const char *options, const char *from, const char *into)    /* from: "" for the dance as it was */
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"build\\tools\\%s.exe --data " HERE_NARROW " --dance " HERE_NARROW "\\%s%sdance.txt --into " HERE_NARROW "\\out\\%s %s Two >" HERE_NARROW "\\said.txt 2>&1\"", program, from, *from ? "\\" : "", into, options);
    return system(command) == 0;
}

/* The dance is handed on in memory by make.exe, and by files if each step is started by itself. */
static void as_one_by_one(void)
{
    static const struct { const char *program, *options; } THEM[] = { { "carry", "--earlier" }, { "change", "" }, { "clear", "" }, { "swing", "" }, { "clear", "" }, { "join", "--inside" } };
    char from[32] = "", into[32] = "";
    write_file(HERE, L"dance.faces", FACES, sizeof FACES - 1);
    system("if exist " HERE_NARROW "\\out rd /s /q " HERE_NARROW "\\out");
    CreateDirectoryW(L"build\\tests\\again\\out", NULL);
    struct result made = once(TURNS, "Two", "made"), by_steps;
    for (int i = 0; i < _countof(THEM); i++) {
        sprintf_s(into, sizeof into, "step-%d", i);
        check(step(THEM[i].program, THEM[i].options, from, into), THEM[i].program);
        sprintf_s(from, sizeof from, "out\\%s", into);
    }
    by_steps = carried(into);
    check(same_all(&made, &by_steps), "make.exe gives the same files as its steps one after another, bit by bit");
    free_result(&made); free_result(&by_steps);
    DeleteFileW(L"build\\tests\\again\\dance.faces");
}

/* ---- A dance that is code ---- */

static int into_code(const char *words)
{
    char command[1024];
    sprintf_s(command, sizeof command, "\"build\\tools\\into_code.exe %s >" HERE_NARROW "\\said.txt 2>&1\"", words);
    return system(command);
}
static int is_there(const char *path) { return GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES; }

/* The same dance from its text and from its code, through all steps; and then on top of what came out, by the record beside it, when the code that it was made from is gone. */
static void from_code(void)
{
    static char record[1 << 16];
    write_file(HERE, L"dance.faces", FACES, sizeof FACES - 1);
    struct result lined = once(TURNS LIFTS, "Two", "lined"), coded, twice;
    system("if exist " HERE_NARROW "\\polka rd /s /q " HERE_NARROW "\\polka");
    check(into_code("--whole --into " HERE_NARROW "\\polka --dance " HERE_NARROW "\\dance.txt") == 0 && into_code("--compile " HERE_NARROW "\\polka") == 0 && into_code("--same-dance " HERE_NARROW "\\polka --dance " HERE_NARROW "\\dance.txt") == 0, "the made-up dance becomes code that says the same");
    system("copy /y " HERE_NARROW "\\dance.faces " HERE_NARROW "\\polka.faces >" HERE_NARROW "\\said.txt");
    check(make_on("polka", "Two", "coded") == 0, "a section of a dance in code can be made");
    coded = carried("coded");
    check(same_all(&lined, &coded), "and is what the text makes of it, bit by bit");
    FILE *file = fopen(HERE_NARROW "\\out\\coded\\polka.made", "rb");
    record[file ? fread(record, 1, sizeof record - 1, file) : 0] = 0;
    if (file) fclose(file);
    check(strstr(record, "\ncode       polka\n") && strstr(record, "\nlies-in    out/coded\n") && strstr(record, "\nmovement   out/coded\n") && strstr(record, "\nmade       ") && strstr(record, "\nchanged    ") && strstr(record, "changed-by 300-400 Eldreda chest turn 8\n"),
          "beside it lies the record: its code, where it lies, and what was done to it");
    check(is_there(HERE_NARROW "\\out\\coded\\polka\\the_dance.c") && is_there(HERE_NARROW "\\out\\coded\\polka\\the_dance.dll") && is_there(HERE_NARROW "\\out\\coded\\polka\\names.h") && is_there(HERE_NARROW "\\out\\coded\\polka.faces"), "and the code itself, with its library and its faces");
    check(!is_there(HERE_NARROW "\\out\\coded, on the way"), "and nothing of what was on the way");
    system("rd /s /q " HERE_NARROW "\\polka");
    check(make_on("out\\coded\\polka.made", "Two", "coded-twice") == 0, "it can be made again by its record, though the code it came from is gone");
    twice = carried("coded-twice");
    check(same_all(&lined, &twice), "and nothing adds up");
    free_result(&lined); free_result(&coded); free_result(&twice);
    DeleteFileW(L"build\\tests\\again\\dance.faces");
    DeleteFileW(L"build\\tests\\again\\polka.faces");
}

int main(void)
{
    more_clips = clips_of_faces;
    hang_clothes();
    settings_of = fringes;
    for (int who = 0; who < THREE; who++) of_her[who] = "hangs Her_Fringe strand 10 0.3 0 0 0\n";
    make_them_move();
    as_one_by_one();
    from_code();
    nothing_adds_up();
    with_wishes();
    where_bodies_stay();
    with_faces();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
