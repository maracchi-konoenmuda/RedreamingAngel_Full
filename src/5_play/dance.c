/* dance.c: has Eldreda stand and dance, by the moment of the song.
 * In:     her file, the marks and the song, from the data folder; when to begin, to stop and to go on
 * Out:    her pose
 * Test:   tests/5_play/test_dance.c */
#include "dance.h"
#include "private_files.h"
#include "report.h"
#include "song.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>

static const char IN_THE_GAME[] = "Sunbringer";       /* what the game's files call Eldreda */
static const char HIPS[] = "Bip001";                  /* the bone that carries all others */
static const double COMES_TO_STAND = 0.35;            /* s from the dance's end until she stands; as long as in the earlier viewer */
static const float FARTHEST_MARK = 100;               /* m; far beyond the floor, so the file is wrong */
static const double LATEST_BEGIN = 600;               /* s; no song lasts so long, so the file is wrong */

static struct character eldreda;
static bool is_there;
static struct vector mark;
static double danced_from;                            /* s in the song */
static double stood;                                  /* s since she began to stand, while the song is still */
static struct pose now, stands;
static uint32_t hips;

/* Lines "RIGHT FORWARDS NAME" say where each stands, in metres; "song FROM LENGTH" when the dance begins, in seconds. */
static bool read_marks(const wchar_t *path, char why[REASON_ROOM])
{
    char line[256];
    bool stands_somewhere = false, begins = false;
    FILE *in = _wfopen(path, L"r");
    while (in && fgets(line, sizeof line, in)) {
        float x, z;
        double from;
        int name = 0;
        line[strcspn(line, "\r\n")] = 0;
        if (sscanf(line, "song %lf", &from) == 1 && from >= 0 && from <= LATEST_BEGIN) {
            danced_from = from;
            begins = true;
        } else if (sscanf(line, "%f %f %n", &x, &z, &name) == 2 && name && !strcmp(line + name, IN_THE_GAME)
                   && fabsf(x) <= FARTHEST_MARK && fabsf(z) <= FARTHEST_MARK) {
            mark = (struct vector){ x, 0, z };
            stands_somewhere = true;
        }
    }
    if (in) fclose(in);
    if (stands_somewhere && begins) return true;
    strcpy_s(why, REASON_ROOM, "it does not say where Eldreda stands and when the dance begins.");
    return false;
}

static bool read_eldreda(const wchar_t *path, char why[REASON_ROOM]) { return character_open(path, &eldreda, why); }

static bool read(const wchar_t *data, const wchar_t *name, bool (*reader)(const wchar_t *path, char why[REASON_ROOM]))
{
    wchar_t path[2 * MAX_PATH];
    char why[REASON_ROOM];
    if (!private_files_find(data, name, path)) return false;
    if (reader(path, why)) return true;
    private_files_cannot_use(name, why);
    return false;
}

void dance_start(const wchar_t *data)
{
    read(data, L"1_source/song.wav", song_open);
    read(data, L"5_characters/together.txt", read_marks);
    is_there = read(data, L"5_characters/Eldreda.character", read_eldreda);
    if (!is_there) return;
    if (!pose_create(&eldreda, &now) || !pose_create(&eldreda, &stands)) report_stop("There is no memory for Eldreda.");
    for (uint32_t i = 0; i < eldreda.bone_count; i++) if (!strcmp(eldreda.bones[i].name, HIPS)) hips = i;
}

void dance_stop(void)
{
    song_close();
    if (!is_there) return;
    pose_free(&now);
    pose_free(&stands);
    character_close(&eldreda);
    is_there = false;
}

static double dance_ends(void) { return is_there ? danced_from + eldreda.dances.head->length : 0; }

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

const struct character *dance_character(void) { return is_there ? &eldreda : NULL; }

/* Before her first frame she waits in it. After her last she comes to stand on her mark, softly at both ends. */
const struct pose *dance_pose(void)
{
    double after = song_state() == SONG_STILL ? COMES_TO_STAND : song_at() - dance_ends();
    double standing = song_state() == SONG_STILL ? stood : after;
    if (after < COMES_TO_STAND) pose_take(&eldreda, &eldreda.dances, song_at() - danced_from, &now);
    else pose_take(&eldreda, &eldreda.stands, standing, &now);
    if (after > 0 && after < COMES_TO_STAND) {
        float share = (float)(after / COMES_TO_STAND);
        pose_take(&eldreda, &eldreda.stands, standing, &stands);
        pose_mix(&eldreda, &now, &stands, share * share * (3 - 2 * share));
    }
    pose_place(&eldreda, mark, &now);
    return &now;
}

void dance_write_down(void)
{
    song_write_down();
    if (!is_there) { report_line("Eldreda missing hips 0 0 0"); return; }
    const struct matrix *place = &dance_pose()->places[hips];
    bool dances = song_state() != SONG_STILL && song_at() <= dance_ends();
    report_line("Eldreda %s hips %.4f %.4f %.4f", dances ? "dances" : "stands", place->row[0][3], place->row[1][3], place->row[2][3]);
}
