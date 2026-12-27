/* video_file.c: decodes a video on a thread of its own, and keeps the frames around the one that is shown.
 * In:     a video file that Windows can read, which frame is wanted now, and what is repeated
 * Out:    that frame, as brightness and color
 * Test:   tests/5_play/test_video.c
 *
 * The processor decodes (docs/adr/0003-plain-c-on-all-cores-first.md): it is ten times as fast as needed. A frame's number is worked out from its time and not counted, so it is
 * right after a jump too: Windows leaves aside what an .mp4 says about when it begins, so the times count from the first frame's. */
#define COBJMACROS
#include "video_file.h"
#include "report.h"
#include <windows.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <math.h>
#include <process.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* A jump takes up to 0.2 s until its frame is decoded. A second ahead leaves time enough for the way back to where a repeated section begins; half of that
 * behind is for steps back. A frame of 1920 by 1080 takes 3 MB, so all of them take 300. Of a faster video there are as many frames, and less time. */
enum { MOST_AHEAD = 60, MOST_BEHIND = MOST_AHEAD / 2, SLOTS = 1 + MOST_AHEAD + MOST_BEHIND };
static const double FEW_BEHIND = 2 / 3.0;    /* only when less than this part is left, all that lack are decoded in one go: each time begins at a key frame, perhaps far before */
static const double ENOUGH_AHEAD = 1 / 2.0;   /* of what is wanted ahead: half a second, more than a jump takes. With less, those behind have to wait */
static const LONGLONG SECOND = 10000000;      /* in the 100 ns that Media Foundation counts */

static SRWLOCK lock = SRWLOCK_INIT;           /* for all that both threads use: these */
static CONDITION_VARIABLE wish_changed, frame_came;
static struct slot { int number; uint8_t *bytes; } slots[SLOTS];    /* number: -1 while there is nothing in it */
static struct { int number; struct video_repeated repeated; bool resting; } wish;
static int frame_count;                       /* INT_MAX until the end was reached once */
static bool opened, failed, closing;
static char reason[REASON_ROOM];
static struct video_about found;

/* Only the decoding thread uses these. */
static IMFSourceReader *reader;
static int coded_height;                      /* pixels; there are rows below the picture that nobody is to see */
static int cut_left, cut_top;                 /* pixels */
static LONGLONG began_at;                     /* the time of the first frame */
static LONGLONG lasts;                        /* the whole video; 0 if it does not say */
static int next_number;                       /* of the frame that comes next; -1 after a jump, until one has come */
static int jumped_to;                         /* the frame that the last jump was for; it comes out at a key frame before it */
static bool filling_behind;
static IMFSample *before;                     /* the frame that was read last; NULL after a jump. Where the video leaves some out, it stays */

static HANDLE thread;
static wchar_t *file_path;

/* ---- Which frames are wanted ---- */

static int slot_of(int number)
{
    for (int i = 0; i < SLOTS; i++) if (slots[i].number == number) return i;
    return -1;
}

static bool is_in(const int *numbers, int count, int number)
{
    for (int i = 0; i < count; i++) if (numbers[i] == number) return true;
    return false;
}

struct wanted { int ahead[1 + MOST_AHEAD], ahead_count, behind_from, behind_to; };    /* ahead: the wanted frame, and then in the order they will be shown */

static struct wanted all_wanted(void)
{
    struct wanted w = { 0 };
    int last = frame_count - 1, now = min(wish.number, last), ahead = min(MOST_AHEAD, (int)ceil(found.rate));
    bool repeats = wish.repeated.last > wish.repeated.first && now <= wish.repeated.last && wish.repeated.first <= last;
    for (int n = now; w.ahead_count <= ahead && !is_in(w.ahead, w.ahead_count, n);) {
        w.ahead[w.ahead_count++] = n;
        if (repeats && n >= min(wish.repeated.last, last)) n = wish.repeated.first;
        else if (n < last) n++;
    }
    w.behind_from = max(0, now - (ahead + 1) / 2);
    w.behind_to = now - 1;
    return w;
}

