#pragma once

#include "Graphics/ConstantBuffer.h"
#include "Graphics/DepthBuffer.h"
#include "Graphics/DescriptorHeap.h"
#include "Graphics/IndexBuffer.h"
#include "Graphics/Material.h"
#include "Graphics/MaterialLayout.h"
#include "Graphics/PipelineState.h"
#include "Graphics/Shader.h"
#include "Graphics/ShaderCompiler.h"
#include "Graphics/ShaderConstants.h"
#include "Graphics/SwapChain.h"
#include "Graphics/Texture.h"
#include "Graphics/Vertex.h"
#include "Graphics/VertexBuffer.h"

#include <directx/d3d12.h>
#include <wrl/client.h>

#include <array>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace Shakunage
{
    class GraphicsDevice;
    class ImGuiLayer;
    struct Camera;
    struct DirectionalLight;

    // 毎フレームの描画の流れをまとめるクラス
    // GPU に渡す描く仕事を書き込み、画面を塗って表に出す
    class Renderer
    {
    public:
        // hwnd のウィンドウに描くための準備をする
        // device は持ち主の Application が片付けるまで覚えておき、毎フレームの同期に使う
        Renderer(GraphicsDevice& device, HWND hwnd, UINT bufferCount);
        // GPU の仕事が終わるのを待ってから片付ける
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;

        // 画面を clearColor で塗り、vertices を indices の順に結んだ三角形に画像を貼って
        // objectConstants の値で動かし、material の値で色を付けて、light の光を当て、
        // camera から見た形で描き、その上に imGuiLayer が締めた UI を描いて、表に出す
        void Render(
            const std::array<float, 4>& clearColor,
            bool vsync,
            const Camera& camera,
            const DirectionalLight& light,
            std::span<const Vertex> vertices,
            std::span<const std::uint16_t> indices,
            const ObjectConstants& objectConstants,
            const Material& material,
            const ImGuiLayer& imGuiLayer);

        // 画面の大きさを width × height に合わせて作り直す
        void Resize(UINT width, UINT height);

        // シェーダーのファイルを読み込み直し、PSO を作り直す
        // 成功したら true を返す。失敗したら今のシェーダーのまま描き続け、false を返す
        bool ReloadShaders();

        // 今のピクセルシェーダーの cbuffer MaterialConstants の中身の一覧を返す
        const MaterialLayout& GetMaterialLayout() const;

    private:
        // バックバッファの枚数分のコマンドアロケータと、コマンドリストを1つ作る
        void CreateCommandObjects(UINT bufferCount);
        // index 番のバックバッファの使い道を before から after に切り替える命令を書き込む
        void TransitionBackBuffer(UINT index, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after);
        // 描く範囲を、index 番のバックバッファ全体に合わせる命令を書き込む
        void SetViewportToBackBuffer(UINT index);
        // index 番のバックバッファの幅 ÷ 高さを返す。高さが 0 のときは補正しない値を返す
        float CalculateAspectRatio(UINT index) const;
        // 書き込んだ命令を締めて、GPU に渡す
        void ExecuteCommandList();
        // Basic.hlsl を、entryPoint の関数から始まる target の種類のシェーダーとしてコンパイルして返す
        // マテリアルの値が定数バッファに入りきらないときも、失敗として例外を投げる
        std::unique_ptr<Shader> CompileShader(const wchar_t* entryPoint, const wchar_t* target) const;

        // 持ち主は Application で、Renderer は見るだけ
        // 毎フレームの同期と、片付ける前の待ちに使う
        GraphicsDevice& m_graphicsDevice;

        // 画面の入れ替えを受け持つ部品。Renderer と同じ寿命なので直接持つ
        SwapChain m_swapChain;

        // 画素ごとの奥行きを控える部品。バックバッファと同じ大きさにするので、SwapChain の後に並べる
        DepthBuffer m_depthBuffer;

        // 命令を書き込む紙。GPU が読み終えるまで書き直せないので、バックバッファ1枚につき1つ持つ
        std::vector<Microsoft::WRL::ComPtr<ID3D12CommandAllocator>> m_commandAllocators;
        // 紙に命令を書き込むペン。書き終えたら次の紙に持ち替えるので1つでよい
        Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> m_commandList;
        // バックバッファごとに、最後に頼んだ仕事のフェンスの番号
        std::vector<std::uint64_t> m_frameFenceValues;

        // HLSL をコンパイルする係。シェーダーを作るときに使うので、シェーダーより先に並べる
        ShaderCompiler m_shaderCompiler;
        // 立方体を塗るシェーダー。PSO を作るときに使うので、PSO より先に並べる
        // 読み込み直すときに作り直すので、unique_ptr で持つ
        std::unique_ptr<Shader> m_vertexShader;
        std::unique_ptr<Shader> m_pixelShader;
        // シェーダーと塗り方を固めた設定。シェーダーと一緒に作り直す
        std::unique_ptr<PipelineState> m_pipelineState;
        // 描く頂点を GPU へ写す場所
        VertexBuffer m_vertexBuffer;
        // 頂点を使う順番を GPU へ写す場所
        IndexBuffer m_indexBuffer;
        // 物ごとの値を GPU へ写す場所
        ConstantBuffer m_objectConstantBuffer;
        // 画面ごとの値を GPU へ写す場所
        ConstantBuffer m_frameConstantBuffer;
        // マテリアルの値を GPU へ写す場所
        ConstantBuffer m_materialConstantBuffer;
        // シェーダーが読む物の札を並べる棚。画像はこの棚に札を書くので、画像より先に並べる
        DescriptorHeap m_srvHeap;
        // 立方体に貼る画像
        Texture m_texture;
    };
}
