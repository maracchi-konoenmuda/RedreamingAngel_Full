/* test_screenshot.c: saves screenshots with F12, reads them back, and looks at what they show, what they are called and what is said of them.
 * In:     build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define COBJMACROS
#include "hidden_viewer.h"
#include <wincodec.h>
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")

static int there(const char *name)    /* in the last run's folder */
{
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%hs", place, name);
    return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES;
}

static void clear(const char *run)    /* what an earlier run of this test saved */
{
    wchar_t all[MAX_PATH], path[MAX_PATH];
    WIN32_FIND_DATAW found;
    swprintf_s(all, MAX_PATH, L"build\\tests\\%hs\\*.png", run);
    HANDLE search = FindFirstFileW(all, &found);
    if (search == INVALID_HANDLE_VALUE) return;
    do {
        swprintf_s(path, MAX_PATH, L"build\\tests\\%hs\\%s", run, found.cFileName);
        DeleteFileW(path);
    } while (FindNextFileW(search, &found));
    FindClose(search);
}

static struct picture open_screenshot(const char *name)    /* read by Windows, as any other program would */
{
    struct picture p = { 0 };
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%hs", place, name);
    IWICImagingFactory *factory = NULL;
    IWICBitmapDecoder *decoder = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    IWICBitmapSource *plain = NULL;
    GUID kind = { 0 };
    UINT width = 0, height = 0;
    if (SUCCEEDED(CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&factory))
        && SUCCEEDED(IWICImagingFactory_CreateDecoderFromFilename(factory, path, NULL, GENERIC_READ, WICDecodeMetadataCacheOnLoad, &decoder))
        && SUCCEEDED(IWICBitmapDecoder_GetContainerFormat(decoder, &kind)) && IsEqualGUID(&kind, &GUID_ContainerFormatPng)
        && SUCCEEDED(IWICBitmapDecoder_GetFrame(decoder, 0, &frame))
        && SUCCEEDED(WICConvertBitmapSource(&GUID_WICPixelFormat24bppBGR, (IWICBitmapSource *)frame, &plain))
        && SUCCEEDED(IWICBitmapSource_GetSize(plain, &width, &height))) {
        p.pixels = calloc((size_t)width * height, 3);
        if (p.pixels && FAILED(IWICBitmapSource_CopyPixels(plain, NULL, width * 3, width * height * 3, p.pixels))) { free(p.pixels); p.pixels = NULL; }
        p.width = (int)width;
        p.height = (int)height;
    }
    if (plain) IWICBitmapSource_Release(plain);
    if (frame) IWICBitmapFrameDecode_Release(frame);
    if (decoder) IWICBitmapDecoder_Release(decoder);
    if (factory) IWICImagingFactory_Release(factory);
    check(p.pixels != NULL, "the screenshot is a .png that can be read");
    if (!p.pixels) { printf("not read: %s\n", name); finish(); exit(1); }
    return p;
}

static RECT difference(const struct picture *a, const struct picture *b)
{
    RECT r = { a->width, a->height, 0, 0 };
    for (int y = 0; y < a->height; y++)
        for (int x = 0; x < a->width; x++)
            if (memcmp(pixel(a, x, y), pixel(b, x, y), 3)) r = (RECT){ min(r.left, x), min(r.top, y), max(r.right, x + 1), max(r.bottom, y + 1) };
    return r;
}

static int light_in(const struct picture *p, RECT r)
{
    int count = 0;
    for (int y = r.top; y < r.bottom; y++) for (int x = r.left; x < r.right; x++) count += pixel(p, x, y)[1] > 150;
    return count;
}

/* 1.85 s is 1.35 s after the first bar began: beats are 0.5 s long, so it is the third beat of bar 1, and frame 111. */
static const char SAVED[] = "Made up 0-01.85 One.png";

