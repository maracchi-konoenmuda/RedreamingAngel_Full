/* test_ways.c: has made-up dancers move single joints straight, in arcs, evenly, and after a tame, and sees whether the program says so of each way.
 * In:     build/tools/ways.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define OWN_FOLDER "ways"
#include "../7_flow/made_up_moves.h"

static int passed, failed;
static char said[1 << 18], written[1 << 18];
static void check(int right, const char *what)
{
    if (right) passed++;
    else { failed++; printf("FAILED: %s; it said:\n%s\n%s\n", what, said, written); }
}
static void read_into(char *to, size_t room, const char *path)
{
    FILE *file = fopen(path, "r");
    to[file ? fread(to, 1, room - 1, file) : 0] = 0;
    if (file) fclose(file);
}
static const char *before = "";              /* what the shell does first, such as setting a variable */
static int run_ways(const char *words)    /* gives back what it ended with */
{
    char command[1024];
    DeleteFileA(HERE_NARROW "\\ways.tsv");
    sprintf_s(command, sizeof command, "\"%sbuild\\tools\\ways.exe %s --dance " HERE_NARROW "\\dance.txt --data " HERE_NARROW " --into " HERE_NARROW "\\ways.tsv >" HERE_NARROW "\\said.txt 2>&1\"", before, words);
    const int code = system(command);
    read_into(said, sizeof said, HERE_NARROW "\\said.txt");
    read_into(written, sizeof written, HERE_NARROW "\\ways.tsv");
    return code;
}

/* The ways of one joint of one dancer, as they were written. */
struct one { int first, last; double length, chord, bow, pace, at; int slow, tame; double slowest; int from, until; double time, way; int settle; char over[16]; };
static int ways_of(const char *who, const char *joint, struct one *ones, int room)    /* joint: with its side, as in "left\telbow" */
{
    char begins[64];
    int count = 0;
    sprintf_s(begins, sizeof begins, "%s\t%s\t", who, joint);
    for (const char *line = written; *line; line += strcspn(line, "\n"), line += *line == '\n') {
        struct one w;
        if (strncmp(line, begins, strlen(begins))) continue;
        if (sscanf(line + strlen(begins), "%d %d %lf %lf %lf %lf %lf %d %d %lf %d %d %lf %lf %d %15s", &w.first, &w.last, &w.length, &w.chord, &w.bow, &w.pace, &w.at, &w.slow, &w.tame, &w.slowest, &w.from, &w.until, &w.time, &w.way, &w.settle, w.over) != 16) return -1;
        if (count < room) ones[count] = w;
        count++;
    }
    return count;
}
static int only_way(const char *who, const char *joint, struct one *one) { *one = (struct one){ 0 }; return ways_of(who, joint, one, 1) == 1; }
static int near_to(double a, double b, double within) { return fabs(a - b) <= within; }

/* So much of an eased way, by its share of the frames from first to last. */
static double gone(int f, double first, double last) { return eased(f + BEGINS_IN, (first + last) / 2, (last - first) / 2); }

static void write_all(void) { write_dances(); write_moves("dance.txt", "120", ""); }
#define SOME_FRAMES "--frames 40-250"
enum { FIRST = 100, LAST = 130 };                    /* 30 frames, of which 15 lie at either side of the middle */

/* Of a way that eases out and in along half a wave: the fastest is half a round over 2 times the mean, and above half of that it is for two thirds of the time, in which it goes 0.866 of the way. */
static void straight_and_round(void)
{
    static const double BOW = 0.2, GOES_ON = 0.4;        /* of the chord; m */
    struct one w;
    stand_still();
    for (int who = 0; who < THREE; who++) for (int f = 0; f < FRAMES; f++) {
        const double s = gone(f, FIRST, LAST);
        way[who][R_HAND][f][1] += GOES_ON * s;
        way[who][L_CALF][f][2] += GOES_ON * s;
        way[who][L_CALF][f][0] += 4 * BOW * GOES_ON * s * (1 - s);
    }
    write_all();
    check(run_ways(SOME_FRAMES) == 0, "some frames are measured");
    for (int who = 0; who < THREE; who++) {
        check(only_way(MADE_UP[who].name, "right\twrist", &w) && near_to(w.length, GOES_ON / LEG, 0.01) && near_to(w.chord, GOES_ON / LEG, 0.01) && w.bow < 0.001, "a straight way is told as straight, and as long as it is by her own leg");
        check(w.pace > PI / 2 - 0.02 && w.pace < 1.85 && near_to(w.at, 0.5, 0.04), "one that only eases out and in is fastest in its middle, by half a round over its mean, or a little more as the frames of its ends are evened out");
        check(near_to(w.time, 2 / 3.0, 0.12) && near_to(w.way, 0.866, 0.05) && near_to(w.from, FIRST + 5, 1) && near_to(w.until, LAST - 5, 1) && near_to(w.settle, LAST - w.until, 3), "and has its tsume in the middle two thirds, and settles after it");
        check(w.tame == 0 && near_to(w.slow, w.from - FIRST, 2), "what is slow only as it sets off is no tame");
        check(only_way(MADE_UP[who].name, "left\tknee", &w) && near_to(w.bow, BOW, 0.01) && near_to(w.chord, GOES_ON / LEG, 0.01) && w.length > w.chord * 1.05, "a way in an arc bows by the share that it is off the straight line");
    }
    check(ways_of("Eldreda", "left\twrist", &w, 1) == 0 && ways_of("Eldreda", "right\tknee", &w, 1) == 0, "a joint that stands has no way");
    check(strstr(said, "all        both  wrist     3   0.00   100%") != NULL && strstr(said, "all        both  knee      3   0.20     0%") != NULL, "the table counts the ways of all of them, and how many are flat");
}

