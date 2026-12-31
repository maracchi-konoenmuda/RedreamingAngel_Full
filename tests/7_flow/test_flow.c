/* test_flow.c: has made-up dancers begin with every part of the body at a moment of its own, and sees whether the matrix says who leads, how she goes from key pose to key pose, and how late things swing.
 * In:     build/tools/flow.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "run_flow.h"

static const char STEP[] = "Step to the side", BACK[] = "Step back";
#define STEP_LINES "move 100-138 hips Step to the side\ntells light, and on the beat\nmoving-hold 211\n"
#define BACK_LINES "move 300-346 hips Step back\ntells the answer\nlike Step to the side\n"

/* One step: every part has its moment. further: how much further than usual. */
static void step(double hips, double hands, double feet, double further)
{
    for (int who = 0; who < THREE; who++) {
        go(who, PELVIS, hips, 0.2 * further, 0, 0);
        go(who, SPINE2, hips + 3, 0.2 * further, 0, 0);
        go(who, L_FOREARM, hips + 5, 0.3 * further, 0, 0);
        go(who, R_HAND, hands, 0, 0.5 * further, 0);
        go(who, HEAD, hips + 14, 0.15 * further, 0, 0);
        go(who, R_FOOT, feet, 0.4 * further, 0, 0); go(who, R_TOE, feet, 0.4 * further, 0, 0);
        tilt(who, CHEST_TILTS, hips + 3, 30);
        tilt(who, CAPE_TILTS, hips + 9, 30);
        tilt(who, SLOW_TILTS, hips + 23, 30);
        tilt(who, RIBBON_TILTS, hips + 23, 30);
    }
}

/* All parts of both sides, each so long after the one before. */
static void one_after_another(double first, const double *later)
{
    static const enum bone PARTS[6][2] = { { PELVIS, PELVIS }, { SPINE2, SPINE2 }, { HEAD, HEAD }, { L_FOREARM, R_FOREARM }, { L_HAND, R_HAND }, { L_FOOT, R_FOOT } };
    for (int who = 0; who < THREE; who++) for (int part = 0; part < 6; part++) for (int side = 0; side < (part < 3 ? 1 : 2); side++) go(who, PARTS[part][side], first + later[part], 0.3, 0, 0);
}

static void two_steps(void)
{
    stand_still();
    step(110, 118, 120, 1);
    step(220, 228, 230, 1);          /* it ends the moving hold after the first */
    step(316, 308, 325, 1.5);
    write_dances();
    write_moves("dance.txt", "120", STEP_LINES BACK_LINES);
}
static int all_three(const char *part, const char *what, double value, double within)    /* of the first step; whether it is so with all of them */
{
    int right = 0;
    for (int who = 0; who < THREE; who++) right += near_to(number_of(STEP, "", who, part, what), value, within);
    return right == THREE;
}
static int is_word(const char *part, const char *what, const char *word) { return !strcmp(word_of(STEP, "", "Eldreda", "default", part, what), word); }

