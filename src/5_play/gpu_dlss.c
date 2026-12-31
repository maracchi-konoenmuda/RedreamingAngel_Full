/* gpu_dlss.c: NVIDIA's DLSS: makes a large, clean picture of a small, grainy one and of those before it.
 * In:     the pictures HANDED_LIGHT and so on of hall_layout.h, which programs of gpu_rays.h write; NVIDIA's kit, if the viewer was built with it
 * Out:    the large picture, as light; or in plain words why there is none
 * Test:   tests/5_play/test_hall_dlss.c
 *
 * The kit is never in this repo: build.cmd says where it is looked for, and without it all here is as if there were no DLSS. The program itself never calls what brings newer versions of DLSS, and has the kit
 * write nothing down. But NVIDIA's driver does ask its servers: whenever a program starts DLSS, it runs nvngx_update.exe, which looks there for newer versions. The kit names no way to switch that off. So nothing of the kit is
 * started before DLSS is first chosen. */
#include "gpu_dlss.h"
#include "gpu_inside.h"
#include "hall_layout.h"

static const struct { const wchar_t *name; bool cleans; } WAYS[DLSS_WAYS] = {
    [DLSS_NOT] = { L"our own cleaning" },
    [DLSS_RAYS_FAST] = { L"DLSS Ray Reconstruction, Performance", true },
    [DLSS_RAYS_MORE] = { L"DLSS Ray Reconstruction, Performance, more samples", true },
    [DLSS_RAYS_FINE] = { L"DLSS Ray Reconstruction, Quality", true },
    [DLSS_LARGER_FAST] = { L"our own cleaning, enlarged by DLSS Super Resolution, Performance" },
};
const wchar_t *dlss_name(enum dlss_way way) { return WAYS[way].name; }
bool dlss_cleans(enum dlss_way way) { return WAYS[way].cleans; }

/* Halton's rows for 2 and 3: any few of them that follow each other are spread evenly over the pixel. */
static float spread(unsigned number, unsigned base)
{
    float sum = 0, part = 1;
    for (; number; number /= base) { part /= (float)base; sum += part * (float)(number % base); }
    return sum;
}
float2 dlss_aside(unsigned picture)
{
    enum { PLACES = 128 };                 /* then they begin again: the guides ask for 32 or more from half the width, and for Ray Reconstruction for still more */
    const unsigned number = picture % PLACES + 1;    /* the row's 0 is the corner of the pixel */
    return (float2){ spread(number, 2) - 0.5f, spread(number, 3) - 0.5f };
}

#ifndef WITH_DLSS
bool dlss_is_built_in(void) { return false; }
bool dlss_ready(ID3D12GraphicsCommandList *list, enum dlss_way way, UINT width, UINT height, int first, char why[REASON_ROOM])
{
    (void)list; (void)way; (void)width; (void)height; (void)first;
    return refuse(why, "This viewer was built without NVIDIA's kit.");
}
struct dlss_size dlss_size(void) { return (struct dlss_size){ 0 }; }
bool dlss_enlarge(ID3D12GraphicsCommandList *list, float2 aside, bool anew, char why[REASON_ROOM])
{
    (void)list; (void)aside; (void)anew;
    return refuse(why, "This viewer was built without NVIDIA's kit.");
}
void dlss_stop(void) { }
#else
#pragma warning(push, 0)                   /* the kit's own files */
#include <nvsdk_ngx.h>
#include <nvsdk_ngx_helpers.h>
#include <nvsdk_ngx_helpers_dlssd_d3d.h>
#pragma warning(pop)
#include <string.h>

/* Made up for this program: NVIDIA asks each to have one. It tells nothing of whoever uses it. */
#define PROGRAM_ID "1dffc942-bc40-4976-bb1e-de89caa86abe"
#define PROGRAM_VERSION "1.0"

static bool began;                         /* the kit has been started */
static NVSDK_NGX_Parameter *says;          /* what it can do here, and what it is asked for */
static NVSDK_NGX_Handle *feature;          /* what makes the large picture; NULL: nothing is made */
static struct { enum dlss_way way; UINT width, height; struct dlss_size from; ID3D12Resource *handed[HANDED_ALL], *large; } made;

bool dlss_is_built_in(void) { return true; }
struct dlss_size dlss_size(void) { return made.from; }

static bool did(NVSDK_NGX_Result result, const char *what, char why[REASON_ROOM])
{
    return NVSDK_NGX_SUCCEED(result) || refuse(why, "NVIDIA's DLSS could not %s: %ls (%08x).", what, GetNGXResultAsString(result), (unsigned)result);
}

static void NVSDK_CONV say_nothing(const char *message, NVSDK_NGX_Logging_Level level, NVSDK_NGX_Feature from) { (void)message; (void)level; (void)from; }

