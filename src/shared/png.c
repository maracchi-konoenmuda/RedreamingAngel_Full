/* png.c: has Windows write a picture as a .png.
 * In:     a file's path, and the picture: red, green, blue and one byte more of each pixel, line by line from the top
 * Out:    the file, or what Windows says is wrong
 * Test:   tests/5_play/test_screenshot.c */
#define COBJMACROS
#include "png.h"
#include <stdlib.h>
#include <wincodec.h>

#pragma comment(lib, "ole32.lib")            /* here, so that every program that has the shared files gets them */
#pragma comment(lib, "windowscodecs.lib")

HRESULT png_write(const wchar_t *path, const unsigned char *pixels, int width, int height, UINT row_bytes)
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
