/* card.c: opens the library that asks the graphics card, or says why it goes on without.
 * In:     card.dll beside the program; the variable WITHOUT_CARD
 * Out:    the questions that it answers
 * Test:   tests/shared/test_in_body.c */
#include "card.h"
#include "in_memory.h"
#include "said_words.h"
#include <windows.h>
#include <stdio.h>

#ifndef CARD_LIBRARY
#define CARD_LIBRARY L"card.dll"             /* as seen from the folder of the program */
#endif

static const struct card_asks *library_asks;
static bool looked;
static SRWLOCK waits = SRWLOCK_INIT;
static int waiting;                          /* how many wait for an answer right now */
static double asked_at;                      /* s; when the first of these began to */

static double now(void)
{
    LARGE_INTEGER ticks, each;
    QueryPerformanceCounter(&ticks);
    QueryPerformanceFrequency(&each);
    return (double)ticks.QuadPart / each.QuadPart;
}

static void goes_on_without(const char *why)
{
    printf(SAYS_WITHOUT_CARD ": %s\n", why);
    fflush(stdout);
    library_asks = NULL;
}

/* Only from there: a library of the same name in another folder is not ours. */
static HMODULE open_library(void)
{
    wchar_t path[1024];
    DWORD length = GetModuleFileNameW(NULL, path, _countof(path));
    if (!length || length == _countof(path)) return NULL;
    wchar_t *name = wcsrchr(path, L'\\') + 1;
    if (wcscpy_s(name, _countof(path) - (name - path), CARD_LIBRARY)) return NULL;
    return LoadLibraryExW(path, NULL, LOAD_LIBRARY_SEARCH_SYSTEM32);
}

static const struct card_asks *open_once(void)
{
    if (looked) return library_asks;
    looked = true;
    if (GetEnvironmentVariableW(L"WITHOUT_CARD", NULL, 0)) { goes_on_without("the variable WITHOUT_CARD is set"); return NULL; }
    HMODULE library = open_library();
    if (!library) { goes_on_without("there is no card.dll beside the program, as build.cmd makes it only with NVIDIA's CUDA toolkit"); return NULL; }
    card_asks_function *get = (card_asks_function *)(void *)GetProcAddress(library, CARD_ASKS_FUNCTION);
    library_asks = get ? get(CARD_ASKS_AS) : NULL;
    if (!library_asks) { goes_on_without("card.dll is of another version than this program; run build.cmd"); return NULL; }
    card_is_asked();
    const char *why = library_asks->begin();
    card_has_answered();
    if (why) goes_on_without(why);
    return library_asks;
}

/* The review room asks from two sides: for chests that give way, and for the ray-traced stage. */
const struct card_asks *card(void)
{
    static SRWLOCK opens = SRWLOCK_INIT;
    AcquireSRWLockExclusive(&opens);
    const struct card_asks *asks = open_once();
    ReleaseSRWLockExclusive(&opens);
    return asks;
}

void card_is_asked(void)
{
    AcquireSRWLockExclusive(&waits);
    if (!waiting++) asked_at = now();
    ReleaseSRWLockExclusive(&waits);
}
void card_has_answered(void)
{
    AcquireSRWLockExclusive(&waits);
    if (!--waiting) in_memory_asked_card(now() - asked_at);
    ReleaseSRWLockExclusive(&waits);
}

void card_failed(void) { goes_on_without(library_asks->went_wrong()); }
