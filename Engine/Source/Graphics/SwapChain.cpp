#include "Graphics/SwapChain.h"
#include "Core/Log.h"
#include "Graphics/DxHelper.h"
#include "Graphics/GraphicsDevice.h"

#include <directx/d3dx12.h>

#include <string>

namespace Shakunage
{
    SwapChain::SwapChain(const GraphicsDevice& device, HWND hwnd, UINT bufferCount)
    {
        IDXGIFactory6* factory = device.GetFactory();

        // VSync を切ったときに画面の書き換えを待たずに出せるかを調べる
        // 対応していない環境でも動けるよう、失敗しても止めない
        BOOL allowTearing = FALSE;
        const HRESULT tearingResult = factory->CheckFeatureSupport(
            DXGI_FEATURE_PRESENT_ALLOW_TEARING,
            &allowTearing,
            sizeof(allowTearing));
        m_isTearingSupported = SUCCEEDED(tearingResult) && allowTearing == TRUE;

        // スワップチェーンの設定を埋める
        // 幅と高さを 0 にすると、ウィンドウの今の大きさが使われる
        // FLIP_DISCARD は DX12 で使える入れ替え方で、表に出した後の古い画面の中身は捨てる
        DXGI_SWAP_CHAIN_DESC1 swapChainDesc{};
        swapChainDesc.Width = 0;
        swapChainDesc.Height = 0;
        swapChainDesc.Format = kBackBufferFormat;
        swapChainDesc.SampleDesc.Count = 1;
        swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        swapChainDesc.BufferCount = bufferCount;
        swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
        swapChainDesc.Flags = m_isTearingSupported ? DXGI_SWAP_CHAIN_FLAG_ALLOW_TEARING : 0;

        // DX12 では、デバイスではなくコマンドキューを渡して作る
        // 作れるのは古い型の IDXGISwapChain1 なので、受け取ってから新しい型に変える
        Microsoft::WRL::ComPtr<IDXGISwapChain1> swapChain1;
        ThrowIfFailed(
            factory->CreateSwapChainForHwnd(
                device.GetCommandQueue(),
                hwnd,
                &swapChainDesc,
                nullptr,
                nullptr,
                &swapChain1),
            "スワップチェーンの作成");
        ThrowIfFailed(
            swapChain1.As(&m_swapChain),
            "IDXGISwapChain4 への変換");

        // Alt+Enter の全画面切り替えは、リサイズに対応してから自分で扱うので、DXGI に任せない
        ThrowIfFailed(
            factory->MakeWindowAssociation(hwnd, DXGI_MWA_NO_ALT_ENTER),
            "Alt+Enter の無効化");

        // RTV を並べる棚を、バックバッファの枚数分だけ作る
        ID3D12Device* d3dDevice = device.GetDevice();
        D3D12_DESCRIPTOR_HEAP_DESC heapDesc{};
        heapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
        heapDesc.NumDescriptors = bufferCount;
        heapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
        ThrowIfFailed(
            d3dDevice->CreateDescriptorHeap(&heapDesc, IID_PPV_ARGS(&m_rtvHeap)),
            "RTV ヒープの作成");

        // 棚の1枠の大きさは GPU ごとに違うので、デバイスに尋ねて覚えておく
        m_rtvDescriptorSize = d3dDevice->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

        m_backBuffers.resize(bufferCount);
        CreateRenderTargetViews(d3dDevice);

        Log::Info("スワップチェーンを作成（バックバッファ "
            + std::to_string(bufferCount)
            + " 枚）");
    }

    SwapChain::~SwapChain()
    {
        Log::Info("スワップチェーンを破棄");
    }

    void SwapChain::Present(bool vsync)
    {
        // 1 なら画面の書き換え1回ごと、0 なら待たずに出す
        const UINT syncInterval = vsync ? 1 : 0;

        // 待たずに出すときは、対応していれば画面の途中で入れ替わることを許す
        const UINT presentFlags = (!vsync && m_isTearingSupported) ? DXGI_PRESENT_ALLOW_TEARING : 0;

        ThrowIfFailed(
            m_swapChain->Present(syncInterval, presentFlags),
            "画面の入れ替え");
    }

    void SwapChain::Resize(const GraphicsDevice& device, UINT width, UINT height)
    {
        // ResizeBuffers は、バックバッファを1つでも握っていると失敗するので、先にすべて手放す
        for (Microsoft::WRL::ComPtr<ID3D12Resource>& backBuffer : m_backBuffers)
        {
            backBuffer.Reset();
        }

        // 枚数・色の形式・フラグは作ったときと同じものを渡す必要があるので、今の設定を読み出して使い回す
        DXGI_SWAP_CHAIN_DESC1 swapChainDesc{};
        ThrowIfFailed(
            m_swapChain->GetDesc1(&swapChainDesc),
            "スワップチェーンの設定の取得");
        ThrowIfFailed(
            m_swapChain->ResizeBuffers(
                swapChainDesc.BufferCount,
                width,
                height,
                swapChainDesc.Format,
                swapChainDesc.Flags),
            "バックバッファの大きさの変更");

        // 新しいバックバッファを取り出し、RTV を同じ棚の位置に置き直す
        CreateRenderTargetViews(device.GetDevice());

        Log::Info("スワップチェーンの大きさを変更（"
            + std::to_string(width)
            + "x"
            + std::to_string(height)
            + "）");
    }

    UINT SwapChain::GetCurrentBackBufferIndex() const
    {
        return m_swapChain->GetCurrentBackBufferIndex();
    }

    ID3D12Resource* SwapChain::GetBackBuffer(UINT index) const
    {
        return m_backBuffers[index].Get();
    }

    D3D12_CPU_DESCRIPTOR_HANDLE SwapChain::GetRtvHandle(UINT index) const
    {
        // RTV は棚に1枚ずつ並べてあるので、先頭から index 枠ぶんずらした位置になる
        return CD3DX12_CPU_DESCRIPTOR_HANDLE(
            m_rtvHeap->GetCPUDescriptorHandleForHeapStart(),
            static_cast<INT>(index),
            m_rtvDescriptorSize);
    }

    void SwapChain::CreateRenderTargetViews(ID3D12Device* device)
    {
        // 棚の先頭の位置から始め、1枚ごとに1枠ずつずらして RTV を置いていく
        CD3DX12_CPU_DESCRIPTOR_HANDLE rtvHandle(m_rtvHeap->GetCPUDescriptorHandleForHeapStart());

        for (UINT i = 0; i < m_backBuffers.size(); ++i)
        {
            ThrowIfFailed(
                m_swapChain->GetBuffer(i, IID_PPV_ARGS(&m_backBuffers[i])),
                "バックバッファの取得");

            device->CreateRenderTargetView(m_backBuffers[i].Get(), nullptr, rtvHandle);
            rtvHandle.Offset(1, m_rtvDescriptorSize);
        }
    }
}
