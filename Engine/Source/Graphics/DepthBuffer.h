#pragma once

#include <directx/d3d12.h>
#include <wrl/client.h>

namespace Shakunage
{
    // 画素ごとに、今までで一番手前の奥行きを控える深度バッファを作って持つクラス
    // GPU はこの控えと比べて、手前の物だけを塗る
    class DepthBuffer
    {
    public:
        // renderTarget と同じ大きさの深度バッファを作る
        DepthBuffer(ID3D12Device* device, ID3D12Resource* renderTarget);

        DepthBuffer(const DepthBuffer&) = delete;
        DepthBuffer& operator=(const DepthBuffer&) = delete;

        // renderTarget と同じ大きさで作り直す
        // GPU が深度バッファを使い終えてから呼ぶこと
        void Resize(ID3D12Device* device, ID3D12Resource* renderTarget);
        // 控えを全部一番奥に戻す命令を書き込む。毎フレーム、描く前に呼ぶ
        void Clear(ID3D12GraphicsCommandList* commandList) const;

        // 深度バッファを指す DSV の、棚の中の位置を返す
        D3D12_CPU_DESCRIPTOR_HANDLE GetDsvHandle() const;

    private:
        // renderTarget と同じ大きさの深度バッファと、それを指す DSV を作る
        void CreateDepthBuffer(ID3D12Device* device, ID3D12Resource* renderTarget);

        // DSV を1つだけ置く棚。大きさが変わっても棚は使い回す
        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_dsvHeap;
        Microsoft::WRL::ComPtr<ID3D12Resource> m_depthBuffer;
    };
}
