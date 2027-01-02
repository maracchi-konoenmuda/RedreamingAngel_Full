/* gpu_dlss.c: NVIDIA DLSS Ray Reconstruction: makes a large, clean picture of a small, grainy one and of those before it.
 * In:     the pictures HANDED_LIGHT and so on of hall_layout.h, which programs of gpu_rays.h write; NVIDIA's kit, if the viewer was built with it
 * Out:    the large picture, as light; or in plain words why there is none
 * Test:   tests/5_play/test_hall_dlss.c
 *
 * The kit is never in this repo: build.cmd says where it is looked for, and without it all here is as if there were no DLSS. The program itself never calls what brings newer versions of DLSS, and has the kit
 * write nothing down. But whenever a program starts DLSS, NVIDIA's driver runs nvngx_update.exe, which looks online for newer versions, and the kit names no way to switch that off. So nothing of the kit is started
 * before F9 first chooses DLSS. */
#include "gpu_dlss.h"
#include "gpu_inside.h"
#include "hall_layout.h"

const wchar_t *dlss_name(enum dlss_way way)
{
    static const wchar_t *const NAMES[DLSS_WAYS] = { [DLSS_NOT] = L"our own cleaning", [DLSS_FAST] = L"NVIDIA DLSS Ray Reconstruction, Performance", [DLSS_FINE] = L"NVIDIA DLSS Ray Reconstruction, Quality" };
    return NAMES[way];
}

