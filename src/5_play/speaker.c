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
#include <stdio.h>
#include <stdlib.h>

/* C has to be told these numbers, by which Windows knows what is asked for; its libraries lack them. */
const CLSID CLSID_MMDeviceEnumerator = { 0xBCDE0395, 0xE52F, 0x467C, { 0x8E, 0x3D, 0xC4, 0x57, 0x92, 0x91, 0x69, 0x2E } };
const IID IID_IMMDeviceEnumerator = { 0xA95664D2, 0x9614, 0x4F35, { 0xA7, 0x46, 0xDE, 0x8D, 0xB6, 0x36, 0x17, 0xE6 } };
const IID IID_IAudioClient = { 0x1CB9AD4C, 0xDBFA, 0x4C32, { 0xB1, 0x78, 0xC2, 0xF5, 0x68, 0xA7, 0x03, 0xB2 } };
const IID IID_IAudioRenderClient = { 0xF294ACFC, 0x3146, 0x4483, { 0xA7, 0xBF, 0xAD, 0xDC, 0xA7, 0xC2, 0x60, 0xE2 } };
const IID IID_IAudioClock = { 0xCD63314F, 0x3FBA, 0x4A1B, { 0x81, 0x2C, 0xEF, 0x96, 0x35, 0x87, 0x28, 0xE7 } };

static const REFERENCE_TIME AHEAD = 1000000;     /* 0.1 s, in 100 ns: so late may the thread be before a gap is heard */
static const REFERENCE_TIME A_SECOND = 10000000;
static const double LONGEST_GUESS = 0.05;        /* s; Windows tells the moment anew more often than that */

static enum speaker_card card = CARD_REAL;
static const double SAME_SAMPLE = 1e-3;          /* of a sample; moments are not exact to the last digit */

/* The made-up card. It is handed its sound ahead as a real one is, and plays it as time passes. */
static double rate = 1, passed;                  /* s */
static BYTE *waiting;                            /* handed over, and not played yet */
static long long gone;                           /* samples that it has played */
static FILE *record;

static const struct sound *playing;
/* All in samples, a sample being one for each channel. What is handed over n-th is sample first + n of the sound, but for what is repeated. */
static SRWLOCK lock = SRWLOCK_INIT;              /* over these four, as the thread that feeds uses them too */
static long long first, handed;
static struct stretch again;                     /* what is repeated, from and to a whole sample */
static double began_after;                       /* of a sample: so much later than first it began */
static double played;                            /* the most that the card has told */
static bool runs;
static double went_on;                           /* s on the computer's clock, when it last began to run */
static IAudioClient *client;                     /* NULL while there is nothing to hear */
static IAudioRenderClient *room;
static IAudioClock *moments;
static UINT64 a_second;                          /* in the units of moments */
static UINT32 room_size;                         /* in samples */
static HANDLE has_room, quit, thread;

void speaker_choose(enum speaker_card which, double how_fast) { card = which; rate = how_fast; }

double stretch_repeating(struct stretch s, double moment, double same)
{
    if (!s.to || moment < s.to - same) return moment;
    return s.from + fmax(fmod(moment - s.from + same, s.to - s.from) - same, 0);
}

/* What is heard now, as a sample of the sound. */
static double sample_now(void) { return stretch_repeating(again, (double)first + began_after + played, SAME_SAMPLE); }

/* The next samples that the card is to play. */
static void hand_over(BYTE *place, long long count)
{
    size_t whole = playing->format.nBlockAlign;
    AcquireSRWLockExclusive(&lock);
    while (count) {
        long long from = llround(stretch_repeating(again, (double)(first + handed), SAME_SAMPLE)), run = count;
        if (again.to) run = min(run, (long long)again.to - from);
        size_t byte = min((size_t)from * whole, playing->size), size = (size_t)run * whole, there = min(size, playing->size - byte);
        memcpy(place, playing->samples + byte, there);
        memset(place + there, 0, size - there);
        place += size;
        handed += run;
        count -= run;
    }
    ReleaseSRWLockExclusive(&lock);
}

static long long samples_ahead(void) { return max(1, playing->format.nSamplesPerSec * AHEAD / A_SECOND); }

