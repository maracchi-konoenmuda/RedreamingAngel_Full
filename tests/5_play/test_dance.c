/* test_dance.c: has the three dance, made up, to a made-up song, stops all of it, and gives the viewer damaged files.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "seen_dance.h"

/* Whether her body, as wide as it is and in her own colors, is seen where her part of the dance has it at a moment of the song. */
static int is_seen(const struct picture *p, const struct seen_camera *c, int who, double at)
{
    static const enum color LEFT[THREE] = { RED, GREEN, CYAN }, RIGHT[THREE] = { CYAN, YELLOW, RED };
    double x = hips_x(who, at), front = hips_z(who, at) + 0.1, half = MADE_UP[who].half_width;
    return color_at(p, c, x - 0.9 * half, 1, front) == LEFT[who] && color_at(p, c, x + 0.9 * half, 1, front) == RIGHT[who]
        && color_at(p, c, x - 1.5 * half, 1, front) == NONE && color_at(p, c, x + 1.5 * half, 1, front) == NONE;
}

static void begin_and_stop(const wchar_t *data)
{
    show("dance-keys", data, "0 write\n0 key Space\n0.5 write\n1 key F6\n1 write\n2.5 write\n2.5 key Space\n2.5 picture stops\n3.5 write\n3.5 picture still\n"
                             "3.5 key Space\n4 write\n4 key F6\n4 write\n5 write\n5 key Space\n5 key F6\n5.75 write\n");
    struct moment before = moment_written(0), space = moment_written(1), begun = moment_written(2), later = moment_written(3),
                  stopped = moment_written(4), on = moment_written(5), again = moment_written(6), after = moment_written(7), paused = moment_written(8);
    check(all_stand_on_marks(&before) && !strcmp(before.song, "still"), "at first each stands on her own mark, without the song");
    check(all_stand_on_marks(&space) && !strcmp(space.song, "still"), "Space begins nothing");
    check(!strcmp(begun.song, "plays") && near_to(begun.at, 0, 0.001), "F6 begins the song");
    check(all_dance_at(&begun, DANCED_FROM, 0.002), "and the dance: each waits about her own mark as she begins, until the song is there");
    check(near_to(later.heard, 1.5, 0.001) && all_dance_at(&later, 1.5, 0.002), "after 1.5 s all three are 1.5 s into the song, each in her own part");
    check(!strcmp(stopped.song, "paused") && near_to(stopped.heard, 1.5, 0.001) && all_dance_at(&stopped, 1.5, 0.002), "Space stops song and dance");
    struct picture stops = open_picture("stops"), still = open_picture("still");
    check(same_picture(&stops, &still), "while stopped, nothing moves");
    check(!strcmp(on.song, "plays") && near_to(on.heard, 2, 0.001) && all_dance_at(&on, 2, 0.002), "Space goes on with both from there");
    check(near_to(again.heard, 0, 0.001) && all_dance_at(&again, DANCED_FROM, 0.002), "F6 begins anew while they play");
    check(all_dance_at(&after, 1, 0.002), "and goes on from there");
    check(!strcmp(paused.song, "plays") && near_to(paused.heard, 0.75, 0.001) && all_dance_at(&paused, 0.75, 0.002), "F6 begins anew while they are stopped");
}

static void looks(const wchar_t *data)
{
    const double mark_x = MADE_UP[ELDREDA].mark[0], mark_z = MADE_UP[ELDREDA].mark[1];
    show("dance-looks", data, "0 write\n0 picture stands\n0 key F6\n1.5 picture early\n1.5 write\n3.5 picture late\n3.5 write\n");
    struct seen_camera c = camera_written(0);
    struct picture stands = open_picture("stands"), early = open_picture("early"), late = open_picture("late");
    check(color_at(&stands, &c, mark_x - 0.15, 1, mark_z + 0.1) == RED && color_at(&stands, &c, mark_x + 0.15, 1, mark_z + 0.1) == CYAN,
          "she stands on her mark with her texture on");

    double x = hips_x(ELDREDA, 1.5);
    check(color_at(&early, &c, x - 0.15, 1, mark_z + 0.1) == RED && color_at(&early, &c, x + 0.15, 1, mark_z + 0.1) == CYAN, "her body is where the dance has it");
    check(color_at(&early, &c, x, 1.9, mark_z + 0.05) == GREEN, "her hair stands up");
    check(color_at(&early, &c, x, 0.4, mark_z + 0.1) == YELLOW, "her skirt is in the middle");
    check(color_at(&early, &c, x, 1.2, mark_z + 0.1) != YELLOW, "her face is not out yet");
    check(color_at(&early, &c, x, 0.8, mark_z + 0.1) != GREEN, "what is behind her is hidden");
    check(color_at(&early, &c, x - 0.6, 1.5, mark_z + 0.6) == NONE, "her weapon is not seen");

    x = hips_x(ELDREDA, 3.5);
    check(color_at(&late, &c, x - 0.15, 0.9, mark_z + 0.1) == RED, "her body has gone on");
    check(color_at(&late, &c, x - 0.3, 1.6, mark_z + 0.05) == GREEN && color_at(&late, &c, x, 1.9, mark_z + 0.05) == NONE, "her hair moves by the dance");
    check(color_at(&late, &c, x + 0.4, 0.4, mark_z + 0.1) == YELLOW && color_at(&late, &c, x, 0.4, mark_z + 0.1) == NONE, "her clothes move by the dance");
    check(color_at(&late, &c, x, 1.2, mark_z + 0.25) == YELLOW, "her face changes its shape by the dance");
}

