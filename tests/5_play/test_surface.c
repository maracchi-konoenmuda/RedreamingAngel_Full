/* test_surface.c: the finer surface on the graphics card: the shaders say of made-up triangles what src/shared/round.h says, and the viewer draws a made-up ball round, or as in the game after F8.
 * In:     src/5_play/surface.hlsl, which is compiled here for the processor's own Direct3D 11 (WARP); src/shared/finer.c; build/RedreamingAngel.exe
 * Out:    what was wrong; ends with 1 if anything was */
#define COBJMACROS
#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include "../../src/shared/finer.c"
#include "../../src/shared/finer_edges.c"
#include "../../src/shared/finer_layers.c"
#include "../../src/shared/finer_points.c"
#include "../../src/shared/edge_words.c"
#include "../../src/shared/bone_name.c"
#include "../../src/shared/memory.c"
#include "../../src/shared/reason.c"
#include "../../src/shared/in_memory.c"
#include "../../src/5_play/layout.h"
#include "made_up_look.h"      /* after those, as its names would hide some of theirs */
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dxguid.lib")

/* ---- The shaders alone ---- */

static HRESULT STDMETHODCALLTYPE open_file(ID3DInclude *self, D3D_INCLUDE_TYPE type, LPCSTR name, LPCVOID parent, LPCVOID *bytes, UINT *size)
{
    static const char *const FOLDERS[] = { "src\\5_play\\", "src\\shared\\" };
    (void)self; (void)type; (void)parent;
    for (int i = 0; i < _countof(FOLDERS); i++) {
        char path[MAX_PATH];
        sprintf_s(path, sizeof path, "%s%s", FOLDERS[i], name);
        FILE *file = fopen(path, "rb");
        if (!file) continue;
        char *all = malloc(1 << 20);
        *size = all ? (UINT)fread(all, 1, 1 << 20, file) : 0;
        *bytes = all;
        fclose(file);
        return all ? S_OK : E_OUTOFMEMORY;
    }
    return E_FAIL;
}
static HRESULT STDMETHODCALLTYPE close_file_again(ID3DInclude *self, LPCVOID bytes) { (void)self; free((void *)bytes); return S_OK; }

static ID3D11Device *device;
static ID3D11DeviceContext *context;

static ID3D11ComputeShader *shader(const char *entry)
{
    static ID3DIncludeVtbl ways = { open_file, close_file_again };
    ID3DInclude include = { &ways };
    ID3DBlob *code = NULL, *said = NULL;
    ID3D11ComputeShader *made = NULL;
    const void *text;
    UINT size;
    if (SUCCEEDED(open_file(NULL, 0, "surface.hlsl", NULL, &text, &size)) && SUCCEEDED(D3DCompile(text, size, "surface.hlsl", NULL, &include, entry, "cs_5_0", D3DCOMPILE_WARNINGS_ARE_ERRORS, 0, &code, &said)))
        ID3D11Device_CreateComputeShader(device, ID3D10Blob_GetBufferPointer(code), ID3D10Blob_GetBufferSize(code), NULL, &made);
    if (said) printf("%s\n", (const char *)ID3D10Blob_GetBufferPointer(said));
    return made;
}

static ID3D11Buffer *buffer(const void *data, UINT each, UINT count, UINT bind)
{
    D3D11_BUFFER_DESC about = { each * count, D3D11_USAGE_DEFAULT, bind, 0, bind == D3D11_BIND_CONSTANT_BUFFER ? 0 : D3D11_RESOURCE_MISC_BUFFER_STRUCTURED, each };
    ID3D11Buffer *made = NULL;
    check(SUCCEEDED(ID3D11Device_CreateBuffer(device, &about, data ? &(D3D11_SUBRESOURCE_DATA){ data } : NULL, &made)), "a buffer can be made");
    return made;
}