static void lead_and_overlap(void)
{
    static const struct { const char *part; double after, metres; } PARTS[] = { { "hips", 0, 0.2 }, { "chest", 3, 0.2 }, { "head", 14, 0.15 }, { "arms", 5, 0.3 }, { "hands", 8, 0.5 }, { "feet", 10, 0.4 } };
    int when = 0, fast = 0, beats = 0;
    two_steps();
    check(measure("One") == 0, "a section is measured");
    for (int i = 0; i < _countof(PARTS); i++) {
        when += all_three(PARTS[i].part, "after lead, frames", PARTS[i].after, 0);
        beats += all_three(PARTS[i].part, "after lead, beats", PARTS[i].after / 30, 0.001);
        fast += all_three(PARTS[i].part, "fastest, legs a second", fastest(PARTS[i].metres), 0.05 * fastest(PARTS[i].metres));
    }
    check(when == _countof(PARTS), "of every part it says how many frames after the lead it begins, whoever dances");
    check(beats == _countof(PARTS), "and how many beats");
    check(fast == _countof(PARTS), "and how fast it gets by the length of her own leg, so that size makes no difference");
    check(is_word("move", "lead", "hips") && all_three("move", "lead begins, frame", 104, 1) && is_word("move", "last to begin", "head"), "the lead is the part that begins first, and the last is told too");
    check(is_word("hands", "side", "right") && is_word("arms", "side", "left"), "and on which side");
    check(says(STEP, "", "") && says("the key pose tells: light, and on the beat", "", "") && says("hips", "+0 (0.00)*", "") && says("hands", "+8 (0.27) ", "r"), "it is told to people too, with what the key pose tells");
    check(!says(BACK, "", ""), "and nothing of another section");

    stand_still();
    one_after_another(110, (double[]){ 6, 1, 0, 1, 9, 12 });
    for (int who = 0; who < THREE; who++) go(who, R_HAND, 130, 0, 0.6, 0);
    write_dances();
    measure("One");
    check(is_word("chest", "begins with the lead", "yes") && is_word("head", "begins with the lead", "yes") && is_word("hips", "begins with the lead", "no"), "what begins within a frame begins together, and no more");
    check(all_three("hands", "after lead, frames", 9, 0), "the first beginning counts, not the fastest moment");

    stand_still();
    step(110, 118, 120, 1);
    for (int who = 0; who < THREE; who++) for (int f = 0; f < FRAMES; f++) way[who][L_HAND][f][0] += f * 0.03 - 0.005 * sin((f + BEGINS_IN - 100) * 0.4);    /* it goes on and on, but a little faster from frame 100 on */
    write_dances();
    measure("One");
    check(is_word("move", "lead", "hips") && is_word("hands", "begins with the lead", "no"), "what only goes on as before does not lead");

    stand_still();
    for (int who = 0; who < THREE; who++) {
        go(who, PELVIS, 122, 0.3, 0, 0);
        tilt(who, CHEST_TILTS, 110, 40);
        tilt(who, HEAD_NODS, 116, 40);
        go(who, L_HAND, 112, 0, 0.3, 0); go(who, R_HAND, 127, 0, 0.3, 0);
    }
    write_dances();
    measure("One");
    check(is_word("move", "lead", "chest") && all_three("head", "after lead, frames", 6, 0), "a chest that only turns can lead, and a head that only nods goes too");
    check(is_word("arms", "after lead, frames", "none") && says("arms", "hardly moves", ""), "what stands still does not begin");
    check(is_word("move", "last to begin", "hands") && is_word("move", "last to begin, side", "right") && all_three("move", "last to begin, frames after lead", 17, 0), "of two hands each has its own beginning");
}

static void from_key_pose_to_key_pose(void)
{
    stand_still();
    one_after_another(120, (double[]){ 0, 0, 0, 0, 0, 0 });
    write_dances();
    write_moves("dance.txt", "120", "move 95-132 hips Step to the side\n");
    measure("One");
    check(all_three("move", "tsume from, frame", 115, 1) && all_three("move", "tsume until, frame", 125, 1) && is_word("move", "tsume is clear", "yes"), "the tsume is where the whole body is faster than half its fastest");
    check(all_three("move", "tame, frames", 20, 1), "a slow stretch before it is a tame");
    check(all_three("move", "key pose, frame", 134, 6) && all_three("move", "settle, frames", number_of(STEP, "", ELDREDA, "move", "key pose, frame") - number_of(STEP, "", ELDREDA, "move", "tsume until, frame"), 0), "she settles until she is slowest");
    check(all_three("move", "fastest, legs a second", fastest(0.3), 0.15 * fastest(0.3)), "and it says how fast the whole body is");
    write_moves("dance.txt", "120", "move 111-129 hips Step to the side\n");
    measure("One");
    check(is_word("move", "tame, frames", "none"), "right before the tsume there is none");

    stand_still();
    for (int who = 0; who < THREE; who++) {
        go(who, PELVIS, 122, 0.3, 0, 0); go(who, SPINE2, 122, 0.3, 0, 0);
        go(who, R_HAND, 106, -0.08, 0, 0); go(who, R_HAND, 124, 0.5, 0, 0);
        go(who, L_HAND, 112, 0, 0.4, 0); go(who, L_HAND, 121, 0.3, 0, 0); go(who, L_HAND, 130, 0, -0.4, 0);
        go(who, R_TOE, 112, 0, 0.2, 0);
    }
    write_dances();
    write_moves("dance.txt", "120", "move 96-142 hips Step to the side\n");
    measure("One");
    check(is_word("move", "wind-back, part", "hands") && is_word("move", "wind-back, side", "right") && all_three("move", "wind-back, share of its way", 0.19, 0.02) && all_three("move", "wind-back, frame", 114, 2), "what goes back before it goes on winds back");
    check(is_word("move", "breakdown, part", "hands") && is_word("move", "breakdown, side", "left") && all_three("move", "breakdown, legs from the straight way", 0.5, 0.03) && all_three("move", "breakdown, frame", 121, 1), "the breakdown is where a part is furthest from the straight way");
    check(is_word("move", "left foot planted", "all through") && !strncmp(word_of(STEP, "", "Eldreda", "default", "move", "right foot planted"), "until 10", 8), "a foot that is lifted is not planted, though it is still");
    two_steps();
    measure("One");
    check(is_word("move", "wind-back, part", "none") && is_word("move", "breakdown, part", "none"), "what goes straight has neither");
    check(!strncmp(word_of(STEP, "", "Eldreda", "default", "move", "right foot planted"), "from 12", 7), "one that steps is planted once it is there");
}

