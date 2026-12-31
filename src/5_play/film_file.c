/* film_file.c: writes pictures and the song that belongs to them into an .mp4, by Windows' own encoders.
 * In:     the size of the pictures, the song and from which moment on it goes with them, and then picture after picture
 * Out:    the file: H.264 and AAC, 60 pictures a second; or in plain words why there is none
 * Test:   tests/5_play/test_film.c
 *
 * When a picture is shown, and which samples of the song go with it, is worked out from its number and never added up: so picture and sound cannot drift apart. */
#define COBJMACROS
#include "film_file.h"
#include <codecapi.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <math.h>
#include <string.h>

static const LONGLONG SECOND = 10000000;          /* in the 100 ns that Media Foundation counts */
static const double BITS_A_PIXEL = 0.13;          /* of each picture: 16 million a second at 1920 by 1080, where the grain of the haze and quick hair still look clean */
enum { SOUND_BYTES = 24000 };                     /* a second: the most that Windows' AAC takes for two channels */
enum { PICTURES_BOTH_WAYS = 0 };                  /* that build on a later one: with them Windows writes every picture a sixtieth of a second late, but not the sound */
enum { KEY_EVERY = 10 * FILM_RATE };              /* pictures. At each the still parts of the ray-traced stage are written anew, and flicker by a level: not every second, then */
enum { MOST_CORES = 4 };                          /* for turning the colors: more are no quicker at 1920 by 1080 */

static struct film_file_about film;
static wchar_t file[MAX_PATH];                    /* empty while none is being written */
static IMFSinkWriter *writer;
static DWORD pictures, sounds;                    /* the two streams */
static long long made;                            /* pictures so far */
static bool started;

static LONGLONG moment_of(long long picture) { return picture * SECOND / FILM_RATE; }
static long long sample_of(long long picture) { return picture * film.song->format.nSamplesPerSec / FILM_RATE; }

static void leave(void)
{
    if (writer) IMFSinkWriter_Release(writer);
    writer = NULL;
    if (started) MFShutdown();
    started = false;
}

void film_file_drop(void)
{
    leave();
    if (file[0]) DeleteFileW(file);               /* half a film is none */
    file[0] = 0;
}

static bool give_up(const char *what, HRESULT how, char why[REASON_ROOM])
{
    film_file_drop();
    return refuse(why, "Windows cannot %s (%08lX).", what, (unsigned long)how);
}

static HRESULT make_type(const GUID *major, const GUID *kind, IMFMediaType **type)
{
    HRESULT how = MFCreateMediaType(type);
    if (SUCCEEDED(how)) how = IMFMediaType_SetGUID(*type, &MF_MT_MAJOR_TYPE, major);
    if (SUCCEEDED(how)) how = IMFMediaType_SetGUID(*type, &MF_MT_SUBTYPE, kind);
    return how;
}

struct number { const GUID *what; UINT32 is; };
static HRESULT set_numbers(IMFMediaType *type, const struct number *numbers, int count)
{
    HRESULT how = S_OK;
    for (int i = 0; SUCCEEDED(how) && i < count; i++) how = IMFMediaType_SetUINT32(type, numbers[i].what, numbers[i].is);
    return how;
}

static HRESULT picture_type(const GUID *kind, IMFMediaType **type)
{
    const struct number numbers[] = {
        { &MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive }, { &MF_MT_YUV_MATRIX, MFVideoTransferMatrix_BT709 }, { &MF_MT_VIDEO_PRIMARIES, MFVideoPrimaries_BT709 },
        { &MF_MT_TRANSFER_FUNCTION, MFVideoTransFunc_709 }, { &MF_MT_VIDEO_NOMINAL_RANGE, MFNominalRange_16_235 },
    };
    HRESULT how = make_type(&MFMediaType_Video, kind, type);
    if (SUCCEEDED(how)) how = IMFMediaType_SetUINT64(*type, &MF_MT_FRAME_SIZE, (UINT64)film.width << 32 | (UINT)film.height);
    if (SUCCEEDED(how)) how = IMFMediaType_SetUINT64(*type, &MF_MT_FRAME_RATE, (UINT64)FILM_RATE << 32 | 1);
    if (SUCCEEDED(how)) how = IMFMediaType_SetUINT64(*type, &MF_MT_PIXEL_ASPECT_RATIO, (UINT64)1 << 32 | 1);
    return SUCCEEDED(how) ? set_numbers(*type, numbers, _countof(numbers)) : how;
}

