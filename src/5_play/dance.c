/* dance.c: has the dancers stand and dance, by the moment of the song, or be driven while it is stopped. How each does it is in dancer.c.
 * In:     the dance's text, the files it names, from the data folder; when to begin, to stop, to go on, where to go, how fast, and what to repeat;
 *         what a driven one is asked for
 * Out:    the pose of each
 * Test:   tests/5_play/test_dance.c */
#include "dance.h"
#include "dancer.h"
#include "pressed_file.h"
#include "private_files.h"
#include "report.h"
#include "song.h"
#include <windows.h>
#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <string.h>

static const double DEGREES = 57.2957795;              /* in a radian */
static const double FRAME = 1.0 / FRAMES_A_SECOND;     /* s; the last moment that can be gone to is so long before the end */

static const struct speed SPEEDS[] = { { 0.25, L"Quarter speed" }, { 0.5, L"Half speed" }, { 1, L"Full speed" } };
enum { FULL_SPEED = _countof(SPEEDS) - 1 };
static int speed = FULL_SPEED;
static bool repeats;

static const struct dance_text *text;
static struct dancer dancers[MOST_DANCERS];
static double stood;                                  /* s since they began to stand, while the song is still */

/* She in one outfit, and her dance in it: without one of the two files the other is of no use. dance: NULL if she dances as in her default outfit.
 * takes_off: of her default outfit. defaults: NULL, or she in that one, if this is another. */
static void read_dressed(const wchar_t *data, const wchar_t *file, const wchar_t *dance, const char *takes_off, const struct dressed *defaults, struct dressed *d)
{
    wchar_t path[2 * MAX_PATH], dance_path[2 * MAX_PATH];
    char why[REASON_ROOM];
    if (!private_files_find(data, file, path)) return;
    bool opened = defaults ? character_open_outfit(path, &defaults->character, &d->character, why) : character_open_without(path, takes_off, &d->character, why);
    if (!opened) { private_files_cannot_use(file, why); return; }
    bool found = !dance || private_files_find(data, dance, dance_path);
    d->is_there = found && (dance ? dance_file_open(dance_path, &d->character, defaults ? &defaults->dance : NULL, &d->dance, why)
                                  : dance_file_borrow(&d->character, &defaults->dance, &d->dance, why));
    if (found && !d->is_there) private_files_cannot_use(dance ? dance : file, why);
    if (!d->is_there) { character_close(&d->character); return; }
    if (!dressed_make_room(d)) report_stop("There is no memory for a dancer.");
}

/* How her arms press into her lies beside the dance that she dances, and counts for that alone. borrowed: NULL, or her outfit's file if it has no dance of its own. defaults: as above. A file that is not there is nothing to tell: then nothing gives way. */
static void read_pressed(const wchar_t *data, const wchar_t *dance, const wchar_t *borrowed, const struct dressed *defaults, struct dressed *d)
{
    wchar_t name[2 * MAX_PATH], path[2 * MAX_PATH];
    char why[REASON_ROOM];
    if (!d->is_there || !pressed_name(dance, borrowed, name, _countof(name)) || !private_files_find(data, name, path)) return;
    d->pressed = pressed_in_begin(path, &d->character, pressed_danced(&d->dance, defaults ? &defaults->dance : NULL), why);
    if (!d->pressed && why[0]) private_files_cannot_use(name, why);
}

static void read_dancer(const wchar_t *data, const struct dancer_text *who, struct dancer *d)
{
    struct dressed *defaults = &d->in[OUTFIT_DEFAULT];
    read_dressed(data, who->file, who->dance, who->takes_off, NULL, defaults);
    if (defaults->is_there && who->outfit) read_dressed(data, who->outfit, who->outfit_dance, NULL, defaults, &d->in[OUTFIT_MOONLIT]);
    if (defaults->is_there && who->further_outfit) read_dressed(data, who->further_outfit, NULL, NULL, defaults, &d->in[OUTFIT_FURTHER]);
    read_pressed(data, who->dance, NULL, NULL, defaults);
    read_pressed(data, who->outfit_dance, NULL, defaults, &d->in[OUTFIT_MOONLIT]);
    read_pressed(data, who->dance, who->further_outfit, defaults, &d->in[OUTFIT_FURTHER]);
}

void dance_start(const struct dance_text *of, const wchar_t *data)
{
    wchar_t path[2 * MAX_PATH];
    char why[REASON_ROOM];
    text = of;
    omp_set_nested(1);
    if (private_files_find(data, text->song, path) && !song_open(path, why)) private_files_cannot_use(text->song, why);
    for (int i = 0; i < text->dancer_count; i++) read_dancer(data, &text->dancers[i], &dancers[i]);
}

