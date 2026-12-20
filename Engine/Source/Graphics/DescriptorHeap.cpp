#include "Graphics/DescriptorHeap.h"
#include "Core/Log.h"
#include "Graphics/DxHelper.h"

#include <directx/d3dx12.h>

#include <format>
#include <stdexcept>
#include <string>

namespace Shakunage
{
    DescriptorHeap::DescriptorHeap(ID3D12Device* device, UINT capacity)
        : m_capacity(capacity)
        , m_descriptorSize(device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV))
    {
        // テクスチャなどの札を置く棚を、シェーダーから見える形で作る
        D3D12_DESCRIPTOR_HEAP_DESC desc{};
        desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
        desc.NumDescriptors = capacity;
        desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
        ThrowIfFailed(
            device->CreateDescriptorHeap(&desc, IID_PPV_ARGS(&m_heap)),
            "ディスクリプタヒープの作成");

        Log::Info(std::format("ディスクリプタヒープを作成（{} マス）", capacity));
    }

    UINT DescriptorHeap::Allocate()
    {
        // 棚がいっぱいなら、知らせて止める
        if (m_nextIndex >= m_capacity)
        {
            const std::string message = std::format("ディスクリプタヒープに空きがない（{} マスまで）", m_capacity);
            Log::Error(message);
            throw std::runtime_error(message);
        }

        // 前から順に貸し出す
        const UINT index = m_nextIndex;
        ++m_nextIndex;
        return index;
    }

    D3D12_CPU_DESCRIPTOR_HANDLE DescriptorHeap::GetCpuHandle(UINT index) const
    {
        // 棚の先頭から、1マスの大きさ × index だけずらした住所
        return CD3DX12_CPU_DESCRIPTOR_HANDLE(
            m_heap->GetCPUDescriptorHandleForHeapStart(),
            static_cast<INT>(index),
            m_descriptorSize);
    }

    D3D12_GPU_DESCRIPTOR_HANDLE DescriptorHeap::GetGpuHandle(UINT index) const
    {
        return CD3DX12_GPU_DESCRIPTOR_HANDLE(
            m_heap->GetGPUDescriptorHandleForHeapStart(),
            static_cast<INT>(index),
            m_descriptorSize);
    }

    ID3D12DescriptorHeap* DescriptorHeap::GetHeap() const
    {
        return m_heap.Get();
    }
}
