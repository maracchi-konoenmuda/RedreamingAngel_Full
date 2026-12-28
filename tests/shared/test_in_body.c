/* test_in_body.c: asks of many places whether they are in a made-up body and which triangle of it is nearest: the graphics card, and C, against looking at every triangle.
 * In:     src/shared/in_body.c and what it needs; build/card.dll if it was built, and a card if there is one
 * Out:    ends with 1 if anything is wrong. Where there is no card it says so, and only C is tested */
#include <windows.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#undef far                                                   /* words of 16-bit Windows */
#undef near
#define CARD_LIBRARY L"..\\card.dll"                         /* a test lies one folder deeper than the programs */
#include "../../src/shared/card.c"
static double waited;
void in_memory_asked_card(double seconds) { waited += seconds; }    /* in place of the memory of make.exe */
#include "../../src/shared/in_body.c"
#include "../../src/shared/memory.c"

static int passed, failed;
static void check(bool right, const char *what) { if (right) passed++; else { failed++; printf("FAILED: %s\n", what); } }

enum { MOST_POINTS = 4000, MOST_TRIANGLES = 8000, PLACES = 300, POSES = 300 };    /* more poses than the card is given at once */
static int corners[MOST_TRIANGLES][3];
static bool outer[MOST_TRIANGLES];
static struct vector at[POSES][MOST_POINTS], places[POSES][PLACES];
static struct in_pose poses[POSES];
static int given[POSES][PLACES];
static struct drawn_body body = { .corners = corners, .outer = outer };
static const struct ahead_of TOWARDS_US = { { 0, 0, 0 }, { 1, 0, 0 }, { 0, 1, 0 }, { 0, 0, 1 } };

static double by_chance(void) { static unsigned long long is = 20261227; is = is * 6364136223846793005ull + 1442695040888963407ull; return (double)(is >> 40) / (1 << 24); }    /* the same each time; from 0 to 1 */
static float off_by(double far) { return (float)((2 * by_chance() - 1) * far); }

/* ---- A block, of which it is known by hand ---- */

static const float WIDE = 0.05f;                             /* m; from its middle to each side */
static void add_triangle(int a, int b, int c) { const int those[3] = { a, b, c }; memcpy(corners[body.count], those, sizeof those); outer[body.count++] = true; }
/* Points 0 to 7: x, y and z of each are its three bits. The front comes first, cut from point 4 to point 7: right below the cut, then above it. */
static void make_block(void)
{
    static const int SIDES_OF_IT[6][4] = { { 4, 5, 7, 6 }, { 1, 0, 2, 3 }, { 0, 4, 6, 2 }, { 5, 1, 3, 7 }, { 6, 7, 3, 2 }, { 0, 1, 5, 4 } };
    body.count = 0;
    body.skin.count = 8;
    for (int i = 0; i < 8; i++) at[0][i] = (struct vector){ i & 1 ? WIDE : -WIDE, i & 2 ? WIDE : -WIDE, i & 4 ? WIDE : -WIDE };
    for (int s = 0; s < 6; s++) { const int *q = SIDES_OF_IT[s]; add_triangle(q[0], q[1], q[2]); add_triangle(q[0], q[2], q[3]); }
    poses[0] = (struct in_pose){ at[0], places[0], TOWARDS_US };
}

static void of_a_block(void)
{
    static const struct { struct vector is; int triangle; const char *what; } KNOWN[] = {
        { { 0.02f, 0.01f, 0.04f }, 0, "below the cut of the front, its lower half is nearest" },
        { { 0.01f, 0.02f, 0.04f }, 1, "above the cut the upper half" },
        { { 0.01f, 0.01f, 0.04f }, 0, "behind the cut itself both are equally near, and the first counts" },
        { { 0, 0, 0 }, 0, "in its middle all sides are equally near, and the first of all counts" },
        { { 0.02f, 0.01f, 0.06f }, NOT_IN_HER, "before it one is not in it" },
        { { 0.02f, 0.01f, -0.06f }, NOT_IN_HER, "nor behind it, where a line ahead goes in and out again" },
        { { 0.06f, 0.01f, 0 }, NOT_IN_HER, "nor beside it" },
    };
    make_block();
    for (int i = 0; i < _countof(KNOWN); i++) places[0][i] = KNOWN[i].is;
    in_body_ask(&body, _countof(KNOWN), 0.07, poses, 1, given[0]);
    for (int i = 0; i < _countof(KNOWN); i++) { if (given[0][i] != KNOWN[i].triangle) printf("  triangle %d\n", given[0][i]); check(given[0][i] == KNOWN[i].triangle, KNOWN[i].what); }

    in_body_ask(&body, 4, 0.04, poses, 1, given[0]);
    check(given[0][0] == 0 && given[0][3] == NOT_IN_HER, "in its middle all of its surface is 5 cm away, and beyond a reach of 4 cm");
    outer[0] = outer[1] = false;
    in_body_ask(&body, 1, 0.07, poses, 1, given[0]);
    check(given[0][0] == 6 || given[0][0] == 7, "what lies under something else is not taken for the nearest");
    struct nearest n = in_body_nearest(&body, at[0], (struct vec){ 0.02, 0.01, 0.04 }, 0);
    check(fabs(n.far - 0.01) < 1e-8 && n.way.z > 0.999999, "from a place 1 cm behind the front it is 1 cm straight ahead");
}

