/* open_wish.h: a wish.exe that stays open while a test calls it.
 * In:     the made-up dance of made_up_moves.h; lines "change" for its text
 * Out:    what a call ended with; what it said is in said */
#pragma once

static HANDLE open_one;

static int run(const char *command)                          /* what it ended with; what it said is in said */
{
    char whole[2048];
    sprintf_s(whole, sizeof whole, "\"%s >" HERE_NARROW "\\said.txt 2>&1\"", command);
    const int code = system(whole);
    FILE *file = fopen(HERE_NARROW "\\said.txt", "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
    return code;
}
static void forget(const char *into)
{
    char command[512];
    sprintf_s(command, sizeof command, "if exist " HERE_NARROW "\\out\\%s rd /s /q " HERE_NARROW "\\out\\%s", into, into);
    system(command);
}

/* The text with these lines, under a name of its own. */
static void put_text(const char *lines, const char *name)
{
    char command[512];
    more_text = lines;
    write_text();
    more_text = "";
    sprintf_s(command, sizeof command, "copy /y " HERE_NARROW "\\dance.txt " HERE_NARROW "\\%s >nul", name);
    system(command);
}

static bool open_it(const char *options)
{
    char command[1024];
    STARTUPINFOA how = { .cb = sizeof how };
    PROCESS_INFORMATION is;
    sprintf_s(command, sizeof command, "build\\wish.exe --open --data " HERE_NARROW " --dance " HERE_NARROW "\\dance.txt --text " HERE_NARROW "\\work.txt %s Two", options);
    if (!CreateProcessA(NULL, command, NULL, NULL, FALSE, CREATE_NO_WINDOW, NULL, NULL, &how, &is)) return false;
    CloseHandle(is.hThread);
    open_one = is.hProcess;
    for (int i = 0; i < 600; i++) {                          /* until it answers, or ends by itself */
        if (run("build\\wish.exe --text " HERE_NARROW "\\work.txt") == 0) return true;
        if (WaitForSingleObject(open_one, 100) == WAIT_OBJECT_0) return false;
    }
    return false;
}
static int wish(const char *words)
{
    char command[1024];
    sprintf_s(command, sizeof command, "build\\wish.exe --text " HERE_NARROW "\\work.txt %s", words);
    return run(command);
}
static void close_it(void)
{
    check(wish("--close") == 0, "it closes");
    check(WaitForSingleObject(open_one, 5000) == WAIT_OBJECT_0, "and ends");
    if (WaitForSingleObject(open_one, 0) != WAIT_OBJECT_0) TerminateProcess(open_one, 1);
}