/* Both elbows go a quarter round about their shoulders: the left one by the shortest turn, the right one aside from it by up to 0.3 radians, most in the middle. */
static void round_a_shoulder(void)
{
    static const double ASIDE = 0.3;
    struct one w;
    stand_still();
    for (int who = 0; who < THREE; who++) for (int right = 0; right < 2; right++) for (int f = 0; f < FRAMES; f++) {
        const enum bone upper = right ? R_UPPER_ARM : L_UPPER_ARM, lower = right ? R_FOREARM : L_FOREARM;
        const double x = HERS[lower].at[0] - HERS[upper].at[0], y = HERS[lower].at[1] - HERS[upper].at[1], is_long = hypot(x, y);
        const double s = gone(f, FIRST, LAST), turned = s * PI / 2, aside = right ? ASIDE * 4 * s * (1 - s) : 0;    /* from hanging down to the front; aside: square to both */
        way[who][lower][f][0] = HERS[upper].at[0] + x * cos(turned) * cos(aside) - y * sin(aside);
        way[who][lower][f][1] = HERS[upper].at[1] + y * cos(turned) * cos(aside) + x * sin(aside);
        way[who][lower][f][2] = HERS[upper].at[2] + is_long * sin(turned) * cos(aside);
    }
    write_all();
    run_ways(SOME_FRAMES);
    const double shortest = (1 - sqrt(0.5)) / sqrt(2), rounder = hypot(cos(ASIDE) - sqrt(0.5), sin(ASIDE)) / sqrt(2);
    for (int who = 0; who < THREE; who++) {
        check(only_way(MADE_UP[who].name, "left\telbow", &w) && near_to(w.bow, shortest, 0.005) && fabs(atof(w.over)) < 0.005, "an elbow that goes round its shoulder by the shortest turn bows, but by nothing above that turn");
        check(only_way(MADE_UP[who].name, "right\telbow", &w) && near_to(w.bow, rounder, 0.005) && near_to(atof(w.over), rounder - shortest, 0.005), "one that goes aside from it bows by more, and it says by how much");
    }
    check(strstr(said, "Lindverne  left  elbow     1   0.20     0%  -0.002       100%") && strstr(said, "Lindverne  right elbow     1   0.27     0%   0.063         0%"), "the table has both, and how many go by the shortest turn");
    go(ELDREDA, L_HAND, 200, 0, 0.3, 0);
    write_all();
    check(run_ways(SOME_FRAMES " --all") == 0 && only_way("Eldreda", "left\twrist", &w) && !strcmp(w.over, "-") && strstr(said, "0.27    0.06 "), "a wrist hangs on no one joint, and has none; and the list tells it of each way");
}

static void even_and_after_a_tame(void)
{
    enum { TAME = 15, FAST = 10 };                   /* frames; a beat has 30 here */
    static const double SLOW = 0.002, QUICK = 0.03;  /* m a frame */
    struct one w;
    stand_still();
    for (int who = 0; who < THREE; who++) for (int f = 0; f < FRAMES; f++) {
        const double since = f + BEGINS_IN - FIRST;
        way[who][L_HAND][f][0] += 0.012 * fmax(0, fmin(since, LAST - FIRST));
        way[who][R_FOREARM][f][0] += SLOW * fmax(0, fmin(since, TAME)) + QUICK * fmax(0, fmin(since - TAME, FAST));
    }
    write_all();
    run_ways(SOME_FRAMES);
    check(only_way("Eldreda", "left\twrist", &w) && w.pace < 1.2 && w.bow < 0.001, "a way at one speed has a pace of about 1");
    check(only_way("Eldreda", "right\telbow", &w) && w.pace > 1.2 && near_to(w.tame, TAME, 2) && w.slowest > 0 && w.slowest < SLOW / QUICK + 0.03 && near_to(w.from, FIRST + TAME, 1) && near_to(w.until, FIRST + TAME + FAST, 1),
          "a joint that goes on slowly before it is fast has a tame, so long and so slow");
    check(strstr(said, "Eldreda    left  wrist     1   0.00   100%") && strstr(said, "100%    0.0     0%") == NULL, "and the table tells both");
    check(run_ways(SOME_FRAMES " --all") == 0 && strstr(said, "Eldreda    left  wrist") && !strstr(said, "all        both"), "every way is listed if that is asked for, in place of the table");
}