static void what_it_shows(const wchar_t *data)
{
    clear("screenshot");
    show("screenshot", data, "0 key F6\n1.85 drag left -100 30\n1.85 write\n1.85 picture seen\n1.85 key F12\n1.85 picture after\n5.5 picture later\n9 picture gone\n");
    check(there(SAVED), "F12 saves a picture that is named after the dance, the time and the section");
    struct picture saved = open_screenshot(SAVED), seen = open_picture("seen"), after = open_picture("after");
    check(saved.width == seen.width && saved.height == seen.height, "as large as the window");
    RECT corner = difference(&saved, &seen);
    check(corner.right > corner.left && corner.right < 450 && corner.bottom < 220, "it shows what is seen, and a corner more");
    check(light_in(&saved, corner) > 500, "in which something is written");
    const char *says = nth_shown("screenshot says ", 0);
    check(says && strstr(says, "Made up | 0:01.85, frame 111 | One | Bar 1, beat 3 | "), "the dance, time, frame, section, bar and beat");
    struct seen_camera c = camera_written(0);
    double x = 0, z = 0, y = 0;
    says = says ? strstr(says, "Camera at ") : NULL;
    check(says && sscanf(says, "Camera at right %lf, front %lf, %lf m high", &x, &z, &y) == 3
          && fabs(c.eye[0] + x) < 0.006 && fabs(c.eye[2] - z) < 0.006 && fabs(c.eye[1] - y) < 0.006 && x > 1, "and where the camera is, in the stage's own numbers");
    RECT notice = difference(&after, &seen);
    check(notice.right > notice.left && notice.bottom < 220 && light_in(&after, notice) > 500, "the window says for a moment where it was saved");
    check(strstr(shown, "notice Saved: Made up 0-01.85 One.png in ") != NULL, "by name and folder");
    struct picture gone = open_picture("gone");
    check(!light_in(&gone, (RECT){ 14, 14, 300, 200 }), "and no longer than that");
}

/* The camera begins straight before the middle, looking at it. A drag to one side and back leaves it there but for what rounding does. */
static void in_the_middle(const wchar_t *data)
{
    clear("screenshot-middle");
    show("screenshot-middle", data, "0 key F12\n0 picture a\n0 drag left 37 0\n0 drag left -37 0\n0 key F12\n0 picture b\n0 drag left 100 0\n0 key F12\n0 picture c\n");
    for (int i = 0; i < 2; i++) {
        const char *says = nth_shown("screenshot says ", i);
        check(says && strstr(says, "Camera at 0.00, front ") && strstr(says, "Looks at 0.00, 0.00, 1.00 m high"), "exactly in the middle there is no side to name");
    }
    const char *says = nth_shown("screenshot says ", 2);
    check(says && (strstr(says, "Camera at left ") || strstr(says, "Camera at right ")), "beside it there is");
}

static void sizes(const wchar_t *data)
{
    static const int SIZES[][2] = { { 260, 220 }, { 320, 240 }, { 640, 360 }, { 1920, 1080 }, { 3840, 2160 } };
    for (int i = 0; i < _countof(SIZES); i++) {
        char script[256];
        clear("screenshot-sizes");
        sprintf_s(script, sizeof script, "0 size %d %d\n0 key F6\n1.85 picture seen\n1.85 key F12\n", SIZES[i][0], SIZES[i][1]);
        show("screenshot-sizes", data, script);
        struct picture saved = open_screenshot(SAVED), seen = open_picture("seen");
        RECT corner = difference(&saved, &seen);
        double line = (corner.bottom - corner.top) / 6.0;    /* pixels; of 6 lines, with the edges */
        check(corner.right < saved.width && corner.bottom < saved.height - 40, "at every size of the window, all of the corner's text is in the picture");
        check(line >= 13 && line >= saved.height / 60.0, "and large enough to be read");
    }
}

