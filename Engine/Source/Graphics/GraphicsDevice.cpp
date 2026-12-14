#include "Graphics/GraphicsDevice.h"
#include "Core/Log.h"
#include "Graphics/AdapterSelector.h"
#include "Graphics/DebugLayer.h"
#include "Graphics/DxHelper.h"
#include "Graphics/GraphicsConstants.h"

// DX12 と DXGI のライブラリをリンクする
// 描画のことを Graphics の中で完結させるため、プロジェクト設定ではなくここに書く
#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")

namespace Shakunage
{
    GraphicsDevice::GraphicsDevice()
    {
        // デバイスより先に有効にしないと、デバイスの作成時の誤りを見てもらえない
        DebugLayer::Enable();

        // GPU を探すためのファクトリを作る
        // スワップチェーンを作るときにも使うので、メンバとして持ち続ける
        ThrowIfFailed(
            CreateDXGIFactory2(0, IID_PPV_ARGS(&m_factory)),
            "DXGIファクトリの作成");

        Microsoft::WRL::ComPtr<IDXGIAdapter1> adapter = AdapterSelector::Select(m_factory.Get());

        // 選んだ GPU の窓口を作り、m_device に受け取る
        ThrowIfFailed(
            D3D12CreateDevice(adapter.Get(), kMinFeatureLevel, IID_PPV_ARGS(&m_device)),
            "DX12デバイスの作成");

        Log::Info("DX12デバイスを作成");

        // GPU に仕事を渡す窓口を作る
        // DIRECT は描画・計算・コピーのすべてを受け付ける種類で、画面に出す仕事にはこれを使う
        D3D12_COMMAND_QUEUE_DESC queueDesc{};
        queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;
        queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
        ThrowIfFailed(
            m_device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&m_commandQueue)),
            "コマンドキューの作成");

        Log::Info("コマンドキューを作成");

        // GPU の仕事の進み具合を知るための目印を、番号 0 から始めて作る
        ThrowIfFailed(
            m_device->CreateFence(m_fenceValue, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&m_fence)),
            "フェンスの作成");

        // 番号が届いたときに CPU を起こしてもらう合図を作る
        m_fenceEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if (m_fenceEvent == nullptr)
        {
            ThrowIfFailed(
                HRESULT_FROM_WIN32(GetLastError()),
                "フェンスの合図の作成");
        }

        Log::Info("フェンスを作成");
    }

    GraphicsDevice::~GraphicsDevice()
    {
        // 合図は ComPtr ではないので、自分で閉じる
        // メンバの ComPtr は、宣言と逆の順に自動で片付けられる
        CloseHandle(m_fenceEvent);
        Log::Info("DX12デバイスを破棄");
    }

    void GraphicsDevice::WaitForGpu()
    {
        // 今までの仕事の終わりに番号を書いてもらい、その番号が届くまで待つ
        WaitForFenceValue(Signal());
    }

    std::uint64_t GraphicsDevice::Signal()
    {
        // 番号を1つ進め、キューに積んだ仕事がすべて終わったら、その番号を目印に書いてもらう
        ++m_fenceValue;
        ThrowIfFailed(
            m_commandQueue->Signal(m_fence.Get(), m_fenceValue),
            "フェンスへの合図");

        return m_fenceValue;
    }

    void GraphicsDevice::WaitForFenceValue(std::uint64_t fenceValue)
    {
        // もう番号が届いていれば、待たずに戻る
        if (m_fence->GetCompletedValue() >= fenceValue)
        {
            return;
        }

        // 番号が届いたら合図を鳴らしてもらうよう頼み、鳴るまで CPU を眠らせる
        ThrowIfFailed(
            m_fence->SetEventOnCompletion(fenceValue, m_fenceEvent),
            "フェンスの待ち合わせ");
        WaitForSingleObject(m_fenceEvent, INFINITE);
    }

    IDXGIFactory6* GraphicsDevice::GetFactory() const
    {
        return m_factory.Get();
    }

    ID3D12Device* GraphicsDevice::GetDevice() const
    {
        return m_device.Get();
    }

    ID3D12CommandQueue* GraphicsDevice::GetCommandQueue() const
    {
        return m_commandQueue.Get();
    }
}
