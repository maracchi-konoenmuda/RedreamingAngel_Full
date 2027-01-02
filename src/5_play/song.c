/* song.c: reads the song, plays it, and keeps the moment of it. If there is no sound, a timer goes on from that moment.
 * In:     a .wav file, and the time that passes
 * Out:    sound, and the moment of the song
 * Test:   tests/5_play/test_dance.c */
#include "song.h"
#include "report.h"
#include "speaker.h"
#include <stdio.h>
#include <stdlib.h>

static uint8_t *file;            /* NULL without a song */
static struct sound sound;
static enum song_state state;
static bool heard;               /* the sound card is the clock, and not the timer */
static bool holds;               /* it plays, but waits at a moment that is still being chosen */
static double at;
static double by_timer;          /* s that the timer has been the clock */
static double speed = 1;
static struct stretch again;     /* what is repeated */

static const double SAME_MOMENT = 1e-6;  /* s; the timer is not exact to the last digit */
static const double ASKS_AGAIN = 1;    /* s; the sound card may be busy for a moment, or be plugged in later */

static bool give_up(char why[REASON_ROOM], const char *reason)
{
    strcpy_s(why, REASON_ROOM, reason);
    free(file);
    file = NULL;
    return false;
}

/* A .wav file is a list of pieces, each with four letters and its size before it. */
static bool find_sound(size_t size, char why[REASON_ROOM])
{
    static const char NOT_ONE[] = "it is not a WAV file with 16-bit sound.";
    if (size < 12 || memcmp(file, "RIFF", 4) || memcmp(file + 8, "WAVE", 4)) return give_up(why, NOT_ONE);
    sound = (struct sound){ 0 };
    for (size_t place = 12; !sound.samples && size - place >= 8;) {
        uint32_t piece;
        memcpy(&piece, file + place + 4, sizeof piece);
        const uint8_t *inside = file + place + 8;
        if (piece > size - place - 8) return give_up(why, "it is cut off.");
        if (!memcmp(file + place, "fmt ", 4) && piece >= sizeof(PCMWAVEFORMAT)) memcpy(&sound.format, inside, sizeof(PCMWAVEFORMAT));
        if (!memcmp(file + place, "data", 4)) { sound.samples = inside; sound.size = piece; }
        size_t step = 8 + (size_t)piece + (piece & 1);
        if (step > size - place) break;
        place += step;
    }
    const WAVEFORMATEX *f = &sound.format;
    if (!sound.samples || f->wFormatTag != WAVE_FORMAT_PCM || f->wBitsPerSample != 16 || !f->nChannels || f->nBlockAlign != 2 * f->nChannels || !f->nSamplesPerSec)
        return give_up(why, NOT_ONE);
    sound.size -= sound.size % f->nBlockAlign;
    return true;
}

bool song_open(const wchar_t *path, char why[REASON_ROOM])
{
    FILE *in = _wfopen(path, L"rb");
    if (!in) return give_up(why, "Windows cannot open it.");
    _fseeki64(in, 0, SEEK_END);
    long long size = _ftelli64(in);
    rewind(in);
    file = size >= 0 ? malloc((size_t)size + 1) : NULL;
    bool read = file && fread(file, 1, (size_t)size, in) == (size_t)size;
    fclose(in);
    return read ? find_sound((size_t)size, why) : give_up(why, "Windows cannot read it.");
}

void song_close(void)
{
    song_stop();
    free(file);
    file = NULL;
}

static void play(void)
{
    heard = file && speed == 1 && speaker_start(&sound, at, again);
    by_timer = 0;
    holds = false;
    state = SONG_PLAYS;
}

void song_begin(struct stretch repeated) { at = 0; again = repeated; play(); }
void song_stop(void) { speaker_stop(); heard = holds = false; state = SONG_STILL; }

void song_pause(void)
{
    if (state != SONG_PLAYS) return;
    if (heard) {
        speaker_pause();
        speaker_at(&at);    /* a sound card that is gone is seen to once she goes on */
    }
    state = SONG_PAUSED;
}

void song_go_on(void)
{
    if (state != SONG_PAUSED) return;
    if (holds) { state = SONG_PLAYS; return; }
    if (heard && speaker_go_on()) state = SONG_PLAYS;
    else play();
}

static void fall_silent(void)
{
    if (heard) speaker_stop();
    heard = false;
}

void song_go_to(double seconds, bool to_hold, struct stretch repeated)
{
    fall_silent();
    at = seconds;
    again = repeated;
    holds = to_hold;
    if (state == SONG_STILL) state = SONG_PAUSED;
    if (state == SONG_PLAYS && !holds) play();
}

void song_let_go(void)
{
    if (!holds) return;
    holds = false;
    if (state == SONG_PLAYS) play();
}

/* From the moment that is heard on: by the timer if nothing is heard, or else once more by the sound card. */
static void start_anew(void)
{
    if (heard) speaker_at(&at);
    fall_silent();
    if (state == SONG_PLAYS && !holds) play();
}

void song_repeat(struct stretch repeated)
{
    again = repeated;
    if (heard && !speaker_repeat(again)) start_anew();
}

void song_set_speed(double times)
{
    bool was_full = speed == 1;
    speed = times;
    if (was_full != (speed == 1)) start_anew();
}

void song_pass(double seconds)
{
    if (state != SONG_PLAYS || holds) return;
    speaker_pass(seconds);
    if (heard && speaker_at(&at)) return;
    at = stretch_repeating(again, at + seconds * speed, SAME_MOMENT);
    by_timer += seconds;
    if (heard || (file && speed == 1 && by_timer >= ASKS_AGAIN)) play();    /* the sound card is gone, as when headphones are pulled out: on by another, or by the timer */
}

double song_at(void) { return at; }
enum song_state song_state(void) { return state; }
const struct sound *song_sound(void) { return file ? &sound : NULL; }
double song_length(void) { return file ? (double)(sound.size / sound.format.nBlockAlign) / sound.format.nSamplesPerSec : 0; }

void song_write_down(void)
{
    static const char *const STATES[] = { "still", "plays", "paused" };
    double now = at;
    if (heard) speaker_at(&now);
    report_line("song %s %.4f heard %.4f by %s", STATES[state], at, now, heard ? "card" : "timer");
}
