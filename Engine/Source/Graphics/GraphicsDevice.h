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
#include <dxgi1_6.h>
#include <wrl/client.h>

#include <cstdint>

namespace Shakunage
{
    // GPU への窓口になるデバイスと、GPU に仕事を渡すコマンドキューを作って持つクラス
    // キューに渡した仕事が終わるのを待つためのフェンスも持つ
    class GraphicsDevice
    {
    public:
        // デバッグレイヤーを有効にし、GPU を選んでデバイスとコマンドキューとフェンスを作る
        GraphicsDevice();
        ~GraphicsDevice();

        GraphicsDevice(const GraphicsDevice&) = delete;
        GraphicsDevice& operator=(const GraphicsDevice&) = delete;

        // コマンドキューに渡した仕事が、GPU ですべて終わるまで待つ
        // GPU が使っている物を片付ける前や、作り直す前に呼ぶ
        void WaitForGpu();
        // ここまでにキューに渡した仕事がすべて終わったら書き込まれる番号を頼み、その番号を返す
        std::uint64_t Signal();
        // フェンスに fenceValue 以上の番号が書き込まれるまで待つ。もう届いていれば待たずに戻る
        void WaitForFenceValue(std::uint64_t fenceValue);

        // 3つとも、持ち主はこのクラスのまま、見るだけのポインタを返す
        IDXGIFactory6* GetFactory() const;
        ID3D12Device* GetDevice() const;
        ID3D12CommandQueue* GetCommandQueue() const;

    private:
        // ファクトリからデバイスを、デバイスからコマンドキューとフェンスを作るので、この順に並べる
        Microsoft::WRL::ComPtr<IDXGIFactory6> m_factory;
        Microsoft::WRL::ComPtr<ID3D12Device> m_device;
        Microsoft::WRL::ComPtr<ID3D12CommandQueue> m_commandQueue;

        // GPU が仕事を終えるたびに番号を書き込んでもらう目印と、最後に頼んだ番号
        Microsoft::WRL::ComPtr<ID3D12Fence> m_fence;
        std::uint64_t m_fenceValue = 0;

        // 目印に番号が届いたことを CPU に知らせてもらうための合図
        HANDLE m_fenceEvent = nullptr;
    };
}