/* Halton's rows for 2 and 3: any few of them that follow each other are spread evenly over the pixel. */
static float spread(unsigned number, unsigned base)
{
    float sum = 0, part = 1;
    for (; number; number /= base) { part /= (float)base; sum += part * (float)(number % base); }
    return sum;
}
float2 dlss_aside(unsigned picture)
{
    enum { PLACES = 128 };                 /* then they begin again: the guide of Super Resolution asks for 32 or more from half the width, and that of Ray Reconstruction for still more */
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
void dlss_let_go(void) { }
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

/* The library has to lie beside the program, or the kit would look for one in other places, of whatever version. */
static bool is_beside(wchar_t folder[MAX_PATH], char why[REASON_ROOM])
{
    static const wchar_t FILE[] = L"nvngx_dlssd.dll";
    wchar_t path[MAX_PATH + 32];
    const DWORD length = GetModuleFileNameW(NULL, folder, MAX_PATH);
    wchar_t *end = length && length < MAX_PATH ? wcsrchr(folder, L'\\') : NULL;
    if (!end) return refuse(why, "Windows does not say where this program lies.");
    *end = 0;
    swprintf_s(path, _countof(path), L"%s\\%s", folder, FILE);
    return GetFileAttributesW(path) != INVALID_FILE_ATTRIBUTES || refuse(why, "%ls is not beside the program.", FILE);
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

static bool is_able(char why[REASON_ROOM])
{
    int able = 0, old_driver = 0;
    NVSDK_NGX_Parameter_GetI(says, NVSDK_NGX_Parameter_SuperSamplingDenoising_NeedsUpdatedDriver, &old_driver);
    if (old_driver) return refuse(why, "It takes a newer driver of NVIDIA's.");
    NVSDK_NGX_Parameter_GetI(says, NVSDK_NGX_Parameter_SuperSamplingDenoising_Available, &able);
    return able || refuse(why, "This graphics card, or its driver, cannot do it. It takes an NVIDIA RTX card.");
}

void dlss_let_go(void)
{
    if (feature) NVSDK_NGX_D3D12_ReleaseFeature(feature);
    feature = NULL;
    for (int i = 0; i < HANDED_ALL; i++) if (made.handed[i]) ID3D12Resource_Release(made.handed[i]);
    if (made.large) ID3D12Resource_Release(made.large);
    memset(&made, 0, sizeof made);
}

static NVSDK_NGX_PerfQuality_Value quality_of(enum dlss_way way) { return way == DLSS_FINE ? NVSDK_NGX_PerfQuality_Value_MaxQuality : NVSDK_NGX_PerfQuality_Value_MaxPerf; }

static bool find_size(enum dlss_way way, UINT width, UINT height, char why[REASON_ROOM])
{
    unsigned most_wide, most_high, least_wide, least_high;
    float sharpness;
    struct dlss_size from = { 0 };
    if (!did(NGX_DLSSD_GET_OPTIMAL_SETTINGS(says, width, height, quality_of(way), &from.width, &from.height, &most_wide, &most_high, &least_wide, &least_high, &sharpness), "say how large a picture it wants", why)) return false;
    if (!from.width || !from.height) return refuse(why, "NVIDIA's DLSS makes no picture of %u by %u pixels.", width, height);
    made.way = way; made.width = width; made.height = height; made.from = from;
    return true;
}

static bool make_pictures(int first, char why[REASON_ROOM])
{
    static const DXGI_FORMAT FORMATS[HANDED_ALL] = { [HANDED_LIGHT] = DXGI_FORMAT_R16G16B16A16_FLOAT, [HANDED_DEPTH] = DXGI_FORMAT_R32_FLOAT, [HANDED_MOTION] = DXGI_FORMAT_R16G16_FLOAT,
        [HANDED_COLORS] = DXGI_FORMAT_R16G16B16A16_FLOAT, [HANDED_MIRRORED] = DXGI_FORMAT_R16G16B16A16_FLOAT, [HANDED_WAYS] = DXGI_FORMAT_R16G16B16A16_FLOAT, [HANDED_MIRRORED_MOTION] = DXGI_FORMAT_R16G16_FLOAT };
    for (int i = 0; i < HANDED_ALL; i++) made.handed[i] = gpu_rays_picture(first + i, FORMATS[i], made.from.width, made.from.height);
    made.large = gpu_rays_picture(first + HANDED_ALL, DXGI_FORMAT_R16G16B16A16_FLOAT, made.width, made.height);
    return gpu_had_all(why);
}

static bool make_feature(ID3D12GraphicsCommandList *list, char why[REASON_ROOM])
{
    if (!gpu_gives_turn(why)) return false;
    NVSDK_NGX_DLSSD_Create_Params asked = {
        .InDenoiseMode = NVSDK_NGX_DLSS_Denoise_Mode_DLUnified, .InRoughnessMode = NVSDK_NGX_DLSS_Roughness_Mode_Packed, .InUseHWDepth = NVSDK_NGX_DLSS_Depth_Type_Linear,
        .InWidth = made.from.width, .InHeight = made.from.height, .InTargetWidth = made.width, .InTargetHeight = made.height, .InPerfQualityValue = quality_of(made.way),
        .InFeatureCreateFlags = NVSDK_NGX_DLSS_Feature_Flags_IsHDR | NVSDK_NGX_DLSS_Feature_Flags_MVLowRes };    /* the light may be brighter than 1, and motion has a value for each pixel of the small picture */
    const bool goes = did(NGX_D3D12_CREATE_DLSSD_EXT(list, 1, 1, &feature, says, &asked), "be made ready", why);
    gpu_rays_begin();                      /* the kit sets things in the list for its own programs */
    return goes;
}

bool dlss_ready(ID3D12GraphicsCommandList *list, enum dlss_way way, UINT width, UINT height, int first, char why[REASON_ROOM])
{
    if (feature && made.way == way && made.width == width && made.height == height) return true;
    wchar_t folder[MAX_PATH];
    if (!is_beside(folder, why) || !begin(folder, why) || !is_able(why)) return false;
    gpu_finish();                          /* the last picture may still be made with it */
    dlss_let_go();
    if (find_size(way, width, height, why) && make_pictures(first, why) && make_feature(list, why)) return true;
    dlss_let_go();                         /* nothing in the list needs it: the feature came last */
    return false;
}

static void change_handed(ID3D12GraphicsCommandList *list, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
{
    for (int i = 0; i < HANDED_ALL; i++) gpu_change(list, made.handed[i], before, after);
}

bool dlss_enlarge(ID3D12GraphicsCommandList *list, float2 aside, bool anew, char why[REASON_ROOM])
{
    if (!gpu_gives_turn(why)) return false;
    ID3D12Resource *const *handed = made.handed;
    const NVSDK_NGX_Dimensions whole = { made.from.width, made.from.height };
    change_handed(list, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE);
    NVSDK_NGX_D3D12_DLSSD_Eval_Params asked = {
        .pInDiffuseAlbedo = handed[HANDED_COLORS], .pInSpecularAlbedo = handed[HANDED_MIRRORED], .pInNormals = handed[HANDED_WAYS], .pInColor = handed[HANDED_LIGHT], .pInOutput = made.large,
        .pInDepth = handed[HANDED_DEPTH], .pInMotionVectors = handed[HANDED_MOTION], .pInMotionVectorsReflections = handed[HANDED_MIRRORED_MOTION],
        .InJitterOffsetX = -aside.x, .InJitterOffsetY = -aside.y, .InRenderSubrectDimensions = whole, .InReset = anew, .InMVScaleX = 1, .InMVScaleY = 1 };
    const NVSDK_NGX_Result result = NGX_D3D12_EVALUATE_DLSSD_EXT(list, feature, says, &asked);
    change_handed(list, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE, D3D12_RESOURCE_STATE_UNORDERED_ACCESS);
    gpu_rays_begin();
    gpu_rays_wrote();
    return did(result, "make a picture", why);
}

void dlss_stop(void)
{
    dlss_let_go();
    if (!began) return;
    NVSDK_NGX_D3D12_DestroyParameters(says);
    NVSDK_NGX_D3D12_Shutdown1(gpu.device);
    began = false;
}
#endif
