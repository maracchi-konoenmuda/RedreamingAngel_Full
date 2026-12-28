/* run.h: starts another program without a window, and has it end if we do.
 * In:     a command, and a file for what it says
 * Out:    whether it ended well; its bytes, or ours to it, if asked for
 * Test:   tests/1_read/test_read.c */
#pragma once
#include "reason.h"
#include <stdio.h>
#include <wchar.h>

enum pipe { NO_PIPE, FROM_IT, TO_IT };
struct program { void *process; FILE *pipe; const wchar_t *log; unsigned long code; };    /* code: what it ended with, once it has */

bool program_start(struct program *p, wchar_t *command, const wchar_t *log, enum pipe pipe, char why[REASON_ROOM]);    /* what it says is added to the log */
bool program_end(struct program *p, char why[REASON_ROOM]);              /* closes the pipe and waits. False if it ended badly */
bool program_run(wchar_t *command, const wchar_t *log, char why[REASON_ROOM]);    /* both */
