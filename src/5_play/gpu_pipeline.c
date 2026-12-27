/* gpu_pipeline.c: what a shader is given, and how what it draws comes into the picture.
 * In:     compiled shaders, and in which ways they draw
 * Out:    pipelines
 * Test:   tests/5_play/test_look.c */
#include "gpu_inside.h"

enum { SMOOTHEST = 8 };    /* samples of a texture seen from the side; more is hardly seen */

static ID3D12RootSignature *signature;

void gpu_pipeline_start(void)
{
    D3D12_DESCRIPTOR_RANGE first = { .RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV, .NumDescriptors = GPU_TEXTURES, .BaseShaderRegister = 2 };
    D3D12_DESCRIPTOR_RANGE last = { .RangeType = D3D12_DESCRIPTOR_RANGE_TYPE_SRV, .NumDescriptors = GPU_VIEWS - GPU_DEPTH_VIEW, .BaseShaderRegister = 2 + GPU_TEXTURES };
    /* Each says its register, also 0: the compiler leaves a union that is not named as it finds it. */
    D3D12_ROOT_PARAMETER parameters[] = {
        [GPU_ROOT_CONSTANTS] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_32BIT_CONSTANTS, .Constants = { .Num32BitValues = GPU_CONSTANTS } },
        [GPU_ROOT_BUFFER] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_SRV, .Descriptor = { .ShaderRegister = 0 } },
        [GPU_ROOT_SECOND_BUFFER] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_SRV, .Descriptor = { .ShaderRegister = 1 } },
        [GPU_ROOT_TEXTURES] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE, .DescriptorTable = { 1, &first } },
        [GPU_ROOT_DRAWN] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_DESCRIPTOR_TABLE, .DescriptorTable = { 1, &last } },
        [GPU_ROOT_MORE_CONSTANTS] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV, .Descriptor = { .ShaderRegister = 1 } },
        [GPU_ROOT_LAST_CONSTANTS] = { .ParameterType = D3D12_ROOT_PARAMETER_TYPE_CBV, .Descriptor = { .ShaderRegister = 2 } },
    };
    /* Sharp also where a surface is seen from the side. */
    D3D12_STATIC_SAMPLER_DESC samplers[3] = { {
        .Filter = D3D12_FILTER_ANISOTROPIC, .MaxAnisotropy = SMOOTHEST, .MaxLOD = D3D12_FLOAT32_MAX, .ComparisonFunc = D3D12_COMPARISON_FUNC_NEVER,
        .AddressU = D3D12_TEXTURE_ADDRESS_MODE_WRAP, .AddressV = D3D12_TEXTURE_ADDRESS_MODE_WRAP, .AddressW = D3D12_TEXTURE_ADDRESS_MODE_WRAP,
    } };
    samplers[1] = samplers[0];
    samplers[1].ShaderRegister = 1;
    samplers[1].AddressU = samplers[1].AddressV = samplers[1].AddressW = D3D12_TEXTURE_ADDRESS_MODE_CLAMP;
    /* Beyond the picture from the light everything is lit. */
    samplers[2] = (D3D12_STATIC_SAMPLER_DESC){
        .Filter = D3D12_FILTER_COMPARISON_MIN_MAG_LINEAR_MIP_POINT, .MaxLOD = D3D12_FLOAT32_MAX, .ShaderRegister = 2,
        .ComparisonFunc = D3D12_COMPARISON_FUNC_LESS_EQUAL, .BorderColor = D3D12_STATIC_BORDER_COLOR_OPAQUE_WHITE,
        .AddressU = D3D12_TEXTURE_ADDRESS_MODE_BORDER, .AddressV = D3D12_TEXTURE_ADDRESS_MODE_BORDER, .AddressW = D3D12_TEXTURE_ADDRESS_MODE_BORDER,
    };
    D3D12_ROOT_SIGNATURE_DESC about = { .NumParameters = _countof(parameters), .pParameters = parameters,
                                        .NumStaticSamplers = _countof(samplers), .pStaticSamplers = samplers };
    ID3DBlob *bytes = NULL;
    gpu_must(D3D12SerializeRootSignature(&about, D3D_ROOT_SIGNATURE_VERSION_1, &bytes, NULL), "describe the shaders' inputs");
    gpu_must(ID3D12Device_CreateRootSignature(gpu.device, 0, ID3D10Blob_GetBufferPointer(bytes), ID3D10Blob_GetBufferSize(bytes),
                                          &IID_ID3D12RootSignature, (void **)&signature), "set up the shaders' inputs");
    ID3D10Blob_Release(bytes);
}

void gpu_pipeline_stop(void) { ID3D12RootSignature_Release(signature); }

