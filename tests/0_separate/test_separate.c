/* test_separate.c: gives the tool made-up files of the earlier form, and compares what comes out with the made-up files that the viewer's tests use.
 * In:     build/tools/separate.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "made_up_earlier.h"

static const wchar_t HERE[] = L"build\\tests\\separate", EARLIER[] = L"build\\tests\\separate\\earlier", INTO[] = L"build\\tests\\separate\\new";
static const int TWO[2] = { ELDREDA, DRACAENE };    /* Dracaene's Moonlit dance moves nothing by itself */
static const wchar_t *const HERS[2] = { L"Ada.character", L"Bea.form" }, *const OUTFITS_OF[2] = { L"Ada.Moonlit.outfit", L"Bea.Moonlit.outfit" };
static const char ALL[] = "Ada.character Ada.Moonlit.outfit Bea.form Bea.Moonlit.outfit";
static int passed, failed;
static char said[65536];

static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; it said:\n%s\n", what, said); }
}

struct read { uint8_t *bytes; size_t size; };
static struct read read_file(const wchar_t *folder, const wchar_t *name)    /* no bytes if it is not there */
{
    struct read r = { 0 };
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", folder, name);
    FILE *file = _wfopen(path, L"rb");
    if (!file) return r;
    r.bytes = malloc(CHARACTER_ROOM);
    if (r.bytes) r.size = fread(r.bytes, 1, CHARACTER_ROOM, file);
    fclose(file);
    return r;
}
static int holds(const wchar_t *folder, const wchar_t *name, const void *bytes, size_t size)
{
    struct read r = read_file(folder, name);
    int same = r.bytes && r.size == size && !memcmp(r.bytes, bytes, size);
    free(r.bytes);
    return same;
}
static int is_there(const wchar_t *folder, const wchar_t *name)
{
    struct read r = read_file(folder, name);
    free(r.bytes);
    return r.bytes != NULL;
}

static const char *keep;    /* what stands in the names of clips that stay though they fight; NULL for none */

/* files: in the folder earlier, with a blank between them. Gives back what the tool ended with; what it said is in said. */
static int separate(const char *dance, const wchar_t *into, const char *files)
{
    static char command[4096];
    char list[1024];
    strcpy_s(list, sizeof list, files);
    sprintf_s(command, sizeof command, "\"build\\tools\\separate.exe --dance %s --into %ls", dance, into);
    if (keep) sprintf_s(command + strlen(command), sizeof command - strlen(command), " --keep %s", keep);
    char *rest = NULL;
    for (char *file = strtok_s(list, " ", &rest); file; file = strtok_s(NULL, " ", &rest)) {
        size_t used = strlen(command);
        sprintf_s(command + used, sizeof command - used, " %ls\\%s", EARLIER, file);
    }
    sprintf_s(command + strlen(command), sizeof command - strlen(command), " >%ls\\said.txt 2>&1\"", HERE);
    int code = system(command);
    struct read r = read_file(HERE, L"said.txt");
    size_t size = r.size < sizeof said ? r.size : sizeof said - 1;
    if (r.bytes) memcpy(said, r.bytes, size);
    said[size] = 0;
    free(r.bytes);
    return code;
}
static int says(const char *words) { return strstr(said, words) != NULL; }

static int count_files(const wchar_t *folder, const wchar_t *which, int remove)
{
    wchar_t path[MAX_PATH];
    WIN32_FIND_DATAW found;
    int count = 0;
    swprintf_s(path, MAX_PATH, L"%s\\%s", folder, which);
    HANDLE search = FindFirstFileW(path, &found);
    for (BOOL more = search != INVALID_HANDLE_VALUE; more; more = FindNextFileW(search, &found)) {
        if (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) continue;
        count++;
        swprintf_s(path, MAX_PATH, L"%s\\%s", folder, found.cFileName);
        if (remove) DeleteFileW(path);
    }
    if (search != INVALID_HANDLE_VALUE) FindClose(search);
    return count;
}