static bool is_wanted(const struct wanted *w, int number)
{
    return (number >= w->behind_from && number <= w->behind_to) || is_in(w->ahead, w->ahead_count, number);
}

/* The frame to decode towards; -1 if all are there. */
static int next_to_decode(const struct wanted *w)
{
    int ready = 0, lack = 0, first = -1, behind = w->behind_to - w->behind_from + 1;
    while (ready < w->ahead_count && slot_of(w->ahead[ready]) >= 0) ready++;
    for (int n = w->behind_to; n >= w->behind_from; n--) if (slot_of(n) < 0) { first = n; lack++; }
    if (filling_behind && lack && ready > ENOUGH_AHEAD * w->ahead_count) return first;
    filling_behind = false;
    if (ready < w->ahead_count) return w->ahead[ready];
    filling_behind = behind - lack < FEW_BEHIND * behind;
    return filling_behind ? first : -1;
}

/* ---- Decoding ---- */

static bool fail(const char *why, HRESULT result)
{
    AcquireSRWLockExclusive(&lock);
    if (FAILED(result)) _snprintf_s(reason, sizeof reason, _TRUNCATE, "%s (%08lX)", why, result);
    else strcpy_s(reason, sizeof reason, why);
    failed = true;
    ReleaseSRWLockExclusive(&lock);
    WakeAllConditionVariable(&frame_came);
    return false;
}

