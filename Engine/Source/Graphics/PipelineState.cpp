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
        // Vertex の m_position を HLSL の POSITION に3つの float として、m_color を COLOR に4つの float として渡す
        constexpr std::array<D3D12_INPUT_ELEMENT_DESC, 2> kInputElements = { {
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
        } };

        // 物ごとの値の定数バッファを、HLSL の何番の入れ物 b0 に渡すか
        constexpr UINT kObjectConstantsShaderRegister = 0;
        // 画面ごとの値の定数バッファを、HLSL の何番の入れ物 b1 に渡すか
        constexpr UINT kFrameConstantsShaderRegister = 1;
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
        // シェーダーに渡す物の一覧
        // 物ごとの値の定数バッファを頂点シェーダーの b0 に、画面ごとの値の定数バッファを b1 に渡す
        std::array<CD3DX12_ROOT_PARAMETER, 2> parameters;
        parameters[kObjectConstantsRootParameterIndex].InitAsConstantBufferView(
            kObjectConstantsShaderRegister,
            0,
            D3D12_SHADER_VISIBILITY_VERTEX);
        parameters[kFrameConstantsRootParameterIndex].InitAsConstantBufferView(
            kFrameConstantsShaderRegister,
            0,
            D3D12_SHADER_VISIBILITY_VERTEX);

        // 一覧と、頂点の並びを使うことを伝える
        CD3DX12_ROOT_SIGNATURE_DESC desc;
        desc.Init(
            static_cast<UINT>(parameters.size()),
            parameters.data(),
            0,
            nullptr,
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
        // 裏向きの三角形も描く。スライダーで頂点の順番が入れ替わっても、三角形が消えないようにするため
        CD3DX12_RASTERIZER_DESC rasterizer(D3D12_DEFAULT);
        rasterizer.CullMode = D3D12_CULL_MODE_NONE;

        // 奥行きはまだ使わないので、深度のテストを切る。5-1 で深度バッファを作るときに入れる
        CD3DX12_DEPTH_STENCIL_DESC depthStencil(D3D12_DEFAULT);
        depthStencil.DepthEnable = FALSE;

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

        // 描き込み先はバックバッファ1枚だけ
        desc.NumRenderTargets = 1;
        desc.RTVFormats[0] = kBackBufferFormat;
        desc.SampleDesc.Count = 1;

        ThrowIfFailed(
            device->CreateGraphicsPipelineState(&desc, IID_PPV_ARGS(&m_pipelineState)),
            "PSO の作成");
    }
}