static void write_earlier(int which)
{
    uint32_t hers = build_earlier(TWO[which]);
    write_file(EARLIER, HERS[which], file_bytes, file_size);
    build_earlier_outfit(TWO[which], hers);
    write_file(EARLIER, OUTFITS_OF[which], file_bytes, file_size);
}
static int earlier_untouched(void)
{
    int count = 0;
    for (int i = 0; i < 2; i++) {
        uint32_t hers = build_earlier(TWO[i]);
        count += holds(EARLIER, HERS[i], file_bytes, file_size);
        build_earlier_outfit(TWO[i], hers);
        count += holds(EARLIER, OUTFITS_OF[i], file_bytes, file_size);
    }
    return count == 4 && count_files(EARLIER, L"*", 0) == 4;
}

/* Byte for byte what made_up_dance.h makes up, with which the viewer is tested. */
static void are_right(const char *when)
{
    static const wchar_t *const NEW[2][4] = { { L"Ada.character", L"Ada.dance", L"Ada.Moonlit.outfit", L"Ada.Moonlit.dance" },
                                              { L"Bea.character", L"Bea.dance", L"Bea.Moonlit.outfit", L"Bea.Moonlit.dance" } };
    for (int i = 0; i < 2; i++) {
        int who = TWO[i], right[4];
        uint32_t hers = build_character(who, 1, NO_FAULT);
        right[0] = holds(INTO, NEW[i][0], file_bytes, file_size);
        build_dance(who, hers);
        right[1] = holds(INTO, NEW[i][1], file_bytes, file_size);
        uint32_t outfit = build_outfit(who, 1, hers);
        right[2] = holds(INTO, NEW[i][2], file_bytes, file_size);
        build_moonlit_dance(who, outfit);
        right[3] = holds(INTO, NEW[i][3], file_bytes, file_size);
        for (int k = 0; k < 4; k++) {
            char what[128];
            sprintf_s(what, sizeof what, "%s, %ls is as it should be", when, NEW[i][k]);
            check(right[k], what);
        }
    }
}

static void parts_them(void)
{
    static const char LIST[] =
        "==== Ada.character: 9 clips before, 4 now ====\n\nGone, as they fight: 2\n  Attack  (made up: Attack)\n  Dodge  (made up: Dodge)\n"
        "\nGone, as they hold no movement: 2\n  Nothing  (made up: Nothing)\n  Empty  (made up: Empty)\n"
        "\nKept: 4\n  Walk  (made up: Walk)\n  Stand  (made up: Stand)\n  Stand other  (made up: Stand other)\n  Turn  (made up: Turn)\n"
        "\nThe dance, now in Ada.dance:\n  Someone_Together_MadeUp\n\n\n==== Ada.Moonlit.outfit: 9 clips before, 4 now ====\n\nGone, as they fight: 2\n";
    check(separate(DANCE_ENDS_IN, INTO, ALL) == 0, "it parts two characters and their outfits");
    are_right("at first");
    check(says("Ada.Moonlit.outfit: ") && says("4 clips stay; gone are 2 that fight and 2 that hold no movement") && says("in all 241 frames every bone and every face shape is the same"),
          "it says what it did, and that the dance is as it was");
    struct read list = read_file(INTO, L"clips-that-are-gone.txt");
    check(list.size > sizeof LIST && !memcmp(list.bytes, LIST, sizeof LIST - 1), "the list names each clip that is gone, and why, and each that is left");
    free(list.bytes);
    check(count_files(INTO, L"*", 0) == 9, "there is nothing else in the folder");
    check(earlier_untouched(), "the earlier files are as they were");
}

static void again(void)
{
    check(separate(DANCE_ENDS_IN, INTO, ALL) == 0 && says("Bea.dance: ") && says("there already and the same") && !says(", new"), "run again, it finds the same files there");
    are_right("run again");
    check(count_files(INTO, L"*", 0) == 9, "and adds nothing");
}

