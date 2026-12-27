/* test_drive.c: drives the three, made up, over the stage by keys, and looks where they go and how they stop.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "seen_dance.h"
#include "made_up_driving.h"

/* How far a dancer has gone from her mark: to the audience's left, +x, and towards the audience, +z. */
static double gone_x(const struct moment *m, int who) { return m->her[who].hips[0] - MADE_UP[who].mark[0]; }
static double gone_z(const struct moment *m, int who) { return m->her[who].hips[2] - MADE_UP[who].mark[1]; }
static int does(const struct moment *m, int who, const char *what) { return !strcmp(m->her[who].does, what); }
static int stands_on_mark(const struct moment *m, int who) { return does(m, who, "stands") && near_to(gone_x(m, who), 0, 0.001) && near_to(gone_z(m, who), 0, 0.001); }

/* She faces the audience, and S drives her towards it: nothing turns her. */
static void runs_and_stops(const wchar_t *data)
{
    show("drive-runs", data, "0 key 1\n0 write\n0 press S\n0.4 write\n1 write\n1 release S\n3 write\n4 write\n");
    struct moment chosen = moment_written(0), sets_out = moment_written(1), runs = moment_written(2), stopped = moment_written(3), later = moment_written(4);
    check(all_stand_on_marks(&chosen), "who is chosen stays where she is until she is asked to go");
    check(does(&sets_out, ELDREDA, "runs") && gone_z(&sets_out, ELDREDA) > 0.5, "S has her set out at once, towards the audience");
    check(does(&runs, ELDREDA, "runs") && near_to(gone_z(&runs, ELDREDA) - gone_z(&sets_out, ELDREDA), 0.6 * RUNS, 0.001) && near_to(gone_x(&runs, ELDREDA), 0, 0.001),
          "and she runs there as fast as her clip does");
    check(stands_on_mark(&runs, LINDVERNE) && stands_on_mark(&runs, DRACAENE), "the other two stay on their marks");
    check(does(&stopped, ELDREDA, "stands") && near_to(gone_z(&stopped, ELDREDA) - gone_z(&runs, ELDREDA), 1.15, 0.7), "let go, she stops by her clip, within a step and what the clip takes");
    check(near_to(gone_z(&later, ELDREDA), gone_z(&stopped, ELDREDA), 0.0001), "and stands there");
}

/* Ctrl has her walk, and Shift has her sprint, also while she is under way. */
static void has_three_paces(const wchar_t *data)
{
    show("drive-paces", data, "0 key 2\n0 press Ctrl\n0 press S\n1 write\n2 write\n2 release Ctrl\n3.5 write\n4 write\n4 press Shift\n5 write\n5.5 write\n5.5 release Shift\n6.5 write\n7 write\n"
                              "7 press Ctrl\n8.5 write\n9.5 write\n");
    const struct { const char *does; double goes; const char *what; } PACES[] = {
        { "walks", 1 * WALKS, "with Ctrl held she walks, as fast as her clip does" }, { "runs", 0.5 * RUNS, "Ctrl let go, she runs" },
        { "sprints", 0.5 * SPRINTS, "with Shift held she sprints" }, { "runs", 0.5 * RUNS, "Shift let go, she runs again" }, { "walks", 1 * WALKS, "and walks again" } };
    for (int i = 0; i < _countof(PACES); i++) {
        struct moment from = moment_written(2 * i), to = moment_written(2 * i + 1);
        check(does(&from, LINDVERNE, PACES[i].does) && does(&to, LINDVERNE, PACES[i].does) && near_to(gone_z(&to, LINDVERNE) - gone_z(&from, LINDVERNE), PACES[i].goes, 0.002), PACES[i].what);
    }
}

