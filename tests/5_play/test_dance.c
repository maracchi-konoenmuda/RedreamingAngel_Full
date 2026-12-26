/* test_dance.c: has a made-up Eldreda dance to a made-up song, stops both, and gives the viewer damaged files.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#include "hidden_viewer.h"

static const double FRAME = 1 / 60.0;
enum color { RED, CYAN, GREEN, YELLOW, NONE };

struct moment { char song[16], clock[16], does[16]; double at, heard, hips[3]; };

/* What was written down the nth time, counted from 0. */
static struct moment moment_written(int nth)
{
    struct moment m = { 0 };
    const char *at = shown;
    for (int i = 0; at && i <= nth; i++) at = strstr(i ? at + 1 : at, "\nsong ");
    int read = at ? sscanf(at, "\nsong %15s %lf heard %lf by %15s", m.song, &m.at, &m.heard, m.clock) : 0;
    at = at ? strstr(at, "\nEldreda ") : NULL;
    read += at ? sscanf(at, "\nEldreda %15s hips %lf %lf %lf", m.does, &m.hips[0], &m.hips[1], &m.hips[2]) : 0;
    check(read == 8, "the song and Eldreda are written down");
    return m;
}

/* The moment of the dance that is shown, in seconds of the song, by where her hips are. */
static double danced(const struct moment *m) { return DANCED_FROM + (m->hips[0] - MARK_X - GOES_FROM) / GOES; }
static int near_to(double a, double b, double by) { return fabs(a - b) <= by; }
static int stands_on_mark(const struct moment *m)
{
    return !strcmp(m->does, "stands") && near_to(m->hips[0], MARK_X, 0.001) && near_to(m->hips[1], 1, 0.001) && near_to(m->hips[2], MARK_Z, 0.001);
}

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

static void begin_and_stop(const wchar_t *data)
{
    show("dance-keys", data, "0 write\n0 key Space\n0.5 write\n1 key F6\n1 write\n2.5 write\n2.5 key Space\n2.5 picture stops\n3.5 write\n3.5 picture still\n"
                             "3.5 key Space\n4 write\n4 key F6\n4 write\n5 write\n5 key Space\n5 key F6\n5.75 write\n");
    struct moment before = moment_written(0), space = moment_written(1), begun = moment_written(2), later = moment_written(3),
                  stopped = moment_written(4), on = moment_written(5), again = moment_written(6), after = moment_written(7), paused = moment_written(8);
    check(stands_on_mark(&before) && !strcmp(before.song, "still"), "at first she stands on her mark, without the song");
    check(stands_on_mark(&space) && !strcmp(space.song, "still"), "Space begins nothing");
    check(!strcmp(begun.song, "plays") && !strcmp(begun.does, "dances") && near_to(begun.at, 0, 0.001), "F6 begins song and dance");
    check(near_to(begun.hips[0], MARK_X + GOES_FROM, 0.001), "she waits as the dance begins until the song is there");
    check(near_to(later.heard, 1.5, 0.001) && near_to(danced(&later), 1.5, 0.002), "after 1.5 s both are 1.5 s into the song");
    check(near_to(later.hips[2], MARK_Z, 0.001), "she dances about her mark");
    check(!strcmp(stopped.song, "paused") && near_to(stopped.heard, 1.5, 0.001) && near_to(danced(&stopped), 1.5, 0.002), "Space stops both");
    struct picture stops = open_picture("stops"), still = open_picture("still");
    check(same_picture(&stops, &still), "while stopped, nothing moves");
    check(!strcmp(on.song, "plays") && near_to(on.heard, 2, 0.001) && near_to(danced(&on), 2, 0.002), "Space goes on with both from there");
    check(near_to(again.heard, 0, 0.001) && near_to(again.hips[0], MARK_X + GOES_FROM, 0.001), "F6 begins anew while they play");
    check(near_to(danced(&after), 1, 0.002), "and goes on from there");
    check(!strcmp(paused.song, "plays") && near_to(paused.heard, 0.75, 0.001) && near_to(danced(&paused), 0.75, 0.002), "F6 begins anew while they are stopped");
}

