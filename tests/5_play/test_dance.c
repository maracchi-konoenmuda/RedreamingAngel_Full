/* test_dance.c: has the three dance, made up, to a made-up song, stops all of it, and gives the viewer damaged files.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

static const double FRAME = 1 / 60.0;
enum color { RED, CYAN, GREEN, YELLOW, NONE };

struct moment { char song[16], clock[16]; double at, heard; struct { char does[16]; double hips[3]; } her[THREE]; };

/* What was written down the nth time, counted from 0. */
static struct moment moment_written(int nth)
{
    struct moment m = { 0 };
    const char *at = shown;
    for (int i = 0; at && i <= nth; i++) at = strstr(i ? at + 1 : at, "\nsong ");
    int read = at ? sscanf(at, "\nsong %15s %lf heard %lf by %15s", m.song, &m.at, &m.heard, m.clock) : 0;
    for (int who = 0; who < THREE; who++) {
        char line[32];
        sprintf_s(line, sizeof line, "\n%s ", MADE_UP[who].name);
        const char *found = at ? strstr(at, line) : NULL;
        double *hips = m.her[who].hips;
        read += found ? sscanf(found + strlen(line), "%15s hips %lf %lf %lf", m.her[who].does, &hips[0], &hips[1], &hips[2]) : 0;
    }
    check(read == 4 + 4 * THREE, "the song and all three are written down");
    return m;
}

static int near_to(double a, double b, double by) { return fabs(a - b) <= by; }

/* The moment of the dance that she shows, in seconds of the song, by how far her hips are on her own way; not a number if she is beside it. */
static double danced(const struct moment *m, int who)
{
    const struct made_up *her = &MADE_UP[who];
    double x = m->her[who].hips[0] - her->mark[0] - her->from[0], z = m->her[who].hips[2] - her->mark[1] - her->from[1];
    double since = (x * her->goes[0] + z * her->goes[1]) / (her->goes[0] * her->goes[0] + her->goes[1] * her->goes[1]);
    return near_to(x, her->goes[0] * since, 0.001) && near_to(z, her->goes[1] * since, 0.001) ? DANCED_FROM + since : NAN;
}
static int all_dance_at(const struct moment *m, double at, double by)
{
    int count = 0;
    for (int who = 0; who < THREE; who++) count += !strcmp(m->her[who].does, "dances") && near_to(danced(m, who), at, by);
    return count == THREE;
}
static int all_stand_on_marks(const struct moment *m)
{
    int count = 0;
    for (int who = 0; who < THREE; who++) {
        const double *hips = m->her[who].hips, *mark = MADE_UP[who].mark;
        count += !strcmp(m->her[who].does, "stands") && near_to(hips[0], mark[0], 0.001) && near_to(hips[1], 1, 0.001) && near_to(hips[2], mark[1], 0.001);
    }
    return count == THREE;
}

/* Where her dance has her hips at a moment of the song, in metres on the stage. */
static double hips_x(int who, double at) { return MADE_UP[who].mark[0] + MADE_UP[who].from[0] + MADE_UP[who].goes[0] * (at - DANCED_FROM); }
static double hips_z(int who, double at) { return MADE_UP[who].mark[1] + MADE_UP[who].from[1] + MADE_UP[who].goes[1] * (at - DANCED_FROM); }

/* Which of the texture's colors is seen at a place on the stage, from where the camera is at first. */
static enum color color_at(const struct picture *p, const struct seen_camera *c, double x, double y, double z)
{
    double forward[3], length = 0, across, up;
    for (int i = 0; i < 3; i++) { forward[i] = c->target[i] - c->eye[i]; length += forward[i] * forward[i]; }
    for (int i = 0; i < 3; i++) forward[i] /= sqrt(length);
    double from[3] = { x - c->eye[0], y - c->eye[1], z - c->eye[2] };
    double away = from[0] * forward[0] + from[1] * forward[1] + from[2] * forward[2];
    across = -from[0];    /* seen from the front, x grows to the left */
    up = from[1] * -forward[2] + from[2] * forward[1];
    double pixels = p->height / (2 * tan(c->view * 3.14159265358979 / 360) * away);
    int right = (int)(p->width / 2.0 + across * pixels), down = (int)(p->height / 2.0 - up * pixels);
    if (right < 0 || down < 0 || right >= p->width || down >= p->height) return NONE;
    const unsigned char *at = pixel(p, right, down);
    int blue = at[0] > 180, green = at[1] > 180, red = at[2] > 180, dark = (at[0] < 75) + (at[1] < 75) + (at[2] < 75);
    if (dark + blue + green + red != 3) return NONE;
    return red && !green && !blue ? RED : !red && green && blue ? CYAN : !red && green && !blue ? GREEN : red && green && !blue ? YELLOW : NONE;
}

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

