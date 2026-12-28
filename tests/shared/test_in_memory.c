/* test_in_memory.c: hands files on in memory from one program to another, as make.exe and its steps do, and looks at what stays, what goes, and what is left if one breaks off.
 * In:     src/shared/in_memory.c, reader.c and bytes.c themselves; this program starts itself again as a step
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#include "../../src/shared/in_memory.c"
#include "../../src/shared/memory.c"
#include "../../src/shared/reader.c"
#include "../../src/shared/bytes.c"
#include "../../src/shared/reason.c"
#include <math.h>
#include <stdlib.h>

#define HERE L"build\\tests\\in memory"
#define FIRST HERE L"\\1"
#define SECOND HERE L"\\2"
enum { LARGE = 3000000, BROKE_OFF = 77 };

static int passed, failed;
static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s\n", what); }
}

static bool put_dance(const wchar_t *path, int of)    /* a file with a head and its checksum, all of whose bytes are the same */
{
    static uint8_t body[LARGE];
    struct bytes b;
    char why[REASON_ROOM];
    memset(body, of, sizeof body);
    bool right = bytes_begin(&b) && bytes_put(&b, body, sizeof body) && bytes_keep(&b, path, &DANCE_FILE, why);
    bytes_free(&b);
    return right;
}
static int dance_at(const wchar_t *path)    /* what its bytes are, or -1 */
{
    char why[REASON_ROOM];
    struct reader r = { .why = why };
    const uint8_t *file = file_open(path, &DANCE_FILE, &r);
    int is = file && r.left == LARGE ? r.next[LARGE - 1] : -1;
    file_close(file);
    return is;
}
static bool on_disk(const wchar_t *path) { return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES; }

/* ---- What the steps do ---- */

static int play(const wchar_t *step)
{
    char why[REASON_ROOM];
    if (!wcscmp(step, L"makes")) return !(CreateDirectoryW(FIRST L".part", NULL) && put_dance(FIRST L".part\\a.dance", 5) && file_name_it(FIRST L".part", FIRST, why));
    if (!wcscmp(step, L"reads")) return dance_at(HERE L"/../in memory/1/A.dance");
    if (!wcscmp(step, L"breaks")) { put_dance(SECOND L"\\a.dance", 6); enter(); TerminateProcess(GetCurrentProcess(), BROKE_OFF); }
    if (!wcscmp(step, L"asks")) { in_memory_asked_card(1.5); return 0; }
    return dance_at(HERE L"\\whole.dance");
}

static int start(const wchar_t *step)
{
    wchar_t own[MAX_PATH], command[2 * MAX_PATH];
    STARTUPINFOW how = { .cb = sizeof how };
    PROCESS_INFORMATION made;
    DWORD code = 0;
    GetModuleFileNameW(NULL, own, MAX_PATH);
    swprintf_s(command, _countof(command), L"\"%s\" %s", own, step);
    if (!CreateProcessW(NULL, command, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &how, &made)) return -2;
    WaitForSingleObject(made.hProcess, INFINITE);
    GetExitCodeProcess(made.hProcess, &code);
    CloseHandle(made.hThread);
    CloseHandle(made.hProcess);
    return (int)code;
}

/* ---- The tests ---- */

static void spoil(const wchar_t *path, bool says_so)    /* another byte in the middle; says_so: with a new time, as every program leaves one */
{
    HANDLE file = CreateFileW(path, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
    FILETIME was;
    DWORD done;
    GetFileTime(file, NULL, NULL, &was);
    if (!says_so) { const FILETIME never = { UINT32_MAX, UINT32_MAX }; SetFileTime(file, NULL, NULL, &never); }
    SetFilePointer(file, LARGE / 2, NULL, FILE_BEGIN);
    WriteFile(file, "x", 1, &done, NULL);
    if (says_so) { was.dwHighDateTime++; SetFileTime(file, NULL, NULL, &was); }
    CloseHandle(file);
}

int wmain(int count, wchar_t **word)
{
    DWORD handles, after;
    if (count > 1) return play(word[1]);
    system("if exist \"build\\tests\\in memory\" rd /s /q \"build\\tests\\in memory\"");
    CreateDirectoryW(HERE, NULL);
    SetEnvironmentVariableW(PASSED_ON, L"1");

    check(!in_memory_put(FIRST L"\\a.dance", "x", 1), "without make.exe nothing is kept in memory");
    check(put_dance(HERE L"\\disk.dance", 3) && on_disk(HERE L"\\disk.dance") && dance_at(HERE L"\\disk.dance") == 3, "and all goes by the disk");
    looked_once = (INIT_ONCE)INIT_ONCE_STATIC_INIT;               /* as make.exe begins it before it asks for anything */
    check(in_memory_begin(), "make.exe can begin it");

    GetProcessHandleCount(GetCurrentProcess(), &handles);
    check(start(L"makes") == 0 && on_disk(FIRST) && !on_disk(FIRST L"\\a.dance"), "what a step passes on is not on the disk");
    check(dance_at(FIRST L"\\a.dance") == 5, "it is there after the step has ended, by the name that its folder got at last");
    check(start(L"reads") == 5, "the next step reads it, however the way to it is written");
    check(dance_at(FIRST L".part\\a.dance") < 0, "and nothing is there by the name before");

    CreateDirectoryW(SECOND, NULL);
    check(start(L"breaks") == BROKE_OFF && dance_at(FIRST L"\\a.dance") == 5, "a step that breaks off harms nothing that was there");
    in_memory_drop(FIRST);
    check(dance_at(FIRST L"\\a.dance") < 0 && dance_at(SECOND L"\\a.dance") == 6, "a folder is given back, and only that one");
    in_memory_drop(SECOND);
    for (int i = 0; i < 2 * MOST_KEPT; i++) in_memory_put(SECOND L"\\a.dance", "again", 5);
    in_memory_drop(SECOND);
    GetProcessHandleCount(GetCurrentProcess(), &after);
    check(after <= handles + 2, "and no memory is left behind, however often");

    SetEnvironmentVariableW(PASSED_ON, NULL);
    check(put_dance(HERE L"\\whole.dance", 4) && on_disk(HERE L"\\whole.dance"), "what is kept lies on the disk");
    check(start(L"looks") == 4 && in_memory_is_whole(INVALID_HANDLE_VALUE) == false, "a step looks whether a file is whole");
    spoil(HERE L"\\whole.dance", false);
    check(dance_at(HERE L"\\whole.dance") == 4, "and the next one does not do it again");
    spoil(HERE L"\\whole.dance", true);
    check(dance_at(HERE L"\\whole.dance") < 0, "unless the file was written since");

    check(start(L"asks") == 0 && start(L"asks") == 0 && fabs(in_memory_card_seconds() - 3) < 1e-6, "what all waited for the graphics card adds up");
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
