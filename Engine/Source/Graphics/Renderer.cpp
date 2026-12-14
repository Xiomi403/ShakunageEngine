#include "Graphics/Renderer.h"
#include "Core/Log.h"
#include "Graphics/DxHelper.h"
#include "Graphics/GraphicsDevice.h"
#include "UI/ImGuiLayer.h"

#include <directx/d3dx12.h>

namespace Shakunage
{
    Renderer::Renderer(GraphicsDevice& device, HWND hwnd, UINT bufferCount)
        : m_graphicsDevice(device)
        , m_swapChain(device, hwnd, bufferCount)
    {
        CreateCommandObjects(bufferCount);

        Log::Info("Renderer を作成");
    }

    Renderer::~Renderer()
    {
        // GPU が使っている途中の紙や画面を片付けないよう、メンバが片付けられる前に GPU の仕事が終わるのを待つ
        m_graphicsDevice.WaitForGpu();

        Log::Info("Renderer を破棄");
    }

    void Renderer::Render(const std::array<float, 4>& clearColor, bool vsync, const ImGuiLayer& imGuiLayer)
    {
        // 今のフレームで描く裏の画面の番号を聞く
        const UINT index = m_swapChain.GetCurrentBackBufferIndex();

        // この番号の紙を GPU がまだ読んでいるかもしれないので、前にこの紙で頼んだ仕事が終わるまで待つ
        m_graphicsDevice.WaitForFenceValue(m_frameFenceValues[index]);

        // 紙を白紙に戻し、ペンをその紙に当てる
        ID3D12CommandAllocator* allocator = m_commandAllocators[index].Get();
        ThrowIfFailed(
            allocator->Reset(),
            "コマンドアロケータのリセット");
        ThrowIfFailed(
            m_commandList->Reset(allocator, nullptr),
            "コマンドリストのリセット");

        // 表示用から描き込み用に切り替える
        TransitionBackBuffer(index, D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);

        // 描き込み先をこのバックバッファに決め、背景を塗ってから、その上に UI を描く
        const D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = m_swapChain.GetRtvHandle(index);
        m_commandList->OMSetRenderTargets(1, &rtvHandle, FALSE, nullptr);
        m_commandList->ClearRenderTargetView(rtvHandle, clearColor.data(), 0, nullptr);
        imGuiLayer.Draw(m_commandList.Get());

        // 表示用に戻す
        TransitionBackBuffer(index, D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);

        ExecuteCommandList();
        m_swapChain.Present(vsync);

        // この紙で頼んだ仕事がいつ終わったか分かるよう、番号を覚えておく
        m_frameFenceValues[index] = m_graphicsDevice.Signal();
    }

    void Renderer::Resize(UINT width, UINT height)
    {
        // GPU が古いバックバッファを使い終わるまで、全部の仕事を待つ
        m_graphicsDevice.WaitForGpu();

        m_swapChain.Resize(m_graphicsDevice, width, height);
    }

    void Renderer::CreateCommandObjects(UINT bufferCount)
    {
        ID3D12Device* device = m_graphicsDevice.GetDevice();

        // GPU が前のフレームの紙を読んでいる間も次のフレームを書けるよう、バックバッファの枚数分の紙を作る
        m_commandAllocators.resize(bufferCount);
        for (Microsoft::WRL::ComPtr<ID3D12CommandAllocator>& allocator : m_commandAllocators)
        {
            ThrowIfFailed(
                device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, IID_PPV_ARGS(&allocator)),
                "コマンドアロケータの作成");
        }

        // ペンは1本あれば足りる
        // 作った直後は書き込み中の状態なので一度締めておき、毎フレームの最初に Reset で開き直す
        ThrowIfFailed(
            device->CreateCommandList(
                0,
                D3D12_COMMAND_LIST_TYPE_DIRECT,
                m_commandAllocators[0].Get(),
                nullptr,
                IID_PPV_ARGS(&m_commandList)),
            "コマンドリストの作成");
        ThrowIfFailed(
            m_commandList->Close(),
            "コマンドリストを閉じる");

        // まだ何も頼んでいないので、どの紙も番号 0 のまま待たずに使える
        m_frameFenceValues.resize(bufferCount, 0);

        Log::Info("コマンドリストを作成");
    }

    void Renderer::TransitionBackBuffer(UINT index, D3D12_RESOURCE_STATES before, D3D12_RESOURCE_STATES after)
    {
        // GPU に「この画面の使い道を切り替える」と伝える命令を書き込む
        // 切り替えを伝えないと、GPU が表示している途中の画面に描いてしまうことがある
        const CD3DX12_RESOURCE_BARRIER barrier = CD3DX12_RESOURCE_BARRIER::Transition(
            m_swapChain.GetBackBuffer(index),
            before,
            after);
        m_commandList->ResourceBarrier(1, &barrier);
    }

    void Renderer::ExecuteCommandList()
    {
        // 書き終えた紙を締め、コマンドキューに渡して GPU に実行してもらう
        ThrowIfFailed(
            m_commandList->Close(),
            "コマンドリストを閉じる");

        ID3D12CommandList* const commandList = m_commandList.Get();
        m_graphicsDevice.GetCommandQueue()->ExecuteCommandLists(1, &commandList);
    }
}
