/* dance.c: has the dancers stand and dance, by the moment of the song.
 * In:     the dance's text, the files it names, from the data folder; when to begin, to stop, to go on, where to go, how fast, and what to repeat
 * Out:    the pose of each
 * Test:   tests/5_play/test_dance.c */
#include "dance.h"
#include "private_files.h"
#include "report.h"
#include "song.h"
#include <windows.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static const char HIPS[] = "Bip";                     /* so begins the name of the bone that carries all others: Bip001, Bip002, Bip003 */
static const double COMES_TO_STAND = 0.35;            /* s from the dance's end until they stand; as long as in the earlier viewer */
static const double FRAME = 1.0 / FRAMES_A_SECOND;     /* s; the last moment that can be gone to is so long before the end */
static const double SAME_FRAME = 1e-6;                 /* of a frame; a bar that begins this little after one begins with it. Less than a beat's tolerance in dance_text.c */

static const struct speed SPEEDS[] = { { 0.25, L"Quarter speed" }, { 0.5, L"Half speed" }, { 1, L"Full speed" } };
enum { FULL_SPEED = _countof(SPEEDS) - 1 };
static int speed = FULL_SPEED;
static bool repeats;

static const struct dance_text *text;
static struct dancer {
    bool is_there;
    struct character character;
    struct pose now, stands;
    uint32_t hips;
} dancers[MOST_DANCERS];
static double stood;                                  /* s since they began to stand, while the song is still */

static void read_dancer(const wchar_t *data, const struct dancer_text *who, struct dancer *d)
{
    wchar_t path[2 * MAX_PATH];
    char why[REASON_ROOM];
    if (!private_files_find(data, who->file, path)) return;
    d->is_there = character_open(path, text->clip, &d->character, why);
    if (!d->is_there) { private_files_cannot_use(who->file, why); return; }
    if (!pose_create(&d->character, &d->now) || !pose_create(&d->character, &d->stands)) report_stop("There is no memory for %s.", who->name);
    while (d->hips + 1 < d->character.bone_count && strncmp(d->character.bones[d->hips].name, HIPS, sizeof HIPS - 1)) d->hips++;
}

void dance_start(const struct dance_text *of, const wchar_t *data)
{
    wchar_t path[2 * MAX_PATH];
    char why[REASON_ROOM];
    text = of;
    if (private_files_find(data, text->song, path) && !song_open(path, why)) private_files_cannot_use(text->song, why);
    for (int i = 0; i < text->dancer_count; i++) read_dancer(data, &text->dancers[i], &dancers[i]);
}

void dance_stop(void)
{
    song_close();
    for (int i = 0; i < text->dancer_count; i++) {
        struct dancer *d = &dancers[i];
        if (!d->is_there) continue;
        pose_free(&d->now);
        pose_free(&d->stands);
        character_close(&d->character);
        d->is_there = false;
    }
}

/* In seconds of the song. Whose clip is shorter waits in its last frame, so that all end together. */
static double dance_ends(void)
{
    double longest = 0;
    for (int i = 0; i < text->dancer_count; i++) if (dancers[i].is_there) longest = max(longest, dancers[i].character.dances.head->length);
    return longest > 0 ? text->begins + longest : 0;
}

/* The last section may go on beyond the song and the dance. */
double dance_length(void)
{
    double sections = dance_text_bar(text, text->sections[text->section_count - 1].last + 1);
    return max(sections, max(song_length(), dance_ends() + COMES_TO_STAND));
}

/* The section that is repeated from a moment on; -1 for none. */
static int repeated_section(double at)
{
    if (!repeats) return -1;
    return at < text->first_bar ? 0 : dance_text_count(text, at).section;
}

static struct stretch repeated_from(double at)
{
    int section = repeated_section(at);
    if (section < 0) return (struct stretch){ 0 };
    return (struct stretch){ dance_text_bar(text, text->sections[section].first), dance_text_bar(text, text->sections[section].last + 1) };
}

void dance_repeat_or_not(void)
{
    repeats = !repeats;
    song_repeat(repeated_from(song_at()));
}
bool dance_repeats(void) { return repeats; }

