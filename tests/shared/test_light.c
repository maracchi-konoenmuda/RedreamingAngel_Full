/* test_light.c: has the graphics card begin to take the grain out of the light with a fence that is none, again and again, and looks whether a try leaves anything behind.
 * In:     build/card.dll if it was built, and a card if there is one
 * Out:    ends with 1 if anything is wrong. Where there is no card it says that this was left out
 *
 * What the light then looks like is seen by tests/5_play/test_hall_motion.c. */
#define COBJMACROS
#include <windows.h>
#include <dxgi.h>
#include <psapi.h>
#include <stdbool.h>
#include <stdio.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#define CARD_LIBRARY L"..\\card.dll"                         /* a test lies one folder deeper than the programs */
#include "../../src/shared/card.c"
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "dxguid.lib")
void in_memory_asked_card(double seconds) { (void)seconds; }    /* in place of the memory of make.exe */

enum { WARMING_UP = 20, TRIES = 400 };
static const double MOST_LEFT = 10;                          /* MB, after all tries: one stream of CUDA's takes a tenth of one, so these would come to 40 */
static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

static double holds(void)                                    /* MB, of the computer's memory */
{
    PROCESS_MEMORY_COUNTERS_EX now = { .cb = sizeof now };
    GetProcessMemoryInfo(GetCurrentProcess(), (PROCESS_MEMORY_COUNTERS *)&now, sizeof now);
    return (double)now.PrivateUsage / (1 << 20);
}

/* On every card that Windows knows; those that are not CUDA's are refused at once. Gives back how often it began, which is never right. */
static int try_all_cards(int times)
{
    IDXGIFactory1 *factory;
    IDXGIAdapter1 *one;
    int began = 0;
    if (FAILED(CreateDXGIFactory1(&IID_IDXGIFactory1, (void **)&factory))) return -1;
    for (UINT i = 0; SUCCEEDED(IDXGIFactory1_EnumAdapters1(factory, i, &one)); i++) {
        DXGI_ADAPTER_DESC1 about;
        IDXGIAdapter1_GetDesc1(one, &about);
        for (int k = 0; k < times; k++) {
            HANDLE no_fence = CreateEventW(NULL, FALSE, FALSE, NULL);
            began += card()->light_begin(&about.AdapterLuid, no_fence);
            CloseHandle(no_fence);
        }
        IDXGIAdapter1_Release(one);
    }
    IDXGIFactory1_Release(factory);
    return began;
}

int main(void)
{
    if (!card()) { printf("Left out: there is no card here, or build\\card.dll was not built.\n"); return 0; }
    int began = try_all_cards(WARMING_UP);
    const double before = holds();
    began += try_all_cards(TRIES);
    const double left = holds() - before;
    printf("%d tries left %.1f MB behind\n", TRIES, left);
    check(!began, "what is no fence is refused");
    check(left < MOST_LEFT, "and nothing of the try is left over");
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