static void change_places(const wchar_t *data)
{
    show("dance-places", data, "0 write\n0 key F6\n1.5 picture before\n1.5 write\n3.5 picture after\n3.5 write\n");
    struct seen_camera c = camera_written(0);
    struct picture before = open_picture("before"), after = open_picture("after");
    struct moment one = moment_written(1), other = moment_written(2);
    check(one.her[ELDREDA].hips[0] < one.her[DRACAENE].hips[0] && other.her[ELDREDA].hips[0] > other.her[DRACAENE].hips[0], "two change places");
    check(all_dance_at(&one, 1.5, 0.002) && all_dance_at(&other, 3.5, 0.002), "each keeps her own part through it");
    for (int who = 0; who < THREE; who++) {
        check(is_seen(&before, &c, who, 1.5), "before it, each is seen in her own place and looks");
        check(is_seen(&after, &c, who, 3.5), "after it, each is seen in her own place and looks");
    }
}

/* Sound cards do not run exactly as fast as the computer's clock. This one is 5 in 100 faster, some 13 frames over the dance. */
static void keeps_time(const wchar_t *data)
{
    show("dance-card", data, "0 card 1.05\n0 key F6\n2 write\n4.25 write\n");
    struct moment middle = moment_written(0), end = moment_written(1);
    check(!strcmp(end.clock, "card") && near_to(end.heard, 4.25 * 1.05, 0.001), "the song is heard as fast as the sound card runs");
    check(all_dance_at(&middle, middle.heard, FRAME) && all_dance_at(&end, end.heard, FRAME),
          "after the whole song, dance and sound are no more than one frame apart");
}

static void ends(const wchar_t *data)
{
    show("dance-ends", data, "0 key F6\n4.45 write\n4.65 write\n5 write\n5 picture after\n7 write\n7 key F6\n8 write\n");
    struct moment last = moment_written(0), over = moment_written(1), after = moment_written(2), later = moment_written(3), again = moment_written(4);
    check(all_dance_at(&last, 4.45, 0.002), "all three dance to the end");
    int softly = 0;
    for (int who = 0; who < THREE; who++) {
        const struct made_up *her = &MADE_UP[who];
        double to_go = hypot(over.her[who].hips[0] - her->mark[0], over.her[who].hips[2] - her->mark[1]);
        double at_the_end = hypot(her->from[0] + her->goes[0] * DANCE_SECONDS, her->from[1] + her->goes[1] * DANCE_SECONDS);
        softly += to_go > 0.01 && to_go < at_the_end - 0.01;
    }
    check(softly == THREE, "each comes to stand without a leap");
    check(all_stand_on_marks(&after) && all_stand_on_marks(&later) && !strcmp(later.song, "still"), "after the ending each stands on her own mark again");
    check(all_dance_at(&again, 1, 0.002), "and F6 begins anew");
}