/* She goes over the stage and turns her chest, with arms that stay on it. */
static void carried_along(void)
{
    struct one w;
    stand_still();
    for (int who = 0; who < THREE; who++) for (int f = 0; f < FRAMES; f++) {
        const double s = gone(f, FIRST, LAST), turned = 60 * s * PI / 180;
        tilts[who][CHEST_TILTS][f] = 60 * s;
        way[who][ALL_OF_HER][f][0] += 0.5 * s;
        for (int b = L_UPPER_ARM; b <= R_HAND; b++) {
            if (b > L_HAND && b < R_UPPER_ARM) continue;
            const double x = HERS[b].at[0], y = HERS[b].at[1] - HERS[SPINE2].at[1];
            way[who][b][f][0] = x * cos(turned) - y * sin(turned);
            way[who][b][f][1] = HERS[SPINE2].at[1] + x * sin(turned) + y * cos(turned);
        }
    }
    write_all();
    run_ways(SOME_FRAMES);
    check(ways_of("Lindverne", "left\telbow", &w, 1) == 0 && ways_of("Lindverne", "right\twrist", &w, 1) == 0 && ways_of("Lindverne", "left\tknee", &w, 1) == 0, "arms that her chest carries along have no way of their own, nor have knees under hips that travel");
    check(only_way("Lindverne", "right\tankle", &w) && near_to(w.chord, 0.5 / LEG, 0.01), "but a foot goes over the stage");
}

static void which_frames(void)
{
    struct one w[4];
    stand_still();
    go(ELDREDA, R_HAND, 100, 0, 0.3, 0);
    go(ELDREDA, R_HAND, 300, 0, -0.3, 0);
    go(ELDREDA, L_HAND, 100, 0.08, 0, 0);
    write_all();
    check(run_ways("One") == 0 && ways_of("Eldreda", "right\twrist", w, 4) == 1 && near_to(w[0].first, 92, 2), "a section has the ways that are fastest in it");
    check(ways_of("Eldreda", "left\twrist", w, 4) == 1 && strstr(said, "Eldreda    left  wrist     0\n"), "one of less than 0.15 legs is written, but does not count in the table");
    check(run_ways("\"Two\"") == 0 && ways_of("Eldreda", "right\twrist", w, 4) == 1 && near_to(w[0].first, 292, 2), "and the next section the next");
    check(run_ways("--frames 40-749") == 0 && ways_of("Eldreda", "right\twrist", w, 4) == 2, "frames may be named instead");
    static char once[sizeof written];
    strcpy_s(once, sizeof once, written);
    before = "set OMP_NUM_THREADS=1&& ";
    check(run_ways("--frames 40-749") == 0 && !strcmp(once, written), "one core gives the same as all of them");
    before = "";
    check(run_ways("--frames 40-900") == 2 && strstr(said, "Not all of it could be measured"), "it says so if the dance does not have all of them");
    check(run_ways("--frames 100-90") == 3 && run_ways("--frames 100") == 3 && run_ways("Nowhere") == 3 && run_ways("One --frames 100-120") == 3 && run_ways("") == 3 && run_ways("One --what") == 3, "and what it cannot understand it does not begin");
    MoveFileExW(L"build\\tests\\ways\\6_characters_and_dance\\Dracaene.dance", L"build\\tests\\ways\\away", MOVEFILE_REPLACE_EXISTING);
    check(run_ways("One") == 2 && strstr(said, "Dracaene: ") && ways_of("Eldreda", "right\twrist", w, 4) == 1, "who is missing is named, and the others are measured");
}

int main(void)
{
    CreateDirectoryW(L"build\\tests", NULL);
    CreateDirectoryW(HERE, NULL);
    CreateDirectoryW(L"build\\tests\\ways\\6_characters_and_dance", NULL);
    write_dancers();
    straight_and_round();
    round_a_shoulder();
    even_and_after_a_tame();
    carried_along();
    which_frames();
    printf("%d checks passed, %d failed\n", passed, failed);
    return failed > 0;
}