static void read_back(ID3D11Buffer *from, void *to, size_t size)
{
    D3D11_BUFFER_DESC about = { (UINT)size, D3D11_USAGE_STAGING, 0, D3D11_CPU_ACCESS_READ };
    ID3D11Buffer *copy = NULL;
    D3D11_MAPPED_SUBRESOURCE seen;
    if (FAILED(ID3D11Device_CreateBuffer(device, &about, NULL, &copy))) { check(0, "what the shader wrote can be read"); return; }
    ID3D11DeviceContext_CopyResource(context, (ID3D11Resource *)copy, (ID3D11Resource *)from);
    if (SUCCEEDED(ID3D11DeviceContext_Map(context, (ID3D11Resource *)copy, 0, D3D11_MAP_READ, 0, &seen))) { memcpy(to, seen.pData, size); ID3D11DeviceContext_Unmap(context, (ID3D11Resource *)copy, 0); }
    ID3D11Buffer_Release(copy);
}

/* Made-up triangles of all kinds, each with some points on it; every point is a spot of its own. */
enum { TRIANGLES = 500, SPOTS = 4 * TRIANGLES, JOINTS = 5 };
static struct vertex vertices[3 * TRIANGLES], placed[SPOTS];
static struct round_triangle triangles[TRIANGLES];
static struct round_point points[SPOTS];
static struct matrix joints[JOINTS];
static uint says[SPOTS];
static struct spot_shift shifts[SPOTS];
static struct f3 places[SPOTS];

static float by_chance(void) { return (float)rand() / RAND_MAX; }
static struct f3 any_way(void)
{
    struct f3 v = f3_is(by_chance() - 0.5f, by_chance() - 0.5f, by_chance() - 0.5f);
    return f3_mix(v, 1 / fmaxf(f3_long(v), 1e-3f), v, 0);
}
static struct vector as_vector(struct f3 v) { return (struct vector){ v.x, v.y, v.z }; }

static void make_up(void)
{
    srand(69);
    for (int i = 0; i < JOINTS; i++)    /* no more than turned a little and stretched, or a triangle would fold */
        for (int row = 0; row < 3; row++) for (int k = 0; k < 4; k++) joints[i].row[row][k] = (k == 3 ? 1 : 0.5f) * (by_chance() - 0.5f) + (row == k);
    for (int i = 0; i < 3 * TRIANGLES; i++) {
        struct vertex *v = &vertices[i];
        v->position = as_vector(any_way());
        v->normal = as_vector(any_way());
        struct f3 along = any_way();
        v->tangent.x = along.x; v->tangent.y = along.y; v->tangent.z = along.z; v->tangent.w = i % 2 ? 1.0f : -1.0f;
        v->uv.x = by_chance(); v->uv.y = by_chance(); v->back_uv.x = by_chance(); v->back_uv.y = by_chance();
        v->line_normal.x = by_chance(); v->line_normal.y = by_chance();
        for (int k = 0; k < 4; k++) { v->joints.of[k] = (uint16_t)(rand() % JOINTS); v->marks.of[k] = (uint8_t)(rand() % 256); }
        float a = by_chance(), b = by_chance() * (1 - a);
        v->weights.x = a; v->weights.y = b; v->weights.z = (1 - a - b) / 2; v->weights.w = v->weights.z;
    }
    for (uint32_t i = 0; i < TRIANGLES; i++) {
        for (uint32_t k = 0; k < 3; k++) triangles[i].corner[k] = (3 * i + 5 * k) % (3 * TRIANGLES);
        for (int k = 0; k < 6; k++) triangles[i].end[k] = (struct edge_end){ any_way(), (uint32_t)(rand() % 3) };
    }
    for (uint32_t i = 0; i < SPOTS; i++) {
        float u = i % 4 ? by_chance() : 1, v = i % 4 ? by_chance() * (1 - u) : 0;
        points[i] = (struct round_point){ i / 4, { u, v }, i };
        says[i] = i;
        shifts[i].by = as_vector(f3_mix(any_way(), 0.01f, any_way(), 0));
        shifts[i].tips = as_vector(f3_mix(any_way(), 0.2f, any_way(), 0));
    }
}