/* The library of that way has to lie beside the program, or the kit would look for one in other places, of whatever version. */
static bool is_beside(enum dlss_way way, wchar_t folder[MAX_PATH], char why[REASON_ROOM])
{
    const wchar_t *file = WAYS[way].cleans ? L"nvngx_dlssd.dll" : L"nvngx_dlss.dll";
    wchar_t path[MAX_PATH + 32];
    const DWORD length = GetModuleFileNameW(NULL, folder, MAX_PATH);
    wchar_t *end = length && length < MAX_PATH ? wcsrchr(folder, L'\\') : NULL;
    if (!end) return refuse(why, "Windows does not say where this program lies.");
    *end = 0;
    swprintf_s(path, _countof(path), L"%s\\%s", folder, file);
    return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES || refuse(why, "%ls is not beside the program.", file);
}

static bool begin(const wchar_t *folder, char why[REASON_ROOM])
{
    if (began) return true;
    wchar_t aside[MAX_PATH + 1];           /* the kit wants a folder that it may write to */
    if (!GetTempPathW(_countof(aside), aside)) return refuse(why, "Windows names no folder for what is only needed for a moment.");
    const NVSDK_NGX_FeatureCommonInfo about = {
        .PathListInfo = { &folder, 1 }, .LoggingInfo = { .LoggingCallback = say_nothing, .MinimumLoggingLevel = NVSDK_NGX_LOGGING_LEVEL_OFF, .DisableOtherLoggingSinks = true } };
    if (!did(NVSDK_NGX_D3D12_Init_with_ProjectID(PROGRAM_ID, NVSDK_NGX_ENGINE_TYPE_CUSTOM, PROGRAM_VERSION, aside, gpu.device, &about, NVSDK_NGX_Version_API), "start", why)) return false;
    if (!did(NVSDK_NGX_D3D12_GetCapabilityParameters(&says), "say what it can do here", why)) { NVSDK_NGX_D3D12_Shutdown1(gpu.device); return false; }
    began = true;
    return true;
}

static bool is_able(enum dlss_way way, char why[REASON_ROOM])
{
    int able = 0, old_driver = 0;
    const bool cleans = WAYS[way].cleans;
    NVSDK_NGX_Parameter_GetI(says, cleans ? NVSDK_NGX_Parameter_SuperSamplingDenoising_NeedsUpdatedDriver : NVSDK_NGX_Parameter_SuperSampling_NeedsUpdatedDriver, &old_driver);
    if (old_driver) return refuse(why, "It takes a newer driver of NVIDIA's.");
    NVSDK_NGX_Parameter_GetI(says, cleans ? NVSDK_NGX_Parameter_SuperSamplingDenoising_Available : NVSDK_NGX_Parameter_SuperSampling_Available, &able);
    return able || refuse(why, "This graphics card, or its driver, cannot do it. It takes an NVIDIA RTX card.");
}

static void let_go(void)
{
    if (feature) NVSDK_NGX_D3D12_ReleaseFeature(feature);
    feature = NULL;
    for (int i = 0; i < HANDED_ALL; i++) if (made.handed[i]) ID3D12Resource_Release(made.handed[i]);
    if (made.large) ID3D12Resource_Release(made.large);
    memset(&made, 0, sizeof made);
}

static bool make(ID3D12GraphicsCommandList *list, enum dlss_way way, UINT width, UINT height, char why[REASON_ROOM])
{
    const NVSDK_NGX_PerfQuality_Value quality = way == DLSS_RAYS_FINE ? NVSDK_NGX_PerfQuality_Value_MaxQuality : NVSDK_NGX_PerfQuality_Value_MaxPerf;
    const int light = NVSDK_NGX_DLSS_Feature_Flags_IsHDR | NVSDK_NGX_DLSS_Feature_Flags_MVLowRes;    /* it may be brighter than 1, and motion has a value for each pixel of the small picture */
    unsigned most_wide, most_high, least_wide, least_high;
    float sharpness;
    struct dlss_size from = { 0 };
    if (WAYS[way].cleans) {
        if (!did(NGX_DLSSD_GET_OPTIMAL_SETTINGS(says, width, height, quality, &from.width, &from.height, &most_wide, &most_high, &least_wide, &least_high, &sharpness), "say how large a picture it wants", why)) return false;
        NVSDK_NGX_DLSSD_Create_Params asked = {
            .InDenoiseMode = NVSDK_NGX_DLSS_Denoise_Mode_DLUnified, .InRoughnessMode = NVSDK_NGX_DLSS_Roughness_Mode_Packed, .InUseHWDepth = NVSDK_NGX_DLSS_Depth_Type_Linear,
            .InWidth = from.width, .InHeight = from.height, .InTargetWidth = width, .InTargetHeight = height, .InPerfQualityValue = quality, .InFeatureCreateFlags = light };
        if (!did(NGX_D3D12_CREATE_DLSSD_EXT(list, 1, 1, &feature, says, &asked), "be made ready", why)) return false;
    } else {
        if (!did(NGX_DLSS_GET_OPTIMAL_SETTINGS(says, width, height, quality, &from.width, &from.height, &most_wide, &most_high, &least_wide, &least_high, &sharpness), "say how large a picture it wants", why)) return false;
        NVSDK_NGX_DLSS_Create_Params asked = { .Feature = { from.width, from.height, width, height, quality },
            .InFeatureCreateFlags = light | NVSDK_NGX_DLSS_Feature_Flags_DepthInverted | NVSDK_NGX_DLSS_Feature_Flags_AutoExposure };
        if (!did(NGX_D3D12_CREATE_DLSS_EXT(list, 1, 1, &feature, says, &asked), "be made ready", why)) return false;
    }
    if (!from.width || !from.height) return refuse(why, "NVIDIA's DLSS makes no picture of %u by %u pixels.", width, height);
    made.from = from;
    return true;
}