void speaker_record(const wchar_t *path) { record = _wfopen(path, L"wb"); }    /* closed as the program ends */

void speaker_pass(double seconds)
{
    if (!runs) return;
    passed += seconds * rate;
    if (!waiting) return;
    long long room_for = samples_ahead();
    size_t whole = playing->format.nBlockAlign;
    for (long long due = (long long)(passed * playing->format.nSamplesPerSec + SAME_SAMPLE) - gone; due > 0;) {
        long long now = min(due, room_for);
        if (record) fwrite(waiting, whole, (size_t)now, record);
        memmove(waiting, waiting + now * whole, (size_t)(room_for - now) * whole);
        hand_over(waiting + (room_for - now) * whole, now);
        gone += now;
        due -= now;
    }
}

static double clock_seconds(void)
{
    LARGE_INTEGER rate_of_clock, now;
    QueryPerformanceFrequency(&rate_of_clock);
    QueryPerformanceCounter(&now);
    return (double)now.QuadPart / (double)rate_of_clock.QuadPart;
}

static bool feed(void)
{
    UINT32 not_heard;
    BYTE *place;
    if (FAILED(IAudioClient_GetCurrentPadding(client, &not_heard))) return false;
    UINT32 count = room_size - not_heard;
    if (!count) return true;
    if (FAILED(IAudioRenderClient_GetBuffer(room, count, &place))) return false;
    hand_over(place, count);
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

/* Both ends on whole samples, and within what was asked for. */
static void set_repeated(struct stretch s)
{
    double a_second_has = playing->format.nSamplesPerSec;
    again = (struct stretch){ ceil(s.from * a_second_has - SAME_SAMPLE), floor(s.to * a_second_has + SAME_SAMPLE) };
    if (again.to <= again.from) again = (struct stretch){ 0 };
}

bool speaker_start(const struct sound *sound, double from, struct stretch repeated)
{
    speaker_stop();
    if (card == CARD_NONE) return false;
    playing = sound;
    first = (long long)(from * sound->format.nSamplesPerSec + SAME_SAMPLE);
    began_after = from * sound->format.nSamplesPerSec - first;
    handed = 0;
    played = 0;
    set_repeated(repeated);
    if (card == CARD_MADE_UP) {
        passed = 0;
        gone = 0;
        waiting = malloc((size_t)samples_ahead() * sound->format.nBlockAlign);
        if (!waiting) return false;
        hand_over(waiting, samples_ahead());
        return runs = true;
    }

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

/* How much of what was handed over has been heard, in samples. */
static bool look_how_far(void)
{
    double a_second_has = playing ? playing->format.nSamplesPerSec : 0;
    if (card == CARD_MADE_UP) { played = fmax(played, passed * a_second_has); return playing; }
    UINT64 at, told;    /* told: when that was so, in 100 ns */
    if (!client || FAILED(IAudioClock_GetPosition(moments, &at, &told))) return false;
    double heard = (double)at / (double)a_second;
    /* What it has played since then; but after a pause Windows may still tell the moment from before it. */
    if (runs && at && (double)told / 1e7 >= went_on) heard += fmin(fmax(clock_seconds() - (double)told / 1e7, 0), LONGEST_GUESS);
    played = fmax(played, heard * a_second_has);    /* never back, by however little */
    return true;
}

bool speaker_at(double *seconds)
{
    if (!look_how_far()) return false;
    *seconds = sample_now() / playing->format.nSamplesPerSec;
    return true;
}

bool speaker_repeat(struct stretch repeated)
{
    if (!look_how_far()) return false;
    AcquireSRWLockExclusive(&lock);
    double now = sample_now(), last_on_its_way = now + ((double)handed - played);
    bool goes_straight_on = !again.to || last_on_its_way <= again.to;
    first += llround(now - ((double)first + began_after + played));    /* as if it had never repeated */
    set_repeated(repeated);
    bool fits = goes_straight_on && (!again.to || last_on_its_way <= again.to);
    ReleaseSRWLockExclusive(&lock);
    return fits;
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
    free(waiting);
    waiting = NULL;
    playing = NULL;
    thread = has_room = quit = NULL;
}