static void real_card(const wchar_t *data)
{
    show("dance-real", data, "0 card real\n0 key F6\n1 write\n1.5 key Space\n1.6 write\n2 write\n2 key Space\n3 write\n");
    struct moment early = moment_written(0), stops = moment_written(1), still = moment_written(2), on = moment_written(3);
    if (strcmp(early.clock, "card")) { printf("not tested: this computer has no sound card\n"); return; }
    check(early.heard > 0.5 && early.heard < 1.05, "a real sound card plays the song");
    check(all_dance_at(&early, early.heard, FRAME) && all_dance_at(&on, on.heard, FRAME), "and the dance keeps time with it");
    check(stops.heard == still.heard && danced(&stops, ELDREDA) == danced(&still, ELDREDA), "it stops");
    check(on.heard - still.heard > 0.7 && on.heard - still.heard < 1.05, "and goes on");
}

/* Runs with a file that is wrong, which has to be named, and says why; the program goes on. */
static struct moment with_fault(const char *name, const wchar_t *data, const char *says)
{
    show(name, data, "0 key F6\n1.5 write\n1.5 picture stage\n");
    check(strstr(shown, says) != NULL, says);
    if (!strstr(shown, says)) printf("%s wrote:\n%s\n", name, shown);
    return moment_written(0);
}

/* Without her own file, or without her dance, she is not there. */
static void one_is_missing(const wchar_t *data)
{
    static const char *const RUNS[THREE] = { "dance-no-eldreda", "dance-no-lindverne", "dance-no-dracaene" };
    static const char *const ENDINGS[] = { "character", "dance" };
    for (int run = 0; run < 2 * THREE; run++) {
        int gone = run % THREE;
        const char *ending = ENDINGS[run / THREE];
        wchar_t path[MAX_PATH];
        char says[128];
        swprintf_s(path, MAX_PATH, L"%s\\%s", data, run < THREE ? MADE_UP[gone].file : MADE_UP[gone].dance);
        DeleteFileW(path);
        sprintf_s(says, sizeof says, "missing 6_characters_and_dance/%s.%s\n", MADE_UP[gone].name, ending);
        struct moment m = with_fault(RUNS[gone], data, says);
        struct picture stage = open_picture("stage");
        struct seen_camera c = camera_written(0);
        check(!strcmp(m.her[gone].does, "missing") && !is_seen(&stage, &c, gone, 1.5) && !strstr(shown, "damaged "), "she whose file is missing is not there");
        for (int who = 0; who < THREE; who++)
            if (who != gone) check(near_to(danced(&m, who), 1.5, 0.002) && is_seen(&stage, &c, who, 1.5), "the others dance their own parts");
        write_character(data, gone, 1, NO_FAULT);
    }
}

/* What is wrong with a file of hers is told, and she is not there; the others dance. */
static void refused(const wchar_t *data, const char *name, const wchar_t *file, size_t size, const char *why)
{
    char says[256];
    write_file(data, file, file_bytes, size);
    sprintf_s(says, sizeof says, "damaged 6_characters_and_dance/%ls: %s", wcschr(file, L'\\') + 1, why);
    struct moment m = with_fault(name, data, says);
    check(!strcmp(m.her[ELDREDA].does, "missing") && near_to(danced(&m, LINDVERNE), 1.5, 0.002) && !strcmp(m.song, "plays") && near_to(m.heard, 1.5, 0.001),
          "without her, the others dance and the song plays on");
    write_character(data, ELDREDA, 1, NO_FAULT);
}

static void number_at(size_t at, uint32_t n) { memcpy(file_bytes + at, &n, sizeof n); }

static void damaged_dance(const wchar_t *data)
{
    /* Behind the head: whose it is, frames, tracks, rate, length and whether it leaves the outfit; then the first track: what it moves, of which bone, how many keys. */
    enum { MADE_FOR = 20, FRAMES = 24, TRACKS = 28, LENGTH = 36, MOVES = 44, TARGET = 48, KEYS = 52 };
    const wchar_t *dance = MADE_UP[ELDREDA].dance;
    uint32_t hers = build_character(ELDREDA, 1, NO_FAULT);
    static const struct { size_t at; uint32_t number; const char *name, *why; } FAULTS[] = {
        { MADE_FOR, 1, "dance-of-other", "it was made for another version of her character's file." },
        { FRAMES, 240, "dance-frames", "the dance has not a key for each of its frames." },
        { FRAMES, 0, "dance-frameless", "the dance makes no sense." },
        { LENGTH, 0, "dance-short", "the dance makes no sense." },
        { TRACKS, 6, "dance-tracks", "it ends in the middle of the dance." },
        { MOVES, 9, "dance-moves", "the dance moves something that is not known." },
        { TARGET, 4, "dance-target", "the dance moves what is not there." },
        { KEYS, 2, "dance-keys", "the dance has not a key for each of its frames." },
    };
    for (int i = 0; i < _countof(FAULTS); i++) {
        build_dance(ELDREDA, hers);
        number_at(FAULTS[i].at, FAULTS[i].number);
        close_file(DANCE_MARK, MADE_UP_VERSION);
        refused(data, FAULTS[i].name, dance, file_size, FAULTS[i].why);
    }
    build_dance(ELDREDA, hers);
    file_bytes[file_size / 2] ^= 1;
    refused(data, "dance-byte", dance, file_size, "it is damaged: its checksum is wrong.");
    build_dance(ELDREDA, hers);
    refused(data, "dance-cut", dance, file_size / 2, "it is cut off: ");
    build_character(ELDREDA, 1, NO_FAULT);
    refused(data, "dance-swapped", dance, file_size, "it is a character's file, not a dance's file.");
}