static void against_the_text(void)
{
    int holds;
    two_steps();
    measure("One");
    holds = all_three("move", "moving hold until, frame", 215, 4);
    check(holds, "a moving hold lasts until the body goes again");
    check(says("Lead and key pose are as the text says.", "", "") && !says("DIFFERENT", "", ""), "where text and dance say the same it says so");
    check(!strcmp(word_of(STEP, "", "text", "", "move", "lead"), "hips") && !strcmp(word_of(STEP, "", "text", "", "move", "key pose, frame"), "138") && !strcmp(word_of(STEP, "", "text", "", "move", "moving hold until, frame"), "211")
          && !strcmp(word_of(STEP, "", "text", "", "move", "key pose tells"), "light, and on the beat"), "what is meant stands beside what is measured");
    check(measure("Two") == 0, "a text that says otherwise is no fault");
    check(says("DIFFERENT lead: by the text hips", "Lindverne it is hands, 8 frames before", ""), "it says who leads instead, and by how much");
    write_moves("dance.txt", "120", "move 100-165 hips Step to the side\nmove 170-200 feet Nothing\nmoving-hold 208\n");
    measure("One");
    check(says("DIFFERENT key pose: by the text it is at 165", "Dracaene settles from 12", " to 14"), "where the key pose is instead");
    check(says("nothing moves", "", "") && !strcmp(word_of("Nothing", "", "Eldreda", "default", "hands", "after lead, frames"), "none") && !strcmp(word_of("Nothing", "", "Eldreda", "default", "move", "lead"), "none"), "a move without movement has no lead");
    write_moves("dance.txt", "120", "move 100-138 hips Step to the side\nmoving-hold 180\n");
    measure("One");
    check(says("DIFFERENT moving hold: by the text it goes until 180; on Eldreda until 2", "", ""), "and until when a moving hold goes");
    for (int who = 0; who < THREE; who++) for (int f = 122 - BEGINS_IN; f < 220 - BEGINS_IN; f++) for (int bone = PELVIS; bone <= SPINE2; bone++) way[who][bone][f][0] += 0.08 * sin((f + BEGINS_IN - 122) * 0.3);
    write_dances();
    measure("One");
    check(says("DIFFERENT moving hold: by the text it goes until 180; Eldreda has none", "", ""), "or that there is none");
    two_steps();
    write_moves("dance.txt", "120", "move 100-138 chest Step to the side\n");
    measure("One");
    check(says("DIFFERENT lead: by the text chest", "Eldreda it is hips, 3 frames before", ""), "three frames can be seen");
    stand_still();
    one_after_another(110, (double[]){ 0, 1, 4, 5, 7, 9 });
    write_dances();
    measure("One");
    check(!says("DIFFERENT lead", "", ""), "one frame cannot");
}

static void patterns(void)
{
    static const char LINES[] = "move 100-135 hips Step to the side\n";
    write_moves("dance.txt", "120", LINES);
    stand_still();
    one_after_another(112, (double[]){ 0, 0, 0, 1, 1, 0 });
    write_dances();
    check(measure("One") == 0 && is_word("move", "looks like", "Cardboard") && says("To look at: Cardboard on Lindverne?", "", ""), "parts that begin and stop together look like Cardboard, and that is no fault either");
    for (int who = 0; who < THREE; who++) go(who, L_HAND, 122, 0.3, 0, 0);
    write_dances();
    measure("One");
    check(is_word("move", "looks like", "none"), "but not if one of them goes on after the others");
    stand_still();
    one_after_another(108, (double[]){ 0, 4, 8, 12, 16, 20 });
    write_dances();
    measure("One");
    check(is_word("move", "looks like", "Dominoes") && says("To look at: Dominoes on Eldreda?", "chest +4", "feet +20"), "the same wait for every part looks like Dominoes");
    stand_still();
    one_after_another(108, (double[]){ 0, 2, 9, 12, 13, 20 });
    write_dances();
    measure("One");
    check(is_word("move", "looks like", "none") && !says("To look at", "", ""), "other waits look like neither");
    two_steps();
    measure("One");
    check(is_word("move", "looks like", "Statue") && says("To look at: Statue on Dracaene?", "until 211", ""), "a moving hold in which nothing moves looks like a Statue");
    for (int who = 0; who < THREE; who++) for (int f = 0; f < FRAMES; f++) tilts[who][SLOW_TILTS][f] += 0.5 * sin(f * 0.1);
    write_dances();
    measure("One");
    check(is_word("move", "looks like", "none"), "a cape that still swings keeps it alive");
}

