/* made_up_video.h: a rehearsal video in which every frame says its own number, made with Windows' own encoder.
 * In:     where to write it, its size, rate and length
 * Out:    an .mp4 of H.264 with frames that depend on later ones and few key frames, and beside them a loud sound of its own
 *
 * The upper half of a frame is ten squares, five beside five: nine bits of its number, the lowest first, and one more,
 * so that the number of white ones is always even. White is 1, black is 0. The lower half are the six patches of PATCHES. */
#pragma once
#define COBJMACROS
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <mferror.h>
#include <codecapi.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#pragma comment(lib, "mfplat.lib")
#pragma comment(lib, "mfreadwrite.lib")
#pragma comment(lib, "mfuuid.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "strmiids.lib")

enum { SQUARES_BESIDE = 5, SQUARES = 10, NUMBER_BITS = 9, PATCH_COUNT = 6 };

/* The textbook's values of BT.709 in its limited range, and the colors that they stand for. */
static const struct patch { uint8_t y, cb, cr, red, green, blue; } PATCHES[PATCH_COUNT] = {
    { 63, 102, 240, 255, 0, 0 }, { 173, 42, 26, 0, 255, 0 }, { 32, 240, 118, 0, 0, 255 },
    { 126, 128, 128, 128, 128, 128 }, { 16, 128, 128, 0, 0, 0 }, { 235, 128, 128, 255, 255, 255 },
};

struct made_up_video {
    int width, height, frames;
    int rate, rate_below;    /* so many frames in so many seconds; rate_below 0 is 1 */
    int key_every;           /* frames; 0: only the first is a key frame */
    int gap_from, gap_to;    /* the frames from the one up to before the other are left out, and as many from half a second after them on come twice: Windows tells the mean rate,
                                which so stays the same. Both 0: none */
    int second;              /* 1: another stream of pictures behind the first, all white */
    int broadcast;           /* 1: as for broadcasting, so that several can stand one behind the other in a file; without a sound. Windows puts sound and pictures into such a file in another
                                order each time, and by some of these it later drops up to a second of the frames before the next video, so that nobody is given them */
};

static void video_must(HRESULT result, const char *what)
{
    if (SUCCEEDED(result)) return;
    printf("the made-up video: cannot %s (%08lX)\n", what, result);
    exit(1);
}

static void paint_frame(uint8_t *nv12, int width, int height, int number)
{
    int white = 0;
    for (int bit = 0; bit < NUMBER_BITS; bit++) white += number >> bit & 1;
    int squares = number | (white & 1) << NUMBER_BITS;
    for (int y = 0; y < height; y++) for (int x = 0; x < width; x++) {
        int row = y * 4 / height, square = x * SQUARES_BESIDE / width + SQUARES_BESIDE * row, patch = x * PATCH_COUNT / width;
        nv12[y * width + x] = y < height / 2 ? squares >> square & 1 ? 235 : 16 : PATCHES[patch].y;
        if (y % 2 || x % 2) continue;
        uint8_t *color = nv12 + width * height + y / 2 * width + x;
        color[0] = y < height / 2 ? 128 : PATCHES[patch].cb;
        color[1] = y < height / 2 ? 128 : PATCHES[patch].cr;
    }
}

static void paint_white(uint8_t *nv12, int width, int height)
{
    memset(nv12, 235, (size_t)width * height);
    memset(nv12 + width * height, 128, (size_t)width * height / 2);
}

static IMFMediaType *media_type(const GUID *major, const GUID *kind)
{
    IMFMediaType *type;
    video_must(MFCreateMediaType(&type), "say what it is");
    IMFMediaType_SetGUID(type, &MF_MT_MAJOR_TYPE, major);
    IMFMediaType_SetGUID(type, &MF_MT_SUBTYPE, kind);
    return type;
}

