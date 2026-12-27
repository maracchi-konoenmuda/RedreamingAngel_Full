/* run.c: starts another program without a window, and has it end if we do.
 * In:     a command, and a file for what it says
 * Out:    whether it ended well; its bytes, or ours to it, if asked for
 * Test:   tests/1_read/test_read.c */
#include "run.h"
#include <windows.h>
#include <fcntl.h>
#include <io.h>

enum { PIPE_ROOM = 1 << 22 };    /* bytes; most of a picture, so that neither side waits for each line of it */

/* Windows ends all programs of a job once nobody holds it any more, and so also if we are killed. */
static HANDLE our_job(void)
{
    static HANDLE job;
    if (!job && (job = CreateJobObjectW(NULL, NULL)) != NULL) {
        JOBOBJECT_EXTENDED_LIMIT_INFORMATION limits = { .BasicLimitInformation.LimitFlags = JOB_OBJECT_LIMIT_KILL_ON_JOB_CLOSE };
        SetInformationJobObject(job, JobObjectExtendedLimitInformation, &limits, sizeof limits);
    }
    return job;
}

bool program_start(struct program *p, wchar_t *command, const wchar_t *log, enum pipe pipe, char why[REASON_ROOM])
{
    *p = (struct program){ .log = log };
    SECURITY_ATTRIBUTES inherited = { sizeof inherited, NULL, TRUE };
    HANDLE said = CreateFileW(log, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, &inherited, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    HANDLE nothing = CreateFileW(L"NUL", GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, &inherited, OPEN_EXISTING, 0, NULL);
    HANDLE reads = NULL, writes = NULL;
    if (said == INVALID_HANDLE_VALUE) { CloseHandle(nothing); return refuse(why, "%ls cannot be written.", log); }
    bool right = pipe == NO_PIPE || CreatePipe(&reads, &writes, &inherited, PIPE_ROOM);
    HANDLE its = pipe == FROM_IT ? writes : reads, ours = pipe == FROM_IT ? reads : writes;
    if (ours) SetHandleInformation(ours, HANDLE_FLAG_INHERIT, 0);

    STARTUPINFOW how = { .cb = sizeof how, .dwFlags = STARTF_USESTDHANDLES, .hStdInput = pipe == TO_IT ? its : nothing,
                         .hStdOutput = pipe == FROM_IT ? its : said, .hStdError = said };
    PROCESS_INFORMATION made = { 0 };
    /* Suspended until it belongs to the job, so that it cannot start anything outside of it. The owner works on this computer meanwhile: hence the priority. */
    right = right && CreateProcessW(NULL, command, NULL, NULL, TRUE, CREATE_NO_WINDOW | CREATE_SUSPENDED | BELOW_NORMAL_PRIORITY_CLASS, NULL, NULL, &how, &made);
    DWORD error = GetLastError();
    CloseHandle(said);
    CloseHandle(nothing);
    if (its) CloseHandle(its);
    if (!right) {
        if (ours) CloseHandle(ours);
        return refuse(why, "a program cannot be started (error %lu): %ls", error, command);
    }
    AssignProcessToJobObject(our_job(), made.hProcess);
    ResumeThread(made.hThread);
    CloseHandle(made.hThread);
    p->process = made.hProcess;
    if (ours) p->pipe = _fdopen(_open_osfhandle((intptr_t)ours, _O_BINARY), pipe == FROM_IT ? "rb" : "wb");
    return true;
}

bool program_end(struct program *p, char why[REASON_ROOM])
{
    DWORD code = 1;
    if (p->pipe) fclose(p->pipe);
    if (!p->process) return false;
    WaitForSingleObject(p->process, INFINITE);
    GetExitCodeProcess(p->process, &code);
    CloseHandle(p->process);
    p->process = NULL;
    return !code || refuse(why, "a program that was started ended with %lu. What it said is at the end of %ls", code, p->log);
}

bool program_run(wchar_t *command, const wchar_t *log, char why[REASON_ROOM])
{
    struct program p;
    return program_start(&p, command, log, NO_PIPE, why) && program_end(&p, why);
}
