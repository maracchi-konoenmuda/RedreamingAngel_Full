/* run_all.c: runs every test side by side and tells which of them failed.
 * In:     build/tests/test_*.exe and tests/test_*.sh, seen from the repo's root
 * Out:    what each test said; ends with 1 if any failed */
#include <windows.h>
#include <stdio.h>

enum { MOST_TESTS = MAXIMUM_WAIT_OBJECTS };
static const DWORD LONGEST_WAIT = 300000;   /* ms; the slowest test takes seconds, so this one hangs */

struct test { wchar_t name[MAX_PATH], said[MAX_PATH]; HANDLE process; };
static struct test tests[MOST_TESTS];
static int count;

static void start(const wchar_t *name, const wchar_t *command)
{
    if (count == MOST_TESTS) { printf("too many tests\n"); exit(1); }
    struct test *test = &tests[count++];
    wcscpy_s(test->name, MAX_PATH, name);
    swprintf_s(test->said, MAX_PATH, L"build\\tests\\%s.txt", name);

    SECURITY_ATTRIBUTES inherited = { sizeof inherited, NULL, TRUE };
    HANDLE said = CreateFileW(test->said, GENERIC_WRITE, FILE_SHARE_READ, &inherited, CREATE_ALWAYS, 0, NULL);
    STARTUPINFOW how = { .cb = sizeof how, .dwFlags = STARTF_USESTDHANDLES, .hStdOutput = said, .hStdError = said };
    PROCESS_INFORMATION made;
    wchar_t line[2 * MAX_PATH];
    wcscpy_s(line, 2 * MAX_PATH, command);
    if (CreateProcessW(NULL, line, NULL, NULL, TRUE, 0, NULL, NULL, &how, &made)) {
        test->process = made.hProcess;
        CloseHandle(made.hThread);
    }
    CloseHandle(said);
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

static void start_all(const wchar_t *pattern, const wchar_t *before)
{
    WIN32_FIND_DATAW found;
    HANDLE search = FindFirstFileW(pattern, &found);
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        wchar_t command[2 * MAX_PATH];
        swprintf_s(command, 2 * MAX_PATH, L"%s%s", before, found.cFileName);
        start(found.cFileName, command);
    } while (FindNextFileW(search, &found));
    FindClose(search);
}

int main(void)
{
    wchar_t shell[MAX_PATH], before[2 * MAX_PATH];
    start_all(L"build\\tests\\test_*.exe", L"build\\tests\\");
    find_shell(shell);
    swprintf_s(before, 2 * MAX_PATH, L"\"%s\" tests/", shell);
    start_all(L"tests\\test_*.sh", before);

    int failed = 0;
    for (int i = 0; i < count; i++) {
        DWORD code = 1;
        if (!tests[i].process) printf("could not be started\n");
        else if (WaitForSingleObject(tests[i].process, LONGEST_WAIT) != WAIT_OBJECT_0) {
            TerminateProcess(tests[i].process, 1);
            printf("took too long\n");
        } else GetExitCodeProcess(tests[i].process, &code);

        printf("%s %ls\n", code ? "FAILED" : "passed", tests[i].name);
        FILE *said = _wfopen(tests[i].said, L"r");
        char line[1024];
        while (said && fgets(line, sizeof line, said)) printf("    %s", line);
        if (said) fclose(said);
        failed += code != 0;
    }
    printf("\n%d of %d tests failed\n", failed, count);
    return failed || !count;
}