static void one_is_missing(const wchar_t *data)
{
    static const char *const RUNS[THREE] = { "dance-no-eldreda", "dance-no-lindverne", "dance-no-dracaene" };
    static const char *const SAYS[THREE] = { "missing 5_characters/Eldreda.character", "missing 5_characters/Lindverne.form", "missing 5_characters/Dracaene.form" };
    for (int gone = 0; gone < THREE; gone++) {
        wchar_t path[MAX_PATH];
        swprintf_s(path, MAX_PATH, L"%s\\%s", data, MADE_UP[gone].file);
        DeleteFileW(path);
        struct moment m = with_fault(RUNS[gone], data, SAYS[gone]);
        struct picture stage = open_picture("stage");
        struct seen_camera c = camera_written(0);
        check(!strcmp(m.her[gone].does, "missing") && !is_seen(&stage, &c, gone, 1.5), "she whose file is missing is not there");
        for (int who = 0; who < THREE; who++)
            if (who != gone) check(near_to(danced(&m, who), 1.5, 0.002) && is_seen(&stage, &c, who, 1.5), "the others dance their own parts");
        write_character(data, gone, 1, NO_FAULT);
    }
}

static void damaged(const wchar_t *data)
{
    struct moment m;
    static const char HER[] = "damaged 5_characters/Eldreda.character: ";
    char says[256];
    struct { const char *name, *why; } faults[] = {
        { "dance-byte", "it is damaged: its checksum is wrong." }, { "dance-cut", "it is cut off: " }, { "dance-empty", "it is not a character's file." },
        { "dance-version", "it is of version 25, and version 26 is needed." }, { "dance-bone", "part Hair hangs on a bone that is not there." },
        { "dance-none", "it holds no dance to ReDreaming Angel." },
    };
    for (int i = 0; i < _countof(faults); i++) {
        build_character(ELDREDA, 1, i == 4 ? BONE_THAT_IS_NOT_THERE : i == 5 ? NO_DANCE : NO_FAULT);
        if (i == 0) file_bytes[file_size / 2] ^= 1;
        if (i == 3) file_bytes[8] = 25;
        write_file(data, MADE_UP[ELDREDA].file, file_bytes, i == 1 ? file_size / 2 : i == 2 ? 0 : file_size);
        sprintf_s(says, sizeof says, "%s%s", HER, faults[i].why);
        m = with_fault(faults[i].name, data, says);
        check(!strcmp(m.her[ELDREDA].does, "missing") && !strcmp(m.song, "plays") && near_to(m.heard, 1.5, 0.001), "without her, the song plays on");
    }
    write_character(data, ELDREDA, 1, NO_FAULT);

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

    write_file(data, L"5_characters\\together.txt", "1 2 Lindverne\n", 14);
    m = with_fault("dance-together", data, "damaged 5_characters/together.txt: it does not say where Eldreda stands, where Dracaene stands, when the dance begins.");
    check(near_to(m.her[LINDVERNE].hips[0], 1, 0.001), "who has a mark dances on it");
    check(near_to(m.her[ELDREDA].hips[0], hips_x(ELDREDA, 2), 0.001) && near_to(m.her[DRACAENE].hips[0], hips_x(DRACAENE, 2), 0.001)
          && near_to(m.her[ELDREDA].hips[2], 0, 0.001), "the others stand side by side, not inside one another");
    write_together(data);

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