static void looks(const wchar_t *data)
{
    show("dance-looks", data, "0 write\n0 picture stands\n0 key F6\n1.5 picture early\n1.5 write\n3.5 picture late\n3.5 write\n");
    struct seen_camera c = camera_written(0);
    struct picture stands = open_picture("stands"), early = open_picture("early"), late = open_picture("late");
    check(color_at(&stands, &c, MARK_X - 0.15, 1, MARK_Z + 0.1) == RED && color_at(&stands, &c, MARK_X + 0.15, 1, MARK_Z + 0.1) == CYAN,
          "she stands on her mark with her texture on");

    double x = MARK_X + GOES_FROM + GOES * (1.5 - DANCED_FROM);
    check(color_at(&early, &c, x - 0.15, 1, MARK_Z + 0.1) == RED && color_at(&early, &c, x + 0.15, 1, MARK_Z + 0.1) == CYAN, "her body is where the dance has it");
    check(color_at(&early, &c, x, 1.9, MARK_Z + 0.05) == GREEN, "her hair stands up");
    check(color_at(&early, &c, x, 0.4, MARK_Z + 0.1) == YELLOW, "her skirt is in the middle");
    check(color_at(&early, &c, x, 1.2, MARK_Z + 0.1) != YELLOW, "her face is not out yet");
    check(color_at(&early, &c, x, 0.8, MARK_Z + 0.1) != GREEN, "what is behind her is hidden");
    check(color_at(&early, &c, x - 0.6, 1.5, MARK_Z + 0.6) == NONE, "her weapon is not seen");

    x = MARK_X + GOES_FROM + GOES * (3.5 - DANCED_FROM);
    check(color_at(&late, &c, x - 0.15, 0.9, MARK_Z + 0.1) == RED, "her body has gone on");
    check(color_at(&late, &c, x - 0.3, 1.6, MARK_Z + 0.05) == GREEN && color_at(&late, &c, x, 1.9, MARK_Z + 0.05) == NONE, "her hair moves by the dance");
    check(color_at(&late, &c, x + 0.4, 0.4, MARK_Z + 0.1) == YELLOW && color_at(&late, &c, x, 0.4, MARK_Z + 0.1) == NONE, "her clothes move by the dance");
    check(color_at(&late, &c, x, 1.2, MARK_Z + 0.25) == YELLOW, "her face changes its shape by the dance");
}

/* Sound cards do not run exactly as fast as the computer's clock. This one is 5 in 100 faster, some 13 frames over the dance. */
static void keeps_time(const wchar_t *data)
{
    show("dance-card", data, "0 card 1.05\n0 key F6\n2 write\n4.25 write\n");
    struct moment middle = moment_written(0), end = moment_written(1);
    check(!strcmp(end.clock, "card") && near_to(end.heard, 4.25 * 1.05, 0.001), "the song is heard as fast as the sound card runs");
    check(near_to(danced(&middle), middle.heard, FRAME) && near_to(danced(&end), end.heard, FRAME),
          "after the whole song, dance and sound are no more than one frame apart");
}

static void ends(const wchar_t *data)
{
    show("dance-ends", data, "0 key F6\n4.45 write\n4.65 write\n5 write\n5 picture after\n7 write\n7 key F6\n8 write\n");
    struct moment last = moment_written(0), over = moment_written(1), after = moment_written(2), later = moment_written(3), again = moment_written(4);
    check(!strcmp(last.does, "dances") && near_to(danced(&last), 4.45, 0.002), "she dances to the end");
    check(over.hips[0] < MARK_X + 1 - 0.01 && over.hips[0] > MARK_X + 0.01, "she comes to stand without a leap");
    check(stands_on_mark(&after) && stands_on_mark(&later) && !strcmp(later.song, "still"), "after the ending she stands on her mark again");
    check(near_to(danced(&again), 1, 0.002), "and F6 begins anew");
}