static void work_out(ID3D11ComputeShader *const work[2], uint shifted)
{
    struct surface_values values = { SPOTS, 0, shifted, 0 };
    ID3D11Buffer *about = buffer(&values, sizeof values, 1, D3D11_BIND_CONSTANT_BUFFER);
    const struct { const void *data; UINT each, count; } READ[] = { { vertices, sizeof *vertices, _countof(vertices) }, { joints, sizeof *joints, JOINTS }, { triangles, sizeof *triangles, TRIANGLES },
                                                                    { points, sizeof *points, SPOTS }, { says, sizeof *says, SPOTS }, { shifts, sizeof *shifts, SPOTS } };
    ID3D11ShaderResourceView *read[_countof(READ)];
    for (UINT i = 0; i < _countof(READ); i++) {
        ID3D11Buffer *b = buffer(READ[i].data, READ[i].each, READ[i].count, D3D11_BIND_SHADER_RESOURCE);
        check(SUCCEEDED(ID3D11Device_CreateShaderResourceView(device, (ID3D11Resource *)b, NULL, &read[i])), "a shader can read it");
    }
    ID3D11Buffer *written[2] = { buffer(NULL, sizeof *places, SPOTS, D3D11_BIND_UNORDERED_ACCESS), buffer(NULL, sizeof *placed, SPOTS, D3D11_BIND_UNORDERED_ACCESS) };
    ID3D11UnorderedAccessView *write[2];
    for (int i = 0; i < 2; i++) check(SUCCEEDED(ID3D11Device_CreateUnorderedAccessView(device, (ID3D11Resource *)written[i], NULL, &write[i])), "a shader can write it");
    ID3D11DeviceContext_CSSetConstantBuffers(context, 0, 1, &about);
    ID3D11DeviceContext_CSSetShaderResources(context, 0, _countof(READ), read);
    ID3D11DeviceContext_CSSetUnorderedAccessViews(context, 0, 2, write, NULL);
    for (int i = 0; i < 2; i++) { ID3D11DeviceContext_CSSetShader(context, work[i], NULL, 0); ID3D11DeviceContext_Dispatch(context, (SPOTS + SURFACE_GROUP - 1) / SURFACE_GROUP, 1, 1); }
    read_back(written[0], places, sizeof places);
    read_back(written[1], placed, sizeof placed);
}

static float apart(struct f3 a, struct vector b) { return f3_long(f3_is(a.x - b.x, a.y - b.y, a.z - b.z)); }

static struct f3 way_in_pose(const struct vertex *v, struct vector way)    /* worked out here anew */
{
    float weights[4] = { v->weights.x, v->weights.y, v->weights.z, v->weights.w }, out[3] = { 0 };
    for (int i = 0; i < 4; i++) for (int r = 0; r < 3; r++) { const float *m = joints[v->joints.of[i]].row[r]; out[r] += weights[i] * (m[0] * way.x + m[1] * way.y + m[2] * way.z); }
    struct f3 sum = f3_is(out[0], out[1], out[2]);
    return f3_mix(sum, 1 / f3_long(sum), sum, 0);
}

