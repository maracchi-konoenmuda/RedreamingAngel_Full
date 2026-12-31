/* made_up_maps.h: made-up depth and facing maps, written by Windows as any other program would.
 * In:     the value of each pixel
 * Out:    a .png of 16 bits of grey, or of 8 bits each of red, green and blue. COM has to be there */
#pragma once
#define COBJMACROS
#include "../6_check/made_up_studio.h"
#include <wincodec.h>
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")

static void write_map(const wchar_t *path, const void *pixels, int wide, int high, const WICPixelFormatGUID *as, int each)    /* each: bytes of a pixel */
{
    IWICImagingFactory *factory = NULL;
    IWICStream *stream = NULL;
    IWICBitmapEncoder *encoder = NULL;
    IWICBitmapFrameEncode *frame = NULL;
    WICPixelFormatGUID format = *as;
    if (FAILED(CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&factory))
        || FAILED(IWICImagingFactory_CreateStream(factory, &stream)) || FAILED(IWICStream_InitializeFromFilename(stream, path, GENERIC_WRITE))
        || FAILED(IWICImagingFactory_CreateEncoder(factory, &GUID_ContainerFormatPng, NULL, &encoder)) || FAILED(IWICBitmapEncoder_Initialize(encoder, (IStream *)stream, WICBitmapEncoderNoCache))
        || FAILED(IWICBitmapEncoder_CreateNewFrame(encoder, &frame, NULL)) || FAILED(IWICBitmapFrameEncode_Initialize(frame, NULL)) || FAILED(IWICBitmapFrameEncode_SetSize(frame, wide, high))
        || FAILED(IWICBitmapFrameEncode_SetPixelFormat(frame, &format)) || !IsEqualGUID(&format, as)
        || FAILED(IWICBitmapFrameEncode_WritePixels(frame, high, wide * each, wide * high * each, (BYTE *)pixels))
        || FAILED(IWICBitmapFrameEncode_Commit(frame)) || FAILED(IWICBitmapEncoder_Commit(encoder))) { printf("cannot write %ls\n", path); exit(1); }
    IWICBitmapFrameEncode_Release(frame);
    IWICBitmapEncoder_Release(encoder);
    IWICStream_Release(stream);
    IWICImagingFactory_Release(factory);
}
static void write_depth(const wchar_t *path, const uint16_t *pixels, int wide, int high) { write_map(path, pixels, wide, high, &GUID_WICPixelFormat16bppGray, 2); }
static void write_facing(const wchar_t *path, const uint8_t *blue_green_red, int wide, int high) { write_map(path, blue_green_red, wide, high, &GUID_WICPixelFormat24bppBGR, 3); }