static void real_card(const wchar_t *data)
{
    show("dance-real", data, "0 card real\n0 key F6\n1 write\n1.5 key Space\n1.6 write\n2 write\n2 key Space\n3 write\n");
    struct moment early = moment_written(0), stops = moment_written(1), still = moment_written(2), on = moment_written(3);
    if (strcmp(early.clock, "card")) { printf("not tested: this computer has no sound card\n"); return; }
    check(early.heard > 0.5 && early.heard < 1.05, "a real sound card plays the song");
    check(near_to(danced(&early), early.heard, FRAME) && near_to(danced(&on), on.heard, FRAME), "and the dance keeps time with it");
    check(stops.heard == still.heard && danced(&stops) == danced(&still), "it stops");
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
        build_character(1, i == 4 ? BONE_THAT_IS_NOT_THERE : i == 5 ? NO_DANCE : NO_FAULT);
        if (i == 0) file_bytes[file_size / 2] ^= 1;
        if (i == 3) file_bytes[8] = 25;
        write_file(data, L"5_characters\\Eldreda.character", file_bytes, i == 1 ? file_size / 2 : i == 2 ? 0 : file_size);
        sprintf_s(says, sizeof says, "%s%s", HER, faults[i].why);
        m = with_fault(faults[i].name, data, says);
        check(!strcmp(m.does, "missing") && !strcmp(m.song, "plays") && near_to(m.heard, 1.5, 0.001), "without her, the song plays on");
    }
    write_character(data, 1, NO_FAULT);

    write_song(data, 1000);
    m = with_fault("dance-song", data, "damaged 1_source/song.wav: it is cut off.");
    check(!strcmp(m.clock, "timer") && near_to(danced(&m), 1.5, 0.002), "without the song, she dances by a timer");
    write_file(data, L"1_source\\song.wav", "no song", 7);
    with_fault("dance-no-wav", data, "damaged 1_source/song.wav: it is not a WAV file with 16-bit sound.");
    wchar_t gone[MAX_PATH];
    swprintf_s(gone, MAX_PATH, L"%s\\1_source\\song.wav", data);
    DeleteFileW(gone);
    m = with_fault("dance-no-song", data, "missing 1_source/song.wav");
    check(!strcmp(m.clock, "timer") && near_to(danced(&m), 1.5, 0.002), "nor does a missing song keep her from it");
    write_song(data, 0);

    write_file(data, L"5_characters\\together.txt", "1 2 Lindverne\n", 14);
    m = with_fault("dance-together", data, "damaged 5_characters/together.txt: it does not say where Eldreda stands and when the dance begins.");
    check(!strcmp(m.does, "dances") && near_to(m.hips[2], 0, 0.001), "without her mark, she dances in the middle");
    write_together(data);

    show("dance-no-card", data, "0 card none\n0 key F6\n1.5 write\n");
    m = moment_written(0);
    check(!strcmp(m.clock, "timer") && near_to(danced(&m), 1.5, 0.002), "without a sound card, she dances by a timer");

    show("dance-card-later", data, "0 key F6\n1 card none\n1.5 write\n1.5 card 1\n3 write\n");
    m = moment_written(0);
    struct moment later = moment_written(1);
    check(!strcmp(m.clock, "timer") && near_to(danced(&m), 1.5, 0.02), "when the sound card goes, she dances on by a timer");
    check(!strcmp(later.clock, "card") && near_to(later.heard, 3, 0.02) && near_to(danced(&later), later.heard, FRAME), "when it is back, the song goes on where she is");
}

int main(void)
{
    const wchar_t *data = made_up_data("dance");
    write_character(data, 1, NO_FAULT);
    begin_and_stop(data);
    looks(data);
    keeps_time(data);
    ends(data);
    real_card(data);
    damaged(data);
    return finish();
}