static void shaders_and_c(void)
{
    if (FAILED(D3D11CreateDevice(NULL, D3D_DRIVER_TYPE_WARP, NULL, 0, NULL, 0, D3D11_SDK_VERSION, &device, NULL, &context))) { check(0, "Windows has a Direct3D of its own"); return; }
    ID3D11ComputeShader *work[2] = { shader("spots_cs"), shader("points_cs") };
    check(work[0] && work[1], "the shaders can be compiled");
    if (!work[0] || !work[1]) return;
    make_up();
    const struct finer_part part = { .cuts = 1, .triangle_count = TRIANGLES, .point_count = SPOTS, .triangles = triangles, .points = points };
    static struct f3 by_c[SPOTS];
    float worst = 0, copied = 0, ways = 0, uvs = 0, shifted = 0;
    int marks = 0, sides = 0;
    work_out(work, 0);
    for (uint32_t i = 0; i < SPOTS; i++) {
        by_c[i] = finer_place(&part, vertices, joints, i);
        worst = fmaxf(worst, apart(by_c[i], as_vector(places[i])));
        copied = fmaxf(copied, apart(places[i], placed[i].position));
        const struct round_triangle *t = &triangles[points[i].triangle];
        const float share[3] = { points[i].share[0], points[i].share[1], 1 - points[i].share[0] - points[i].share[1] };
        struct f3 normal = f3_is(0, 0, 0);
        float u = 0, thick = 0;
        int most = 0;
        for (int k = 0; k < 3; k++) {
            const struct vertex *v = &vertices[t->corner[k]];
            normal = f3_mix(normal, 1, way_in_pose(v, v->normal), share[k]);
            u += v->uv.x * share[k];
            thick += v->marks.of[0] * share[k];
            if (share[k] > share[most]) most = k;
        }
        ways = fmaxf(ways, apart(normal, placed[i].normal));
        uvs = fmaxf(uvs, fabsf(u - placed[i].uv.x));
        marks += fabsf(thick - placed[i].marks.of[0]) > 0.51f || placed[i].marks.of[2] != vertices[t->corner[0]].marks.of[2];
        sides += placed[i].tangent.w != vertices[t->corner[most]].tangent.w;
    }
    printf("shaders and C: places %.7f m apart at most, ways %.7f, places in the texture %.7f\n", worst, ways, uvs);
    check(worst < 5e-6f, "the shader places every point where C does");
    check(copied == 0, "a point is at the very place of its spot");
    check(ways < 1e-5f && uvs < 1e-5f, "light and texture are mixed by the shares");
    check(!marks, "amounts among the marks are mixed, and what kind of thing it is stays that of the first corner");
    check(!sides, "to which side v goes is taken from the nearest corner");
    work_out(work, 1);
    for (uint32_t i = 0; i < SPOTS; i++) shifted = fmaxf(shifted, apart(f3_mix(by_c[i], 1, f3_is(shifts[i].by.x, shifts[i].by.y, shifts[i].by.z), 1), placed[i].position));
    check(shifted < 5e-6f, "a spot that is shifted takes its points along");
}

/* ---- The viewer ---- */

/* A ball of 20 triangles, 0.5 m in radius, from her hips above the middle of the stage. It has no drawn look, so it is one plain color. */
static const double RADIUS = 0.5, HIPS = 1;
static void write_ball(const wchar_t *folder)
{
    static const int FACES[20][3] = { { 0, 11, 5 }, { 0, 5, 1 }, { 0, 1, 7 }, { 0, 7, 10 }, { 0, 10, 11 }, { 1, 5, 9 }, { 5, 11, 4 }, { 11, 10, 2 }, { 10, 7, 6 }, { 7, 1, 8 },
                                      { 3, 9, 4 }, { 3, 4, 2 }, { 3, 2, 6 }, { 3, 6, 8 }, { 3, 8, 9 }, { 4, 9, 5 }, { 2, 4, 11 }, { 6, 2, 10 }, { 8, 6, 7 }, { 9, 8, 1 } };
    const double g = 1.6180339887498949, C[12][3] = { { -1, g, 0 }, { 1, g, 0 }, { -1, -g, 0 }, { 1, -g, 0 }, { 0, -1, g }, { 0, 1, g }, { 0, -1, -g }, { 0, 1, -g }, { g, 0, -1 }, { g, 0, 1 }, { -g, 0, -1 }, { -g, 0, 1 } };
    begin_character();
    put_number(2); put_number(1); put_number(1); put_number(1); put_number(0); put_number(1); put_number(0);
    put_bone("Bone_Root", -1, 0);
    put_bone(MADE_UP[ELDREDA].hips, 0, HIPS);
    put_words("made up", 64);
    put_number(29); put_number(1); put_number(1); put_number(1); put_number(4);
    put((uint8_t[]){ 230, 230, 230, 255 }, 4);
    plain_material(0);
    put(material, sizeof material);
    put_part_head("ball", 1, 60, 60, NO_HEAD);
    for (int i = 0; i < 20; i++)
        for (int k = 0; k < 3; k++) {
            const double *c = C[FACES[i][k]], by = RADIUS / sqrt(1 + g * g);
            put_vertex((double[]){ c[0] * by - 1, c[1] * by, c[2] * by + 0.85 }, (double[]){ 0, 0, 0, 0 }, (double[]){ 0, 0, 1 }, (double[]){ 1, 0, 0, 1 }, (uint8_t[]){ 0, 0, 0, 0 });
        }
    put_joint(1);
    for (uint32_t i = 0; i < 60; i++) put_number(i);
    put_number(0); put_number(60); put_number(0);
    write_still(folder);
}

