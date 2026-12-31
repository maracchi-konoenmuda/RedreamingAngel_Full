/* test_join.c: joins a made-up section whose hair, clothes and small bones begin and end elsewhere than what is around it, and looks at what comes out.
 * In:     build/tools/join.exe; made-up dancers whose dance jumps where a test says
 * Out:    how many tests passed and failed; ends with 1 if one failed */
#define OWN_FOLDER "join"
#define PROGRAM "join"
#include "with_sections.h"

enum { BEGINS = 30, GIVES = 45 };                          /* frames; section Two is dance frames FIRST to LAST */

/* ---- What jumps: in section Two these go otherwise than around it ---- */

static double jumps(int f) { return f >= FIRST && f <= LAST; }
static double hair_goes(int f) { return 10 * sin(0.05 * f) + jumps(f) * (25 + 8 * sin(0.11 * f)); }    /* degrees, about one line, so that they can be counted together */
static int hair_jumps(int who, int moonlit, int b, int f, struct turn *own)
{
    (void)who;
    if (b != HAIR && b != SKIRT && !(b == RIBBON && moonlit)) return 0;
    *own = round_about((struct place){ 0, 0, 1 }, hair_goes(f));
    return MOVES;
}
static double elbow_jumps(int who, int moonlit, int f, int right) { (void)who; (void)moonlit; (void)right; return 0.001 * sin(0.06 * f) + 0.02 * jumps(f); }
static double size_jumps(int b, int f) { (void)b; return 1 + 0.01 * sin(0.04 * f) + 0.2 * jumps(f); }

static struct result as_it_was;
static void write_all(void)
{
    danced = hair_jumps;
    elbow_goes = elbow_jumps;
    sized = size_jumps;
    first_sized = SKIRT;
    write_bodies();
    as_it_was = read_result("movement", "6_characters_and_dance");
}

/* ---- What comes out ---- */

struct looked_at { const char *name; int moonlit, moves, bone; double limit; };    /* limit: of what is off; degrees, m, or of a size */
static const struct looked_at JUMPED[] = {
    { "hair", 0, 1, HAIR, 0.4 }, { "skirt", 0, 1, SKIRT, 0.4 }, { "a ribbon that only Moonlit has", 1, 1, RIBBON, 0.4 }, { "the place of a small bone", 0, 0, ELBOW, 0.0003 }, { "the size of a skirt", 0, 2, SKIRT, 0.003 },
};
static double number_of(const struct result *r, int who, const struct looked_at *l, int f)    /* one that says all, as each goes along or about one line only */
{
    const float *k = track_at(&r->dances[who][l->moonlit], l->moves, l->bone, f);
    if (!k) return 0;
    return l->moves == 1 ? 2 * atan2(k[3] < 0 ? -k[2] : k[2], fabs(k[3])) * 180 / 3.14159265358979 : l->moves == 0 ? k[1] : k[0];
}
static double off_at(const struct result *r, int who, const struct looked_at *l, int f)       /* how far it is in a frame from where it would be if it had gone on as in the two before */
{
    return fabs(number_of(r, who, l, f) - 2 * number_of(r, who, l, f - 1) + number_of(r, who, l, f - 2));
}
/* All that is stored, but for what may change and only between these frames: the same, bit by bit. */
static int same_but(const struct result *r, int first, int last, int also_body)
{
    static const int NUMBERS[] = { 3, 4, 3, 1 };
    for (int who = 0; who < THREE; who++) for (int outfit = 0; outfit < 2; outfit++) for (int b = 0; b < MOONLIT_BONES; b++) for (uint32_t moves = 0; moves < 4; moves++) for (int f = 0; f < FRAMES; f++) {
        if (f >= first && f <= last && (also_body || (b >= SKIRT || b == ELBOW || b == ELBOW + RIGHT))) continue;
        const float *was = track_at(&as_it_was.dances[who][outfit], moves, b, f), *is = track_at(&r->dances[who][outfit], moves, b, f);
        if (!was != !is) return 0;
        if (!is) break;
        if (memcmp(was, is, NUMBERS[moves] * sizeof *is)) return 0;
    }
    return 1;
}

/* ---- The tests ---- */

static double worst_at(const struct result *r, int border)    /* times as far off as is allowed */
{
    double most = 0;
    for (int i = 0; i < _countof(JUMPED); i++) for (int who = 0; who < THREE; who++) for (int f = border - GIVES; f < border + GIVES; f++) most = max(most, off_at(r, who, &JUMPED[i], f) / JUMPED[i].limit);
    return most;
}

