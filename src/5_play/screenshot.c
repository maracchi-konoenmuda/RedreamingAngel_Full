/* screenshot.c: finds a name for the picture and has Windows write it as a .png.
 * In:     the moment of the dance, the camera, and the picture's pixels
 * Out:    the file, or in plain words why there is none
 * Test:   tests/5_play/test_screenshot.c */
#define COBJMACROS
#include "screenshot.h"
#include "timeline.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <wincodec.h>

enum { MOST_OF_A_NAME = 999 };             /* of the same moment; then something else is wrong */
enum { SIDE_ROOM = 24, PLACE_ROOM = 80 };  /* letters: "right 12.34", and two of these with a height; the rest is to spare */

static void section_name(const struct dance_text *text, double at, const wchar_t *otherwise, wchar_t name[TEXT_ROOM])
{
    struct count c = dance_text_count(text, at);
    if (c.section < 0 || !MultiByteToWideChar(CP_UTF8, 0, text->sections[c.section].name, -1, name, TEXT_ROOM)) wcscpy_s(name, TEXT_ROOM, otherwise);
}

static void dance_name(const struct dance_text *text, wchar_t name[TEXT_ROOM])
{
    if (!MultiByteToWideChar(CP_UTF8, 0, text->name, -1, name, TEXT_ROOM)) wcscpy_s(name, TEXT_ROOM, L"Dance");
}

/* As the numbers on the stage say it. What is in the middle once it is rounded has no side. */
static void side_in_words(float metres, const wchar_t *below, const wchar_t *above, wchar_t to[SIDE_ROOM])
{
    double rounded = round(fabs(metres) * 100) / 100;    /* to whole centimetres, as it is written */
    if (rounded == 0) wcscpy_s(to, SIDE_ROOM, L"0.00");
    else swprintf_s(to, SIDE_ROOM, L"%s %.2f", metres < 0 ? below : above, rounded);
}

static void place_in_words(const float p[3], wchar_t to[PLACE_ROOM])
{
    wchar_t beside[SIDE_ROOM], before[SIDE_ROOM];
    side_in_words(p[0], L"right", L"left", beside);    /* the audience sees +x at its left */
    side_in_words(p[2], L"back", L"front", before);
    swprintf_s(to, PLACE_ROOM, L"%s, %s, %.2f m high", beside, before, p[1]);
}

void screenshot_about(const struct dance_text *text, double at, const struct camera *camera, wchar_t about[ABOUT_ROOM])
{
    wchar_t dance[TEXT_ROOM], time[16], section[TEXT_ROOM], bar[40] = L"Outside of all bars", eye[PLACE_ROOM], target[PLACE_ROOM];
    struct count c = dance_text_count(text, at);
    dance_name(text, dance);
    time_in_words(at, time);
    section_name(text, at, L"Outside of all sections", section);
    if (c.bar) swprintf_s(bar, _countof(bar), L"Bar %d, beat %d", c.bar, c.beat);
    place_in_words(camera_look(camera).eye, eye);
    place_in_words(camera->target, target);
    _snwprintf_s(about, ABOUT_ROOM, _TRUNCATE, L"%s\n%s, frame %d\n%s\n%s\nCamera at %s\nLooks at %s", dance, time, dance_text_frame(at), section, bar, eye, target);
}

static HRESULT write_png(const wchar_t *path, const unsigned char *pixels, int width, int height, UINT row_bytes)
{
    IWICImagingFactory *factory = NULL;
    IWICStream *stream = NULL;
    IWICBitmapEncoder *encoder = NULL;
    IWICBitmapFrameEncode *frame = NULL;
    WICPixelFormatGUID format = GUID_WICPixelFormat24bppBGR;
    UINT line_bytes = (UINT)width * 3;
    unsigned char *line = malloc(line_bytes);
    HRESULT came = CoInitializeEx(NULL, COINIT_MULTITHREADED), how = line ? S_OK : E_OUTOFMEMORY;
    if (SUCCEEDED(how)) how = CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&factory);
    if (SUCCEEDED(how)) how = IWICImagingFactory_CreateStream(factory, &stream);
    if (SUCCEEDED(how)) how = IWICStream_InitializeFromFilename(stream, path, GENERIC_WRITE);
    if (SUCCEEDED(how)) how = IWICImagingFactory_CreateEncoder(factory, &GUID_ContainerFormatPng, NULL, &encoder);
    if (SUCCEEDED(how)) how = IWICBitmapEncoder_Initialize(encoder, (IStream *)stream, WICBitmapEncoderNoCache);
    if (SUCCEEDED(how)) how = IWICBitmapEncoder_CreateNewFrame(encoder, &frame, NULL);
    if (SUCCEEDED(how)) how = IWICBitmapFrameEncode_Initialize(frame, NULL);
    if (SUCCEEDED(how)) how = IWICBitmapFrameEncode_SetSize(frame, (UINT)width, (UINT)height);
    if (SUCCEEDED(how)) how = IWICBitmapFrameEncode_SetPixelFormat(frame, &format);
    if (SUCCEEDED(how) && !IsEqualGUID(&format, &GUID_WICPixelFormat24bppBGR)) how = E_UNEXPECTED;    /* every .png encoder takes it */
    for (int y = 0; SUCCEEDED(how) && y < height; y++) {
        const unsigned char *from = pixels + (size_t)y * row_bytes;
        for (int x = 0; x < width; x++) for (int color = 0; color < 3; color++) line[x * 3 + color] = from[x * 4 + 2 - color];
        how = IWICBitmapFrameEncode_WritePixels(frame, 1, line_bytes, line_bytes, line);
    }
    if (SUCCEEDED(how)) how = IWICBitmapFrameEncode_Commit(frame);
    if (SUCCEEDED(how)) how = IWICBitmapEncoder_Commit(encoder);
    if (frame) IWICBitmapFrameEncode_Release(frame);
    if (encoder) IWICBitmapEncoder_Release(encoder);
    if (stream) IWICStream_Release(stream);
    if (factory) IWICImagingFactory_Release(factory);
    if (SUCCEEDED(came)) CoUninitialize();
    free(line);
    return how;
}

