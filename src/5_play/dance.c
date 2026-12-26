/* dance.c: has the three stand and dance, by the moment of the song.
 * In:     their files, the marks and the song, from the data folder; when to begin, to stop and to go on
 * Out:    the pose of each
 * Test:   tests/5_play/test_dance.c */
#include "dance.h"
#include "private_files.h"
#include "report.h"
#include "song.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

static const char HIPS[] = "Bip";                     /* so begins the name of the bone that carries all others: Bip001, Bip002, Bip003 */
static const double COMES_TO_STAND = 0.35;            /* s from the dance's end until they stand; as long as in the earlier viewer */
static const float FARTHEST_MARK = 100;               /* m; far beyond the floor, so the file is wrong */
static const double LATEST_BEGIN = 600;               /* s; no song lasts so long, so the file is wrong */

static struct dancer {
    const char *name, *in_the_game;                   /* the second is what the game's files call her */
    const wchar_t *file;
    struct vector mark;                               /* m; until together.txt says it, they stand side by side */
    bool has_mark, is_there;
    struct character character;
    struct pose now, stands;
    uint32_t hips;
} dancers[DANCERS] = {
    { "Eldreda", "Sunbringer", L"5_characters/Eldreda.character", { 1, 0, 0 } },
    { "Lindverne", "Lindverne", L"5_characters/Lindverne.form", { -1, 0, 0 } },
    { "Dracaene", "Campus Lead", L"5_characters/Dracaene.form", { 0, 0, 0 } },
};
static double danced_from;                            /* s in the song */
static double stood;                                  /* s since they began to stand, while the song is still */

static void take_mark(const char *name, float x, float z)
{
    if (fabsf(x) > FARTHEST_MARK || fabsf(z) > FARTHEST_MARK) return;
    for (int i = 0; i < DANCERS; i++) {
        if (strcmp(name, dancers[i].in_the_game)) continue;
        dancers[i].mark = (struct vector){ x, 0, z };
        dancers[i].has_mark = true;
    }
}

/* Lines "RIGHT FORWARDS NAME" say where each stands, in metres; "song FROM LENGTH" when the dance begins, in seconds. */
static bool read_marks(const wchar_t *path, char why[REASON_ROOM])
{
    char line[256];
    bool begins = false;
    FILE *in = _wfopen(path, L"r");
    while (in && fgets(line, sizeof line, in)) {
        float x, z;
        double from;
        int name = 0;
        line[strcspn(line, "\r\n")] = 0;
        if (sscanf(line, "song %lf", &from) == 1 && from >= 0 && from <= LATEST_BEGIN) {
            danced_from = from;
            begins = true;
        } else if (sscanf(line, "%f %f %n", &x, &z, &name) == 2 && name) take_mark(line + name, x, z);
    }
    if (in) fclose(in);

    char missing[REASON_ROOM] = "";
    for (int i = 0; i < DANCERS; i++) {
        if (dancers[i].has_mark) continue;
        strcat_s(missing, sizeof missing, ", where ");
        strcat_s(missing, sizeof missing, dancers[i].name);
        strcat_s(missing, sizeof missing, " stands");
    }
    if (!begins) strcat_s(missing, sizeof missing, ", when the dance begins");
    if (!missing[0]) return true;
    _snprintf_s(why, REASON_ROOM, _TRUNCATE, "it does not say%s.", missing + 1);
    return false;
}

static void read(const wchar_t *data, const wchar_t *name, bool (*reader)(const wchar_t *path, char why[REASON_ROOM]))
{
    wchar_t path[2 * MAX_PATH];
    char why[REASON_ROOM];
    if (private_files_find(data, name, path) && !reader(path, why)) private_files_cannot_use(name, why);
}

static void read_dancer(const wchar_t *data, struct dancer *d)
{
    wchar_t path[2 * MAX_PATH];
    char why[REASON_ROOM];
    if (!private_files_find(data, d->file, path)) return;
    d->is_there = character_open(path, &d->character, why);
    if (!d->is_there) { private_files_cannot_use(d->file, why); return; }
    if (!pose_create(&d->character, &d->now) || !pose_create(&d->character, &d->stands)) report_stop("There is no memory for %s.", d->name);
    while (d->hips + 1 < d->character.bone_count && strncmp(d->character.bones[d->hips].name, HIPS, sizeof HIPS - 1)) d->hips++;
}

void dance_start(const wchar_t *data)
{
    read(data, L"1_source/song.wav", song_open);
    read(data, L"5_characters/together.txt", read_marks);
    for (int i = 0; i < DANCERS; i++) read_dancer(data, &dancers[i]);
}

void dance_stop(void)
{
    song_close();
    for (int i = 0; i < DANCERS; i++) {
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
    for (int i = 0; i < DANCERS; i++) if (dancers[i].is_there) longest = max(longest, dancers[i].character.dances.head->length);
    return longest > 0 ? danced_from + longest : 0;
}

void dance_begin(void) { song_begin(); }

void dance_pause_or_go_on(void)
{
    if (song_state() == SONG_PLAYS) song_pause();
    else song_go_on();
}

void dance_pass(double seconds)
{
    if (song_state() == SONG_STILL) { stood += seconds; return; }
    song_pass(seconds);
    if (song_at() < max(song_length(), dance_ends() + COMES_TO_STAND)) return;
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
    if (after < COMES_TO_STAND) pose_take(her, &her->dances, song_at() - danced_from, &d->now);
    else pose_take(her, &her->stands, standing, &d->now);
    if (after > 0 && after < COMES_TO_STAND) {
        float share = (float)(after / COMES_TO_STAND);
        pose_take(her, &her->stands, standing, &d->stands);
        pose_mix(her, &d->now, &d->stands, share * share * (3 - 2 * share));
    }
    pose_place(her, d->mark, &d->now);
    return &d->now;
}

void dance_write_down(void)
{
    bool dances = song_state() != SONG_STILL && song_at() <= dance_ends();
    song_write_down();
    for (int i = 0; i < DANCERS; i++) {
        const struct dancer *d = &dancers[i];
        if (!d->is_there) { report_line("%s missing hips 0 0 0", d->name); continue; }
        const struct matrix *place = &dance_pose(i)->places[d->hips];
        report_line("%s %s hips %.4f %.4f %.4f", d->name, dances ? "dances" : "stands", place->row[0][3], place->row[1][3], place->row[2][3]);
    }
}
