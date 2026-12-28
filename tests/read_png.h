/* read_png.h: reads a .png by Windows, as any other program would.
 * In:     a file
 * Out:    its pixels: blue, green and red of each, the top row first; NULL if it cannot be read. Free them. COM has to be there */
#pragma once
#define COBJMACROS
#include <windows.h>
#include <wincodec.h>
#include <stdlib.h>
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")

static unsigned char *read_png(const wchar_t *path, int *wide, int *high)
{
    IWICImagingFactory *factory = NULL;
    IWICBitmapDecoder *decoder = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    IWICBitmapSource *plain = NULL;
    GUID kind = { 0 };
    UINT width = 0, height = 0;
    unsigned char *pixels = NULL;
    if (SUCCEEDED(CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&factory))
        && SUCCEEDED(IWICImagingFactory_CreateDecoderFromFilename(factory, path, NULL, GENERIC_READ, WICDecodeMetadataCacheOnLoad, &decoder))
        && SUCCEEDED(IWICBitmapDecoder_GetContainerFormat(decoder, &kind)) && IsEqualGUID(&kind, &GUID_ContainerFormatPng)
        && SUCCEEDED(IWICBitmapDecoder_GetFrame(decoder, 0, &frame))
        && SUCCEEDED(WICConvertBitmapSource(&GUID_WICPixelFormat24bppBGR, (IWICBitmapSource *)frame, &plain))
        && SUCCEEDED(IWICBitmapSource_GetSize(plain, &width, &height))) {
        pixels = calloc((size_t)width * height, 3);
        if (pixels && FAILED(IWICBitmapSource_CopyPixels(plain, NULL, width * 3, width * height * 3, pixels))) { free(pixels); pixels = NULL; }
        *wide = (int)width;
        *high = (int)height;
    }
    if (plain) IWICBitmapSource_Release(plain);
    if (frame) IWICBitmapFrameDecode_Release(frame);
    if (decoder) IWICBitmapDecoder_Release(decoder);
    if (factory) IWICImagingFactory_Release(factory);
    return pixels;
}
