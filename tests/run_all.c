/* run_all.c: runs the tests side by side, all or those that are named, and tells which of them failed.
 * In:     build/tests/test_*.exe and tests/test_*.sh, seen from the repo's root; names such as test_dance
 * Out:    what each test said, and at the end which failed; a failed test's words stay in build/tests/failed/
 *         ends with 0 if all passed, 1 if any failed, 2 if one could not be run or a name is not known
 * Test:   tests/test_run_all.sh */
#include <windows.h>
#include <stdbool.h>
#include <stdio.h>

enum { MOST_TESTS = 64 };                   /* far more than there are */
enum { MOST_KEPT = 10000 };                 /* failures of one test; build/ is made again long before */
static const DWORD LONGEST_WAIT = 300000;   /* ms; the slowest test takes seconds, so this one hangs */

struct test {
    wchar_t name[MAX_PATH], command[2 * MAX_PATH];
    wchar_t said[MAX_PATH], kept[MAX_PATH];   /* files: its words of this run, and those of a failure */
    HANDLE process, words;
    bool failed;
};
static struct test tests[MOST_TESTS];
static int count;

static int length_without_ending(const wchar_t *name)
{
    const wchar_t *dot = wcsrchr(name, L'.');
    return (int)(dot ? dot - name : wcslen(name));
}

static bool is_called(const struct test *test, const wchar_t *name)   /* test_dance, or test_dance.exe */
{
    int length = length_without_ending(test->name);
    return !_wcsicmp(test->name, name)
        || (wcslen(name) == (size_t)length && !_wcsnicmp(test->name, name, length));
}

static void find_shell(wchar_t *shell)   /* Git's own sh, as Windows' bash would be another system */
{
    wchar_t git[MAX_PATH], *file;
    shell[0] = 0;
    if (!SearchPathW(NULL, L"git.exe", NULL, MAX_PATH, git, &file)) return;
    for (int up = 0; up < 3; up++) {
        wchar_t *slash = wcsrchr(git, L'\\');
        if (!slash) return;
        *slash = 0;
        swprintf_s(shell, MAX_PATH, L"%s\\bin\\sh.exe", git);
        if (GetFileAttributesW(shell) != INVALID_FILE_ATTRIBUTES) return;
    }
    shell[0] = 0;
}

static void find_tests(const wchar_t *pattern, const wchar_t *before)
{
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW(pattern, &found);
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        if (count == MOST_TESTS) { printf("too many tests\n"); exit(2); }
        struct test *test = &tests[count++];
        wcscpy_s(test->name, MAX_PATH, found.cFileName);
        swprintf_s(test->command, 2 * MAX_PATH, L"%s%s", before, found.cFileName);
        swprintf_s(test->said, MAX_PATH, L"build\\tests\\%s.txt", found.cFileName);
    } while (FindNextFileW(search, &found));
    FindClose(search);
}

static void keep_only(int names, wchar_t **name)
{
    bool wanted[MOST_TESTS] = { 0 }, all_known = true;
    for (int n = 0; n < names; n++) {
        bool known = false;
        for (int i = 0; i < count; i++)
            if (is_called(&tests[i], name[n])) wanted[i] = known = true;
        if (!known) printf("no test is called \"%ls\"\n", name[n]);
        all_known &= known;
    }
    if (!all_known) {
        printf("there are:");
        for (int i = 0; i < count; i++) printf(" %.*ls", length_without_ending(tests[i].name), tests[i].name);
        printf("\n");
        exit(2);
    }
    int kept = 0;
    for (int i = 0; i < count; i++) if (wanted[i]) tests[kept++] = tests[i];
    count = kept;
}

static void start(struct test *test)
{
    SECURITY_ATTRIBUTES inherited = { sizeof inherited, NULL, TRUE };
    test->words = CreateFileW(test->said, GENERIC_WRITE, FILE_SHARE_READ, &inherited, CREATE_ALWAYS, 0, NULL);
    STARTUPINFOW how = { .cb = sizeof how, .dwFlags = STARTF_USESTDHANDLES,
                         .hStdOutput = test->words, .hStdError = test->words };
    PROCESS_INFORMATION made;
    if (CreateProcessW(NULL, test->command, NULL, NULL, TRUE, 0, NULL, NULL, &how, &made)) {
        test->process = made.hProcess;
        CloseHandle(made.hThread);
    }
    SetHandleInformation(test->words, HANDLE_FLAG_INHERIT, 0);   /* the next test has words of its own */
}

static void add_words(const struct test *test, const char *words)
{
    DWORD written;
    WriteFile(test->words, words, (DWORD)strlen(words), &written, NULL);
}

static void wait_for(struct test *test)   /* adds to its words how it ended, if not well */
{
    DWORD code = 1;
    if (!test->process) add_words(test, "could not be started\n");
    else if (WaitForSingleObject(test->process, LONGEST_WAIT) != WAIT_OBJECT_0) {
        TerminateProcess(test->process, 1);
        add_words(test, "took too long\n");
    } else {
        char ending[64];
        GetExitCodeProcess(test->process, &code);
        sprintf_s(ending, sizeof ending, code > 0xFFFF ? "ended with 0x%08lX\n" : "ended with %lu\n", code);
        if (code) add_words(test, ending);   /* a crash has a large code, best known in hexadecimal */
    }
    CloseHandle(test->words);
    test->failed = code != 0;
}

static void keep_words(struct test *test)   /* under the first free number, so that none is ever written over */
{
    CreateDirectoryW(L"build\\tests\\failed", NULL);
    for (int number = 1; number <= MOST_KEPT; number++) {
        swprintf_s(test->kept, MAX_PATH, L"build\\tests\\failed\\%.*s-%d.txt",
                   length_without_ending(test->name), test->name, number);
        if (CopyFileW(test->said, test->kept, TRUE)) return;
        if (GetLastError() != ERROR_FILE_EXISTS) break;
    }
    wcscpy_s(test->kept, MAX_PATH, L"its words could not be kept");
}

static void tell(const struct test *test)
{
    printf("%s %ls\n", test->failed ? "FAILED" : "passed", test->name);
    FILE *said = _wfopen(test->said, L"r");
    char line[1024];
    while (said && fgets(line, sizeof line, said)) printf("    %s", line);
    if (said) fclose(said);
}

int wmain(int words, wchar_t **word)
{
    wchar_t shell[MAX_PATH], before[2 * MAX_PATH];
    find_tests(L"build\\tests\\test_*.exe", L"build\\tests\\");
    find_shell(shell);
    swprintf_s(before, 2 * MAX_PATH, L"\"%s\" tests/", shell);
    find_tests(L"tests\\test_*.sh", before);
    if (words > 1) keep_only(words - 1, word + 1);

    for (int i = 0; i < count; i++) start(&tests[i]);
    int failed = 0;
    bool all_ran = count > 0;
    for (int i = 0; i < count; i++) {
        wait_for(&tests[i]);
        if (tests[i].failed) keep_words(&tests[i]);
        tell(&tests[i]);
        failed += tests[i].failed;
        all_ran &= tests[i].process != NULL;
    }
    printf("\n");
    for (int i = 0; i < count; i++)
        if (tests[i].failed) printf("FAILED %ls: %ls\n", tests[i].name, tests[i].kept);
    printf("%d of %d tests failed\n", failed, count);
    return !all_ran ? 2 : failed != 0;
}