static void names(const wchar_t *data)
{
    clear("screenshot-names");
    show("screenshot-names", data, "0 key F12\n0 picture a\n0 key F12\n0 picture b\n0 key F6\n1.85 key F12\n1.85 picture c\n1.85 drag left 100 0\n1.85 key F12\n1.85 picture d\n1.85 key F12\n");
    check(there("Made up 0-00.00 no section.png") && there("Made up 0-00.00 no section (2).png"), "outside of the sections the name says so");
    check(there(SAVED) && there("Made up 0-01.85 One (2).png") && there("Made up 0-01.85 One (3).png"), "each gets a name of its own");
    struct picture first = open_screenshot(SAVED), second = open_screenshot("Made up 0-01.85 One (2).png");
    check(!same_picture(&first, &second), "and none is written over");
    struct picture third = open_screenshot("Made up 0-01.85 One (3).png");
    check(same_picture(&second, &third), "what the window said of the one before is not in it");
}

static void bare(const wchar_t *data)
{
    clear("screenshot-bare");
    show("screenshot-bare", data, "0 key F6\n1.85 key H\n1.85 picture seen\n1.85 key F12\n1.85 picture after\n9 write\n");
    struct picture saved = open_screenshot(SAVED), seen = open_picture("seen"), after = open_picture("after");
    check(same_picture(&saved, &seen), "with markings hidden, nothing is written in it");
    check(!same_picture(&after, &seen), "but the window still says where it was saved");
}

/* Asked for in the same moment as a jump, so it too has to wait for the video's frame. */
static void beside_the_video(const wchar_t *data)
{
    static const char BEGINNING[] = "Made up 0-00.00 no section.png";
    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\%s", data, REHEARSAL);
    write_a_video(path, &(struct made_up_video){ .width = 320, .height = 180, .frames = 150, .rate = 60 });
    clear("screenshot-video");
    with_video = 1;
    show("screenshot-video", data, "0 key F6\n0 key H\n1.85 key F12\n1.85 picture seen\n1.9 key F6\n1.9 key F12\n1.9 picture beginning\n1.9 key F5\n1.9 picture hidden\n");
    with_video = 0;
    struct picture saved = open_screenshot(SAVED), seen = open_picture("seen"), first = open_screenshot(BEGINNING), beginning = open_picture("beginning"), hidden = open_picture("hidden");
    /* What the window says of a screenshot lies over the window alone, along its upper edge: above video and dancers. */
    RECT a = difference(&saved, &seen), b = difference(&first, &beginning);
    check(a.bottom < 100 && b.bottom < 100, "beside the rehearsal video it shows what is seen, also right after a jump");
    RECT other = difference(&saved, &first);
    check(other.left < 640 && other.bottom > 300 && !same_picture(&beginning, &hidden), "and the video in it");
}

/* A folder in which nothing new may be made, as Windows would refuse it on a disk that is not one's own. */
static void refused(const wchar_t *data)
{
    show("screenshot-refused", data, "0 write\n");
    clear("screenshot-refused");
    check(!system("icacls build\\tests\\screenshot-refused /deny *S-1-1-0:(WD) >nul"), "the folder can be closed");
    show("screenshot-refused", data, "0 key F12\n0 write\n");
    check(strstr(shown, "notice Not saved: Made up 0-00.00 no section.png in ") != NULL, "a folder that takes nothing is named, and the program goes on");
    check(strstr(shown, "\\build\\tests\\screenshot-refused Access is denied.") != NULL, "by its whole path, and why it took nothing");
    check(!there("Made up 0-00.00 no section.png"), "nothing is left behind");
    system("icacls build\\tests\\screenshot-refused /remove:d *S-1-1-0 >nul");
}

int main(void)
{
    if (FAILED(CoInitializeEx(NULL, COINIT_MULTITHREADED))) return 1;
    const wchar_t *data = made_up_data("screenshot");
    for (int who = 0; who < THREE; who++) write_character(data, who, 1, NO_FAULT);
    what_it_shows(data);
    in_the_middle(data);
    sizes(data);
    names(data);
    bare(data);
    beside_the_video(data);
    refused(data);
    return finish();
}