static void what_swings(void)
{
    int from = 0;
    two_steps();
    measure("One");
    check(all_three("Cape", "late, frames", 6, 0) && all_three("Slow cape", "late, frames", 20, 0) && all_three("Slow cape", "late, beats", 20 / 30.0, 0.001), "of what hangs it says how much later it turns than what carries it");
    check(all_three("Slow cape", "at rest after tsume, frames", 133 + 6 - number_of(STEP, "", ELDREDA, "move", "tsume until, frame"), 3), "how long after the tsume it comes to rest");
    for (int who = 0; who < THREE; who++) from += near_to(number_of(STEP, "", who, "Cape", "from hanging, degrees, most"), 30, 0.2);
    check(from == THREE && all_three("Cape", "from hanging, degrees, mean", 26, 2), "and how far from hanging it is");
    check(is_word("Tassel", "late, frames", "") && says("Eldreda: the dance keys nothing of Tassel", "", ""), "of what the dance does not key it says just that");
    check(is_word("Ribbon", "late, frames", "") && !strcmp(word_of(STEP, "", "Eldreda", "Moonlit", "Ribbon", "late, frames"), "none") && says("Eldreda, Moonlit", "", ""), "what only Moonlit has is there, and nothing carries it that turns");
    check(!strcmp(word_of(STEP, "", "Eldreda", "Moonlit", "Cape", "late, frames"), "6") && !strcmp(word_of(STEP, "", "Eldreda", "Moonlit", "hands", "after lead, frames"), "8"), "all of both outfits is written");
    for (int who = 0; who < THREE; who++) for (int f = 0; f < FRAMES; f++) tilts[who][SLOW_TILTS][f] += 20 * sin(f * 0.2);
    write_dances();
    measure("One");
    check(is_word("Slow cape", "at rest after tsume, frames", "none") && says("Slow cape", "goes on", "") && near_to(number_of(STEP, "", ELDREDA, "Slow cape", "from hanging, degrees, most"), 50, 1), "what never rests in the moving hold is said to go on");
    stand_still();
    step(110, 118, 120, 1);
    step(142, 150, 152, 1);
    write_dances();
    measure("One");
    check(is_word("move", "moving hold from, frame", "none") && says("Slow cape", "at most", " -") && !says("Slow cape", "goes on", ""), "where the next move follows at once nobody asks whether it rests");
}

static void held_beside(void)
{
    two_steps();
    measure("Two");
    check(near_to(number_of(BACK, "like", ELDREDA, "hands", "after lead, frames"), 8, 0) && near_to(number_of(BACK, "", ELDREDA, "hands", "after lead, frames"), 0, 0), "a move is shown beside the one it is like");
    check(says("Beside \"Step to the side\", which it is like", "frames 100 to 138", "no faults"), "and it says which that is");
    check(says("hands", "+0 | +8 (-0.27)", "(+"), "with the differences");
    check(!strcmp(word_of(BACK, "", "text", "", "move", "like"), STEP), "other programs read it too");

    /* The same dance again, but the hands go later and not so far, and another tempo, in a folder of its own; there one of them has no dance. */
    static const char AGAINST[] = "One --against " HERE_NARROW "\\other.txt";
    stand_still();
    step(110, 121, 120, 0.8);
    folder = "other";
    write_dances();
    write_moves("other.txt", "120", "");
    check(measure(AGAINST) == 0, "two versions of a dance are held against each other");
    check(near_to(number_of(STEP, "against", LINDVERNE, "hands", "after lead, frames"), 11, 0) && says("Beside the same frames of the other dance", "frames 100 to 138", ""), "a text without moves is measured in the same frames");
    check(says("hands", "+8 | +11 (-0.10)", ""), "and differs where it does");
    write_moves("other.txt", "150", "move 98-140 hips Step to the side\n");
    folder = "6_characters_and_dance";
    measure(AGAINST);
    check(!strcmp(word_of(STEP, "against", "Eldreda", "default", "hands", "after lead, beats"), "0.458") && says("hands", "+8 | +11 (-0.19)", "") && says("Beside the same move of the other dance", "frames 98 to 140", ""),
          "a move of the same name counts in its own frames, and by the beats of its own tempo");
    DeleteFileW(L"build\\tests\\flow\\other\\Eldreda.dance");
    check(measure(AGAINST) == 2 && says("she is not there", "", "") && near_to(number_of(STEP, "", ELDREDA, "hands", "after lead, frames"), 8, 0), "who cannot be measured there is said to be missing");
}