static HRESULT add_pictures(void)
{
    const struct number numbers[] = {
        { &MF_MT_AVG_BITRATE, (UINT32)(BITS_A_PIXEL * film.width * film.height * FILM_RATE) },
        { &MF_MT_MPEG2_PROFILE, eAVEncH264VProfile_High }, { &MF_MT_MAX_KEYFRAME_SPACING, KEY_EVERY },
    };
    IMFMediaType *coded = NULL, *given = NULL;
    IMFAttributes *by = NULL;
    HRESULT how = picture_type(&MFVideoFormat_H264, &coded);
    if (SUCCEEDED(how)) how = set_numbers(coded, numbers, _countof(numbers));
    if (SUCCEEDED(how)) how = IMFSinkWriter_AddStream(writer, coded, &pictures);
    if (SUCCEEDED(how)) how = picture_type(&MFVideoFormat_NV12, &given);
    if (SUCCEEDED(how)) how = MFCreateAttributes(&by, 2);
    if (SUCCEEDED(how)) how = IMFAttributes_SetUINT32(by, &CODECAPI_AVEncMPVDefaultBPictureCount, PICTURES_BOTH_WAYS);
    if (SUCCEEDED(how)) how = IMFAttributes_SetUINT32(by, &CODECAPI_AVEncMPVGOPSize, KEY_EVERY);
    if (SUCCEEDED(how)) how = IMFSinkWriter_SetInputMediaType(writer, pictures, given, by);
    if (by) IMFAttributes_Release(by);
    if (coded) IMFMediaType_Release(coded);
    if (given) IMFMediaType_Release(given);
    return how;
}

static HRESULT add_sound(void)
{
    const WAVEFORMATEX *f = &film.song->format;
    const struct number coded_as[] = {
        { &MF_MT_AUDIO_BITS_PER_SAMPLE, 16 }, { &MF_MT_AUDIO_SAMPLES_PER_SECOND, f->nSamplesPerSec }, { &MF_MT_AUDIO_NUM_CHANNELS, f->nChannels },
        { &MF_MT_AUDIO_AVG_BYTES_PER_SECOND, SOUND_BYTES },
    }, given_as[] = {
        { &MF_MT_AUDIO_BITS_PER_SAMPLE, 16 }, { &MF_MT_AUDIO_SAMPLES_PER_SECOND, f->nSamplesPerSec }, { &MF_MT_AUDIO_NUM_CHANNELS, f->nChannels },
        { &MF_MT_AUDIO_BLOCK_ALIGNMENT, f->nBlockAlign }, { &MF_MT_AUDIO_AVG_BYTES_PER_SECOND, f->nSamplesPerSec * f->nBlockAlign },
    };
    IMFMediaType *coded = NULL, *given = NULL;
    HRESULT how = make_type(&MFMediaType_Audio, &MFAudioFormat_AAC, &coded);
    if (SUCCEEDED(how)) how = set_numbers(coded, coded_as, _countof(coded_as));
    if (SUCCEEDED(how)) how = IMFSinkWriter_AddStream(writer, coded, &sounds);
    if (SUCCEEDED(how)) how = make_type(&MFMediaType_Audio, &MFAudioFormat_PCM, &given);
    if (SUCCEEDED(how)) how = set_numbers(given, given_as, _countof(given_as));
    if (SUCCEEDED(how)) how = IMFSinkWriter_SetInputMediaType(writer, sounds, given, NULL);
    if (coded) IMFMediaType_Release(coded);
    if (given) IMFMediaType_Release(given);
    return how;
}