/* W is away from the camera, S towards it, A to its left and D to its right, wherever it is; two keys together are half way between. */
static void goes_as_the_camera_sees_it(const wchar_t *data)
{
    static const struct { const char *key; double right, away; } WAYS[] = { { "W", 0, 1 }, { "D", 1, 0 }, { "S", 0, -1 }, { "A", -1, 0 }, { "W+D", 1, 1 } };
    static const char *const CAMERAS[] = { "", "0 drag left 250 60\n" };
    for (int c = 0; c < _countof(CAMERAS); c++) {
        char script[1024], name[32];
        sprintf_s(script, sizeof script, "0 key 3\n%s0 press W\n2 write\n2.5 write\n2.5 release W\n2.5 press D\n4.5 write\n5 write\n5 release D\n5 press S\n7 write\n7.5 write\n7.5 release S\n"
                  "7.5 press A\n9.5 write\n10 write\n10 release A\n10 press W\n10 press D\n12 write\n12.5 write\n", CAMERAS[c]);
        sprintf_s(name, sizeof name, "drive-camera-%d", c);
        show(name, data, script);
        struct seen_camera camera = camera_written(0);
        double x = camera.target[0] - camera.eye[0], z = camera.target[2] - camera.eye[2], level = hypot(x, z);
        for (int i = 0; i < _countof(WAYS); i++) {
            struct moment from = moment_written(2 * i), to = moment_written(2 * i + 1);
            double long_way = hypot(WAYS[i].right, WAYS[i].away), right = WAYS[i].right / long_way, away = WAYS[i].away / long_way, goes = 0.5 * RUNS;
            /* seen along x, z, the camera's right is z, -x, as x is at the left of who looks along -z */
            double want_x = (away * x + right * z) / level * goes, want_z = (away * z - right * x) / level * goes;
            char what[128];
            sprintf_s(what, sizeof what, "%s drives her where the camera has it%s", WAYS[i].key, c ? ", also when it looks from aside" : "");
            check(near_to(to.her[DRACAENE].hips[0] - from.her[DRACAENE].hips[0], want_x, 0.02) && near_to(to.her[DRACAENE].hips[2] - from.her[DRACAENE].hips[2], want_z, 0.02), what);
        }
    }
}

/* Standing, and asked to walk aside, she turns on the spot by the clip for that side, and never goes the long way round. */
static void turns_the_short_way(const wchar_t *data)
{
    static const struct { const char *key; double faces; } SIDES[] = { { "A", 90 }, { "D", -90 } };    /* the audience's left is at 90 degrees */
    for (int i = 0; i < _countof(SIDES); i++) {
        char script[4096];
        int used = sprintf_s(script, sizeof script, "0 key 1\n0 press Ctrl\n0 press %s\n", SIDES[i].key), wrong = 0, turned = 0;
        for (int frame = 1; frame <= 120; frame++) used += sprintf_s(script + used, sizeof script - used, "%.5f feet\n", frame / 60.0);
        show("drive-aside", data, script);
        for (const char *at = shown; (at = strstr(at, " faces ")) != NULL; at++) {
            double faces = atof(at + 7) / SIDES[i].faces;
            wrong += faces < -0.02 || faces > 1.1;
            turned = near_to(faces, 1, 0.02);
        }
        check(nth_shown("\nfeet Eldreda turns ", 0) && nth_shown("\nfeet Eldreda walks ", 0) && !wrong && turned, "standing, she turns on the spot to walk aside, the short way round");
    }
}

/* Running, and asked to go the other way, she turns back by the clip for it; asked to go half aside, she runs on in a curve. */
static void turns_back(const wchar_t *data)
{
    static const char *const RUNS_TO[] = { "0 key 1\n0 press S\n1 press W\n1 release S\n", "0 key 1\n0 press S\n1 press A\n1 release S\n" };
    for (int aside = 0; aside < 2; aside++) {
        char script[4096];
        int used = sprintf_s(script, sizeof script, "%s", RUNS_TO[aside]), turns = 0;
        for (int frame = 61; frame <= 130; frame++) used += sprintf_s(script + used, sizeof script - used, "%.5f feet\n", frame / 60.0);
        show("drive-back", data, script);
        for (const char *at = shown; (at = strstr(at, "\nfeet Eldreda turns ")) != NULL; at++) turns++;
        const char *last = nth_shown(" faces ", 69);
        double faces = last ? atof(last + 7) : NAN;
        check(aside ? !turns && near_to(faces, 90, 1) : near_to(turns, 30, 3) && near_to(fabs(faces), 180, 1),
              aside ? "running, she goes round a corner without a halt" : "and turns back by her clip, for as long as that takes");
    }
}

