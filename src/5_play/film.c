/* film.c: saves a section of the dance with its song as a video, picture after picture, however long each takes.
 * In:     the dance's text, which section or from when to when, and what is seen
 * Out:    an .mp4 where a hidden run's screenshots go, and lines in shown.txt
 * Test:   tests/5_play/test_film.c */
#include "film.h"
#include "dance.h"
#include "film_file.h"
#include "hall.h"
#include "report.h"
#include "screenshot.h"
#include "script.h"
#include "song.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

static const double SAME_MOMENT = 1e-4;    /* s; far less than a picture, and more than the rounding of the sound card's samples */

static const struct dance_text *text;
static const wchar_t *folder;
static struct { double from, to; int pictures, made, width, height; wchar_t name[MAX_PATH]; } film;    /* pictures: 0 while there is none */

void film_start(const struct dance_text *of, const wchar_t *into)
{
    text = of; folder = into;
    report_at_stop(film_file_drop);        /* whatever the program stops for, half a film is none */
}
bool film_runs(void) { return film.pictures > 0; }

/* The plain floor in place of a stage that was asked for is not what was to be filmed. */
static void stop_without_stage(void)
{
    if (hall_why_not()) report_stop("The film: the ray-traced stage cannot be shown: %s", hall_why_not());
}

static void find_stretch(const char *what)
{
    char after;
    for (int i = 0; i < text->section_count; i++) {
        const struct section *s = &text->sections[i];
        if (strcmp(s->name, what)) continue;
        film.from = dance_text_bar(text, s->first);
        film.to = dance_text_bar(text, s->last + 1);
        return;
    }
    if (sscanf(what, "%lf %lf %c", &film.from, &film.to, &after) != 2) report_stop("\"film %s\": it needs the name of a section, or from when to when in the song, in seconds, such as \"45 55\".", what);
    if (!(film.from >= 0 && film.to > film.from && film.to <= dance_length())) report_stop("\"film %s\": it has to begin before it ends, and to lie between 0 and %.2f s.", what, dance_length());
}

void film_begin(const char *what, int width, int height)
{
    wchar_t path[MAX_PATH];
    char why[REASON_ROOM];
    if (film_runs()) report_stop("\"film %s\": another film is still being made.", what);
    if (script_rate() != FILM_RATE || script_in_real_time()) report_stop("\"film %s\": a film has %d pictures a second, however long each takes: it goes neither with another rate nor with \"card real\".", what, FILM_RATE);
    if (width < 2 || height < 2 || width % 2 || height % 2) report_stop("\"film %s\": its width and height have to be even numbers of pixels, and not %d by %d.", what, width, height);
    stop_without_stage();
    find_stretch(what);
    film.width = width; film.height = height; film.made = 0;
    film.pictures = max(1, (int)lround((film.to - film.from) * FILM_RATE));
    const DWORD wrong = screenshot_take_a_name(folder, text, film.from, L"mp4", film.name, path);
    if (wrong) report_stop("\"film %s\": there can be no file in %ls (Windows' error %lu).", what, folder, wrong);
    const struct sound *song = song_sound();
    if (!film_file_begin(path, &(struct film_file_about){ width, height, song, film.from }, why)) report_stop("\"film %s\": %s", what, why);
    report_line("film from %.4f to %.4f, %d pictures of %d by %d, %s", film.from, film.to, film.pictures, width, height, song ? "with the song" : "without a song");

    song_pause();
    dance_go_to(film.from, false);
    hall_for_film(true);
}

void film_roll(void) { dance_pause_or_go_on(); }

void film_take(const unsigned char *pixels, int width, int height, UINT row_bytes)
{
    char why[REASON_ROOM];
    stop_without_stage();
    const double due = film.from + (double)film.made / FILM_RATE;
    /* Song and pictures go into the file each by their own count: only so do they belong together. */
    if (fabs(song_at() - due) > SAME_MOMENT || width != film.width || height != film.height)
        report_stop("The film cannot go on after %d pictures: at %.4f s of the song and %d by %d pixels it came to %.4f s and %d by %d. Nothing may stop, slow or repeat the dance meanwhile, or change the window's size.",
                    film.made, due, film.width, film.height, song_at(), width, height);
    if (!film_file_picture(pixels, row_bytes, why)) report_stop("The film: %s", why);
    if (++film.made < film.pictures) return;
    if (!film_file_end(why)) report_stop("The film: %s", why);
    hall_for_film(false);
    film.pictures = 0;
    report_line("film saved: %ls", film.name);
}