bool film_file_begin(const wchar_t *path, const struct film_file_about *about, char why[REASON_ROOM])
{
    IMFAttributes *as = NULL;
    film = *about;
    made = 0;
    wcscpy_s(file, _countof(file), path);
    CoInitializeEx(NULL, COINIT_MULTITHREADED);   /* like the song's: until the program ends */
    HRESULT how = MFStartup(MF_VERSION, MFSTARTUP_LITE);
    started = SUCCEEDED(how);
    if (SUCCEEDED(how)) how = MFCreateAttributes(&as, 1);
    if (SUCCEEDED(how)) how = IMFAttributes_SetGUID(as, &MF_TRANSCODE_CONTAINERTYPE, &MFTranscodeContainerType_MPEG4);
    if (SUCCEEDED(how)) how = MFCreateSinkWriterFromURL(path, NULL, as, &writer);
    if (as) IMFAttributes_Release(as);
    if (FAILED(how)) return give_up("make the film's file", how, why);
    how = add_pictures();
    if (FAILED(how)) return give_up("make a film of this size", how, why);
    if (film.song) how = add_sound();
    if (FAILED(how)) return give_up("put this song into a film: it takes 44100 or 48000 samples a second, in one or two channels", how, why);
    how = IMFSinkWriter_BeginWriting(writer);
    return SUCCEEDED(how) || give_up("begin the film", how, why);
}

/* ---- What goes in ---- */

/* The colors that a screen shows into BT.709 in its limited range: brightness from 16 to 235, colors from 16 to 240. It is the way back of video.hlsl. In whole numbers, as 65536ths. */
enum { SHIFT = 16, HALF = 1 << (SHIFT - 1) };
static int fixed(double of) { return (int)floor(of * (1 << SHIFT) + 0.5); }

static void turn_colors(const unsigned char *pixels, UINT row_bytes, BYTE *to)
{
    static const double RED = 0.2126, GREEN = 0.7152, BLUE = 0.0722;
    const double light = 219.0 / 255, blue_by = 224.0 / 255 / (2 * (1 - BLUE)), red_by = 224.0 / 255 / (2 * (1 - RED));
    const int yr = fixed(RED * light), yg = fixed(GREEN * light), yb = fixed(BLUE * light);
    const int br = fixed(-RED * blue_by), bg = fixed(-GREEN * blue_by), bb = -br - bg, rg = fixed(-GREEN * red_by), rb = fixed(-BLUE * red_by), rr = -rg - rb;    /* so that gray stays gray */
    const int wide = film.width, high = film.height;
    int y;
#pragma omp parallel for num_threads(MOST_CORES)
    for (y = 0; y < high; y += 2) {
        const unsigned char *rows[2] = { pixels + (size_t)y * row_bytes, pixels + (size_t)(y + 1) * row_bytes };
        for (int k = 0; k < 2; k++) {
            BYTE *line = to + (size_t)(y + k) * wide;
            for (int x = 0; x < wide; x++) {
                const unsigned char *p = rows[k] + 4 * x;
                line[x] = (BYTE)((yr * p[0] + yg * p[1] + yb * p[2] + (16 << SHIFT) + HALF) >> SHIFT);
            }
        }
        BYTE *colors = to + (size_t)high * wide + (size_t)(y / 2) * wide;
        for (int x = 0; x < wide; x += 2) {       /* a color lies at the left one of its two pixels, and between its two rows (H.264's usual place for it) */
            int sum[3];
            const int left = 4 * max(x - 1, 0), here = 4 * x, right = here + 4;
            for (int c = 0; c < 3; c++) sum[c] = rows[0][left + c] + 2 * rows[0][here + c] + rows[0][right + c] + rows[1][left + c] + 2 * rows[1][here + c] + rows[1][right + c];
            colors[x] = (BYTE)((br * sum[0] + bg * sum[1] + bb * sum[2] + (128 << (SHIFT + 3)) + (HALF << 3)) >> (SHIFT + 3));
            colors[x + 1] = (BYTE)((rr * sum[0] + rg * sum[1] + rb * sum[2] + (128 << (SHIFT + 3)) + (HALF << 3)) >> (SHIFT + 3));
        }
    }
}