/* Makes an empty file under the first name that is still free. Gives back 0, or what Windows says is wrong. */
static DWORD take_a_name(const wchar_t *folder, const struct dance_text *text, double at, wchar_t name[MAX_PATH], wchar_t path[MAX_PATH])
{
    wchar_t dance[TEXT_ROOM], time[16], section[TEXT_ROOM], plain[MAX_PATH];
    dance_name(text, dance);
    time_in_words(at, time);
    section_name(text, at, L"no section", section);
    swprintf_s(plain, _countof(plain), L"%s %s %s", dance, time, section);
    for (wchar_t *c = plain; *c; c++) if (*c < L' ' || wcschr(L"<>:\"/\\|?*", *c)) *c = L'-';    /* Windows takes none of these in a name */
    for (int nth = 1; nth <= MOST_OF_A_NAME; nth++) {
        if (nth == 1) swprintf_s(name, MAX_PATH, L"%s.png", plain);
        else swprintf_s(name, MAX_PATH, L"%s (%d).png", plain, nth);
        if (_snwprintf_s(path, MAX_PATH, _TRUNCATE, L"%s\\%s", folder, name) < 0) return ERROR_FILENAME_EXCED_RANGE;
        HANDLE file = CreateFileW(path, GENERIC_WRITE, 0, NULL, CREATE_NEW, FILE_ATTRIBUTE_NORMAL, NULL);
        if (file != INVALID_HANDLE_VALUE) { CloseHandle(file); return 0; }
        DWORD wrong = GetLastError();
        if (wrong != ERROR_FILE_EXISTS && wrong != ERROR_ALREADY_EXISTS) return wrong;
    }
    return ERROR_FILE_EXISTS;
}

bool screenshot_save(const wchar_t *folder, const struct dance_text *text, double at, const unsigned char *pixels, int width, int height, UINT row_bytes,
                     wchar_t said[SAID_ROOM])
{
    wchar_t name[MAX_PATH], path[MAX_PATH], why[256] = L"";
    DWORD wrong = 0;
    if (!CreateDirectoryW(folder, NULL) && GetLastError() != ERROR_ALREADY_EXISTS) {
        wrong = GetLastError();
        _snwprintf_s(said, SAID_ROOM, _TRUNCATE, L"Not saved: the folder %s cannot be made", folder);
    } else {
        wrong = take_a_name(folder, text, at, name, path);
        if (!wrong) {
            HRESULT how = write_png(path, pixels, width, height, row_bytes);
            if (FAILED(how)) {
                wrong = (DWORD)how;
                DeleteFileW(path);    /* half a picture is none */
            }
        }
        _snwprintf_s(said, SAID_ROOM, _TRUNCATE, L"%s: %s\nin %s", wrong ? L"Not saved" : L"Saved", name, folder);
    }
    if (!wrong) return true;
    FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, wrong, MAKELANGID(LANG_ENGLISH, SUBLANG_ENGLISH_US), why, _countof(why), NULL);
    if (!why[0]) FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, wrong, 0, why, _countof(why), NULL);
    why[wcscspn(why, L"\r\n")] = 0;
    size_t used = wcslen(said);
    if (why[0]) _snwprintf_s(said + used, SAID_ROOM - used, _TRUNCATE, L"\n%s", why);
    else _snwprintf_s(said + used, SAID_ROOM - used, _TRUNCATE, L"\nWindows calls the reason %08lX.", wrong);
    return false;
}