void dance_stop(void)
{
    song_close();
    for (int i = 0; i < text->dancer_count; i++) {
        for (int outfit = OUTFITS_WORN - 1; outfit >= 0; outfit--) {    /* the default last, as the others lead into it */
            struct dressed *d = &dancers[i].in[outfit];
            if (!d->is_there) continue;
            dressed_free_room(d);
            pressed_in_end(d->pressed);
            d->pressed = NULL;
            dance_file_close(&d->dance);
            character_close(&d->character);
            d->is_there = false;
        }
    }
}

static bool is_there(int dancer) { return dancers[dancer].in[OUTFIT_DEFAULT].is_there; }
static struct dressed *dressed(int dancer) { return &dancers[dancer].in[dancers[dancer].wears]; }

/* In seconds of the song. Whose dance is shorter waits in its last frame, so that all end together. In each outfit it is as long. */
static double dance_ends(void)
{
    double longest = 0;
    for (int i = 0; i < text->dancer_count; i++) if (is_there(i)) longest = max(longest, dancers[i].in[OUTFIT_DEFAULT].dance.clip.length);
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
struct stretch dance_repeated(void) { return repeated_from(song_at()); }

const struct speed *dance_speed(void) { return &SPEEDS[speed]; }
void dance_change_speed(int by)
{
    speed = max(0, min(speed + by, FULL_SPEED));
    song_set_speed(SPEEDS[speed].times);
}

static void nobody_is_driven(void) { for (int i = 0; i < text->dancer_count; i++) dancer_let_go(&dancers[i]); }

static void go_to(double seconds, bool holds)
{
    nobody_is_driven();
    song_go_to(seconds, holds, repeated_from(seconds));
}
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
    dance_go_to((double)dance_text_first_frame(text, text->sections[to].first) / FRAMES_A_SECOND, false);
}

void dance_step(int by)
{
    /* From the frame that is shown; once it is paused, the sound card may tell a moment a little later. */
    int to = dance_text_frame(song_at()) + by, last = dance_text_last_frame(dance_length(), FRAMES_A_SECOND);
    to = max(0, min(to, last));
    /* Two sections can share a frame. Where it is the repeated one's first, that one is meant: it is the one to go on with. */
    double from = repeated_from(song_at()).from;
    song_pause();
    go_to(dance_text_frame(from) == to ? from : (double)to / FRAMES_A_SECOND, false);
}

void dance_begin(void)
{
    nobody_is_driven();
    song_begin(repeated_from(0));
}

void dance_pause_or_go_on(void)
{
    if (song_state() == SONG_PLAYS) { song_pause(); return; }
    song_go_on();
    if (song_state() == SONG_PLAYS) nobody_is_driven();
}

static struct when now(void)
{
    bool still = song_state() == SONG_STILL;
    return (struct when){ song_at() - text->begins, still ? stood : song_at() - dance_ends(), still };
}

static struct spot mark_of(int dancer) { return (struct spot){ text->dancers[dancer].mark_x, text->dancers[dancer].mark_z, 0 }; }

void dance_ask(int dancer, struct asked asked)
{
    if (song_state() == SONG_PLAYS || dancer >= text->dancer_count || !is_there(dancer)) return;
    const struct when when = now();
    dancer_ask(&dancers[dancer], &when, mark_of(dancer), asked);
}

static void pass(double seconds)
{
    if (song_state() == SONG_STILL) { stood += seconds; return; }
    song_pass(seconds);
    if (song_at() < dance_length()) return;
    stood = song_at() - dance_ends();
    song_stop();
}

/* After a jump what swings is worked out from long before: of all together, each and each outfit on a core of its own. */
static void catch_up(const struct when *when)
{
    int i, count = 0, those[MOST_DANCERS];
    for (i = 0; i < text->dancer_count; i++) if (is_there(i) && dancer_far_from(&dancers[i], when)) those[count++] = i;
#pragma omp parallel for num_threads(MOST_DANCERS) if (count > 1)
    for (i = 0; i < count; i++) dancer_go_on(&dancers[those[i]], when, mark_of(those[i]), 0);
}

void dance_pass(double seconds)
{
    double slowed = seconds * dance_speed()->times;
    pass(song_state() == SONG_STILL ? slowed : seconds);    /* the song slows itself down */
    const struct when when = now();
    catch_up(&when);
    for (int i = 0; i < text->dancer_count; i++) if (is_there(i)) dancer_go_on(&dancers[i], &when, mark_of(i), slowed);
}

const struct character *dance_character(int dancer, enum outfit outfit)
{
    struct dressed *d = &dancers[dancer].in[outfit];
    return d->is_there ? &d->character : NULL;
}
enum outfit dance_outfit(int dancer) { return dancers[dancer].wears; }