static void damaged(const wchar_t *data)
{
    struct moment m;
    const wchar_t *hers = MADE_UP[ELDREDA].file;
    build_character(ELDREDA, 1, NO_FAULT);
    file_bytes[file_size / 2] ^= 1;
    refused(data, "dance-byte", hers, file_size, "it is damaged: its checksum is wrong.");
    build_character(ELDREDA, 1, NO_FAULT);
    refused(data, "dance-cut", hers, file_size / 2, "it is cut off: ");
    refused(data, "dance-empty", hers, 0, "it is not a character's file.");
    build_character(ELDREDA, 1, NO_FAULT);
    close_file(HER_MARK, 2);
    refused(data, "dance-version", hers, file_size, "it is of version 2, and version 1 is needed.");
    build_character(ELDREDA, 1, NO_FAULT);
    close_file("CHARACTR", 26);
    refused(data, "dance-earlier", hers, file_size, "it is an earlier file, which holds character and dance together; build\\separate.exe parts them.");
    build_dance(ELDREDA, 1);
    refused(data, "dance-swapped", hers, file_size, "it is a dance's file, not a character's file.");
    build_character(ELDREDA, 1, BONE_THAT_IS_NOT_THERE);
    refused(data, "dance-bone", hers, file_size, "part Hair hangs on a bone that is not there.");
    build_character(ELDREDA, 1, NO_STANDING);
    refused(data, "dance-none", hers, file_size, "it holds no clip in which she stands.");
    damaged_dance(data);

    write_song(data, 1000);
    m = with_fault("dance-song", data, "damaged 1_source/song.wav: it is cut off.");
    check(!strcmp(m.clock, "timer") && all_dance_at(&m, 1.5, 0.002), "without the song, they dance by a timer");
    write_file(data, L"1_source\\song.wav", "no song", 7);
    with_fault("dance-no-wav", data, "damaged 1_source/song.wav: it is not a WAV file with 16-bit sound.");
    wchar_t gone[MAX_PATH];
    swprintf_s(gone, MAX_PATH, L"%s\\1_source\\song.wav", data);
    DeleteFileW(gone);
    m = with_fault("dance-no-song", data, "missing 1_source/song.wav");
    check(!strcmp(m.clock, "timer") && all_dance_at(&m, 1.5, 0.002), "nor does a missing song keep them from it");
    write_song(data, 0);

    show("dance-no-card", data, "0 card none\n0 key F6\n1.5 write\n");
    m = moment_written(0);
    check(!strcmp(m.clock, "timer") && all_dance_at(&m, 1.5, 0.002), "without a sound card, they dance by a timer");

    show("dance-card-later", data, "0 key F6\n1 card none\n1.5 write\n1.5 card 1\n3 write\n");
    m = moment_written(0);
    struct moment later = moment_written(1);
    check(!strcmp(m.clock, "timer") && all_dance_at(&m, 1.5, 0.02), "when the sound card goes, they dance on by a timer");
    check(!strcmp(later.clock, "card") && near_to(later.heard, 3, 0.02) && all_dance_at(&later, later.heard, FRAME), "when it is back, the song goes on where they are");
}

int main(void)
{
    const wchar_t *data = made_up_data("dance");
    write_character(data, ELDREDA, 1, NO_FAULT);
    begin_and_stop(data);
    looks(data);
    keeps_time(data);
    ends(data);
    for (int who = 0; who < THREE; who++) write_character(data, who, 1, NO_FAULT);
    change_places(data);
    one_is_missing(data);
    real_card(data);
    damaged(data);
    return finish();
}
