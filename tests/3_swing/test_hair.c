/* test_hair.c: long hair that lies on made-up dancers and on a cape: whether it is kept off both as they are drawn, by what the dance's text says it lies on.
 * In:     build/tools/swing.exe, with build/card.dll if it was built, and made-up dancers with a round body, a cape and three locks, who bend down, whose cape is lifted, who hold their head far to the side, and whose hair sways as in a clip of theirs
 * Out:    ends with 1 if anything is wrong */
#define OWN_FOLDER "hair"
#define MOST_POINTS 1200
#define MORE_PARTS { "Body", SPINE2, 0 }, { "Cape", CAPE, 0 }, { "Lock 1", LOCKS, 0 }, { "Lock 2", LOCKS + 1, 0 }, { "Lock 3", LOCKS + 2, 0 }, { "Lock tip 1", LOCK_TIPS, 0 }, { "Lock tip 2", LOCK_TIPS + 1, 0 }, { "Lock tip 3", LOCK_TIPS + 2, 0 },
#define EVEN_MORE_BONES CAPE, LOCKS, LOCK_TIPS = LOCKS + 3, AFTER_TIPS = LOCK_TIPS + 2,
#define LOCK(name, on, x, y) { name, on, { x, y, -0.12 }, AS_A_LEG }
#define EVEN_MORE_BUILT { "Ctr_Cape_01", SPINE2, { 0, 1.4, -0.1 }, AS_THE_ROOM }, LOCK("Ctr_L_Lock_01", HEAD, -0.06, 1.45), LOCK("Ctr_M_Lock_01", HEAD, 0, 1.45), LOCK("Ctr_R_Lock_01", HEAD, 0.06, 1.45), \
    LOCK("Ctr_L_Lock_02", LOCKS, -0.06, 1.3), LOCK("Ctr_M_Lock_02", LOCKS + 1, 0, 1.3), LOCK("Ctr_R_Lock_02", LOCKS + 2, 0.06, 1.3),
#include "made_up_hanging.h"
#include "../3_clear/made_up_egg.h"
#define CARD_LIBRARY L"..\\card.dll"                         /* a test lies one folder deeper than the programs */
#include "../../src/shared/card.c"
void in_memory_asked_card(double seconds) { (void)seconds; }    /* nobody counts it here */

static const struct place BODY_MIDDLE = { 0, 1.2, 0 }, BODY_WIDE = { 0.14, 0.22, 0.08 };    /* m, as she is built */
static const double PIECE_LONG = 0.15, CAPE_AT = -0.1, CAPE_HALF = 0.16, CAPE_TOP = 1.4, CAPE_LONG = 0.45;
enum { HER_BODY = FACE + 1, HER_CAPE, HER_LOCKS, COLUMNS = 5, ROWS = 10 };    /* of PARTS; the cape has so many points */

static void shape_them(void)
{
    struct hung *cape = &PARTS[HER_CAPE];
    make_egg(&PARTS[HER_BODY], BODY_MIDDLE, BODY_WIDE);
    cape->corners = malloc(2 * COLUMNS * ROWS * sizeof *cape->corners);
    for (int d = 0; d < ROWS; d++) for (int a = 0; a < COLUMNS; a++) {
        int is = cape->count;
        cape->at[cape->count++] = (struct place){ CAPE_HALF * (2.0 * a / (COLUMNS - 1) - 1), CAPE_TOP - CAPE_LONG * d / (ROWS - 1), CAPE_AT };
        if (d == ROWS - 1 || a == COLUMNS - 1) continue;
        int two[2][3] = { { is, is + 1, is + COLUMNS }, { is + 1, is + COLUMNS + 1, is + COLUMNS } };    /* as seen from behind her they face there */
        for (int i = 0; i < 2; i++) memcpy(cape->corners[cape->triangles++], two[i], sizeof two[i]);
    }
    for (int i = 0; i < 6; i++) for (int down = 0; down <= 4; down++) for (int side = -1; side <= 1; side++) {
        struct hung *lock = &PARTS[HER_LOCKS + i];
        lock->at[lock->count++] = sum(built[LOCKS + i].at, (struct place){ 0.01 * side, -PIECE_LONG * down / 4, 0 });
    }
}

