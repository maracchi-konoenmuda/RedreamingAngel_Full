/* png.c: has Windows write a picture as a .png, and read one.
 * In:     a file's path, and the picture: red, green, blue and one byte more of each pixel, line by line from the top
 * Out:    the file, or the picture, or what Windows says is wrong
 * Test:   tests/5_play/test_screenshot.c */
#define COBJMACROS
#include "png.h"
#include <stdlib.h>
#include <wincodec.h>

#pragma comment(lib, "ole32.lib")            /* here, so that every program that has the shared files gets them */
#pragma comment(lib, "windowscodecs.lib")

static HRESULT write_picture(const wchar_t *path, const unsigned char *pixels, int width, int height, UINT row_bytes, bool with_cover)
{
    const WICPixelFormatGUID needed = with_cover ? GUID_WICPixelFormat32bppBGRA : GUID_WICPixelFormat24bppBGR;    /* every .png encoder takes both */
    const int bytes = with_cover ? 4 : 3;
    IWICImagingFactory *factory = NULL;
    IWICStream *stream = NULL;
    IWICBitmapEncoder *encoder = NULL;
    IWICBitmapFrameEncode *frame = NULL;
    WICPixelFormatGUID format = needed;
    UINT line_bytes = (UINT)width * bytes;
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
    if (SUCCEEDED(how) && !IsEqualGUID(&format, &needed)) how = E_UNEXPECTED;
    for (int y = 0; SUCCEEDED(how) && y < height; y++) {
        const unsigned char *from = pixels + (size_t)y * row_bytes;
        for (int x = 0; x < width; x++) for (int k = 0; k < bytes; k++) line[x * bytes + k] = from[x * 4 + (k < 3 ? 2 - k : k)];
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

HRESULT png_write(const wchar_t *path, const unsigned char *pixels, int width, int height, UINT row_bytes) { return write_picture(path, pixels, width, height, row_bytes, false); }
HRESULT png_write_layer(const wchar_t *path, const unsigned char *pixels, int width, int height, UINT row_bytes) { return write_picture(path, pixels, width, height, row_bytes, true); }

bool png_read(const wchar_t *path, rgba **pixels, int *wide, int *high, char why[REASON_ROOM])
{
    IWICImagingFactory *factory = NULL;
    IWICBitmapDecoder *decoder = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    IWICBitmapSource *plain = NULL;
    UINT width = 0, height = 0;
    HRESULT came = CoInitializeEx(NULL, COINIT_MULTITHREADED), how = CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&factory);
    *pixels = NULL;
    if (SUCCEEDED(how)) how = IWICImagingFactory_CreateDecoderFromFilename(factory, path, NULL, GENERIC_READ, WICDecodeMetadataCacheOnLoad, &decoder);
    if (SUCCEEDED(how)) how = IWICBitmapDecoder_GetFrame(decoder, 0, &frame);
    if (SUCCEEDED(how)) how = WICConvertBitmapSource(&GUID_WICPixelFormat32bppRGBA, (IWICBitmapSource *)frame, &plain);
    if (SUCCEEDED(how)) how = IWICBitmapSource_GetSize(plain, &width, &height);
    if (SUCCEEDED(how) && !(*pixels = malloc((size_t)width * height * sizeof **pixels))) how = E_OUTOFMEMORY;
    if (SUCCEEDED(how)) how = IWICBitmapSource_CopyPixels(plain, NULL, width * (UINT)sizeof **pixels, width * height * (UINT)sizeof **pixels, (uint8_t *)*pixels);
    if (plain) IWICBitmapSource_Release(plain);
    if (frame) IWICBitmapFrameDecode_Release(frame);
    if (decoder) IWICBitmapDecoder_Release(decoder);
    if (factory) IWICImagingFactory_Release(factory);
    if (SUCCEEDED(came)) CoUninitialize();
    *wide = (int)width; *high = (int)height;
    if (SUCCEEDED(how)) return true;
    free(*pixels);
    *pixels = NULL;
    return refuse(why, "%ls cannot be read as a picture (0x%08lx).", path, (unsigned long)how);
}