const struct speed *dance_speed(void) { return &SPEEDS[speed]; }
void dance_change_speed(int by)
{
    speed = max(0, min(speed + by, FULL_SPEED));
    song_set_speed(SPEEDS[speed].times);
}

static void go_to(double seconds, bool holds) { song_go_to(seconds, holds, repeated_from(seconds)); }
void dance_go_to(double seconds, bool holds) { go_to(max(0, min(seconds, dance_length() - FRAME)), holds); }
void dance_let_go(void) { song_let_go(); }

void dance_go_to_section(int by)
{
    int count = text->section_count, last = count - 1;
    int now = dance_text_count(text, song_at()).section;
    if (now < 0) now = song_at() < text->first_bar ? -1 : count;
    int to = now + by;
    if (now == 0 && by < 0) to = 0;    /* before the first there is none: to its beginning */
    if (to < 0 || to > last) return;
    /* Its first whole frame, as in the frame in which its first bar begins the section before is still shown. */
    double frame = ceil(dance_text_bar(text, text->sections[to].first) * FRAMES_A_SECOND - SAME_FRAME);
    dance_go_to(frame / FRAMES_A_SECOND, false);
}

void dance_step(int by)
{
    /* From the frame that is shown; once it is paused, the sound card may tell a moment a little later. */
    int to = dance_text_frame(song_at()) + by, last = (int)ceil(dance_length() * FRAMES_A_SECOND - SAME_FRAME) - 1;
    song_pause();
    go_to((double)max(0, min(to, last)) / FRAMES_A_SECOND, false);
}

void dance_begin(void) { song_begin(repeated_from(0)); }

void dance_pause_or_go_on(void)
{
    if (song_state() == SONG_PLAYS) song_pause();
    else song_go_on();
}

void dance_pass(double seconds)
{
    if (song_state() == SONG_STILL) { stood += seconds * dance_speed()->times; return; }
    song_pass(seconds);
    if (song_at() < dance_length()) return;
    stood = song_at() - dance_ends();
    song_stop();
}

const struct character *dance_character(int dancer) { return dancers[dancer].is_there ? &dancers[dancer].character : NULL; }

/* Before her first frame she waits in it. After the last she comes to stand on her mark, softly at both ends. */
const struct pose *dance_pose(int dancer)
{
    struct dancer *d = &dancers[dancer];
    const struct character *her = &d->character;
    double after = song_state() == SONG_STILL ? COMES_TO_STAND : song_at() - dance_ends();
    double standing = song_state() == SONG_STILL ? stood : after;
    if (after < COMES_TO_STAND) pose_take(her, &her->dances, song_at() - text->begins, &d->now);
    else pose_take(her, &her->stands, standing, &d->now);
    if (after > 0 && after < COMES_TO_STAND) {
        float share = (float)(after / COMES_TO_STAND);
        pose_take(her, &her->stands, standing, &d->stands);
        pose_mix(her, &d->now, &d->stands, share * share * (3 - 2 * share));
    }
    pose_place(her, (struct vector){ text->dancers[dancer].mark_x, 0, text->dancers[dancer].mark_z }, &d->now);
    return &d->now;
}

void dance_write_down(void)
{
    bool dances = song_state() != SONG_STILL && song_at() <= dance_ends();
    song_write_down();
    int repeated = repeated_section(song_at());
    report_line("speed %.2f repeat %s", dance_speed()->times, !repeats ? "off" : repeated < 0 ? "no section" : text->sections[repeated].name);
    for (int i = 0; i < text->dancer_count; i++) {
        const struct dancer *d = &dancers[i];
        const char *name = text->dancers[i].name;
        if (!d->is_there) { report_line("%s missing hips 0 0 0", name); continue; }
        const struct matrix *place = &dance_pose(i)->places[d->hips];
        report_line("%s %s hips %.4f %.4f %.4f", name, dances ? "dances" : "stands", place->row[0][3], place->row[1][3], place->row[2][3]);
    }
}