static uint32_t settings_for_hair(int who, int moonlit, int put)
{
    (void)moonlit;
    if (!put) return 1;
    put_cloth("Her_Long_Hair", 9, 0, 0, 0, (double[]){ 1, 0.5, 0.5, 0.5 });
    for (int i = 0; i < 3; i++) put_line_of(who, 3 * i, LOCKS + i, LOCK_TIPS - LOCKS, 2, (double[]){ -PIECE_LONG, 0, 0 }, 0, 3);
    return 1;
}
#define HAIR_HANGS "hangs Her_Long_Hair on-her 12 0.4 0.4 10 0.012\n"

/* First the cape is thrown up behind her, faster than what is evened out goes along; later she bends down, and her hair falls onto her back. */
enum { CAPE_UP = 280, CAPE_DOWN = 340, BENDS = 410 };
static const double LIFTED = 45, BENT = 80;                  /* degrees */
static int lifts_and_bends(int who, int moonlit, int b, int f, struct turn *own)
{
    (void)who; (void)moonlit;
    double degrees = b == CAPE ? LIFTED * (from_to(f, CAPE_UP, CAPE_UP + 6) - from_to(f, CAPE_DOWN, CAPE_DOWN + 6)) : b == ALL ? BENT * from_to(f, BENDS, BENDS + 30) : 0;
    if (b != CAPE && b != ALL) return b >= LOCKS && b < LOCKS + 6 ? (*own = built[b].turn, STANDS_OTHERWISE) : 0;
    *own = then(round_about((struct place){ 1, 0, 0 }, degrees), built[b].turn);
    return MOVES;
}

static struct place seen_as_built(const struct posed *p, int bone, struct place at)    /* where in the room it would be if that bone were as it was built */
{
    return sum(built[bone].at, turned_by(built[bone].round, by(turned_by(undone(p->round[bone]), off(at, p->at[bone])), 1 / p->larger)));
}
/* The least that any point of the locks is off, in m; below 0: it is in her, or in front of the cape. */
static void how_near(const struct result *r, int who, int first, int last, double *body, double *cape)
{
    *body = *cape = 1;
    for (int f = first; f <= last; f++) {
        struct posed p = pose(r, who, 0, f);
        for (int i = 0; i < 6; i++) for (int k = 0; k < PARTS[HER_LOCKS + i].count; k++) {
            struct place at = hangs(&p, LOCKS + i, PARTS[HER_LOCKS + i].at[k]), in = off(seen_as_built(&p, SPINE2, at), BODY_MIDDLE), on = seen_as_built(&p, CAPE, at);
            double times_out = length_of((struct place){ in.x / BODY_WIDE.x, in.y / BODY_WIDE.y, in.z / BODY_WIDE.z });
            *body = min(*body, length_of(in) * (1 - 1 / times_out));
            if (fabs(on.x) < CAPE_HALF / 2 && on.y < CAPE_TOP - 0.05 && on.y > CAPE_TOP - CAPE_LONG + 0.05) *cape = min(*cape, CAPE_AT - on.z);
        }
    }
}

/* Later still: her head leans far to the side, and is held there. */
enum { LEANS = 300, HANGS_BY = 400 };
static const double LEANT = 45;                              /* degrees */
static int leans_and_holds(int who, int moonlit, int b, int f, struct turn *own)
{
    (void)who; (void)moonlit;
    if (b != HEAD) return b >= LOCKS && b < LOCKS + 6 ? (*own = built[b].turn, STANDS_OTHERWISE) : 0;
    *own = then(round_about((struct place){ 0, 0, 1 }, LEANT * from_to(f, LEANS, LEANS + 20)), built[b].turn);
    return MOVES;
}
static double most_from_down(const struct result *r, int who, int first, int last)    /* degrees, of any piece of the locks */
{
    double most = 0;
    for (int f = first; f <= last; f++) {
        struct posed p = pose(r, who, 0, f);
        for (int i = 0; i < 6; i++) {
            struct place goes = off(ends_at(&p, LOCKS + i, (struct place){ -PIECE_LONG, 0, 0 }), p.at[LOCKS + i]);
            most = max(most, acos(max(-1, min(1, -goes.y / length_of(goes)))) * 180 / 3.14159265358979);
        }
    }
    return most;
}

