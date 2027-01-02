/* test_film.c: has a hidden run save sections as videos, and reads these: which pictures are in them, when each is shown, and how the song lies beside them.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was. Where no card traces rays, a line says that the ray-traced stage was left out */
#include "hidden_viewer.h"
#include "made_up_hall.h"

/* The window is 640 by 400, so that the made-up rehearsal video lies in it at its own size, 320 by 180, in the left half and in the middle of the height. Every frame of it says its number. */
enum { WIDE = 640, HIGH = 400, VIDEO_TOP = 110, VIDEO_WIDE = 320, VIDEO_HIGH = 180, MOST_PICTURES = 200 };
#define SMALL "0 size 640 400\n"

enum { FILM_SOUND_RATE = 48000, MOST_SAMPLES = 4 * FILM_SOUND_RATE, SONG_SAMPLES = (int)(4.8 * FILM_SOUND_RATE) };
static int16_t song[SONG_SAMPLES];

/* ---- What is made up ---- */

/* A noise in which no moment is like another, without what is so high that a film's sound leaves it out. */
static void write_a_noise(const wchar_t *folder)
{
    static uint8_t file[44 + sizeof song];
    uint32_t chance = 1;
    double low = 0;
    for (int i = 0; i < SONG_SAMPLES; i++) {
        chance = chance * 1664525 + 1013904223;
        low += ((double)(int32_t)chance / 2147483648.0 - low) * 0.2;
        song[i] = (int16_t)(20000 * low);
    }
    const uint32_t size = sizeof song, numbers[] = { 36 + size, 16, 1 | 1 << 16, FILM_SOUND_RATE, FILM_SOUND_RATE * 2, 2 | 16 << 16, size };
    memcpy(file, "RIFF", 4); memcpy(file + 4, &numbers[0], 4); memcpy(file + 8, "WAVEfmt ", 8);
    memcpy(file + 16, &numbers[1], 20); memcpy(file + 36, "data", 4); memcpy(file + 40, &numbers[6], 4);
    memcpy(file + 44, song, size);
    write_file(folder, L"1_source\\song.wav", file, sizeof file);
}

static const wchar_t *with_song_and_video(const char *name)
{
    const wchar_t *data = made_up_data(name);
    wchar_t path[MAX_PATH];
    write_a_noise(data);
    swprintf_s(path, MAX_PATH, L"%s\\%s", data, REHEARSAL);
    write_a_video(path, &(struct made_up_video){ .width = VIDEO_WIDE, .height = VIDEO_HIGH, .frames = 290, .rate = 60 });
    return data;
}

/* ---- Reading a film ---- */

static struct film {
    int there, pictures, samples, has_sound;
    double at[MOST_PICTURES], sound_from;    /* s, as the file says it */
    int number[MOST_PICTURES];               /* of the rehearsal video's frame in it; -1 if it cannot be read */
    BYTE first[WIDE * HIGH * 3 / 2], last[WIDE * HIGH * 3 / 2];
    int16_t sound[MOST_SAMPLES];
} film;

static int number_in(const BYTE *bright)
{
    int number = 0, white = 0;
    for (int square = 0; square < SQUARES; square++) {
        const int x = (2 * (square % SQUARES_BESIDE) + 1) * VIDEO_WIDE / (2 * SQUARES_BESIDE), y = VIDEO_TOP + (2 * (square / SQUARES_BESIDE) + 1) * VIDEO_HIGH / 8, at = bright[y * WIDE + x];
        if (at > 50 && at < 200) return -1;
        white += at >= 200;
        if (square < NUMBER_BITS) number |= (at >= 200) << square;
    }
    return white % 2 ? -1 : number;
}

static void take_picture(const BYTE *bytes, DWORD size, double at)
{
    if (film.pictures == MOST_PICTURES || size < sizeof film.first) { film.pictures = -1; return; }
    if (!film.pictures) memcpy(film.first, bytes, sizeof film.first);
    memcpy(film.last, bytes, sizeof film.last);
    film.at[film.pictures] = at;
    film.number[film.pictures++] = number_in(bytes);
}

static void take_sound(const BYTE *bytes, DWORD size, double at)
{
    if (!film.samples) film.sound_from = at;
    const int count = min((int)(size / 2), MOST_SAMPLES - film.samples);
    memcpy(film.sound + film.samples, bytes, (size_t)count * 2);
    film.samples += count;
}

