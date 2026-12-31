/* open_wish.h: a wish.exe that stays open while a test calls it.
 * In:     the made-up dance of made_up_moves.h; lines "change" for its text
 * Out:    what a call ended with; what it said is in said. What was said at opening lies in SAID_AT_OPENING */
#pragma once

#define SAID_AT_OPENING HERE_NARROW "\\opened.txt"
static HANDLE open_one;
static const char *work_text = "work.txt";                    /* what somebody goes on writing in: a text, or the folder of a dance that is code */

static void read_said(const char *name)
{
    FILE *file = fopen(name, "rb");
    said[file ? fread(said, 1, sizeof said - 1, file) : 0] = 0;
    if (file) fclose(file);
}
static int run(const char *command)                          /* what it ended with; what it said is in said */
{
    char whole[2048];
    sprintf_s(whole, sizeof whole, "\"%s >" HERE_NARROW "\\said.txt 2>&1\"", command);
    const int code = system(whole);
    read_said(HERE_NARROW "\\said.txt");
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

static int wish(const char *words)
{
    char command[1024];
    sprintf_s(command, sizeof command, "build\\tools\\wish.exe --text " HERE_NARROW "\\%s %s", work_text, words);
    return run(command);
}

static bool open_it(const char *options)
{
    char command[1024];
    SECURITY_ATTRIBUTES goes_on = { .nLength = sizeof goes_on, .bInheritHandle = TRUE };    /* the program may write into it */
    HANDLE into = CreateFileA(SAID_AT_OPENING, GENERIC_WRITE, FILE_SHARE_READ, &goes_on, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    STARTUPINFOA how = { .cb = sizeof how, .dwFlags = STARTF_USESTDHANDLES, .hStdOutput = into, .hStdError = into };
    PROCESS_INFORMATION is;
    sprintf_s(command, sizeof command, "build\\tools\\wish.exe --open --data " HERE_NARROW " --dance " HERE_NARROW "\\dance.txt --text " HERE_NARROW "\\%s %s Two", work_text, options);
    const bool runs = CreateProcessA(NULL, command, NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &how, &is);
    CloseHandle(into);
    if (!runs) return false;
    CloseHandle(is.hThread);
    open_one = is.hProcess;
    for (int i = 0; i < 600; i++) {                          /* until it answers, or ends by itself */
        if (wish("") == 0) return true;
        if (WaitForSingleObject(open_one, 100) == WAIT_OBJECT_0) return false;
    }
    return false;
}
static void close_it(void)
{
    check(wish("--close") == 0, "it closes");
    check(WaitForSingleObject(open_one, 5000) == WAIT_OBJECT_0, "and ends");
    if (WaitForSingleObject(open_one, 0) != WAIT_OBJECT_0) TerminateProcess(open_one, 1);
}