/* And her cape flips to and fro, so that its back is on one side of the locks for three frames, and on the other for the next three. */
enum { FLIPS = 300, FLIPS_NO_MORE = 360, FLIPS_EVERY = 3 };
static const double FLIPPED = 80;                            /* degrees */
static int flips(int who, int moonlit, int b, int f, struct turn *own)
{
    (void)who; (void)moonlit;
    if (b != CAPE) return b >= LOCKS && b < LOCKS + 6 ? (*own = built[b].turn, STANDS_OTHERWISE) : 0;
    double degrees = f < FLIPS || f >= FLIPS_NO_MORE ? 0 : (f - FLIPS) / FLIPS_EVERY % 2 ? -FLIPPED : FLIPPED;
    *own = then(round_about((struct place){ 0, 1, 0 }, degrees), built[b].turn);
    return MOVES;
}
static double most_jump(const struct result *r, int who, int first, int last)    /* degrees: so much more or less any piece of the locks turns from one frame to the next than from the one before */
{
    double most = 0;
    for (int f = first; f <= last; f++) {
        struct posed was = pose(r, who, 0, f - 1), is = pose(r, who, 0, f), next = pose(r, who, 0, f + 1);
        for (int b = LOCKS; b < LOCKS + 6; b++) {
            struct turn goes_on = then(then(is.own[b], undone(was.own[b])), is.own[b]), t = then(undone(goes_on), next.own[b]);
            most = max(most, 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / 3.14159265358979);
        }
    }
    return most;
}

/* At last they stand still, and their hair sways as in a clip that goes round: aslant to and fro, and turning about itself, further forwards than their backs are away. */
enum { ROUND = 120, SWAYS_FROM = 300 };                      /* frames */
static const double SWAYS = 14;                              /* degrees */
static struct turn swayed(double f) { return round_about((struct place){ 1, 0, 2 }, SWAYS * sin(2 * 3.14159265358979 * f / ROUND)); }
static uint32_t clip_of_air(int put)
{
    if (!put) return 1;
    put_clip("Her_Breeze_Loop", 5, 1, UINT32_MAX, ROUND + 1, 3, 0);
    for (int b = LOCKS; b < LOCKS + 3; b++) {
        put_track(1, (uint32_t)b, ROUND + 1);
        for (int f = 0; f <= ROUND; f++) { struct turn t = then(built[b].turn, swayed(f)); put_floats(4, &t.x); }
    }
    return 1;
}
static int stands(int who, int moonlit, int b, int f, struct turn *own)
{
    (void)who; (void)moonlit; (void)f;
    return b >= LOCKS && b < LOCKS + 6 ? (*own = built[b].turn, STANDS_OTHERWISE) : 0;
}
static double off_the_clip(const struct result *r, int who, int first, int last)    /* degrees, the most of any upper piece */
{
    double most = 0;
    for (int f = first; f <= last; f++) {
        struct posed p = pose(r, who, 0, f);
        for (int b = LOCKS; b < LOCKS + 3; b++) {
            struct turn t = then(undone(then(built[b].turn, swayed(f))), p.own[b]);
            most = max(most, 2 * atan2(sqrt(t.x * t.x + t.y * t.y + t.z * t.z), fabs(t.w)) * 180 / 3.14159265358979);
        }
    }
    return most;
}