static void goes_on_in_place_and_speed(void)
{
    write_text();
    check(run_on("dance.txt", "", "Two", "joined") == 0 && strstr(said, "The section is joined."), "a section is joined with what is around it");
    struct result r = carried("joined");
    if (!r.dances[0][1].at) { check(0, "and a dance of each comes out"); return; }
    for (int i = 0; i < _countof(JUMPED); i++) for (int who = 0; who < THREE; who++) {
        const struct looked_at *l = &JUMPED[i];
        double before = 0, after = 0;
        for (int end = 0; end < 2; end++) for (int f = 0; f < GIVES; f++) {
            int at = (end ? LAST + 1 : FIRST) + f;
            before = max(before, off_at(&as_it_was, who, l, at));
            after = max(after, off_at(&r, who, l, at));
        }
        if (after > l->limit) printf("  %s of %s: %.4f off before, %.4f after\n", l->name, MADE_UP[who].name, before, after);
        check(before > 40 * l->limit && after <= l->limit, "what jumped where the section begins and ends goes on in place and speed");
    }
    double first = number_of(&r, 0, &JUMPED[0], FIRST), goes_on_to = 2 * number_of(&as_it_was, 0, &JUMPED[0], FIRST - 1) - number_of(&as_it_was, 0, &JUMPED[0], FIRST - 2);
    check(fabs(first - goes_on_to) < 0.1, "the first frame is where it would be if it had gone on");
    int same = 1;
    for (int who = 0; who < THREE; who++) for (int f = FIRST + GIVES; f <= LAST; f++) same = same && !memcmp(track_at(&r.dances[who][0], 1, HAIR, f), track_at(&as_it_was.dances[who][0], 1, HAIR, f), 16);
    check(same, "after three quarters of a second the section is as it was made");
    check(same_but(&r, FIRST, LAST + GIVES, 0), "the body, the face and all other frames are the same bit by bit");
    check(run_on("dance.txt", "", "--inside Two", "inside") == 0, "it can be asked to leave alone what comes after the section");
    struct result inside = carried("inside");
    check(same_but(&inside, FIRST, LAST, 0) && worst_at(&inside, LAST + 1) <= 1, "then the section itself gives way at its end, and all others are the same bit by bit");
    free_result(&inside);
    check(same_bytes(r.movements[0], as_it_was.movements[0]), "and so is the movement as it is stored");
    free_result(&r);
}

static void what_is_accepted_stays(void)
{
    write_text_with("section 1-2 accepted One\nsection 3-4 open Two\nsection 5-6 accepted Three\n", "");
    check(run_on("dance.txt", "", "Two", "between") == 0 && strstr(said, "frames 465 to 509 give way"), "a section between two that are accepted gives way at both ends");
    struct result r = carried("between");
    check(same_but(&r, FIRST, LAST, 0), "and what is accepted is the same bit by bit");
    check(worst_at(&r, FIRST) <= 1 && worst_at(&r, LAST + 1) <= 1, "it goes on in place and speed at both ends all the same");
    free_result(&r);

    write_text_with("section 1-2 open One\nsection 3-4 way-out-open Two\nsection 5-6 open Three\n", "");    /* a reading is of frames 260 to 600 */
    check(run_on("dance.txt", "", "Two", "read") == 0 && strstr(said, "frames 270 to 314 give way"), "of a section whose way out alone is open those frames may change that a reading is of");
    reading_frames = "360-600";
    write_text_with("section 1-2 open One\nsection 3-4 way-out-open Two\nsection 5-6 open Three\n", "");
    check(run_on("dance.txt", "", "Two", "clip") == 0 && strstr(said, "frames 225 to 269 give way"), "and the game's clip in it stays: what is before it gives way");
    r = carried("clip");
    check(same_but(&r, FIRST - GIVES, FIRST - 1, 0) == 0 && worst_at(&r, FIRST) <= 1, "in place and speed");
    int same = 1;
    for (int who = 0; who < THREE; who++) for (int f = FIRST; f < 330; f++) same = same && !memcmp(track_at(&r.dances[who][0], 1, HAIR, f), track_at(&as_it_was.dances[who][0], 1, HAIR, f), 16);
    check(same, "and the clip is the same bit by bit");
    free_result(&r);
    reading_frames = "260-600";

    write_text_with("section 1-2 accepted One\nsection 3-4 accepted Two\nsection 5-6 open Three\n", "");
    check(run_on("dance.txt", "", "Two", "nothing") == 0 && strstr(said, "at frame 270 NOTHING is joined"), "between two that are accepted nothing is joined, and it is said");
}

static void where_nothing_jumps(void)
{
    write_text();
    check(run_on("dance.txt", "", "--frames 100-200 One", "calm") == 0 && strstr(said, "at frame 100 everything goes on already"), "where nothing jumps nothing is changed");
    struct result r = carried("calm");
    check(same_but(&r, 1, 0, 0), "bit by bit");
    free_result(&r);
    check(run_on("out\\joined\\dance.txt", "", "Two", "again") == 0, "what was joined can be joined again");
    struct result one = carried("joined"), other = carried("again");
    double apart = 0;
    for (int i = 0; i < _countof(JUMPED); i++) for (int who = 0; who < THREE; who++) for (int f = 0; f < FRAMES; f++)
        apart = max(apart, fabs(number_of(&one, who, &JUMPED[i], f) - number_of(&other, who, &JUMPED[i], f)) / JUMPED[i].limit);
    check(apart < 1, "and next to nothing of it changes");
    free_result(&one);
    free_result(&other);
}

static void what_is_refused(void)
{
    check(run_on("dance.txt", "", "Four", "none") != 0 && strstr(said, "Four"), "a section that is not there is refused");
    check(run_on("dance.txt", "", "", "none") != 0 && strstr(said, "join ["), "and without one it says what it needs");
}

int main(void)
{
    make_all();
    build_body("Bip001");
    write_all();
    goes_on_in_place_and_speed();
    where_nothing_jumps();
    what_is_accepted_stays();
    what_is_refused();
    printf("%d passed, %d failed\n", passed, failed);
    return failed != 0;
}