/* How the decoder lays out its frames. It can say so anew at the first one. */
static bool read_layout(void)
{
    IMFMediaType *type;
    HRESULT result = IMFSourceReader_GetCurrentMediaType(reader, (DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, &type);
    if (FAILED(result)) return fail("Windows does not say how it decodes it", result);
    UINT64 size = 0, rate = 0;
    MFVideoArea shown = { 0 };
    IMFMediaType_GetUINT64(type, &MF_MT_FRAME_SIZE, &size);
    IMFMediaType_GetUINT64(type, &MF_MT_FRAME_RATE, &rate);
    if (FAILED(IMFMediaType_GetBlob(type, &MF_MT_MINIMUM_DISPLAY_APERTURE, (UINT8 *)&shown, sizeof shown, NULL)))
        shown = (MFVideoArea){ .Area = { (LONG)(size >> 32), (LONG)(UINT32)size } };
    IMFMediaType_Release(type);
    coded_height = (int)(UINT32)size;
    cut_left = shown.OffsetX.value & ~1;
    cut_top = shown.OffsetY.value & ~1;
    struct video_about about = { .width = shown.Area.cx & ~1, .height = shown.Area.cy & ~1 };
    about.row = (size_t)about.width;
    about.rate = (UINT32)rate ? (double)(rate >> 32) / (double)(UINT32)rate : 0;
    if (about.width < 2 || about.height < 2) return fail("it does not say how large its pictures are", S_OK);
    if (about.rate <= 0) return fail("it does not say how many frames a second it has", S_OK);
    if (!found.width) { found = about; return true; }
    if (about.width != found.width || about.height != found.height) return fail("its pictures change their size", S_OK);
    return true;
}

/* The whole file, in memory: a disk may halt for seconds, and the picture is not to halt with it. The memory goes with the stream. */
static bool read_whole(IStream **stream)
{
    HANDLE file = CreateFileW(file_path, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (file == INVALID_HANDLE_VALUE) return fail("Windows cannot open it", HRESULT_FROM_WIN32(GetLastError()));
    LARGE_INTEGER size = { 0 };
    GetFileSizeEx(file, &size);
    HGLOBAL memory = size.QuadPart && !size.HighPart ? GlobalAlloc(GMEM_MOVEABLE, (SIZE_T)size.QuadPart) : NULL;    /* a stream over memory holds no more than 4 GB */
    uint8_t *bytes = memory ? GlobalLock(memory) : NULL;
    DWORD done = 0;
    bool read = bytes && ReadFile(file, bytes, size.LowPart, &done, NULL) && done == size.LowPart;
    if (bytes) GlobalUnlock(memory);
    CloseHandle(file);
    if (!read || FAILED(CreateStreamOnHGlobal(memory, TRUE, stream))) {
        if (memory) GlobalFree(memory);
        return fail(!size.QuadPart ? "it is empty" : memory ? "Windows cannot read it" : "there is not enough memory for it", S_OK);
    }
    IStream_SetSize(*stream, (ULARGE_INTEGER){ .QuadPart = (ULONGLONG)size.QuadPart });    /* the memory can be a few bytes larger */
    return true;
}

static bool open_reader(void)
{
    IStream *stream;
    IMFByteStream *bytes;
    if (!read_whole(&stream)) return false;
    HRESULT result = MFCreateMFByteStreamOnStreamEx((IUnknown *)stream, &bytes);
    IStream_Release(stream);
    if (SUCCEEDED(result)) {
        result = MFCreateSourceReaderFromByteStream(bytes, NULL, &reader);
        IMFByteStream_Release(bytes);
    }
    if (FAILED(result)) return fail("it is no video that Windows can read", result);
    IMFSourceReader_SetStreamSelection(reader, (DWORD)MF_SOURCE_READER_ALL_STREAMS, FALSE);
    result = IMFSourceReader_SetStreamSelection(reader, (DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, TRUE);
    if (FAILED(result)) return fail("there are no moving pictures in it", result);
    IMFMediaType *wanted;
    result = MFCreateMediaType(&wanted);
    if (FAILED(result)) return fail("Windows cannot decode it", result);
    IMFMediaType_SetGUID(wanted, &MF_MT_MAJOR_TYPE, &MFMediaType_Video);
    IMFMediaType_SetGUID(wanted, &MF_MT_SUBTYPE, &MFVideoFormat_NV12);
    result = IMFSourceReader_SetCurrentMediaType(reader, (DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, NULL, wanted);
    IMFMediaType_Release(wanted);
    if (FAILED(result)) return fail("Windows cannot decode it", result);
    PROPVARIANT whole;
    if (SUCCEEDED(IMFSourceReader_GetPresentationAttribute(reader, (DWORD)MF_SOURCE_READER_MEDIASOURCE, &MF_PD_DURATION, &whole)))
        lasts = (LONGLONG)whole.uhVal.QuadPart;
    return read_layout();
}

enum came { CAME, ENDED, BROKEN };
static enum came read_frame(IMFSample **sample, LONGLONG *at)
{
    for (*sample = NULL; !*sample;) {
        DWORD stream, flags = 0;
        HRESULT result = IMFSourceReader_ReadSample(reader, (DWORD)MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0, &stream, &flags, at, sample);
        if (FAILED(result) || flags & MF_SOURCE_READERF_ERROR) {
            if (*sample) IMFSample_Release(*sample);
            fail("it cannot be decoded to its end", FAILED(result) ? result : E_FAIL);
            return BROKEN;
        }
        if (flags & MF_SOURCE_READERF_CURRENTMEDIATYPECHANGED && !read_layout()) {
            if (*sample) IMFSample_Release(*sample);
            return BROKEN;
        }
        if (flags & MF_SOURCE_READERF_ENDOFSTREAM && !*sample) return ENDED;
    }
    return CAME;
}

static void copy_rows(uint8_t *to, const uint8_t *from, LONG pitch)
{
    for (int y = 0; y < found.height; y++) memcpy(to + y * found.row, from + (ptrdiff_t)(cut_top + y) * pitch + cut_left, (size_t)found.width);
    to += found.height * found.row;
    from += (ptrdiff_t)coded_height * pitch;
    for (int y = 0; y < found.height / 2; y++) memcpy(to + y * found.row, from + (ptrdiff_t)(cut_top / 2 + y) * pitch + cut_left, (size_t)found.width);
}

static bool copy_frame(IMFSample *sample, uint8_t *to)
{
    IMFMediaBuffer *buffer;
    IMF2DBuffer *flat;
    BYTE *from;
    LONG pitch;
    HRESULT result = IMFSample_ConvertToContiguousBuffer(sample, &buffer);
    if (FAILED(result)) return fail("a decoded frame cannot be read", result);
    result = IMFMediaBuffer_QueryInterface(buffer, &IID_IMF2DBuffer, (void **)&flat);
    if (SUCCEEDED(result)) {
        result = IMF2DBuffer_Lock2D(flat, &from, &pitch);
        if (SUCCEEDED(result)) {
            copy_rows(to, from, pitch);
            IMF2DBuffer_Unlock2D(flat);
        }
        IMF2DBuffer_Release(flat);
    }
    IMFMediaBuffer_Release(buffer);
    return SUCCEEDED(result) || fail("a decoded frame cannot be read", result);
}

/* Keeps a frame under every number from first to last that is wanted. */
static bool keep(IMFSample *sample, int first, int last)
{
    AcquireSRWLockExclusive(&lock);
    struct wanted w = all_wanted();
    for (int number = first; number <= last; number++) {
        if (!is_wanted(&w, number) || slot_of(number) >= 0) continue;
        int free = 0;
        while (slots[free].number >= 0 && is_wanted(&w, slots[free].number)) free++;    /* there always is one, as this one has none yet */
        slots[free].number = -1;
        ReleaseSRWLockExclusive(&lock);
        if (!slots[free].bytes && (slots[free].bytes = malloc(found.row * found.height * 3 / 2)) == NULL) return fail("there is not enough memory for its frames", S_OK);
        if (!copy_frame(sample, slots[free].bytes)) return false;
        AcquireSRWLockExclusive(&lock);
        slots[free].number = number;
        WakeAllConditionVariable(&frame_came);
        w = all_wanted();
    }
    ReleaseSRWLockExclusive(&lock);
    return true;
}

static void forget_before(void)
{
    if (before) IMFSample_Release(before);
    before = NULL;
}

static void end_reached(int count)
{
    AcquireSRWLockExclusive(&lock);
    frame_count = count;
    ReleaseSRWLockExclusive(&lock);
    WakeAllConditionVariable(&frame_came);
}

static LONGLONG time_of(int number) { return began_at + (LONGLONG)((double)number / found.rate * (double)SECOND); }

/* Reads the next frame, and keeps it if it is wanted; and the one before it for all that are left out between the two.
 * target: the one that this is for. Sets landed to false if it is behind that already. */
static bool go_on(int target, bool *landed)
{
    IMFSample *sample;
    LONGLONG at;
    enum came came = read_frame(&sample, &at);
    if (came == BROKEN) return false;
    if (came == ENDED) {
        if (next_number <= 0) *landed = false;
        else end_reached(next_number);
        next_number = -1;
        forget_before();
        return true;
    }
    int number = max(0, (int)floor((double)(at - began_at) * found.rate / (double)SECOND + 0.5));
    if (next_number < 0 && number > target) {
        *landed = false;
        IMFSample_Release(sample);
        return true;
    }
    bool good = (!before || keep(before, next_number, number - 1)) && keep(sample, number, number);
    next_number = max(next_number, number + 1);
    forget_before();
    before = sample;
    return good;
}

/* Windows goes to the key frame before a moment. Where that comes out behind the frame that is meant, or at no frame at all, it is tried from further before. */
static bool jump_to(int target)
{
    LONGLONG to = time_of(target);
    jumped_to = target;
    forget_before();
    if (lasts) to = min(to, lasts);
    for (LONGLONG earlier = 0;; earlier = earlier ? 2 * earlier : SECOND) {
        PROPVARIANT position = { .vt = VT_I8, .hVal.QuadPart = max(0, to - earlier) };
        HRESULT result = IMFSourceReader_SetCurrentPosition(reader, &GUID_NULL, &position);
        if (FAILED(result)) return fail("one cannot jump in it", result);
        bool landed = true, from_beginning = !position.hVal.QuadPart;
        next_number = from_beginning ? 0 : -1;
        if (!go_on(target, &landed)) return false;
        if (landed) return true;
        if (from_beginning) return fail("it has no frames", S_OK);
    }
}

static void decode(void)
{
    AcquireSRWLockExclusive(&lock);
    while (!closing && !failed) {
        struct wanted w = all_wanted();
        int target = wish.resting ? -1 : next_to_decode(&w);
        if (target < 0) { SleepConditionVariableSRW(&wish_changed, &lock, INFINITE, 0); continue; }
        ReleaseSRWLockExclusive(&lock);
        /* So little further on, a jump would hardly be faster, and perhaps come out where the decoder has been already. */
        bool near_enough = next_number >= 0 && target >= next_number && target <= max(next_number, jumped_to) + MOST_AHEAD, landed = true;
        if (near_enough) go_on(target, &landed);
        else jump_to(target);
        AcquireSRWLockExclusive(&lock);
    }
    ReleaseSRWLockExclusive(&lock);
}

/* The first frame says from when on the times count, and that the others can be decoded. */
static bool take_first(void)
{
    IMFSample *sample;
    enum came came = read_frame(&sample, &began_at);
    if (came == BROKEN) return false;
    if (came == ENDED) return fail("it has no frames", S_OK);
    next_number = 1;
    before = sample;
    return keep(sample, 0, 0);
}

static unsigned __stdcall run(void *unused)
{
    (void)unused;
    HRESULT com = CoInitializeEx(NULL, COINIT_MULTITHREADED), started = MFStartup(MF_VERSION, MFSTARTUP_LITE);
    if (FAILED(started)) fail("Windows cannot decode videos", started);
    else if (open_reader() && take_first()) {
        AcquireSRWLockExclusive(&lock);
        opened = true;
        ReleaseSRWLockExclusive(&lock);
        WakeAllConditionVariable(&frame_came);
        decode();
    }
    forget_before();
    if (reader) IMFSourceReader_Release(reader);
    if (SUCCEEDED(started)) MFShutdown();
    if (SUCCEEDED(com)) CoUninitialize();
    return 0;
}

/* ---- For the thread that draws ---- */

bool video_file_open(const wchar_t *path, struct video_about *about, char why[REASON_ROOM])
{
    for (int i = 0; i < SLOTS; i++) slots[i].number = -1;
    frame_count = INT_MAX;
    file_path = _wcsdup(path);
    thread = (HANDLE)_beginthreadex(NULL, 0, run, NULL, 0, NULL);
    if (!thread) report_stop("Windows could not start a thread.");
    AcquireSRWLockExclusive(&lock);
    while (!opened && !failed) SleepConditionVariableSRW(&frame_came, &lock, INFINITE, 0);
    bool good = !failed;
    *about = found;
    strcpy_s(why, REASON_ROOM, reason);
    ReleaseSRWLockExclusive(&lock);
    return good;
}

void video_file_close(void)
{
    if (!thread) return;
    AcquireSRWLockExclusive(&lock);
    closing = true;
    ReleaseSRWLockExclusive(&lock);
    WakeAllConditionVariable(&wish_changed);
    WaitForSingleObject(thread, INFINITE);
    CloseHandle(thread);
    thread = NULL;
    for (int i = 0; i < SLOTS; i++) free(slots[i].bytes);
    free(file_path);
}

struct video_frame video_file_take(int number, struct video_repeated repeated, char why[REASON_ROOM])
{
    struct video_frame frame = { 0 };
    AcquireSRWLockExclusive(&lock);
    wish.number = max(0, number);
    wish.repeated = repeated;
    wish.resting = false;
    WakeAllConditionVariable(&wish_changed);
    int slot;
    while (frame.number = min(wish.number, frame_count - 1), slot = slot_of(frame.number), slot < 0 && !failed) {
        frame.waited = true;
        SleepConditionVariableSRW(&frame_came, &lock, INFINITE, 0);
    }
    if (slot < 0) strcpy_s(why, REASON_ROOM, reason);
    else frame.bytes = slots[slot].bytes;    /* also if decoding failed further ahead: up to there all is well */
    ReleaseSRWLockExclusive(&lock);
    return frame;
}

void video_file_rest(void)
{
    AcquireSRWLockExclusive(&lock);
    wish.resting = true;
    ReleaseSRWLockExclusive(&lock);
}