static void proposals(void)
{
    int first = 0, last = 0, held = 0, then = 0, after = 0;
    char lead[16] = "", pasted[1024];
    two_steps();
    step(560, 552, 570, 1);
    step(650, 660, 662, 1);
    write_dances();
    check(measure("3") == 0 && says("No moves are written for this section", "", ""), "a section without moves gets proposals");
    const char *line = strstr(said, "\nmove ");
    check(line && sscanf(line, "\nmove %d-%d %15s open\ntells        open\nmoving-hold %d", &first, &last, lead, &held) == 4 && first >= 510 && first < 552 && last >= 566 && last <= 590 && !strcmp(lead, "hands") && abs(held - 647) <= 3,
          "each from key pose to key pose, with the lead and a moving hold as measured");
    const char *next = line ? strstr(line + 1, "\nmove ") : NULL;
    check(next && sscanf(next, "\nmove %d-%d", &then, &after) == 2 && then == held && after >= 660 && after <= 690, "the next begins where that ends");
    check(says("not filled in yet: what she does, and what the key pose tells", "", "") && !strcmp(word_of("open", "", "Eldreda", "default", "hands", "after lead, frames"), "0"), "what it means is left open, and the moves are measured as well");
    if (line) {
        const char *end = strstr(line, "\n\n");
        sprintf_s(pasted, sizeof pasted, "%.*s\n", (int)(end - line), line);
        write_moves("dance.txt", "120", pasted);
        check(measure("3") == 0 && !says("No moves are written", "", "") && says("not filled in yet", "", "") && says("as the text says", "", "") && !says("DIFFERENT", "", ""), "the lines can be put into the text as they are; then it names what is not filled in");
    }
    stand_still();
    write_moves("dance.txt", "100", "");    /* a beat has 36 frames */
    one_after_another(640, (double[]){ 0, 0, 0, 0, 0, 0 });
    one_after_another(654, (double[]){ 0, 0, 0, 0, 0, 0 });
    one_after_another(668, (double[]){ 0, 0, 0, 0, 0, 0 });
    write_dances();
    measure("3");
    int count = 0;
    for (line = said; (line = strstr(line, "\nmove ")) != NULL; line++) count++;
    check(count == 2, "what is much shorter than a beat is a part of a move");
    stand_still();
    step(40, 40, 45, 1);
    step(250, 250, 255, 1);
    write_dances();
    write_moves("dance.txt", "60", "");    /* a beat has 60 frames; they are quiet again 35 after the section begins */
    measure("1");
    int proposed = 0, shortest = FRAMES;
    for (line = said; (line = strstr(line, "\nmove ")) != NULL; line++) if (sscanf(line, "\nmove %d-%d", &first, &last) == 2) { proposed++; shortest = min(shortest, last - first); }
    printf("  the shortest of %d proposed moves has %d frames\n", proposed, shortest);
    check(proposed > 1 && shortest >= 0.7 * 60, "nor is a move shorter than that because its moving hold begins early");
    check(measure("3") == 2 && says("Three: the dance is over before it begins", "", "") && says("Not all of it could be measured", "", ""), "a section behind the end of the dance is told");
    stand_still();
    write_moves("dance.txt", "100", "");
    write_dances();
    check(measure("3") == 0 && says("none can be proposed", "", ""), "where nobody moves nothing is proposed");
}

static void what_the_text_says(void)
{
    static const char *const WRONG[][2] = {
        { "move 100 hips A step\n", "move needs its frames" }, { "move 100-160 knees A step\n", "move needs its frames" }, { "move 100-160 hips\n", "move needs its frames" },
        { "move 160-100 hips A step\n", "ends before it begins" }, { "move 100-160 hips A step\nmoving-hold 150\n", "over before the key pose" }, { "move 100-160 hips A step\nmoving-hold long\n", "moving-hold needs the last frame" },
        { "move 100-160 hips A step\nmove 90-95 hips B\n", "begins before the one above" }, { "move 100-160 hips A step\nmove 170-190 hips A step\n", "called so already" },
        { "tells light\n", "has to come before" }, { "move 100-160 hips A step\ntells a\ntells b\n", "such a line already" }, { "move 100-160 hips A step\nmoving-hold 170\nmoving-hold 171\n", "such a line already" },
        { "move 100-160 hips A step\ntells\n", "nothing stands after" },
    };
    int found = 0;
    two_steps();
    for (int i = 0; i < _countof(WRONG); i++) {
        write_moves("dance.txt", "120", WRONG[i][0]);
        int right = measure("One") == 3 && says("text file: line ", WRONG[i][1], "dance.txt");
        if (!right) printf("not refused: %s", WRONG[i][0]);
        found += right;
    }
    check(found == _countof(WRONG), "it says which line of a move it cannot read, and why");
    write_moves("dance.txt", "120", "move 100-138 hips A step\nlike Another\n");
    check(measure("One") == 3 && says("is to be like \"Another\", which is no other move", "", ""), "and that a move is like none");
    write_moves("dance.txt", "120", "move 100-138 hips open\nlike Later\nmove 210-250 hips open\ntells open\nmove 300-346 hands Later\n");
    check(measure("One") == 0 && says("Beside \"Later\"", "", ""), "it may stand further down, and several may be open");
}