static void read_stream(IMFSourceReader *reader, DWORD stream, const GUID *major, const GUID *kind, void (*take)(const BYTE *bytes, DWORD size, double at))
{
    IMFMediaType *type = media_type(major, kind);
    const HRESULT is_there = IMFSourceReader_SetCurrentMediaType(reader, stream, NULL, type);
    IMFMediaType_Release(type);
    if (FAILED(is_there)) return;
    if (stream == (DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM) film.has_sound = 1;
    IMFSourceReader_SetStreamSelection(reader, (DWORD)MF_SOURCE_READER_ALL_STREAMS, FALSE);
    IMFSourceReader_SetStreamSelection(reader, stream, TRUE);
    for (DWORD flags = 0; !(flags & MF_SOURCE_READERF_ENDOFSTREAM) && film.pictures >= 0;) {
        IMFSample *sample = NULL;
        LONGLONG at;
        video_must(IMFSourceReader_ReadSample(reader, stream, 0, NULL, &flags, &at, &sample), "be read");
        if (!sample) continue;
        IMFMediaBuffer *buffer;
        BYTE *bytes;
        DWORD size;
        video_must(IMFSample_ConvertToContiguousBuffer(sample, &buffer), "be read");
        video_must(IMFMediaBuffer_Lock(buffer, &bytes, NULL, &size), "be read");
        take(bytes, size, (double)at / 1e7);
        IMFMediaBuffer_Unlock(buffer);
        IMFMediaBuffer_Release(buffer);
        IMFSample_Release(sample);
    }
}

static int film_there(const char *name)
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%hs", place, name);
    return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

static void read_film(const char *name)
{
    wchar_t path[MAX_PATH];
    IMFSourceReader *reader = NULL;
    memset(&film, 0, sizeof film);
    swprintf_s(path, MAX_PATH, L"%s\\%hs", place, name);
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    MFStartup(MF_VERSION, MFSTARTUP_LITE);
    film.there = SUCCEEDED(MFCreateSourceReaderFromURL(path, NULL, &reader));
    check(film.there, "the film is there, and Windows can read it");
    if (!film.there) { printf("not read: %s\n%s\n", name, shown); return; }
    read_stream(reader, (DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, &MFMediaType_Video, &MFVideoFormat_NV12, take_picture);
    PROPVARIANT start = { .vt = VT_I8 };
    IMFSourceReader_SetStreamSelection(reader, (DWORD)MF_SOURCE_READER_ALL_STREAMS, TRUE);
    IMFSourceReader_SetCurrentPosition(reader, &GUID_NULL, &start);
    read_stream(reader, (DWORD)MF_SOURCE_READER_FIRST_AUDIO_STREAM, &MFMediaType_Audio, &MFAudioFormat_PCM, take_sound);
    IMFSourceReader_Release(reader);
}

/* So much later than it should the song is heard at a moment of a film that begins at `from` in the song: s. */
static double late_at(double moment, double from)
{
    enum { WINDOW = FILM_SOUND_RATE / 5, FURTHEST = FILM_SOUND_RATE / 20 };
    const int in_film = (int)lround((moment - film.sound_from) * FILM_SOUND_RATE), in_song = (int)lround((from + moment) * FILM_SOUND_RATE);
    double most = -1;
    int best = 0;
    if (in_film < 0 || in_film + WINDOW > film.samples) return 1;
    for (int late = -FURTHEST; late <= FURTHEST; late++) {
        double both = 0, own = 1;
        for (int i = 0; i < WINDOW; i++) {
            const int k = in_song + i - late;
            const double a = film.sound[in_film + i], b = k >= 0 && k < SONG_SAMPLES ? song[k] : 0;
            both += a * b;
            own += b * b;
        }
        if (both / sqrt(own) > most) { most = both / sqrt(own); best = late; }
    }
    return most > 0 ? (double)best / FILM_SOUND_RATE : 1;
}

static void clear(const char *run)    /* what an earlier run of this test saved */
{
    wchar_t all[MAX_PATH], path[MAX_PATH];
    WIN32_FIND_DATAW found;
    swprintf_s(all, MAX_PATH, L"build\\tests\\%hs\\*.mp4", run);
    HANDLE search = FindFirstFileW(all, &found);
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        swprintf_s(path, MAX_PATH, L"build\\tests\\%hs\\%s", run, found.cFileName);
        DeleteFileW(path);
    } while (FindNextFileW(search, &found));
    FindClose(search);
}

/* ---- What is looked at ---- */

static void every_picture(int count, int first_number)
{
    int wrong = 0, late = 0;
    for (int i = 0; i < film.pictures; i++) {
        if (film.number[i] != first_number + i && !wrong++) printf("picture %d shows frame %d, and not %d\n", i, film.number[i], first_number + i);
        if (fabs(film.at[i] - i / 60.0) > 0.0001 && !late++) printf("picture %d is shown at %.6f s\n", i, film.at[i]);
    }
    if (film.pictures != count) printf("%d pictures, and not %d\n", film.pictures, count);
    check(film.pictures == count, "the film has 60 pictures for each second of the section");
    check(!wrong, "each shows the next moment of the dance: none is left out, and none comes twice");
    check(!late, "and is shown a sixtieth of a second after the one before, the first at once");
}

static void in_time(double seconds, double from)
{
    const double beginning = late_at(0.1, from), end = late_at(seconds - 0.4, from);
    printf("the song comes %.2f ms late at the beginning and %.2f ms at the end\n", beginning * 1000, end * 1000);
    check(film.has_sound && fabs(beginning) < 0.001, "at its beginning the song is in time with the pictures");
    check(fabs(end) < 0.001, "and at its end");
}

/* The patches of the rehearsal video have known colors; so have they in the film, if nothing on the way changes them. */
static void colors(void)
{
    for (int i = 0; i < PATCH_COUNT; i++) {
        const int x = (2 * i + 1) * VIDEO_WIDE / (2 * PATCH_COUNT), y = VIDEO_TOP + VIDEO_HIGH * 3 / 4;
        const BYTE bright = film.first[y * WIDE + x], *color = film.first + WIDE * HIGH + y / 2 * WIDE + x / 2 * 2;
        if (abs(bright - PATCHES[i].y) > 3 || abs(color[0] - PATCHES[i].cb) > 3 || abs(color[1] - PATCHES[i].cr) > 3) {
            printf("patch %d: %d %d %d\n", i, bright, color[0], color[1]);
            check(0, "the colors are those that were seen");
        }
    }
}

/* From 2.5 s to 4.5 s of the song. The film is the script's last line, and is made to its end all the same. */
static void a_section(void)
{
    const wchar_t *data = with_song_and_video("film");
    clear("film");
    with_video = 1;
    show("film", data, SMALL "0 film Two\n");
    check(strstr(shown, "film from 2.5000 to 4.5000, 120 pictures of 640 by 400, with the song\n") != NULL, "it is written down what is filmed");
    check(strstr(shown, "film saved: Made up 0-02.50 Two.mp4\n") != NULL, "and that it is there, named after the dance, the time and the section");
    read_film("Made up 0-02.50 Two.mp4");
    every_picture(120, 150);
    in_time(2, 2.5);
    colors();

    /* Between two moments, while the dance plays elsewhere; and what comes after goes on. */
    show("film", data, SMALL "0 key F6\n0.5 film 1.25 2.75\n1 write\n2.5 write\n");
    read_film("Made up 0-01.25 One.mp4");
    every_picture(90, 75);
    in_time(1.5, 1.25);
    check(nth_shown("\nsong plays 1.7500", 0) && nth_shown("\nsong plays 3.2500", 0), "the script goes on meanwhile, and the dance after it");
    show("film", data, SMALL "0 film 1.25 1.5\n");
    check(film_there("Made up 0-01.25 One.mp4") && film_there("Made up 0-01.25 One (2).mp4"), "a film that is there is not written over");
    with_video = 0;
}

static void refused(const wchar_t *data, const char *script, const char *says, const char *what)
{
    clear("film-refused");
    const int code = run_viewer("film-refused", data, script);
    const int right = code != 0 && strstr(shown, "stopped: ") && strstr(shown, says) && !film_there("Made up 0-02.50 Two.mp4");
    check(right, what);
    if (!right) printf("it ended with %d and wrote:\n%s\n", code, shown);
}

static void what_cannot_be(void)
{
    const wchar_t *data = made_up_data("film-refused");
    write_a_noise(data);
    refused(data, SMALL "0 film Three\n", "name of a section", "a section that is not there is told");
    refused(data, SMALL "0 film 2 1\n", "begin before it ends", "and an end before the beginning");
    refused(data, "0 size 641 400\n0 film Two\n", "even numbers", "an odd size");
    refused(data, SMALL "0 rate 30\n0 film Two\n", "60 pictures a second", "another rate");
    refused(data, SMALL "0 film Two\n1 key Space\n", "after 61 pictures", "and a dance that is stopped meanwhile: then no half film is left");
    refused(data, SMALL "0 card 1.05\n0 film Two\n", "cannot go on", "a sound card that runs too fast");
    refused(data, SMALL "0 film Two\n1 kye Space\n", "there is no word \"kye\"", "a wrong line further down in the script: no half film is left of that either");
    /* This data folder has no files of the stage, so on every computer F8 finds a reason why it cannot be shown. */
    refused(data, SMALL "0 key F8\n0 film Two\n", "the ray-traced stage cannot be shown", "a stage that cannot be shown is not filmed as the plain floor");
    refused(data, SMALL "0 film Two\n1 key F8\n", "the ray-traced stage cannot be shown", "nor when it is asked for in the middle of the film");
}

static void without_song(void)
{
    const wchar_t *data = made_up_data("film-silent");
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\1_source\\song.wav", data);
    DeleteFileW(path);
    clear("film-silent");
    show("film-silent", data, SMALL "0 film Two\n");
    read_film("Made up 0-02.50 Two.mp4");
    check(strstr(shown, ", without a song\n") && film.pictures == 120 && !film.has_sound, "without the song there is a silent film");
}

/* How far the brightness of the first picture is off from that of a saved one: levels, in the mean. */
static double off(const BYTE *bright, const struct picture *p)
{
    double sum = 0;
    for (int y = 0; y < HIGH; y++) for (int x = 0; x < WIDE; x++) {
        const unsigned char *c = pixel(p, x, y);
        sum += fabs(16 + (0.2126 * c[2] + 0.7152 * c[1] + 0.0722 * c[0]) * 219 / 255 - bright[y * WIDE + x]);
    }
    return sum / (WIDE * HIGH);
}

static void on_both_stages(void)
{
    const wchar_t *data = made_up_data("film-hall");
    for (int who = 0; who < THREE; who++) write_character(data, who, 1, NO_FAULT);
    write_a_noise(data);
    write_hall(data);
    clear("film-hall");
    show("film-hall-able", data, "0 key F8\n0 write\n");
    const int able = !strstr(shown, "no ray-traced stage");
    show("film-hall", data, !able ? SMALL "0 key H\n0 film Two\n0 picture floor\n" : SMALL "0 key H\n0 film Two\n0 picture floor\n2.5 key F8\n2.5 film 2.5 3.5\n2.5 picture hall\n3 write\n4 write\n");
    read_film("Made up 0-02.50 Two.mp4");
    struct picture floor = open_picture("floor");
    printf("the plain floor is off by %.2f levels in the film\n", off(film.first, &floor));
    check(film.pictures == 120 && off(film.first, &floor) < 1.5, "the film shows the plain floor as it is seen");
    if (!able) { printf("left out: no ray-traced stage on this computer\n"); return; }
    read_film("Made up 0-02.50 Two (2).mp4");
    struct picture hall = open_picture("hall");
    printf("the ray-traced stage by %.2f, and by %.2f from the floor\n", off(film.first, &hall), off(film.first, &floor));
    check(film.pictures == 60 && off(film.first, &hall) < 2 && off(film.first, &floor) > 5, "and after F8 the ray-traced stage");
    in_time(1, 2.5);
    check(nth_shown("\nview ray-traced stage, 16 samples\n", 0) && nth_shown("\nview ray-traced stage, 4 samples\n", 0), "with more samples for each picture than in the window, and only there");
    refused(data, SMALL "0 key F8\n0 film Two\n1 memory 0\n", "the ray-traced stage cannot be shown", "and if the card runs out of memory on the way there is no film, and not one that goes on with the plain floor");
}

/* A film is made with our own cleaning, whatever F9 has chosen for the window, even where the dance already stands at its beginning. F9 has to wait until it is made. */
static void same_after_f9(void)
{
    static BYTE first[sizeof film.first], last[sizeof film.last];
    const wchar_t *data = made_up_data("film-f9");
    write_a_noise(data);
    write_hall(data);
    clear("film-f9");
    show("film-f9", data, SMALL "0 key H\n0 key F8\n2.5 key Space\n2.55 film 2.5 3\n");
    if (strstr(shown, "no ray-traced stage")) return;
    read_film("Made up 0-02.50 Two.mp4");
    memcpy(first, film.first, sizeof first);
    memcpy(last, film.last, sizeof last);
    const int pictures = film.pictures;
    show("film-f9", data, SMALL "0 keys\n0 key H\n0 key F8\n0 key F9\n0.4 write\n0.5 key H\n0.5 key H\n2.5 key Space\n2.55 film 2.5 3\n2.7 key F9\n2.9 write\n3.3 write\n");
    if (!strstr(shown, "key F9: ")) { printf("left out: this viewer was built without NVIDIA's DLSS, so that F9 does nothing\n"); return; }
    read_film("Made up 0-02.50 Two (2).mp4");
    check(pictures == 30 && film.pictures == 30 && !memcmp(first, film.first, sizeof first) && !memcmp(last, film.last, sizeof last), "a film after F9 is the same as one without it");
    const char *before = nth_shown(" samples, NVIDIA DLSS Ray Reconstruction, Performance\n", 0), *then = nth_shown(" samples, NVIDIA DLSS Ray Reconstruction, Performance\n", 1);
    const char *meanwhile = strstr(shown, "\nview ray-traced stage, 16 samples\n");
    check(before && meanwhile > before, "and it is made without DLSS");
    check(then > meanwhile, "after it DLSS goes on as before");
}

int main(void)
{
    a_section();
    what_cannot_be();
    without_song();
    on_both_stages();
    same_after_f9();
    return finish();
}
