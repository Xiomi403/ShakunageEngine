#include "Graphics/PipelineState.h"
#include "Core/Log.h"
#include "Graphics/DxHelper.h"
#include "Graphics/GraphicsConstants.h"
#include "Graphics/Shader.h"
#include "Graphics/Vertex.h"

#include <directx/d3dx12.h>

#include <array>
#include <cstddef>
#include <string>

namespace Shakunage
{
    namespace
    {
        // 頂点の中身の並び
        // Vertex の m_position を HLSL の POSITION に3つの float として、m_color を COLOR に4つの float として、
        // m_uv を TEXCOORD に2つの float として、m_normal を NORMAL に3つの float として渡す
        constexpr std::array<D3D12_INPUT_ELEMENT_DESC, 4> kInputElements = { {
            {
                "POSITION",
                0,
                DXGI_FORMAT_R32G32B32_FLOAT,
                0,
                offsetof(Vertex, m_position),
                D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
                0
            },
            {
                "COLOR",
                0,
                DXGI_FORMAT_R32G32B32A32_FLOAT,
                0,
                offsetof(Vertex, m_color),
                D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
                0
            },
            {
                "TEXCOORD",
                0,
                DXGI_FORMAT_R32G32_FLOAT,
                0,
                offsetof(Vertex, m_uv),
                D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
                0
            },
            {
                "NORMAL",
                0,
                DXGI_FORMAT_R32G32B32_FLOAT,
                0,
                offsetof(Vertex, m_normal),
                D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA,
                0
            },
        } };

        // 物ごとの値の定数バッファを、HLSL の何番の入れ物 b0 に渡すか
        constexpr UINT kObjectConstantsShaderRegister = 0;
        // 画面ごとの値の定数バッファを、HLSL の何番の入れ物 b1 に渡すか
        constexpr UINT kFrameConstantsShaderRegister = 1;
        // マテリアルの値の定数バッファを、HLSL の何番の入れ物 b2 に渡すか
        constexpr UINT kMaterialConstantsShaderRegister = 2;
        // 貼る画像を、HLSL の何番の入れ物 t0 に渡すか
        constexpr UINT kTextureShaderRegister = 0;
        // 画像の読み方を、HLSL の何番の入れ物 s0 に渡すか
        constexpr UINT kSamplerShaderRegister = 0;
    }

    PipelineState::PipelineState(ID3D12Device* device, const Shader& vertexShader, const Shader& pixelShader)
    {
        CreateRootSignature(device);
        CreatePipelineState(device, vertexShader, pixelShader);

        Log::Info("PSO を作成");
    }

    void PipelineState::Apply(ID3D12GraphicsCommandList* commandList) const
    {
        commandList->SetGraphicsRootSignature(m_rootSignature.Get());
        commandList->SetPipelineState(m_pipelineState.Get());
    }