static int lines_said(void) { int count = 0; for (const char *c = said; *c; c++) count += *c == '\n'; return count; }

static void all_on_one_screen(void)
{
    char swing[256];
    two_steps();
    check(overview("One") == 0 && says("frames", "key pose  what she does", "lead   last to begin  wind-back    tame  tsume        breakdown     settle  moving hold"), "what comes without asking is one matrix, with a head line");
    check(says("100-138      1:4.6     Step to the side ", " hips   head +14 ", "") && !says("Overlap", "", "") && lines_said() < 40, "each move is one row: its frames, bar and beat of the key pose, what she does, lead, and the last to begin");
    int until = (int)number_of(STEP, "", ELDREDA, "move", "moving hold until, frame"), from = (int)number_of(STEP, "", ELDREDA, "move", "moving hold from, frame");
    int tsume = (int)number_of(STEP, "", ELDREDA, "move", "tsume from, frame"), ends = (int)number_of(STEP, "", ELDREDA, "move", "tsume until, frame");
    char held[64], fast[64];
    sprintf_s(held, sizeof held, " %d-%d ", from, until);
    sprintf_s(fast, sizeof fast, " %d-%d ", tsume, ends);
    check(says("100-138 ", fast, held), "and tsume and moving hold, as measured");
    check(says("100-138      light, and on the beat", "", "") && says("What text and measurement disagree about: nothing", "", "") && !says("~ Not all", "", ""), "below it stands what the key poses tell, and that text and dance agree");
    sprintf_s(swing, sizeof swing, "%.0f", number_of(STEP, "", ELDREDA, "Slow cape", "at rest after tsume, frames"));
    check(says("Eldreda", "Lindverne", "Dracaene                   late  hanging most rest") && says("Slow cape                    20 ", "   60 ", swing), "one small table tells how all that hangs swings, one dancer beside the other");
    check(strstr(said, "in Moonlit:\nRibbon") && says("Ribbon", "?", "") && says("rest: frames from the tsume of 100-138", "", ""), "with what only Moonlit has, and which moving hold it rests in");
    check(says("nothing of 6 other things", "--whole names them", "") && !says("Tassel", "", ""), "what the dance does not key is only counted");

    write_moves("dance.txt", "120", "move 100-138 hips Step to the side, and then further outwards until she is there at last\ntells a pose of which there is far more to be said than would fit into half of a line, however wide the screen may be\nmove 210-250 hips Second\ntells ready\n");
    overview("One");
    check(says("100-138 ", "Step to the side, and then further...  ", " hips ") && says("100-138      a pose of which", "may be", "") && !says("a pose of which", "ready", "") && says("210-250      ready", "", "") && says("Patterns to look at: nothing", "", ""), "what is too long for the row is cut between two words, and what the key pose tells is not cut");
    write_moves("dance.txt", "120", STEP_LINES "move 211-250 hips Second\ntells ready\n");
    overview("One");
    check(says("100-138      light, and on the beat ", "211-250      ready", ""), "two short ones stand beside each other");

    two_steps();
    step(566, 574, 576, 1);
    step(634, 636, 638, 0.12);
    write_dances();
    write_moves("dance.txt", "120", "move 556-594 hips First\nmove 620-655 hips Second\n");
    overview("3");
    check(says("rest: frames from the tsume of 556-594", "", ""), "of two moves in one moving hold it is the one that begins it");
}

