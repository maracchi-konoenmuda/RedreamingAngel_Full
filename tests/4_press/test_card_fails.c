/* test_card_fails.c: has the graphics card fail for all outfits of a made-up dancer at once, while press.exe works on them side by side, and looks whether each comes out right all the same.
 * In:     build/press.exe, and a made-up dancer. This program itself plays the card: it lies as card.dll beside a second press.exe
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "card-fails"
#include <windows.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#include "../../src/shared/card_asks.h"
#undef FAR_AWAY                                              /* another one, among the made-up things */
#include "into_her.h"

/* ---- What plays the card. Windows only lays a program into another one and does not make it ready to run: nothing here may call anything that it does not bring along itself ---- */

static volatile long begun;                                  /* outfits whose flesh is on the card */
static const long LONGEST_WAIT = 2000000000;                 /* turns; some seconds: then something else is wrong */

static const char *no_fault(void) { return NULL; }
static const char *is_lost(void) { return "the card is lost"; }
static struct card_flesh *takes_flesh(const struct flesh_at *f) { (void)f; _InterlockedIncrement(&begun); return (struct card_flesh *)&begun; }
static bool takes_frame(struct card_flesh *there, const float (*rest)[3], const float (*arms)[3]) { (void)there, (void)rest, (void)arms; return true; }
static bool does(struct card_flesh *there, int stage, int which, float by, int count) { (void)there, (void)stage, (void)which, (void)by, (void)count; return true; }
static bool runs(struct card_flesh *there, const struct flesh_run *run) { (void)there, (void)run; return true; }
static bool takes_pairs(struct card_flesh *there, int room) { (void)there, (void)room; return true; }
static bool gives_nothing(struct card_flesh *there, float (*goes)[3]) { (void)there, (void)goes; return false; }
static void lets_go(struct card_flesh *there) { (void)there; }
/* The first answer that anybody waits for never comes: and that is told to all of them at the same time. */
static bool fails(struct card_flesh *there, struct flesh_counted *to)
{
    (void)there, (void)to;
    for (long i = 0; i < LONGEST_WAIT && begun < HER_OUTFITS; i++) _mm_pause();
    return false;
}
static const struct card_asks ASKS = { .begin = no_fault, .went_wrong = is_lost, .flesh_begin = takes_flesh, .flesh_frame = takes_frame, .flesh_do = does, .flesh_run = runs, .flesh_counted = fails,
                                       .flesh_pairs = takes_pairs, .flesh_goes = gives_nothing, .flesh_end = lets_go };
__declspec(dllexport) const struct card_asks *card_asks(int asks_as) { return asks_as == CARD_ASKS_AS ? &ASKS : NULL; }

/* ---- The test ---- */

#define BESIDE HERE_NARROW "\\build"                          /* a second press.exe, and the card that fails */
static const char FRAMES_ASKED[] = "--frames 132-135 all", NO_ARM[] = "--frames 30-33 all";    /* the arm touches her only in the last few of the 24 frames that are worked out beyond the first: each takes long in C */

static int times_said(const char *what) { int times = 0; for (const char *at = said; (at = strstr(at, what)) != NULL; at++) times++; return times; }

int main(void)
{
    char own[MAX_PATH];
    hang_clothes();
    shape_her();
    make_all();
    lay_into_her(INTO_HER, GIVES);
    CreateDirectoryA(BESIDE, NULL);
    GetModuleFileNameA(NULL, own, sizeof own);
    if (!CopyFileA("build\\press.exe", BESIDE "\\press.exe", FALSE) || !CopyFileA(own, BESIDE "\\card.dll", FALSE)) { printf("cannot write into " BESIDE "\n"); return 1; }

    _putenv("WITHOUT_CARD=1");
    check(run_on("dance.txt", "", FRAMES_ASKED, "in-c") == 0 && all_made("in-c") == HER_OUTFITS && strstr(said, "WITHOUT_CARD"), "without a card flesh is worked out in C");
    check(run_on("dance.txt", "", NO_ARM, "still") == 0 && !same_made("in-c", "still", IN_DEFAULT_OUTFIT), "and gives way there, as nothing does where no arm is");
    _putenv("WITHOUT_CARD=");
    const int code = run_on("dance.txt", HERE_NARROW "\\", FRAMES_ASKED, "fails");
    check(code == 0 && strstr(said, "The flesh gives way."), "if the card fails for all outfits at once the work goes on");
    check(times_said("It goes on without the graphics card, in C: the card is lost") == 1, "it says so, and why, and once only");
    for (int i = 0; i < HER_OUTFITS; i++) check(same_made("in-c", "fails", i), HER_FILES[i]);    /* the same as in C from the beginning */
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
