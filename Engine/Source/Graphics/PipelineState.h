#pragma once

#include <directx/d3d12.h>
#include <wrl/client.h>

namespace Shakunage
{
    class Shader;

    // シェーダーに何を渡すかの一覧であるルートシグネチャと、
    // シェーダー・頂点の形・塗り方を1つに固めた設定である PSO を作って持つクラス
    class PipelineState
    {
    public:
        // vertexShader と pixelShader を使い、Vertex の位置と色で三角形を塗る設定を作る
        PipelineState(ID3D12Device* device, const Shader& vertexShader, const Shader& pixelShader);

        PipelineState(const PipelineState&) = delete;
        PipelineState& operator=(const PipelineState&) = delete;

        // ルートシグネチャと PSO を、これから描くときの設定として commandList に書き込む
        void Apply(ID3D12GraphicsCommandList* commandList) const;

    private:
        // 物ごとの値を入れた定数バッファを、頂点シェーダーに渡すルートシグネチャを作る
        void CreateRootSignature(ID3D12Device* device);
        // シェーダー・頂点の形・塗り方を決めて PSO を作る
        void CreatePipelineState(ID3D12Device* device, const Shader& vertexShader, const Shader& pixelShader);

        // PSO はルートシグネチャを使って作るので、この順に並べる
        Microsoft::WRL::ComPtr<ID3D12RootSignature> m_rootSignature;
        Microsoft::WRL::ComPtr<ID3D12PipelineState> m_pipelineState;
    };
}