void gpu_pipeline_begin(void) { ID3D12GraphicsCommandList_SetGraphicsRootSignature(gpu.list, signature); }

ID3D12PipelineState *gpu_pipeline(const void *vertex, size_t vertex_size, const void *pixel, size_t pixel_size, unsigned ways)
{
    D3D12_DEPTH_STENCILOP_DESC marks = {
        .StencilFailOp = D3D12_STENCIL_OP_KEEP, .StencilDepthFailOp = D3D12_STENCIL_OP_KEEP,
        .StencilPassOp = ways & GPU_MARKS ? D3D12_STENCIL_OP_REPLACE : D3D12_STENCIL_OP_KEEP,
        .StencilFunc = ways & GPU_WHERE_MARKED ? D3D12_COMPARISON_FUNC_EQUAL :
                       ways & GPU_WHERE_NOT_MARKED ? D3D12_COMPARISON_FUNC_NOT_EQUAL : D3D12_COMPARISON_FUNC_ALWAYS,
    };
    D3D12_GRAPHICS_PIPELINE_STATE_DESC about = {
        .pRootSignature = signature,
        .VS = { vertex, vertex_size },
        .PS = { pixel, pixel_size },
        .BlendState.RenderTarget[0] = {
            .BlendEnable = (ways & (GPU_BLENDED | GPU_ADDED | GPU_LIGHTENS)) != 0,
            .SrcBlend = ways & GPU_ADDED ? D3D12_BLEND_ONE : ways & GPU_LIGHTENS ? D3D12_BLEND_INV_DEST_COLOR : D3D12_BLEND_SRC_ALPHA,
            .DestBlend = ways & (GPU_ADDED | GPU_LIGHTENS) ? D3D12_BLEND_ONE : D3D12_BLEND_INV_SRC_ALPHA, .BlendOp = D3D12_BLEND_OP_ADD,
            /* On the stage this says how much does not glow, and what is drawn over something does not. */
            .SrcBlendAlpha = D3D12_BLEND_ONE, .DestBlendAlpha = D3D12_BLEND_INV_SRC_ALPHA, .BlendOpAlpha = D3D12_BLEND_OP_ADD,
            .LogicOp = D3D12_LOGIC_OP_NOOP,
            .RenderTargetWriteMask = D3D12_COLOR_WRITE_ENABLE_ALL,
        },
        .SampleMask = UINT_MAX,
        .RasterizerState = { .FillMode = D3D12_FILL_MODE_SOLID, .DepthClipEnable = TRUE,
                             .CullMode = ways & GPU_ONE_SIDE ? D3D12_CULL_MODE_BACK : ways & GPU_OTHER_SIDE ? D3D12_CULL_MODE_FRONT : D3D12_CULL_MODE_NONE },
        .DepthStencilState = {
            .DepthEnable = (ways & (GPU_HIDDEN | GPU_HIDES)) != 0,
            .DepthWriteMask = ways & GPU_HIDES ? D3D12_DEPTH_WRITE_MASK_ALL : D3D12_DEPTH_WRITE_MASK_ZERO,
            .StencilEnable = (ways & (GPU_MARKS | GPU_WHERE_MARKED | GPU_WHERE_NOT_MARKED)) != 0,
            .StencilReadMask = 0xFF, .StencilWriteMask = ways & GPU_MARKS ? 0xFF : 0,
            .FrontFace = marks, .BackFace = marks,
            .DepthFunc = ways & GPU_OTHER_SIDE ? D3D12_COMPARISON_FUNC_LESS : ways & GPU_HIDDEN ? D3D12_COMPARISON_FUNC_LESS_EQUAL : D3D12_COMPARISON_FUNC_ALWAYS,
        },
        .DSVFormat = ways & (GPU_ASIDE | GPU_ON_WINDOW | GPU_ON_GLOW) ? DXGI_FORMAT_UNKNOWN : ways & GPU_ON_SHADOW ? GPU_SHADOW_FORMAT : GPU_DEPTH_FORMAT,
        .PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE,
        .NumRenderTargets = pixel ? 1 : 0,
        .RTVFormats = { !pixel ? DXGI_FORMAT_UNKNOWN : ways & GPU_ASIDE ? GPU_ASIDE_FORMAT : ways & GPU_ON_GLOW ? GPU_GLOW_FORMAT : GPU_FORMAT },
        .SampleDesc = { ways & (GPU_ON_WINDOW | GPU_ON_SHADOW | GPU_ON_GLOW) ? 1 : STAGE_SAMPLES, 0 },
    };
    ID3D12PipelineState *pipeline;
    gpu_must(ID3D12Device_CreateGraphicsPipelineState(gpu.device, &about, &IID_ID3D12PipelineState, (void **)&pipeline), "set up a shader");
    return pipeline;
}