/* How far the ball reaches in the picture at its flattest place, as a share of how far a true ball does. */
static double flattest(const struct picture *p, const struct seen_camera *c)
{
    enum { WAYS = 180 };
    double x, y, side_x, side_y, away = 0, least = 9;
    for (int i = 0; i < 3; i++) away += (c->eye[i] - (i == 1 ? HIPS : 0)) * (c->eye[i] - (i == 1 ? HIPS : 0));
    project(p, c, (double[]){ 0, HIPS, 0 }, &x, &y);
    project(p, c, (double[]){ RADIUS / sqrt(1 - RADIUS * RADIUS / away), HIPS, 0 }, &side_x, &side_y);    /* the edge that is seen lies a little before the middle */
    double radius = fabs(side_x - x);
    for (int i = 0; i < WAYS; i++) {
        double way = i * 6.283185307 / WAYS, r = 0;
        while (r < 2 * radius && *pixel_at(p, x + r * cos(way), y + r * sin(way)) > 120) r += 0.25;
        least = fmin(least, r / radius);
    }
    return least;
}

static void write_text(const wchar_t *path, const char *words)
{
    FILE *file = _wfopen(path, L"wb");
    if (!file) { check(0, "a text can be written"); return; }
    fputs(words, file);
    fclose(file);
}

static void in_the_viewer(void)
{
    const wchar_t *folder = made_up_data("surface");
    write_ball(folder);
    show("surface", folder, "0 key H\n0 picture round\n0 write\n0 key F8\n0 picture flat\n0 write\n0 key F8\n0 picture again\n");
    struct seen_camera c = camera_written(0);
    struct picture round = open_picture("round"), flat = open_picture("flat"), again = open_picture("again");
    double by_cards = flattest(&round, &c), as_in_file = flattest(&flat, &c);
    printf("the ball's flattest place: %.3f of its radius, and %.3f by the triangles of its file\n", by_cards, as_in_file);
    check(nth_shown("figures round\n", 0) && nth_shown("figures as in the game\n", 0), "it is round from the start, and F8 changes that");
    check(by_cards > 0.95 && by_cards < 1.02, "a ball of 20 triangles is drawn round");
    check(as_in_file < 0.90, "and after F8 by its 20 triangles");
    check(same_picture(&round, &again), "F8 once more, and it is round again");

    wchar_t path[MAX_PATH];
    swprintf_s(path, MAX_PATH, L"%s\\dance.edges", folder);
    write_text(path, "sharp * material made*\n");
    show("surface-sharp", folder, "0 key H\n0 picture sharp\n");
    struct picture sharp = open_picture("sharp");
    check(flattest(&sharp, &c) < 0.90, "the text beside the dance's can call it sharp");
    write_text(path, "sharp made*\n");
    check(run_viewer("surface-damaged", folder, "0 write\n") != 0 && strstr(shown, "stopped:") && strstr(shown, "line 1"), "a line in it that says nothing is told of");
    DeleteFileW(path);
}

int main(void)
{
    shaders_and_c();
    in_the_viewer();
    return finish();
}