/* After the song's end there is silence, as at the window. */
static void take_sound(long long first, long long count, BYTE *to)
{
    const size_t whole = film.song->format.nBlockAlign, from = min((size_t)first * whole, film.song->size), size = (size_t)count * whole, there = min(size, film.song->size - from);
    memcpy(to, film.song->samples + from, there);
    memset(to + there, 0, size - there);
}

static HRESULT hand_in(DWORD stream, IMFMediaBuffer *buffer, DWORD size, LONGLONG at, LONGLONG lasts)
{
    IMFSample *sample = NULL;
    HRESULT how = IMFMediaBuffer_Unlock(buffer);
    if (SUCCEEDED(how)) how = IMFMediaBuffer_SetCurrentLength(buffer, size);
    if (SUCCEEDED(how)) how = MFCreateSample(&sample);
    if (SUCCEEDED(how)) how = IMFSample_AddBuffer(sample, buffer);
    if (SUCCEEDED(how)) how = IMFSample_SetSampleTime(sample, at);
    if (SUCCEEDED(how)) how = IMFSample_SetSampleDuration(sample, lasts);
    if (SUCCEEDED(how)) how = IMFSinkWriter_WriteSample(writer, stream, sample);
    if (sample) IMFSample_Release(sample);
    return how;
}

static HRESULT write_picture(const unsigned char *pixels, UINT row_bytes)
{
    const DWORD size = (DWORD)film.width * (DWORD)film.height * 3 / 2;
    IMFMediaBuffer *buffer = NULL;
    BYTE *to = NULL;
    HRESULT how = MFCreateMemoryBuffer(size, &buffer);
    if (SUCCEEDED(how)) how = IMFMediaBuffer_Lock(buffer, &to, NULL, NULL);
    if (SUCCEEDED(how)) {
        turn_colors(pixels, row_bytes, to);
        how = hand_in(pictures, buffer, size, moment_of(made), moment_of(made + 1) - moment_of(made));
    }
    if (buffer) IMFMediaBuffer_Release(buffer);
    return how;
}

static HRESULT write_sound(void)
{
    const DWORD rate = film.song->format.nSamplesPerSec;
    const long long first = sample_of(made), count = sample_of(made + 1) - first;
    const DWORD size = (DWORD)count * film.song->format.nBlockAlign;
    IMFMediaBuffer *buffer = NULL;
    BYTE *to = NULL;
    HRESULT how = MFCreateMemoryBuffer(size, &buffer);
    if (SUCCEEDED(how)) how = IMFMediaBuffer_Lock(buffer, &to, NULL, NULL);
    if (SUCCEEDED(how)) {
        take_sound(llround(film.from * rate) + first, count, to);
        how = hand_in(sounds, buffer, size, first * SECOND / rate, count * SECOND / rate);
    }
    if (buffer) IMFMediaBuffer_Release(buffer);
    return how;
}

bool film_file_picture(const unsigned char *pixels, UINT row_bytes, char why[REASON_ROOM])
{
    HRESULT how = write_picture(pixels, row_bytes);
    if (SUCCEEDED(how) && film.song) how = write_sound();
    if (FAILED(how)) return give_up("write the film", how, why);
    made++;
    return true;
}

bool film_file_end(char why[REASON_ROOM])
{
    const HRESULT how = IMFSinkWriter_Finalize(writer);
    if (FAILED(how)) return give_up("finish the film", how, why);
    file[0] = 0;                                  /* it is whole, and stays */
    leave();
    return true;
}