bool dlss_ready(ID3D12GraphicsCommandList *list, enum dlss_way way, UINT width, UINT height, int first, char why[REASON_ROOM])
{
    static const DXGI_FORMAT FORMATS[HANDED_ALL] = { [HANDED_LIGHT] = DXGI_FORMAT_R16G16B16A16_FLOAT, [HANDED_DEPTH] = DXGI_FORMAT_R32_FLOAT, [HANDED_MOTION] = DXGI_FORMAT_R16G16_FLOAT,
        [HANDED_COLORS] = DXGI_FORMAT_R16G16B16A16_FLOAT, [HANDED_MIRRORED] = DXGI_FORMAT_R16G16B16A16_FLOAT, [HANDED_WAYS] = DXGI_FORMAT_R16G16B16A16_FLOAT, [HANDED_MIRRORED_MOTION] = DXGI_FORMAT_R16G16_FLOAT };
    if (feature && made.way == way && made.width == width && made.height == height) return true;
    wchar_t folder[MAX_PATH];
    if (!is_beside(way, folder, why) || !begin(folder, why) || !is_able(way, why)) return false;
    gpu_finish();                          /* the last picture may still be made with it */
    let_go();
    const bool goes = make(list, way, width, height, why);
    gpu_rays_begin();                      /* the kit sets things in the list for its own programs */
    if (!goes) { let_go(); return false; }
    made.way = way; made.width = width; made.height = height;
    for (int i = 0; i < HANDED_ALL; i++) made.handed[i] = gpu_rays_picture(first + i, FORMATS[i], made.from.width, made.from.height);
    made.large = gpu_rays_picture(first + HANDED_ALL, DXGI_FORMAT_R16G16B16A16_FLOAT, width, height);
    return true;
}

static void change_handed(ID3D12GraphicsCommandList *list, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
{
    for (int i = 0; i < HANDED_ALL; i++) gpu_change(list, made.handed[i], before, after);
}

bool dlss_enlarge(ID3D12GraphicsCommandList *list, float2 aside, bool anew, char why[REASON_ROOM])
{
    ID3D12Resource *const *handed = made.handed;
    const NVSDK_NGX_Dimensions whole = { made.from.width, made.from.height };
    NVSDK_NGX_Result result;
    change_handed(list, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    if (WAYS[made.way].cleans) {
        NVSDK_NGX_D3D12_DLSSD_Eval_Params asked = {
            .pInDiffuseAlbedo = handed[HANDED_COLORS], .pInSpecularAlbedo = handed[HANDED_MIRRORED], .pInNormals = handed[HANDED_WAYS], .pInColor = handed[HANDED_LIGHT], .pInOutput = made.large,
            .pInDepth = handed[HANDED_DEPTH], .pInMotionVectors = handed[HANDED_MOTION], .pInMotionVectorsReflections = handed[HANDED_MIRRORED_MOTION],
            .InJitterOffsetX = -aside.x, .InJitterOffsetY = -aside.y, .InRenderSubrectDimensions = whole, .InReset = anew, .InMVScaleX = 1, .InMVScaleY = 1 };
        result = NGX_D3D12_EVALUATE_DLSSD_EXT(list, feature, says, &asked);
    } else {
        NVSDK_NGX_D3D12_DLSS_Eval_Params asked = {
            .Feature = { .pInColor = handed[HANDED_LIGHT], .pInOutput = made.large }, .pInDepth = handed[HANDED_DEPTH], .pInMotionVectors = handed[HANDED_MOTION],
            .InJitterOffsetX = -aside.x, .InJitterOffsetY = -aside.y, .InRenderSubrectDimensions = whole, .InReset = anew, .InMVScaleX = 1, .InMVScaleY = 1 };
        result = NGX_D3D12_EVALUATE_DLSS_EXT(list, feature, says, &asked);
    }
    change_handed(list, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    gpu_rays_begin();
    gpu_rays_wrote();
    return did(result, "make a picture", why);
}

void dlss_stop(void)
{
    let_go();
    if (!began) return;
    NVSDK_NGX_D3D12_DestroyParameters(says);
    NVSDK_NGX_D3D12_Shutdown1(gpu.device);
    began = false;
}
#endif
