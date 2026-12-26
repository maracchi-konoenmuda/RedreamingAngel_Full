/* speaker.c: hands sound to Windows (WASAPI) bit by bit, from a thread of its own, so that it goes on while a picture takes long.
 * In:     sound as numbers, and from where on to play it
 * Out:    what is heard, and the moment of it
 * Test:   tests/5_play/test_dance.c */
#define COBJMACROS
#include "speaker.h"
#include "report.h"
#include <mmdeviceapi.h>
#include <audioclient.h>
#include <math.h>

/* C has to be told these numbers, by which Windows knows what is asked for; its libraries lack them. */
const CLSID CLSID_MMDeviceEnumerator = { 0xBCDE0395, 0xE52F, 0x467C, { 0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E } };
const IID IID_IMMDeviceEnumerator = { 0xA95664D2, 0x9614, 0x4F35, { 0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6 } };
const IID IID_IAudioClient = { 0x1CB9AD4C, 0xDBFA, 0x4C32, { 0xB1, 0x78, 0xC2, 0xF5, 0x68, 0xA7, 0x03, 0xB2 } };
const IID IID_IAudioRenderClient = { 0xF294ACFC, 0x3146, 0x4483, { 0xA7, 0xBF, 0xAD, 0xDC, 0xA7, 0xC2, 0x60, 0xE2 } };
const IID IID_IAudioClock = { 0xCD63314F, 0x3FBA, 0x4A1B, { 0x81, 0x2C, 0xEF, 0x96, 0x35, 0x87, 0x28, 0xE7 } };

static const REFERENCE_TIME AHEAD = 1000000;     /* 0.1 s, in 100 ns: so late may the thread be before a gap is heard */
static const double LONGEST_GUESS = 0.05;        /* s; Windows tells the moment anew more often than that */

static enum speaker_card card = CARD_REAL;
static double rate = 1, passed;                  /* of the made-up card */

static const struct sound *playing;
static double began;                             /* the moment of the sound that was handed over first */
static size_t next;                              /* byte of the sound */
static bool runs;
static double went_on;                           /* s on the computer's clock, when it last began to run */
static IAudioClient *client;                     /* NULL while there is nothing to hear */
static IAudioRenderClient *room;
static IAudioClock *moments;
static UINT64 a_second;                          /* in the units of moments */
static UINT32 room_size;                         /* in samples */
static HANDLE has_room, quit, thread;

void speaker_choose(enum speaker_card which, double how_fast) { card = which; rate = how_fast; }
void speaker_pass(double seconds) { if (runs) passed += seconds * rate; }

static double clock_seconds(void)
{
    LARGE_INTEGER rate_of_clock, now;
    QueryPerformanceFrequency(&rate_of_clock);
    QueryPerformanceCounter(&now);
    return (double)now.QuadPart / (double)rate_of_clock.QuadPart;
}

static bool feed(void)
{
    UINT32 waiting;
    BYTE *place;
    if (FAILED(IAudioClient_GetCurrentPadding(client, &waiting))) return false;
    UINT32 count = room_size - waiting;
    if (!count) return true;
    if (FAILED(IAudioRenderClient_GetBuffer(room, count, &place))) return false;
    size_t size = (size_t)count * playing->format.nBlockAlign, there = min(size, playing->size - next);
    memcpy(place, playing->samples + next, there);
    memset(place + there, 0, size - there);
    next += there;
    return SUCCEEDED(IAudioRenderClient_ReleaseBuffer(room, count, 0));
}

static DWORD WINAPI feed_on(void *unused)
{
    (void)unused;
    HANDLE either[] = { quit, has_room };
    while (WaitForMultipleObjects(_countof(either), either, FALSE, INFINITE) == WAIT_OBJECT_0 + 1)
        if (!feed()) break;    /* the sound card is gone; speaker_at finds that out too */
    return 0;
}