static void who_goes_otherwise(void)
{
    two_steps();
    go(DRACAENE, HEAD, 124, -0.15, 0, 0); go(DRACAENE, HEAD, 127, 0.15, 0, 0);
    go(LINDVERNE, HEAD, 124, -0.15, 0, 0); go(LINDVERNE, HEAD, 132, 0.15, 0, 0);
    write_dances();
    overview("One");
    check(says("100-138 ", " head +14~ ", "") && says("~ Not all of them", "", "") && says("100-138      last to begin: Lindverne head +22", "", ""), "where one of them goes otherwise a sign says so, and below who it is and how");
    check(!says("last to begin:", "Dracaene", "") && !says("last to begin:", "Eldreda", ""), "three frames are nothing to tell");
    two_steps();
    go(ELDREDA, HEAD, 124, -0.15, 0, 0); go(ELDREDA, HEAD, 132, 0.15, 0, 0);
    write_dances();
    overview("One");
    check(says("100-138 ", " head +14~ ", "") && says("100-138      last to begin: Eldreda head +22", "", ""), "what most of them do stands in the matrix, whoever comes first in the text");
    check(says(" hips  ", "100-138", "") && !says("hips*", "", ""), "as the lead is that of the text there is no other sign");
}

static void signs_of_the_text(void)
{
    two_steps();
    check(overview("Two") == 0 && says("300-346 ", " hips* ", "") && says("* What text and measurement disagree about", "", "") && says("300-346      lead: by the text hips", "Dracaene it is hands, 8 frames before", ""), "a lead that is measured otherwise has a sign, and stands in the list");
    write_moves("dance.txt", "120", "move 100-165 hips Step to the side\n");
    overview("One");
    check(says("100-165      2:1.5* ", "", "") && says("100-165      key pose: by the text it is at 165", "", ""), "a key pose too");
    write_moves("dance.txt", "120", "move 100-138 hips Step to the side\nmoving-hold 180\n");
    overview("One");
    check(says("100-138      1:4.6 ", "*", "") && says("100-138      moving hold: by the text it goes until 180; on Eldreda", "", ""), "and a moving hold");
    stand_still();
    one_after_another(112, (double[]){ 0, 0, 0, 1, 1, 0 });
    write_dances();
    write_moves("dance.txt", "120", "move 100-135 hips Step to the side\n");
    overview("One");
    check(says("Patterns to look at", "", "") && says("100-135      Cardboard on Lindverne?", "", ""), "a pattern is named with the frames of its move");
}

static void what_is_apart(void)
{
    static const char AGAINST[] = "One --against " HERE_NARROW "\\other.txt";
    two_steps();
    overview("Two");
    check(says("300-346      like 100-138: ", "hands 0 | 8 (-8)", "") && !says("| none", "", ""), "of the move it is like it tells where they are more than a few frames apart, once for all three");
    step(566, 574, 576, 1);
    write_dances();
    write_moves("dance.txt", "120", STEP_LINES "move 556-594 hips Again\nlike Step to the side\n");
    overview("3");
    check(says("556-594      like 100-138: nothing", "", ""), "and that they are not");

    two_steps();
    stand_still();
    step(110, 121, 120, 1);
    for (int who = 0; who < THREE; who++) go(who, L_FOOT, 118, 0, 0, 0.3);
    folder = "other";
    write_dances();
    write_moves("other.txt", "120", "");
    folder = "6_characters_and_dance";
    overview(AGAINST);
    check(says("100-138      in the other dance 100-138: nothing", "", ""), "against another dance three frames are nothing either");
    check(says("swing in the same frames of the other dance: nothing", "", ""), "and what hangs swings the same");
    stand_still();
    step(110, 122, 120, 1);
    for (int who = 0; who < THREE; who++) { tilt(who, SLOW_TILTS, 133, -30); tilt(who, SLOW_TILTS, 127, 30); }
    folder = "other";
    write_dances();
    folder = "6_characters_and_dance";
    overview(AGAINST);
    check(says("in the other dance 100-138: hands 8 | 12 (-4)", "", ""), "four are told");
    check(says("swing in the same frames of the other dance: ", "Slow cape late Eldreda 20 | 14 (+6)", ""), "and what swings otherwise");
    folder = "other";
    write_moves("other.txt", "150", "");
    folder = "6_characters_and_dance";
    overview(AGAINST);
    check(says("in the other dance 100-138: ", "hands 8 | 15 (-7)", ""), "what goes by another tempo is counted in our beats");
    stand_still();
    one_after_another(108, (double[]){ 0, 20, 30, 40, 50, 60 });
    folder = "other";
    write_dances();
    folder = "6_characters_and_dance";
    overview(AGAINST);
    check(says("in the other dance 100-138: ", "head ", "arms ") && strstr(said, ";\n             "), "what is too much for one line goes on in the next");
    DeleteFileW(L"build\\tests\\flow\\other\\Eldreda.dance");
    check(overview(AGAINST) == 2 && says("in the other dance 100-138: Eldreda is not there", "", ""), "who is missing there is named");
}