static IMFMediaType *picture_type(const struct made_up_video *v, const GUID *kind)
{
    IMFMediaType *type = media_type(&MFMediaType_Video, kind);
    IMFMediaType_SetUINT64(type, &MF_MT_FRAME_SIZE, (UINT64)v->width << 32 | (UINT)v->height);
    IMFMediaType_SetUINT64(type, &MF_MT_FRAME_RATE, (UINT64)v->rate << 32 | (UINT)max(1, v->rate_below));
    IMFMediaType_SetUINT64(type, &MF_MT_PIXEL_ASPECT_RATIO, (UINT64)1 << 32 | 1);
    IMFMediaType_SetUINT32(type, &MF_MT_INTERLACE_MODE, MFVideoInterlace_Progressive);
    IMFMediaType_SetUINT32(type, &MF_MT_YUV_MATRIX, MFVideoTransferMatrix_BT709);
    IMFMediaType_SetUINT32(type, &MF_MT_VIDEO_PRIMARIES, MFVideoPrimaries_BT709);
    IMFMediaType_SetUINT32(type, &MF_MT_TRANSFER_FUNCTION, MFVideoTransFunc_709);
    IMFMediaType_SetUINT32(type, &MF_MT_VIDEO_NOMINAL_RANGE, MFNominalRange_16_235);
    return type;
}

