#pragma once

#include <directx/d3d12.h>
#include <wrl/client.h>

namespace Shakunage
{
    // シェーダーが読む物の札（ディスクリプタ）を並べる棚を作って持つクラス
    // 棚のマスは前から順に貸し出す。マスを返す仕組みは、使い道ができたら足す
    class DescriptorHeap
    {
    public:
        // シェーダーから見える棚を、capacity マスぶん作る
        DescriptorHeap(ID3D12Device* device, UINT capacity);

        DescriptorHeap(const DescriptorHeap&) = delete;
        DescriptorHeap& operator=(const DescriptorHeap&) = delete;

        // 空いているマスを1つ貸し出し、その番号を返す。空きが無ければ知らせて止める
        UINT Allocate();

        // index 番のマスの、CPU から札を書き込むときの住所を返す
        D3D12_CPU_DESCRIPTOR_HANDLE GetCpuHandle(UINT index) const;
        // index 番のマスの、GPU が札を読むときの住所を返す
        D3D12_GPU_DESCRIPTOR_HANDLE GetGpuHandle(UINT index) const;
        // 持ち主はこのクラスのまま、見るだけのポインタを返す
        ID3D12DescriptorHeap* GetHeap() const;

    private:
        // 棚のマスの数と、1マスの大きさ。1マスの大きさは GPU によって違うので、デバイスに聞く
        UINT m_capacity;
        UINT m_descriptorSize;
        // 次に貸し出すマスの番号
        UINT m_nextIndex = 0;

        Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> m_heap;
    };
}