/* ---- Round shapes in many poses, against looking at every triangle ---- */

static void add_round(struct vector middle, struct vector wide, double shakes)    /* shakes: m; by that much each point is somewhere else */
{
    enum { DOWN = 20, ROUND = 40 };
    int first = body.skin.count;
    for (int d = 0; d <= DOWN; d++) for (int r = 0; r < ROUND; r++) {
        double down = d * HALF_ROUND / DOWN, round = r * 2 * HALF_ROUND / ROUND;
        at[0][body.skin.count++] = (struct vector){ middle.x + (float)(wide.x * sin(down) * sin(round)) + off_by(shakes), middle.y + (float)(wide.y * cos(down)) + off_by(shakes), middle.z + (float)(wide.z * sin(down) * cos(round)) + off_by(shakes) };
    }
    for (int d = 0; d < DOWN; d++) for (int r = 0; r < ROUND; r++) {
        int a = first + d * ROUND + r, b = first + d * ROUND + (r + 1) % ROUND;
        add_triangle(a, a + ROUND, b);
        add_triangle(b, a + ROUND, b + ROUND);
    }
}

/* At each pole all of one row of points are at one spot, so half of the triangles there have no area. */
static void make_dancer(void)
{
    body.count = body.skin.count = 0;
    add_round((struct vector){ 0, 1.2f, 0 }, (struct vector){ 0.15f, 0.25f, 0.1f }, 0);
    add_round((struct vector){ -0.07f, 1.3f, 0.07f }, (struct vector){ 0.05f, 0.05f, 0.05f }, 0.003);
    for (int t = 0; t < 40; t++) { memcpy(corners[body.count], corners[1600 + 37 * t], sizeof *corners); outer[body.count++] = true; }    /* some are there twice */
    for (int t = 0; t < 40; t++) add_triangle(17 * t, 17 * t + 1, 1600 - 11 * t);    /* needles right through her */
    for (int t = 0; t < body.count; t += 7) outer[t] = false;
    for (int p = 0; p < POSES; p++) {
        struct quat q = turn_up(p * 0.1);
        struct vec goes = { 3 + 0.01 * p, 0.02 * sin(p), -4 };
        for (int i = 0; p && i < body.skin.count; i++) {
            struct vec v = plus(turn_vec(q, exactly(at[0][i])), goes);
            at[p][i] = (struct vector){ (float)v.x + off_by(0.0005), (float)v.y + off_by(0.0005), (float)v.z + off_by(0.0005) };
        }
        for (int i = 0; i < PLACES; i++) {
            const struct vector near_by = at[p][(int)(by_chance() * (body.skin.count - 1))];    /* every third one is right at a corner, where many triangles are equally near */
            double off = i % 3 ? 0.03 : 0;
            places[p][i] = (struct vector){ near_by.x + off_by(off), near_by.y + off_by(off), near_by.z + off_by(off) };
        }
        poses[p] = (struct in_pose){ at[p], places[p], p ? (struct ahead_of){ goes, turn_vec(q, (struct vec){ 1, 0, 0 }), { 0, 1, 0 }, turn_vec(q, (struct vec){ 0, 0, 1 }) } : TOWARDS_US };
    }
}

/* A line that only grazes a triangle, right along it, may be taken to go through somewhere else, as nothing but rounding is left of it there. So a triangle counts
 * only if it lies over the square that the place is in, as the rule has always been. */
static bool lies_over(struct square is, const struct vec c[3], struct vec low)
{
    struct square from = look_square(less_of(less_of(c[0], c[1]), c[2]), low), to = look_square(more_of(more_of(c[0], c[1]), c[2]), low);
    return is.x >= from.x && is.x <= to.x && is.y >= from.y && is.y <= to.y;
}