enum { LOUD_RATE = 48000 };
static IMFMediaType *loud_type(const GUID *kind)
{
    IMFMediaType *type = media_type(&MFMediaType_Audio, kind);
    IMFMediaType_SetUINT32(type, &MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
    IMFMediaType_SetUINT32(type, &MF_MT_AUDIO_SAMPLES_PER_SECOND, LOUD_RATE);
    IMFMediaType_SetUINT32(type, &MF_MT_AUDIO_NUM_CHANNELS, 2);
    return type;
}

/* Gives back what to write the bytes into; they go off with send_sample. */
static BYTE *begin_sample(IMFMediaBuffer **buffer, DWORD size)
{
    BYTE *bytes;
    video_must(MFCreateMemoryBuffer(size, buffer), "make room");
    video_must(IMFMediaBuffer_Lock(*buffer, &bytes, NULL, NULL), "make room");
    return bytes;
}
static void send_sample(IMFSinkWriter *writer, DWORD stream, IMFMediaBuffer *buffer, DWORD size, LONGLONG at, LONGLONG lasts)
{
    IMFSample *sample;
    IMFMediaBuffer_Unlock(buffer);
    IMFMediaBuffer_SetCurrentLength(buffer, size);
    video_must(MFCreateSample(&sample), "make a sample");
    IMFSample_AddBuffer(sample, buffer);
    IMFSample_SetSampleTime(sample, at);
    IMFSample_SetSampleDuration(sample, lasts);
    video_must(IMFSinkWriter_WriteSample(writer, stream, sample), "write a sample");
    IMFSample_Release(sample);
    IMFMediaBuffer_Release(buffer);
}

/* v NULL: only the sound. */
static void write_a_video(const wchar_t *path, const struct made_up_video *v)
{
    static const LONGLONG SECOND = 10000000;    /* in the 100 ns that Media Foundation counts */
    video_must(CoInitializeEx(NULL, COINIT_MULTITHREADED), "start");
    video_must(MFStartup(MF_VERSION, MFSTARTUP_LITE), "start");
    IMFSinkWriter *writer;
    IMFAttributes *container;
    MFCreateAttributes(&container, 1);
    IMFAttributes_SetGUID(container, &MF_TRANSCODE_CONTAINERTYPE, v && v->broadcast ? &MFTranscodeContainerType_MPEG2 : &MFTranscodeContainerType_MPEG4);
    video_must(MFCreateSinkWriterFromURL(path, NULL, container, &writer), "make the file");
    IMFAttributes_Release(container);

    DWORD loud = 0, streams[2] = { 0 };
    const int is_loud = !v || !v->broadcast;
    IMFMediaType *type = loud_type(&MFAudioFormat_AAC);
    IMFMediaType_SetUINT32(type, &MF_MT_AUDIO_AVG_BYTES_PER_SECOND, 16000);
    if (is_loud) video_must(IMFSinkWriter_AddStream(writer, type, &loud), "add a sound");
    IMFMediaType_Release(type);
    type = loud_type(&MFAudioFormat_PCM);
    IMFMediaType_SetUINT32(type, &MF_MT_AUDIO_BLOCK_ALIGNMENT, 4);
    IMFMediaType_SetUINT32(type, &MF_MT_AUDIO_AVG_BYTES_PER_SECOND, 4 * LOUD_RATE);
    if (is_loud) video_must(IMFSinkWriter_SetInputMediaType(writer, loud, type, NULL), "take the sound");
    IMFMediaType_Release(type);
    for (int i = 0; v && i <= v->second; i++) {
        IMFAttributes *how;
        type = picture_type(v, &MFVideoFormat_H264);
        IMFMediaType_SetUINT32(type, &MF_MT_AVG_BITRATE, 4000000);
        IMFMediaType_SetUINT32(type, &MF_MT_MPEG2_PROFILE, eAVEncH264VProfile_High);
        IMFMediaType_SetUINT32(type, &MF_MT_MAX_KEYFRAME_SPACING, (UINT)(v->key_every ? v->key_every : v->frames));
        video_must(IMFSinkWriter_AddStream(writer, type, &streams[i]), "add the pictures");
        IMFMediaType_Release(type);
        MFCreateAttributes(&how, 2);
        IMFAttributes_SetUINT32(how, &CODECAPI_AVEncMPVDefaultBPictureCount, 2);
        IMFAttributes_SetUINT32(how, &CODECAPI_AVEncMPVGOPSize, (UINT)(v->key_every ? v->key_every : v->frames));
        type = picture_type(v, &MFVideoFormat_NV12);
        video_must(IMFSinkWriter_SetInputMediaType(writer, streams[i], type, how), "take the pictures");
        IMFMediaType_Release(type);
        IMFAttributes_Release(how);
    }
    video_must(IMFSinkWriter_BeginWriting(writer), "begin");

    int below = v ? max(1, v->rate_below) : 1, tenths = v ? v->frames * below * 10 / v->rate + 1 : 10, next = 0;
    for (int tenth = 0; tenth < tenths; tenth++) {
        IMFMediaBuffer *buffer;
        if (is_loud) {
            int samples = LOUD_RATE / 10;
            int16_t *sound = (int16_t *)begin_sample(&buffer, (DWORD)samples * 4);
            for (int i = 0; i < samples; i++) sound[2 * i] = sound[2 * i + 1] = (int16_t)(30000 * sin(2 * 3.14159265 * 440 * i / LOUD_RATE));
            send_sample(writer, loud, buffer, (DWORD)samples * 4, tenth * SECOND / 10, SECOND / 10);
        }
        for (; v && next < v->frames && (LONGLONG)next * below * 10 < (LONGLONG)(tenth + 1) * v->rate; next++) {
            if (next >= v->gap_from && next < v->gap_to) continue;
            DWORD size = (DWORD)(v->width * v->height * 3 / 2);
            LONGLONG at = next * below * SECOND / v->rate, lasts = below * SECOND / v->rate;
            if (v->second) {
                paint_white(begin_sample(&buffer, size), v->width, v->height);
                send_sample(writer, streams[1], buffer, size, at, lasts);
            }
            int twice = next >= v->gap_to + v->rate / 2 && next < 2 * v->gap_to - v->gap_from + v->rate / 2;
            paint_frame(begin_sample(&buffer, size), v->width, v->height, next);
            send_sample(writer, streams[0], buffer, size, at, twice ? lasts / 4 : lasts);
            if (!twice) continue;
            paint_frame(begin_sample(&buffer, size), v->width, v->height, next);
            send_sample(writer, streams[0], buffer, size, at + lasts / 4, lasts - lasts / 4);
        }
    }
    video_must(IMFSinkWriter_Finalize(writer), "finish");
    IMFSinkWriter_Release(writer);
    MFShutdown();
    CoUninitialize();
}

/* Two videos made for broadcasting, one behind the other in one file. */
static void join_videos(const wchar_t *path, const wchar_t *first, const wchar_t *second)
{
    const wchar_t *const parts[] = { first, second };
    FILE *whole = _wfopen(path, L"wb");
    for (int i = 0; i < 2; i++) {
        FILE *part = _wfopen(parts[i], L"rb");
        if (!whole || !part) video_must(E_FAIL, "join the parts");
        for (int byte; (byte = getc(part)) != EOF;) putc(byte, whole);
        fclose(part);
    }
    fclose(whole);
}