static bool open_client(void)
{
    IMMDeviceEnumerator *all = NULL;
    IMMDevice *device = NULL;
    CoInitializeEx(NULL, COINIT_MULTITHREADED);
    HRESULT result = CoCreateInstance(&CLSID_MMDeviceEnumerator, NULL, CLSCTX_ALL, &IID_IMMDeviceEnumerator, (void **)&all);
    if (SUCCEEDED(result)) result = IMMDeviceEnumerator_GetDefaultAudioEndpoint(all, eRender, eMultimedia, &device);
    if (SUCCEEDED(result)) result = IMMDevice_Activate(device, &IID_IAudioClient, CLSCTX_ALL, NULL, (void **)&client);
    if (SUCCEEDED(result))
        result = IAudioClient_Initialize(client, AUDCLNT_SHAREMODE_SHARED,
                                         AUDCLNT_STREAMFLAGS_EVENTCALLBACK | AUDCLNT_STREAMFLAGS_AUTOCONVERTPCM | AUDCLNT_STREAMFLAGS_SRC_DEFAULT_QUALITY,
                                         AHEAD, 0, &playing->format, NULL);
    if (SUCCEEDED(result)) result = IAudioClient_SetEventHandle(client, has_room);
    if (SUCCEEDED(result)) result = IAudioClient_GetBufferSize(client, &room_size);
    if (SUCCEEDED(result)) result = IAudioClient_GetService(client, &IID_IAudioRenderClient, (void **)&room);
    if (SUCCEEDED(result)) result = IAudioClient_GetService(client, &IID_IAudioClock, (void **)&moments);
    if (SUCCEEDED(result)) result = IAudioClock_GetFrequency(moments, &a_second);
    if (device) IMMDevice_Release(device);
    if (all) IMMDeviceEnumerator_Release(all);
    if (FAILED(result)) report_line("no sound: Windows says 0x%08lX", (unsigned long)result);
    return SUCCEEDED(result) && a_second;
}

bool speaker_start(const struct sound *sound, double from)
{
    speaker_stop();
    if (card == CARD_NONE) return false;
    size_t sample = (size_t)(from * sound->format.nSamplesPerSec);
    playing = sound;
    next = min(sample * sound->format.nBlockAlign, sound->size);
    began = from;
    if (card == CARD_MADE_UP) { passed = 0; return runs = true; }

    has_room = CreateEventW(NULL, FALSE, FALSE, NULL);
    quit = CreateEventW(NULL, TRUE, FALSE, NULL);
    if (has_room && quit && open_client() && feed() && (thread = CreateThread(NULL, 0, feed_on, NULL, 0, NULL)) != NULL) {
        SetThreadPriority(thread, THREAD_PRIORITY_HIGHEST);
        if (speaker_go_on()) return true;
    }
    speaker_stop();
    return false;
}

bool speaker_go_on(void)
{
    if (card == CARD_REAL && (!client || FAILED(IAudioClient_Start(client)))) return false;
    went_on = clock_seconds();
    return runs = true;
}

void speaker_pause(void)
{
    if (client) IAudioClient_Stop(client);
    runs = false;
}

bool speaker_at(double *seconds)
{
    if (card == CARD_MADE_UP) { *seconds = began + passed; return true; }
    UINT64 at, told;    /* told: when that was so, in 100 ns */
    if (!client || FAILED(IAudioClock_GetPosition(moments, &at, &told))) return false;
    double heard = (double)at / (double)a_second;
    /* What it has played since then; but after a pause Windows may still tell the moment from before it. */
    if (runs && at && (double)told / 1e7 >= went_on) heard += fmin(fmax(clock_seconds() - (double)told / 1e7, 0), LONGEST_GUESS);
    *seconds = began + heard;
    return true;
}

void speaker_stop(void)
{
    runs = false;
    if (thread) {
        SetEvent(quit);
        WaitForSingleObject(thread, INFINITE);
        CloseHandle(thread);
    }
    if (client) { IAudioClient_Stop(client); IAudioClient_Release(client); }
    if (room) IAudioRenderClient_Release(room);
    if (moments) IAudioClock_Release(moments);
    if (has_room) CloseHandle(has_room);
    if (quit) CloseHandle(quit);
    client = NULL;
    room = NULL;
    moments = NULL;
    thread = has_room = quit = NULL;
}