static int by_every_triangle(const struct in_pose *pose, struct vector is, double within)
{
    struct vec place = exactly(is), p = seen_flat(&pose->of, place), low = { INFINITY, INFINITY, INFINITY }, high = times(low, -1);
    for (int i = 0; i < body.skin.count; i++) { struct vec f = seen_flat(&pose->of, exactly(pose->body[i])); low = less_of(low, f); high = more_of(high, f); }
    if (!is_in_box(p, low, high)) return NOT_IN_HER;
    int comes_out = 0, best = NOT_IN_HER;
    double far = within, share[3];
    for (int t = 0; t < body.count; t++) {
        struct vec c[3];
        for (int k = 0; k < 3; k++) c[k] = seen_flat(&pose->of, exactly(pose->body[corners[t][k]]));
        if (lies_over(look_square(p, low), c, low)) comes_out += goes_through(minus(c[0], p), minus(c[1], p), minus(c[2], p));
    }
    if (comes_out <= 0) return NOT_IN_HER;
    for (int t = 0; t < body.count; t++) {
        if (!outer[t]) continue;
        double is_far = long_is(way_to_triangle(place, exactly(pose->body[corners[t][0]]), exactly(pose->body[corners[t][1]]), exactly(pose->body[corners[t][2]]), share));
        if (is_far < far) { far = is_far; best = t; }
    }
    return best;
}

static void of_a_dancer(void)
{
    static const double WITHIN = 0.02;                       /* m; less than she is thick, so that some places are beyond reach */
    int others = 0, in_her = 0, out_of_reach = 0;
    make_dancer();
    in_body_ask(&body, PLACES, WITHIN, poses, POSES, given[0]);
    for (int p = 0; p < POSES; p++) for (int i = 0; i < PLACES; i++) {
        int is = by_every_triangle(&poses[p], places[p][i], WITHIN);
        if (is != given[p][i] && others++ < 5) printf("  pose %d, place %d: triangle %d, and not %d\n", p, i, given[p][i], is);
        in_her += is != NOT_IN_HER;
        out_of_reach += is == NOT_IN_HER && by_every_triangle(&poses[p], places[p][i], 1) != NOT_IN_HER;
    }
    printf("  %d places, %d of them in her, %d in her and beyond reach; %d answers are others\n", POSES * PLACES, in_her, out_of_reach, others);
    check(in_her > POSES * PLACES / 10 && out_of_reach > POSES, "of these places many are in her, and some of them beyond reach");
    check(!others, "the answers are those of looking at every triangle");

    make_block();                                            /* another body, and fewer places */
    places[0][0] = (struct vector){ 0.02f, 0.01f, 0.04f };
    in_body_ask(&body, 1, 0.07, poses, 1, given[0]);
    check(given[0][0] == 0, "asked of another body afterwards the answers are of that");
}

/* ---- With the card and without ---- */

static char said[4096];
static int run(const char *before, const char *program)
{
    char command[2 * MAX_PATH];
    sprintf_s(command, sizeof command, "\"%s\"%s\" once 2>&1\"", before, program);
    FILE *out = _popen(command, "r");
    said[out ? fread(said, 1, sizeof said - 1, out) : 0] = 0;
    return out ? _pclose(out) : -1;
}

/* Two that wait at the same time wait once, and what is done in between is not waited for. */
static void how_long_it_is_waited(void)
{
    enum { WAITS = 100 };                                    /* ms */
    waited = 0;
    double begins = now();
    card_is_asked(); Sleep(WAITS); card_is_asked(); Sleep(WAITS); card_has_answered(); Sleep(WAITS); card_has_answered();
    double whole = now() - begins;
    Sleep(WAITS);
    check(waited > 0.9 * 3 * WAITS / 1000 && waited <= whole, "two that wait for the card at once count once, from the first question to the last answer");
}

int main(int count, char **word)
{
    if (count > 1) {
        of_a_block();
        of_a_dancer();
        check(waited > 0 || !card(), "it is counted how long the card was waited for, if there is one");
        how_long_it_is_waited();
        printf("%d passed, %d failed\n", passed, failed);
        return failed > 0;
    }
    static const char WITHOUT[] = "It goes on without the graphics card, in C";
    char elsewhere[MAX_PATH];
    check(!run("", word[0]), "the answers are right as this computer gives them");
    printf("As this computer does it:\n%s", said);
    if (strstr(said, WITHOUT)) printf("ONLY C WAS TESTED: there is no card here, or build\\card.dll was not built\n");
    check(!run("set WITHOUT_CARD=1&& ", word[0]) && strstr(said, WITHOUT) && strstr(said, "WITHOUT_CARD is set"), "they are right without the card, and it says so");
    printf("Without the card:\n%s", said);

    CreateDirectoryA("build\\tests\\in_body", NULL);         /* where no card.dll lies in the folder above */
    CreateDirectoryA("build\\tests\\in_body\\alone", NULL);
    sprintf_s(elsewhere, sizeof elsewhere, "build\\tests\\in_body\\alone\\alone.exe");
    check(CopyFileA(word[0], elsewhere, FALSE) != 0, "it is put where there is no library");
    _putenv_s("WITHOUT_CARD", "");                           /* these tests may be run with it set, and then it would say that */
    check(!run("", elsewhere) && strstr(said, WITHOUT) && strstr(said, "no card.dll"), "they are right without the library, and it says so");
    if (failed) printf("%s", said);
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