static void one_or_all(void)
{
    static char all[sizeof written];
    two_steps();
    overview("One");
    strcpy_s(all, sizeof all, written);
    check(run_measure("One", "--move \"step to the side\"") == 0 && says("Overlap", "", "") && says("hands", "+8 (0.27) ", "r") && says("Lead and key pose are as the text says.", "", "") && !says("Swing over the whole", "", "") && !says("what she does", "", ""), "one move is told whole when it is asked for by what she does");
    check(*all && !strcmp(all, written), "and for other programs all is written whatever is shown");
    measure("One");
    check(!strcmp(all, written) && says("Swing over the whole section, frames", "", "") && !says("key pose  what she does", "", ""), "all moves can be told whole");
    check(run_measure("all", "--move 300-346") == 0 && says(BACK, "", "") && says("Beside \"Step to the side\"", "", "") && !says("three, ", "", "") && says("frames 300 to 346", "", ""), "or by its frames, with the one it is like");
    check(run_measure("One", "--move Hop") == 3 && says("No move there is called \"Hop\"", "", ""), "and it says when there is none");
    write_moves("dance.txt", "120", "move 700-800 hips Too long\n");
    check(overview("3") == 2 && says("700-800 was not measured of Dracaene: ", "her dance does not have all of these frames", ""), "a move beyond the end of the dance is named below the matrix");
    step(566, 574, 576, 1);
    write_dances();
    write_moves("dance.txt", "120", "");
    check(overview("3") == 0 && says("tells ", "open", "") && says(" open ", " hips ", "") && says("Not filled in yet: what she does in ", "", "") && !says("disagree", "", ""), "proposed moves stand in the matrix too, and are held against no text");
}

static void what_is_asked(void)
{
    static char once[sizeof written];
    two_steps();
    check(measure("all") == 0 && says(STEP, "", "") && says(BACK, "", "") && says("Three, bars 5 to 6", "", ""), "all sections are measured one after another");
    strcpy_s(once, sizeof once, written);
    run_flow("set OMP_NUM_THREADS=1&& ", "all --dance " HERE_NARROW "\\dance.txt --data " HERE_NARROW " --into " HERE_NARROW "\\matrix.tsv");
    check(*once && !strcmp(once, written), "one core gives the same as all of them");
    check(!strncmp(written, "section\tmove\tbeside\tfirst\tlast\tdancer\toutfit\tpart\tmeasure\tvalue\n", 64), "the file begins with what its columns are");
    write_moves("dance.txt", "120", "move 230-265 hips Before the beat\nmove 300-346 hips Step back\n");
    check(measure("Two") == 0 && says("Before the beat", "", "") && measure("One") == 0 && !says("Before the beat", "", ""), "a key pose a little before the first beat of a section belongs to that");
    check(measure("4") == 3 && says("   1  One", "", ""), "a section that is not there is not measured; it lists those that are");
    check(measure("1 --quick") == 3 && says("--quick", "", ""), "it says what it does not know");
    check(run_flow("", "One --dance " HERE_NARROW "\\dance.txt --data " HERE_NARROW " --into " HERE_NARROW "\\nowhere\\matrix.tsv") == 3 && says("cannot be written", "", ""), "and that the matrix cannot be written");
    write_moves("dance.txt", "120", "move 700-800 hips Too long\n");
    check(measure("3") == 2 && says("her dance does not have all of these frames", "", ""), "a move beyond the end of the dance is not measured, and it says so");
    write_moves("dance.txt", "120", STEP_LINES);
    MoveFileExW(L"build\\tests\\flow\\6_characters_and_dance\\Dracaene.dance", L"build\\tests\\flow\\away", MOVEFILE_REPLACE_EXISTING);
    check(measure("One") == 2 && says("Dracaene", "cannot be measured", "") && says("Not all of it could be measured", "", "") && near_to(number_of(STEP, "", ELDREDA, "hands", "after lead, frames"), 8, 0), "who is missing is named, and the others are measured");
}

int main(void)
{
    CreateDirectoryW(L"build\\tests", NULL);
    CreateDirectoryW(HERE, NULL);
    CreateDirectoryW(L"build\\tests\\flow\\6_characters_and_dance", NULL);
    CreateDirectoryW(L"build\\tests\\flow\\other", NULL);
    write_dancers();
    lead_and_overlap();
    from_key_pose_to_key_pose();
    against_the_text();
    patterns();
    what_swings();
    held_beside();
    proposals();
    what_the_text_says();
    all_on_one_screen();
    who_goes_otherwise();
    signs_of_the_text();
    what_is_apart();
    one_or_all();
    what_is_asked();
    check(widest > 100 && widest < 160, "no line of it is wider than a console of 160 letters");
    printf("%d passed, %d failed\n", passed, failed);
    return failed > 0;
}