/* One file there is another, and one is missing: neither is written. */
static void never_over_another(void)
{
    write_file(INTO, L"Bea.dance", "somebody's own work", 19);
    check(count_files(INTO, L"Ada.dance", 1) == 1, "a file can be taken away");
    check(separate(DANCE_ENDS_IN, INTO, ALL) != 0 && says("Bea.dance is there already, and differs.") && says("Nothing was written."), "a file that is there and differs stops it");
    check(holds(INTO, L"Bea.dance", "somebody's own work", 19), "that file is left as it is");
    check(!is_there(INTO, L"Ada.dance") && !count_files(INTO, L"*.part", 0), "and nothing else is written, not even in part");
    count_files(INTO, L"Bea.dance", 1);
    check(separate(DANCE_ENDS_IN, INTO, ALL) == 0, "once it is gone, the tool goes on");
    are_right("after that");

    check(separate(DANCE_ENDS_IN, EARLIER, ALL) != 0 && says("Ada.character is there already, and differs."), "into the folder of the earlier files it writes nothing");
    check(earlier_untouched(), "and they are as they were");
}

/* A .part file that the tool did not make may belong to a run that is going on: here a file of somebody's own, and then one more name of an earlier file. */
static void never_over_a_part(void)
{
    static const char THEIRS[] = "another run's work";
    count_files(INTO, L"*", 1);
    write_file(INTO, L"Bea.dance.part", THEIRS, sizeof THEIRS);
    for (int run = 0; run < 2; run++) {
        check(separate(DANCE_ENDS_IN, INTO, ALL) == 1 && says("Bea.dance.part lies in the new folder already.") && says("Nothing was written."), "a .part file that is there stops it");
        check(holds(INTO, L"Bea.dance.part", THEIRS, sizeof THEIRS), "that file is left as it is, byte for byte");
        check(count_files(INTO, L"*", 0) == 1, "and nothing else is written");
    }
    count_files(INTO, L"*", 1);
    check(CreateHardLinkW(L"build\\tests\\separate\\new\\Ada.character.part", L"build\\tests\\separate\\earlier\\Ada.character", NULL), "a file can have a second name");
    check(separate(DANCE_ENDS_IN, INTO, ALL) == 1 && says("Ada.character.part lies in the new folder already."), "a second name of an earlier file stops it too");
    check(earlier_untouched() && is_there(INTO, L"Ada.character.part"), "and that file is as it was, under both names");
    count_files(INTO, L"*", 1);
    check(separate(DANCE_ENDS_IN, INTO, ALL) == 0, "once it is gone, the tool goes on");
    are_right("after a .part file");
    check(count_files(INTO, L"*", 0) == 9, "and leaves no .part file of its own");
}

static void refuses(const char *dance, const char *files, const char *why)
{
    count_files(INTO, L"*", 1);
    int code = separate(dance, INTO, files);
    char what[256];
    sprintf_s(what, sizeof what, "it refuses, and says: %s", why);
    check(code == 1 && says(why) && says("Nothing was written."), what);
    check(!count_files(INTO, L"*", 0), "and nothing is written");
}

/* Attack fights, and stays because it is asked for; Dodge fights too, but has no movement that could stay. */
static void keeps_what_is_asked_for(void)
{
    static const char LIST[] =
        "==== Ada.character: 9 clips before, 5 now ====\n\nGone, as they fight: 1\n  Dodge  (made up: Dodge)\n"
        "\nGone, as they hold no movement: 2\n  Nothing  (made up: Nothing)\n  Empty  (made up: Empty)\n"
        "\nKept: 5\n  Attack  (made up: Attack), though marked as fighting\n  Walk  (made up: Walk)\n  Stand  (made up: Stand)\n";
    count_files(INTO, L"*", 1);
    keep = "Attack";
    check(separate(DANCE_ENDS_IN, INTO, ALL) == 0, "it keeps a clip that is asked for by a word in its name");
    check(says("5 clips stay, 1 of them though marked as fighting; gone are 1 that fight and 2 that hold no movement"), "and says so");
    check(says("in all 241 frames every bone and every face shape is the same"), "the dance is as it was");
    struct read list = read_file(INTO, L"clips-that-are-gone.txt");
    check(list.size > sizeof LIST && !memcmp(list.bytes, LIST, sizeof LIST - 1), "the list names it among those that are kept");
    free(list.bytes);
    keep = "Dodge";
    refuses(DANCE_ENDS_IN, ALL, "no clip that fights and holds movement has Dodge in its name.");
    keep = "Atack";
    refuses(DANCE_ENDS_IN, ALL, "no clip that fights and holds movement has Atack in its name.");
    keep = NULL;
    count_files(INTO, L"*", 1);
}