void dance_change_outfit(int dancer)
{
    if (dancer >= text->dancer_count || !is_there(dancer)) return;
    struct dancer *d = &dancers[dancer];
    do d->wears = (d->wears + 1) % OUTFITS_WORN; while (!d->in[d->wears].is_there);
}

void dance_change_outfits(void)
{
    bool all = true;
    for (int i = 0; i < text->dancer_count; i++) if (dancers[i].in[OUTFIT_MOONLIT].is_there) all &= dancers[i].wears == OUTFIT_MOONLIT;
    for (int i = 0; i < text->dancer_count; i++) if (dancers[i].in[OUTFIT_MOONLIT].is_there) dancers[i].wears = all ? OUTFIT_DEFAULT : OUTFIT_MOONLIT;
}

const struct pose *dance_pose(int dancer)
{
    const struct when when = now();
    catch_up(&when);
    return dancer_pose(&dancers[dancer], &when, mark_of(dancer));
}

const struct pressed_in *dance_pressed(int dancer, const struct pose *pose)
{
    const struct when when = now();
    struct pressed_in *pressed = dressed(dancer)->pressed;
    return pressed && pressed_in_take(pressed, when.danced, dancer_dances_by(&dancers[dancer], &when), pose->places) ? pressed : NULL;
}

void dance_write_down(void)
{
    bool dances = song_state() != SONG_STILL && song_at() <= dance_ends();
    song_write_down();
    int repeated = repeated_section(song_at());
    report_line("speed %.2f repeat %s", dance_speed()->times, !repeats ? "off" : repeated < 0 ? "no section" : text->sections[repeated].name);
    for (int i = 0; i < text->dancer_count; i++) {
        const struct dressed *d = dressed(i);
        const char *name = text->dancers[i].name;
        if (!d->is_there) { report_line("%s missing hips 0 0 0", name); continue; }
        const struct driven *driven = &dancers[i].driven;
        const char *does = driven->is_on ? drive_does(&dancers[i].shown, &d->character) : dances ? "dances" : "stands";
        struct vector hips = bone_place(&dance_pose(i)->places[pose_hips(&d->character)]);
        const char *worn = dancers[i].wears == OUTFIT_DEFAULT ? "default" : dancers[i].wears == OUTFIT_MOONLIT ? "Moonlit" : d->character.name + NAME_ROOM;
        report_line("%s %s hips %.4f %.4f %.4f wears %s", name, does, hips.x, hips.y, hips.z, worn);
    }
}

void dance_write_feet(void)
{
    for (int i = 0; i < text->dancer_count; i++) {
        const struct driven *driven = &dancers[i].shown;
        if (!dancers[i].driven.is_on) continue;
        const struct character *her = &dressed(i)->character;
        const struct pose *pose = dance_pose(i);
        struct vector left = feet_ball(her, pose, LEFT), right = feet_ball(her, pose, RIGHT), hips = bone_place(&pose->places[pose_hips(her)]);
        report_line("feet %s %s left %.4f %.4f %.4f %s right %.4f %.4f %.4f %s faces %.1f hips %.4f %.4f %.4f", text->dancers[i].name, drive_does(driven, her),
                    left.x, left.y, left.z, driven->feet[LEFT].planted ? "planted" : "lifted", right.x, right.y, right.z,
                    driven->feet[RIGHT].planted ? "planted" : "lifted", short_way(driven->spot.turn) * DEGREES, hips.x, hips.y, hips.z);
    }
}

void dance_write_swing(void)
{
    for (int i = 0; i < text->dancer_count; i++) {
        if (!is_there(i)) continue;
        const struct pose *pose = dance_pose(i);
        const struct rest *rest = &dressed(i)->character.rest;
        for (uint32_t k = 0; k < rest->cloth_count; k++)
            for (uint32_t n = 0; n < rest->cloths[k].head->nodes; n++) {
                const struct file_node *node = &rest->cloths[k].nodes[n];
                if (node->parent < 0) continue;
                int32_t bone = rest->cloths[k].nodes[node->parent].bone;
                struct vector from = bone_place(&pose->places[bone]), to = place_from(&pose->places[node->bone], node->end);
                report_line("swing %s %.3f from %.5f %.5f %.5f to %.5f %.5f %.5f %s", text->dancers[i].name, dancers[i].swings ? swing_loose(dressed(i)->hangs, &rest->cloths[k], node->parent) : 0, from.x, from.y, from.z,
                            to.x, to.y, to.z, dressed(i)->character.bones[bone].name);
            }
    }
}
