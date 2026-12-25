#pragma once

// Windows.h から使わない部分を省き、min と max が標準ライブラリとぶつかるのを防ぐ
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <directx/d3d12.h>
#include <wrl/client.h>

#include <string>
#include <vector>

struct ImGui_ImplDX12_InitInfo;

namespace Shakunage
{
    class GraphicsDevice;

    // Dear ImGui の準備・毎フレームの始めと締め・描画・片付けを受け持つクラス
    // パネルの中身は持たず、BeginFrame と EndFrame の間に Application の OnImGui が組む
    class ImGuiLayer
    {
    public:
        // hwnd のウィンドウと device で ImGui を使えるようにし、パネルの文字に使うフォントを読み込む
        // device は持ち主の Application が片付けるまで覚えておき、片付ける前の待ちに使う
        ImGuiLayer(
            GraphicsDevice& device,
            HWND hwnd,
            UINT bufferCount,
            const std::string& fontPath,
            float fontSize);
        // GPU の仕事が終わるのを待ってから ImGui を片付ける
        ~ImGuiLayer();

        ImGuiLayer(const ImGuiLayer&) = delete;
        ImGuiLayer& operator=(const ImGuiLayer&) = delete;

        // 新しいフレームの UI を組み始める
        // 窓全体を、パネルをくっつけられる場所にする
        void BeginFrame();
        // 組んだ UI を締めて、描く形に変える
        void EndFrame();
        // 締めた UI を描く命令を commandList に書き込む
        // 呼ぶ前に、描き込み先のバックバッファを OMSetRenderTargets で決めておくこと
        void Draw(ID3D12GraphicsCommandList* commandList) const;

        // パネルの上でマウスを使っているか、パネルに文字を打っている間は true を返す
        bool IsUsingInput() const;

    private:
        // fontPath のフォントを読み込み、パネルの文字に使う。見つからなければ ImGui の最初の文字のまま続ける
        void LoadFont(const std::string& fontPath, float fontSize);

        // ImGui が文字の画像などを置くための、シェーダーから見えるディスクリプタヒープを作る
        void CreateSrvHeap(ID3D12Device* device);

        // ImGui に頼まれたときに、ヒープの空いている場所を1つ渡す
        static void AllocateSrvDescriptor(
            ImGui_ImplDX12_InitInfo* info,
            D3D12_CPU_DESCRIPTOR_HANDLE* outCpuHandle,
            D3D12_GPU_DESCRIPTOR_HANDLE* outGpuHandle);
        // ImGui が使い終えた場所を、空いている場所に戻す
        static void FreeSrvDescriptor(
            ImGui_ImplDX12_InitInfo* info,
            D3D12_CPU_DESCRIPTOR_HANDLE cpuHandle,
            D3D12_GPU_DESCRIPTOR_HANDLE gpuHandle);

        // ヒープの場所の数。ImGui が使うのは文字の画像など数枚なので、余裕を持たせておく
        static constexpr UINT kSrvDescriptorCount = 64;

        // 持ち主は Application で、ImGuiLayer は見るだけ
        GraphicsDevice& m_graphicsDevice;

        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_srvHeap;
        UINT m_srvDescriptorSize = 0;
        // ヒープの中で、まだ誰にも渡していない場所の番号
        std::vector<UINT> m_freeSrvIndices;
    };
}
