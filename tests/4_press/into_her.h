/* into_her.h: a made-up dancer with a body and a chest of round shapes, whose forearm lies in her chest for a while; and in a further outfit too, which has no dance of its own.
 * In:     when the arm comes and goes; OWN_FOLDER, as every test that runs a program has one
 * Out:    her files; what press.exe made of them */
#pragma once
#define PROGRAM "press"
#define MOST_POINTS 1200
#define MORE_WORN { "Body", SPINE2, 0 }, { "Left chest", CHEST1, 0 }, { "Right chest", CHEST1 + RIGHT, 0 },
#include "../3_clear/lay_arm.h"
#include "../3_clear/made_up_egg.h"

enum { HER_BODY = SLEEVES + 4, HER_CHEST };                  /* of PARTS */
enum { COMES = 100, GOES_AGAIN = 220, BEFORE_THE_TIMELINE = 30 };    /* frames of the dance; its first is the 30th of the timeline */
static const struct lies INTO_HER = { { -0.54, -0.65, 0.35 }, { 0.93, 0.36, 0.02 } }, THROUGH_HER = { { 0.35, -0.92, 0.17 }, { 0.97, 0.24, -0.05 } };    /* the second lies behind her ribs, where nothing gives way */
#define FURTHER "6_characters_and_dance/Eldreda.Further.outfit"
static const char GIVES[] = "chest-gives 0.06\nfurther-outfit " FURTHER "\n";

static void shape_her(void)
{
    const struct place chest = { -0.07, 1.3, 0.07 }, wide = { 0.05, 0.05, 0.05 };    /* m, as she is built; of the left side */
    make_egg(&PARTS[HER_BODY], (struct place){ 0, 1.25, 0 }, (struct place){ 0.12, 0.2, 0.08 });
    make_egg(&PARTS[HER_CHEST], chest, wide);
    make_egg(&PARTS[HER_CHEST + 1], (struct place){ -chest.x, chest.y, chest.z }, wide);
}
/* The further outfit looks as Moonlit does. But she dances as in her default outfit in it, and in Moonlit with a left arm of her own. */
static void lay_into_her(struct lies lies, const char *text)
{
    static wchar_t from[MAX_PATH], to[MAX_PATH];
    they_dance_so(ELDREDA, 0, lies, COMES, GOES_AGAIN, text);
    swprintf_s(from, MAX_PATH, L"%s\\%s", HERE, MADE_UP[ELDREDA].moonlit);
    swprintf_s(to, MAX_PATH, L"%s\\%hs", HERE, FURTHER);
    if (!CopyFileW(from, to, FALSE)) { printf("cannot write %ls\n", to); exit(1); }
}

static const char *const HER_FILES[] = { "Eldreda.dance.pressed", "Eldreda.Moonlit.dance.pressed", "Eldreda.Further.outfit.pressed" };    /* in the order in which they are told */
enum { IN_DEFAULT_OUTFIT, IN_THE_OTHER, IN_THE_FURTHER, HER_OUTFITS };
static struct bytes made(const char *into, const char *name) { char folder[64]; sprintf_s(folder, sizeof folder, "out\\%s", into); return read_bytes(folder, name); }
static int is_made(const char *into, const char *name) { struct bytes b = made(into, name); const int is = b.at != NULL; free(b.at); return is; }
static int all_made(const char *into) { int count = 0; for (int i = 0; i < HER_OUTFITS; i++) count += is_made(into, HER_FILES[i]); return count; }
static int same_made(const char *a, const char *b, int outfit)
{
    struct bytes one = made(a, HER_FILES[outfit]), other = made(b, HER_FILES[outfit]);
    const int same = one.at && same_bytes(one, other);
    free(one.at), free(other.at);
    return same;
}