/* One after the other, in one outfit and then in the other, in which bones and clips are numbered in another way. She changes while she runs. */
static void drives_each_in_both_outfits(const wchar_t *data)
{
    static const char *const OUTFITS[] = { "default", "Moonlit" };
    for (int moonlit = 0; moonlit < 2; moonlit++) {
        show(moonlit ? "drive-moonlit" : "drive-default", data, moonlit ? "0 key V\n0 key 1\n0 press S\n1 key 2\n2 key 3\n3 release S\n5 write\n"
                                                                        : "0 key 1\n0 press S\n1 key 2\n2 key 3\n3 release S\n5 write\n");
        struct moment all = moment_written(0);
        for (int who = 0; who < THREE; who++) {
            char what[128], wears[128];
            sprintf_s(what, sizeof what, "%s is driven in her %s outfit, and stays where she stopped when another is chosen", MADE_UP[who].name, OUTFITS[moonlit]);
            sprintf_s(wears, sizeof wears, "wears %s", OUTFITS[moonlit]);
            check(does(&all, who, "stands") && near_to(gone_z(&all, who), 4, 1) && near_to(gone_x(&all, who), 0, 0.01) && nth_shown(wears, 2), what);
        }
    }
    show("drive-changes", data, "0 key 1\n0 press S\n1 write\n1 key V\n1 write\n1.5 write\n");
    struct moment before = moment_written(0), changed = moment_written(1), after = moment_written(2);
    check(near_to(gone_z(&changed, ELDREDA), gone_z(&before, ELDREDA), 0.001) && near_to(gone_z(&after, ELDREDA) - gone_z(&changed, ELDREDA), 0.5 * RUNS, 0.001) && does(&after, ELDREDA, "runs"),
          "she runs on when she changes her outfit");
}

static int same_moments(struct moment *a, const char *first, struct moment *b, const char *second, int count, const wchar_t *data)
{
    int same = 0;
    show("drive-compared", data, first);
    for (int i = 0; i < count; i++) a[i] = moment_written(i);
    struct picture one = open_picture("seen");
    show("drive-compared", data, second);
    for (int i = 0; i < count; i++) b[i] = moment_written(i);
    struct picture other = open_picture("seen");
    for (int i = 0; i < count; i++) same += !memcmp(&a[i], &b[i], sizeof *a);
    return same == count && same_picture(&one, &other);
}

static void leaves_the_dance_alone(const wchar_t *data)
{
    struct moment a[3], b[3];
    check(same_moments(a, "0 key F6\n1 write\n2 write\n2 picture seen\n4 write\n", b, "0 key 1\n0 key F6\n0.2 press W\n0.4 press Shift\n1 write\n2 write\n2 picture seen\n2.5 key 2\n4 write\n", 3, data)
          && all_dance_at(&b[1], 2, 0.002), "while the dance plays, the keys that drive do nothing for the one who is chosen");
    show("drive-chosen-late", data, "0 key 1\n0 key F6\n1 key 2\n1.5 key Space\n1.5 press W\n2.5 write\n");
    struct moment late = moment_written(0);
    check(does(&late, ELDREDA, "runs") && does(&late, LINDVERNE, "dances"), "nor does a key choose another then");
    check(same_moments(a, "3 key F6\n4 write\n5 write\n5 picture seen\n9 write\n", b, "0 key 1\n0 press D\n1 key 2\n2 key 3\n2.8 release D\n3 key F6\n4 write\n5 write\n5 picture seen\n9 write\n", 3, data)
          && all_dance_at(&b[1], 2, 0.002) && all_stand_on_marks(&b[2]), "after driving, F6 begins the dance exactly as without it, with all three on their marks");
    check(same_moments(a, "0 key F6\n1.5 key Space\n4 key Space\n4.5 write\n4.5 picture seen\n", b, "0 key F6\n1.5 key Space\n1.6 key 1\n1.6 press D\n3 release D\n4 key Space\n4.5 write\n4.5 picture seen\n", 1, data)
          && all_dance_at(&b[0], 2, 0.002), "Space goes on with the dance where it was, with her back in it");
    check(same_moments(a, "0 key F6\n1.5 key Space\n4 key .\n4.5 write\n4.5 picture seen\n", b, "0 key F6\n1.5 key Space\n1.6 key 1\n1.6 press D\n3 release D\n4 key .\n4.5 write\n4.5 picture seen\n", 1, data),
          "and so does one frame on");
}

