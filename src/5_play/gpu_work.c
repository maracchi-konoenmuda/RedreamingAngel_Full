/* gpu_work.c: what the graphics card works out before it draws, from buffers into buffers.
 * In:     compiled shaders, and which buffers they read and write
 * Out:    those buffers, filled
 * Test:   tests/5_play/test_surface.c */
#include "gpu_inside.h"

static ID3D12RootSignature *signature;
enum { FIRST_READ = 1, FIRST_WRITE = FIRST_READ + GPU_WORK_READS, PARAMETERS = FIRST_WRITE + GPU_WORK_WRITES };

void gpu_work_start(void)
{
    D3D12_ROOT_PARAMETER parameters[PARAMETERS] = { { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS, .Constants = { .Num32BitValues = GPU_WORK_CONSTANTS } } };
    for (UINT i = 0; i < GPU_WORK_READS; i++)
        parameters[FIRST_READ + i] = (D3D12_ROOT_PARAMETER){ .ParameterType = D3D12_ROOT_PARAMETER_TYPE_SRV, .Descriptor = { .ShaderRegister = i } };
    for (UINT i = 0; i < GPU_WORK_WRITES; i++)
        parameters[FIRST_WRITE + i] = (D3D12_ROOT_PARAMETER){ .ParameterType = D3D12_ROOT_PARAMETER_TYPE_UAV, .Descriptor = { .ShaderRegister = i } };
    D3D12_ROOT_SIGNATURE_DESC about = { .NumParameters = PARAMETERS, .pParameters = parameters };
    ID3DBlob *bytes = NULL;
    gpu_must(D3D12SerializeRootSignature(&about, D3D_ROOT_SIGNATURE_VERSION_1, &bytes, NULL), "describe what it works out");
    gpu_must(ID3D12Device_CreateRootSignature(gpu.device, 0, ID3D10Blob_GetBufferPointer(bytes), ID3D10Blob_GetBufferSize(bytes),
                                              &IID_ID3D12RootSignature, (void **)&signature), "set up what it works out");
    ID3D10Blob_Release(bytes);
}

void gpu_work_stop(void) { ID3D12RootSignature_Release(signature); }

ID3D12PipelineState *gpu_work(const void *shader, size_t size)
{
    D3D12_COMPUTE_PIPELINE_STATE_DESC about = { .pRootSignature = signature, .CS = { shader, size } };
    ID3D12PipelineState *work;
    gpu_must(ID3D12Device_CreateComputePipelineState(gpu.device, &about, &IID_ID3D12PipelineState, (void **)&work), "set up a shader");
    return work;
}

/* Direct3D takes it from D3D12_RESOURCE_STATE_COMMON to what the first work does with it, and back after each picture. */
ID3D12Resource *gpu_card_buffer(size_t size)
{
    return gpu_make_buffer(size, D3D12_HEAP_TYPE_DEFAULT, D3D12_RESOURCE_STATE_COMMON, D3D12_RESOURCE_FLAG_ALLOW_UNORDERED_ACCESS);
}

void gpu_work_begin(ID3D12PipelineState *work)
{
    ID3D12GraphicsCommandList_SetComputeRootSignature(gpu.list, signature);
    ID3D12GraphicsCommandList_SetPipelineState(gpu.list, work);
}

void gpu_work_do(const struct gpu_work_step *step)
{
    ID3D12GraphicsCommandList_SetComputeRoot32BitConstants(gpu.list, 0, GPU_WORK_CONSTANTS, step->constants, 0);
    for (UINT i = 0; i < GPU_WORK_READS; i++) ID3D12GraphicsCommandList_SetComputeRootShaderResourceView(gpu.list, FIRST_READ + i, step->reads[i]);
    for (UINT i = 0; i < GPU_WORK_WRITES; i++) ID3D12GraphicsCommandList_SetComputeRootUnorderedAccessView(gpu.list, FIRST_WRITE + i, step->writes[i]);
    ID3D12GraphicsCommandList_Dispatch(gpu.list, step->groups, 1, 1);
}

void gpu_work_written(ID3D12Resource *buffer, bool drawn_from)
{
    if (drawn_from) { gpu_change(gpu.list, buffer, D3D12_RESOURCE_STATE_UNORDERED_ACCESS, D3D12_RESOURCE_STATE_NON_PIXEL_SHADER_RESOURCE); return; }
    D3D12_RESOURCE_BARRIER barrier = { .Type = D3D12_RESOURCE_BARRIER_TYPE_UAV, .UAV = { buffer } };
    ID3D12GraphicsCommandList_ResourceBarrier(gpu.list, 1, &barrier);
}