    void PipelineState::CreateRootSignature(ID3D12Device* device)
    {
        // 貼る画像の SRV は棚のマスに書いてあるので、何番から何マスを使うかを書いた範囲で渡す
        const CD3DX12_DESCRIPTOR_RANGE textureRange(D3D12_DESCRIPTOR_RANGE_TYPE_SRV, 1, kTextureShaderRegister);

        // シェーダーに渡す物の一覧
        // 物ごとの値の定数バッファを頂点シェーダーの b0 に渡す
        // 画面ごとの値の定数バッファは、カメラの行列を頂点シェーダーが、光の値をピクセルシェーダーが使うので、両方の b1 に渡す
        // 貼る画像の SRV を指すテーブルをピクセルシェーダーの t0 に、マテリアルの値の定数バッファをピクセルシェーダーの b2 に渡す
        std::array<CD3DX12_ROOT_PARAMETER, 4> parameters;
        parameters[kObjectConstantsRootParameterIndex].InitAsConstantBufferView(
            kObjectConstantsShaderRegister,
            0,
            D3D12_SHADER_VISIBILITY_VERTEX);
        parameters[kFrameConstantsRootParameterIndex].InitAsConstantBufferView(
            kFrameConstantsShaderRegister,
            0,
            D3D12_SHADER_VISIBILITY_ALL);
        parameters[kTextureRootParameterIndex].InitAsDescriptorTable(
            1,
            &textureRange,
            D3D12_SHADER_VISIBILITY_PIXEL);
        parameters[kMaterialConstantsRootParameterIndex].InitAsConstantBufferView(
            kMaterialConstantsShaderRegister,
            0,
            D3D12_SHADER_VISIBILITY_PIXEL);

        // 画像の読み方。拡大・縮小したときは近くの画素を混ぜてなめらかにし、0〜1 の外は画像を繰り返す
        // 読み方は変えないので、ルートシグネチャに固定で書き、ピクセルシェーダーの s0 に渡す
        CD3DX12_STATIC_SAMPLER_DESC sampler(
            kSamplerShaderRegister,
            D3D12_FILTER_MIN_MAG_MIP_LINEAR,
            D3D12_TEXTURE_ADDRESS_MODE_WRAP,
            D3D12_TEXTURE_ADDRESS_MODE_WRAP,
            D3D12_TEXTURE_ADDRESS_MODE_WRAP);
        sampler.ShaderVisibility = D3D12_SHADER_VISIBILITY_PIXEL;

        // 一覧と、画像の読み方と、頂点の並びを使うことを伝える
        CD3DX12_ROOT_SIGNATURE_DESC desc;
        desc.Init(
            static_cast<UINT>(parameters.size()),
            parameters.data(),
            1,
            &sampler,
            D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT);

        // 一覧を GPU に渡せる形に書き出す。間違いがあれば errors に理由が入る
        Microsoft::WRL::ComPtr<ID3DBlob> signature;
        Microsoft::WRL::ComPtr<ID3DBlob> errors;
        const HRESULT hr = D3D12SerializeRootSignature(
            &desc,
            D3D_ROOT_SIGNATURE_VERSION_1,
            &signature,
            &errors);
        if (errors)
        {
            Log::Error(static_cast<const char*>(errors->GetBufferPointer()));
        }
        ThrowIfFailed(hr, "ルートシグネチャの書き出し");

        ThrowIfFailed(
            device->CreateRootSignature(
                0,
                signature->GetBufferPointer(),
                signature->GetBufferSize(),
                IID_PPV_ARGS(&m_rootSignature)),
            "ルートシグネチャの作成");
    }

    void PipelineState::CreatePipelineState(ID3D12Device* device, const Shader& vertexShader, const Shader& pixelShader)
    {
        // 裏向きの三角形も描く。手前と奥の隠し合いは、深度バッファが受け持つ
        CD3DX12_RASTERIZER_DESC rasterizer(D3D12_DEFAULT);
        rasterizer.CullMode = D3D12_CULL_MODE_NONE;

        // 控えてある奥行きより手前のときだけ塗り、控えを書き換える。DX12 の既定の設定がこの動きになっている
        const CD3DX12_DEPTH_STENCIL_DESC depthStencil(D3D12_DEFAULT);

        D3D12_GRAPHICS_PIPELINE_STATE_DESC desc{};

        // 使うルートシグネチャとシェーダー、頂点の中身の並び
        desc.pRootSignature = m_rootSignature.Get();
        desc.VS = vertexShader.GetBytecode();
        desc.PS = pixelShader.GetBytecode();
        desc.InputLayout = { kInputElements.data(), static_cast<UINT>(kInputElements.size()) };

        // 塗り方。色は混ぜずに上書きし、三角形として並べる
        desc.RasterizerState = rasterizer;
        desc.BlendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
        desc.DepthStencilState = depthStencil;
        desc.SampleMask = D3D12_DEFAULT_SAMPLE_MASK;
        desc.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

        // 描き込み先はバックバッファ1枚と、深度バッファ
        desc.NumRenderTargets = 1;
        desc.RTVFormats[0] = kBackBufferFormat;
        desc.DSVFormat = kDepthBufferFormat;
        desc.SampleDesc.Count = 1;

        ThrowIfFailed(
            device->CreateGraphicsPipelineState(&desc, IID_PPV_ARGS(&m_pipelineState)),
            "PSO の作成");
    }
}