/* In this dance she faces to her left all through it, away from her mark. She sets out from there, as she is. */
static void sets_out_from_the_dance(const wchar_t *data)
{
    char script[8192];
    int used = sprintf_s(script, sizeof script, "0 key F6\n1.5 key Space\n1.6 write\n1.6 key 2\n1.6 press Ctrl\n1.6 press S\n");
    enum { WATCHED = 60 };
    for (int i = 1; i <= WATCHED; i++) used += sprintf_s(script + used, sizeof script - used, "%.5f write\n%s", 1.6 + i / 60.0, i == 1 ? "1.61667 feet\n" : "");
    sprintf_s(script + used, sizeof script - used, "4 write\n4 feet\n");
    show("drive-from-dance", data, script);
    struct moment before = moment_written(0), last = before, end = moment_written(WATCHED + 1);
    double leaps = 0, faces = 0, faces_then = 0;
    for (int i = 1; i <= WATCHED; i++) {
        struct moment now = moment_written(i);
        leaps = max(leaps, hypot(now.her[LINDVERNE].hips[0] - last.her[LINDVERNE].hips[0], now.her[LINDVERNE].hips[2] - last.her[LINDVERNE].hips[2]));
        last = now;
    }
    const char *first = nth_shown(" faces ", 0), *then = nth_shown(" faces ", 1);
    check(first && then && sscanf(first, " faces %lf", &faces) == 1 && sscanf(then, " faces %lf", &faces_then) == 1, "which way she faces is written down");
    check(!strcmp(before.song, "paused") && leaps > 0 && leaps < 0.05, "out of the stopped dance she sets out from where she is in it, without a leap");
    check(near_to(faces, -90, 15) && near_to(faces_then, 0, 1), "and turns to where she is asked to go from the way she faces in it");
    check(does(&end, LINDVERNE, "walks") && does(&end, ELDREDA, "dances") && does(&end, DRACAENE, "dances") && near_to(danced(&end, ELDREDA), 1.5, 0.002), "the others wait in the dance");
}

static void says_what_is_wrong(const wchar_t *data)
{
    static const struct { enum legged_fault fault; const char *says; } FAULTS[] = {
        { NO_SUCH_CLIP, "state Walk_Loop has a clip that is not there." }, { NO_SUCH_KIND, "state Walk_Loop makes no sense." }, { TOO_MANY_FRAMES, "state Walk_Loop makes no sense." },
        { NO_SUCH_LEG, "a leg has a bone that is not there." }, { NEVER_STANDS, "she has no state in which she stands." }, { MOVE_TO_NOWHERE, "a move goes from or to a state that is not there." },
        { WINDOW_TOO_LATE, "a move from state Idle makes no sense." }, { NO_FADE, "a move from state Idle makes no sense." }, { WAY_TOO_SHORT, "clip " },
        { TWO_STANCES, "state Walk_Loop has another clip than the one in which she stands." }, { LOOSE_LEG, "a leg hangs on nothing." },
        { OTHER_STATES, "she has other states in this outfit than in the default one." },
    };
    for (int i = 0; i < _countof(FAULTS); i++) {
        legged_fault = FAULTS[i].fault;
        write_legged(data, ELDREDA, 0);
        show("drive-damaged", data, "0 write\n");
        const char *damaged = strstr(shown, "damaged");
        check(damaged && strstr(damaged, FAULTS[i].says), FAULTS[i].says);
        if (!damaged || !strstr(damaged, FAULTS[i].says)) printf("%.300s\n", shown);
    }
    legged_fault = NO_STATES;
    write_legged(data, ELDREDA, 0);
    show("drive-stateless", data, "0 key 1\n0 press S\n1 write\n");
    struct moment stays = moment_written(0);
    check(!strstr(shown, "damaged") && all_stand_on_marks(&stays), "who has no states stands on her mark, and cannot be driven");
    legged_fault = LEGS_RIGHT;
    write_legged(data, ELDREDA, 0);
}

int main(void)
{
    const wchar_t *data = made_up_data("drive");
    for (int who = 0; who < THREE; who++) write_legged(data, who, 0);
    runs_and_stops(data);
    has_three_paces(data);
    goes_as_the_camera_sees_it(data);
    turns_the_short_way(data);
    turns_back(data);
    drives_each_in_both_outfits(data);
    leaves_the_dance_alone(data);
    says_what_is_wrong(data);
    write_legged(data, LINDVERNE, 1);
    sets_out_from_the_dance(data);
    return finish();
}
