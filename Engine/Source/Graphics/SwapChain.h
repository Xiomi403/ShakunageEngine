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

#include <vector>

namespace Shakunage
{
    class GraphicsDevice;

    // 裏で描く画面と表に出す画面を入れ替える仕組みを作って持つクラス
    // 描き込み先になるバックバッファと、それを指す RTV もここで持つ
    class SwapChain
    {
    public:
        // hwnd のウィンドウに表示する、bufferCount 枚のバックバッファを持つスワップチェーンを作る
        // 大きさはウィンドウの今の大きさを自動で読む
        SwapChain(const GraphicsDevice& device, HWND hwnd, UINT bufferCount);
        ~SwapChain();

        SwapChain(const SwapChain&) = delete;
        SwapChain& operator=(const SwapChain&) = delete;

        // 裏で描き終えた画面を表に出す
        // vsync が true なら画面の書き換えの合図を待ってから出す
        void Present(bool vsync);
        // バックバッファを width × height の大きさで作り直す
        // GPU がバックバッファを使い終えてから呼ぶこと
        void Resize(const GraphicsDevice& device, UINT width, UINT height);

        // 今のフレームで描き込む裏の画面の番号を返す。Present するたびに次の番号に変わる
        UINT GetCurrentBackBufferIndex() const;
        // index 番のバックバッファを、持ち主はこのクラスのまま、見るだけのポインタで返す
        ID3D12Resource* GetBackBuffer(UINT index) const;
        // index 番のバックバッファを指す RTV の、棚の中の位置を返す
        D3D12_CPU_DESCRIPTOR_HANDLE GetRtvHandle(UINT index) const;

    private:
        // バックバッファごとに、描き込み先を指す RTV を作る
        void CreateRenderTargetViews(ID3D12Device* device);

        // 画面の色の形式。赤・緑・青・透明度を 8 ビットずつ、0〜1 の値として持つ
        static constexpr DXGI_FORMAT kBackBufferFormat = DXGI_FORMAT_R8G8B8A8_UNORM;

        // VSync を切ったときに、画面の書き換えを待たずに出せる環境かどうか
        bool m_isTearingSupported = false;

        // スワップチェーンを先に作り、そこからバックバッファを取り出すので、この順に並べる
        Microsoft::WRL::ComPtr<IDXGISwapChain4> m_swapChain;
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_rtvHeap;
        UINT m_rtvDescriptorSize = 0;
        std::vector<Microsoft::WRL::ComPtr<ID3D12Resource>> m_backBuffers;
    };
}