int main(void)
{
    more_clips = clip_of_air;
    settings_of = settings_for_hair;
    danced = lifts_and_bends;
    build_body("Bip001");
    shape_them();
    make_all();
    as_it_was = read_result("movement", "6_characters_and_dance");
    of_her[ELDREDA] = HAIR_HANGS "lies-on *Spine*\nlies-on-back-of Ctr_Cape_*\n";
    of_her[LINDVERNE] = HAIR_HANGS "lies-on *Spine* *Pelvis\n";
    of_her[DRACAENE] = HAIR_HANGS "lies-on *Hand\n";
    write_text();
    check(run_on("dance.txt", "", "Two", "lies") == 0 && strstr(said, "6 of them are hair that lies on her"), "long hair is worked out");
    const bool by_card = card() != NULL;
    if (!by_card) printf("ONLY C WAS TESTED: there is no card here, or build\\card.dll was not built\n");
    check(by_card != (strstr(said, SAYS_WITHOUT_CARD) != NULL), "by the graphics card, if there is one");
    struct result r = carried("lies");
    double body, cape, was;
    how_near(&as_it_was, ELDREDA, CAPE_UP + 20, CAPE_DOWN, &body, &was);
    check(was < -0.03, "the test itself: the cape goes through the hair as it was");
    how_near(&r, ELDREDA, CAPE_UP, CAPE_DOWN, &body, &cape);
    if (cape < 0.006) printf("  %.4f m off the cape\n", cape);
    check(cape >= 0.006, "a cape that is lifted takes the hair along on its back");
    how_near(&r, LINDVERNE, BENDS, LAST, &body, &cape);
    how_near(&r, DRACAENE, BENDS, LAST, &was, &cape);
    if (body < 0.006 || was > -0.005) printf("  %.4f m off her, and %.4f where nothing says that it lies on her\n", body, was);
    check(body >= 0.006, "bent down, her hair falls onto her back and stays on it");
    check(was < -0.005, "which only the lines of the dance's text say");
    double apart = 0, before = 0, swings_on = 0;
    for (int f = CAPE_DOWN + 15; f < CAPE_DOWN + 40; f++) swings_on = max(swings_on, turned_from_standing(&r, ELDREDA, 0, f, LOCKS + 1));
    if (swings_on < 0.7) printf("  %.2f degrees\n", swings_on);
    check(swings_on >= 0.7, "and once the cape is down again the hair still sways, as it was pushed and not only moved");
    for (int b = LOCKS; b < LOCKS + 6; b++) { apart = max(apart, turned_from_standing(&r, ELDREDA, 0, BENDS - 1, b)); before = max(before, turned_from_standing(&r, ELDREDA, 0, FIRST + 20, b)); }
    if (apart > 3 || before > 0.5) printf("  %.2f degrees, and %.2f before\n", apart, before);
    check(before <= 0.5 && apart <= 3, "as she stands it hangs as it does then");
    check(else_as_it_was(&r, ELDREDA, FIRST, LAST), "nothing changes but the hair, and that only in the section");
    check(run_on("dance.txt", "set OMP_NUM_THREADS=1&& ", "Two", "one-core") == 0, "one core does it too");
    struct result alone = carried("one-core");
    check(same_dances(&alone, &r), "one core gives the same bytes as all of them");
    check(run_on("dance.txt", "set WITHOUT_CARD=1&& ", "Two", "no-card") == 0 && strstr(said, SAYS_WITHOUT_CARD), "it is done without the graphics card too, and that is said");
    struct result in_c = carried("no-card");
    check(same_dances(&in_c, &r), "and gives the same bytes as with it");
    check(run_on("dance.txt", "set WITHOUT_CARD=1&& set OMP_NUM_THREADS=1&& ", "Two", "no-card-one-core") == 0, "one core does that too");
    struct result in_c_alone = carried("no-card-one-core");
    check(same_dances(&in_c_alone, &r), "and gives the same bytes");
    check(run_on("dance.txt", "set CARD_STOPS_AFTER=8&& ", "Two", "stops") == 0 && strstr(said, SAYS_WITHOUT_CARD), "if the card stops on the way, it is done from the beginning, and that is said");
    struct result stopped = carried("stops");
    check(same_dances(&stopped, &r), "and gives the same bytes too");
    of_her[ELDREDA] = "takes-off C?pe\n" HAIR_HANGS "lies-on *Spine*\nlies-on-back-of Ctr_Cape_*\n";
    write_text();
    check(run_on("dance.txt", "", "Two", "without-cape") == 0, "she may dance without the cape");
    struct result bare = carried("without-cape");
    how_near(&bare, ELDREDA, CAPE_UP + 20, CAPE_DOWN, &body, &cape);
    if (cape > -0.03 || body < 0.006) printf("  %.4f m off the cape that she has taken off, and %.4f off her\n", cape, body);
    check(cape < -0.03 && body >= 0.006, "then her hair stays on her back, wherever the cape would be");
    of_her[DRACAENE] = HAIR_HANGS;
    write_text();
    check(run_on("dance.txt", "", "Two", "refused") && strstr(said, "lies-on"), "hair that lies on nobody knows what is refused");
    danced = leans_and_holds;
    write_bodies();
    as_it_was = read_result("movement", "6_characters_and_dance");
    of_her[DRACAENE] = "hangs Her_Long_Hair on-her 12 0.4 0.4 26 0.012\nlies-on *Hand\n";    /* these pieces are longer than real ones, and take more weight to come down */
    write_text();
    check(run_on("dance.txt", "", "Two", "leans") == 0, "a head that is held far to the side is worked out");
    r = carried("leans");
    was = most_from_down(&as_it_was, DRACAENE, HANGS_BY, LAST);
    double hangs_at = most_from_down(&r, DRACAENE, HANGS_BY, LAST);
    if (was < LEANT - 1 || hangs_at > 8) printf("  %.1f degrees from straight down, and %.1f if it only went along\n", hangs_at, was);
    check(was > LEANT - 1 && hangs_at <= 8, "with nothing in the way her hair falls until it hangs near straight down");
    danced = flips;
    write_bodies();
    as_it_was = read_result("movement", "6_characters_and_dance");
    for (int who = 0; who < THREE; who++) of_her[who] = HAIR_HANGS "lies-on *Hand\nlies-on-back-of Ctr_Cape_*\n";
    write_text();
    check(run_on("dance.txt", "", "Two", "flips") == 0, "a cape that flips to and fro is worked out");
    r = carried("flips");
    double jumps = max(max(most_jump(&r, ELDREDA, FLIPS - 20, FLIPS_NO_MORE + 20), most_jump(&r, LINDVERNE, FLIPS - 20, FLIPS_NO_MORE + 20)), most_jump(&r, DRACAENE, FLIPS - 20, FLIPS_NO_MORE + 20));
    if (jumps > 5) printf("  jumps by %.1f degrees\n", jumps);
    check(jumps <= 5, "hair that is pushed one way and then the other is not thrown to and fro");
    check(run_on("dance.txt", "set WITHOUT_CARD=1&& ", "Two", "flips-in-c") == 0, "without the card too");
    in_c = carried("flips-in-c");
    check(same_dances(&in_c, &r), "and gives the same bytes");
    danced = stands;
    write_bodies();
    as_it_was = read_result("movement", "6_characters_and_dance");
#define HAIR_SWAYS "hangs Her_Long_Hair on-her 40 1 0 0 0.012\nsways Breeze_Loop 0 330-600 by 1 comes 0 goes 0\n"    /* so stiff that it is all but where the clip has it */
    of_her[ELDREDA] = HAIR_SWAYS "lies-on *Spine*\n";
    of_her[LINDVERNE] = of_her[DRACAENE] = HAIR_SWAYS "lies-on *Hand\n";
    write_text();
    check(run_on("dance.txt", "", "Two", "sways") == 0, "long hair that sways while she stands is worked out");
    r = carried("sways");
    double freely = off_the_clip(&r, DRACAENE, SWAYS_FROM + 20, LAST), most = 0;
    for (int f = SWAYS_FROM + 20; f <= LAST; f++) most = max(most, turned_from_standing(&r, ELDREDA, 0, f, LOCKS + 1));
    how_near(&r, DRACAENE, SWAYS_FROM + 20, LAST, &was, &cape);
    how_near(&r, ELDREDA, SWAYS_FROM, LAST, &body, &cape);
    if (freely > 2 || most < 0.8 * SWAYS || was > -0.005 || body < 0.006) printf("  %.2f degrees off the clip; %.2f to and fro; %.4f m off her where nothing says that it lies on her, and %.4f\n", freely, most, was, body);
    check(freely <= 2, "it goes as in the clip, about itself too");
    check(was < -0.005 && body >= 0.006, "and is kept off her where the clip would have it in her");
    check(most >= 0.8 * SWAYS, "while it sways away from her as far as there");
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