static void damaged(void)
{
    static const struct { enum earlier_fault fault; const char *why; } FAULTS[] = {
        { LEADS_INTO_COMBAT, "clip Turn stays, but leads into one that does not." },
        { TWO_DANCES, "the names of two clips end in _Together_MadeUp: Someone_Together_MadeUp and Another_Together_MadeUp." },
        { STAYS_IN_ONE, "Ada.Moonlit.outfit: clip Attack goes in one outfit and stays in the other." },
        { STATE_WITHOUT_CLIP, "state Idle has a clip that is not there." },
        { GOES_ON, "it goes on for 4 bytes after its end." },
    };
    for (int i = 0; i < _countof(FAULTS); i++) {
        earlier_fault = FAULTS[i].fault;
        write_earlier(0);
        refuses(DANCE_ENDS_IN, ALL, FAULTS[i].why);
    }
    earlier_fault = AS_IT_WAS;
    write_earlier(0);

    /* The second character is wrong: of the first nothing is written either. */
    build_earlier(TWO[1]);
    file_bytes[file_size / 2] ^= 1;
    write_file(EARLIER, HERS[1], file_bytes, file_size);
    refuses(DANCE_ENDS_IN, ALL, "Bea.form: it is damaged: its checksum is wrong.");
    build_earlier(TWO[1]);
    write_file(EARLIER, HERS[1], file_bytes, file_size / 2);
    refuses(DANCE_ENDS_IN, ALL, "Bea.form: it is cut off: ");
    write_file(EARLIER, HERS[1], "", 0);
    refuses(DANCE_ENDS_IN, ALL, "Bea.form: it is not a file of the earlier project.");
    build_character(TWO[1], 1, NO_FAULT);
    write_file(EARLIER, HERS[1], file_bytes, file_size);
    refuses(DANCE_ENDS_IN, ALL, "Bea.form: it is a character's file, not a file of the earlier project.");
    write_earlier(1);

    refuses("_Alone", ALL, "Ada.character: it holds no dance: no clip's name ends in _Alone.");
    refuses(DANCE_ENDS_IN, "Ada.Moonlit.outfit", "it is an outfit's file; the file of the character it belongs to has to be named before it.");
    refuses(DANCE_ENDS_IN, "Ada.character Bea.Moonlit.outfit", "it was not made together with the character's file that is named before it.");
    refuses(DANCE_ENDS_IN, "Ada.character Ada.character", "two files would be called Ada.character.");
    refuses(DANCE_ENDS_IN, "Nobody.character", "Nobody.character: Windows cannot open it (error 2).");
    check(separate(DANCE_ENDS_IN, INTO, "") == 1 && says("separate --dance <"), "without files it says how it is called");
}

int main(void)
{
    CreateDirectoryW(HERE, NULL);
    CreateDirectoryW(EARLIER, NULL);
    CreateDirectoryW(INTO, NULL);
    count_files(EARLIER, L"*", 1);
    count_files(INTO, L"*", 1);
    RemoveDirectoryW(INTO);    /* the tool makes it */
    for (int i = 0; i < 2; i++) write_earlier(i);
    parts_them();
    again();
    never_over_another();
    never_over_a_part();
    keeps_what_is_asked_for();
    damaged();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
