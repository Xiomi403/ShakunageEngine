#include "Graphics/ConstantBuffer.h"
#include "Core/Log.h"
#include "Graphics/DxHelper.h"

#include <directx/d3dx12.h>

#include <cstring>
#include <format>
#include <stdexcept>

namespace Shakunage
{
    namespace
    {
        // size を、alignment の倍数に切り上げる
        UINT AlignUp(UINT size, UINT alignment)
        {
            return (size + alignment - 1) / alignment * alignment;
        }
    }

    ConstantBuffer::ConstantBuffer(ID3D12Device* device, UINT dataSize, UINT bufferCount)
        : m_dataSize(dataSize)
        , m_regionSize(AlignUp(dataSize, D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT))
    {
        // CPU から書けて GPU からも読めるアップロードヒープに、場所を bufferCount 個並べた大きさで作る
        const CD3DX12_HEAP_PROPERTIES heapProperties(D3D12_HEAP_TYPE_UPLOAD);
        const CD3DX12_RESOURCE_DESC desc = CD3DX12_RESOURCE_DESC::Buffer(static_cast<UINT64>(m_regionSize) * bufferCount);
        ThrowIfFailed(
            device->CreateCommittedResource(
                &heapProperties,
                D3D12_HEAP_FLAG_NONE,
                &desc,
                D3D12_RESOURCE_STATE_GENERIC_READ,
                nullptr,
                IID_PPV_ARGS(&m_buffer)),
            "定数バッファの作成");

        // CPU から書き込む住所を開き、片付けるまで閉じない
        // 読み取る範囲を 0〜0 にして、CPU からは読まないことを伝える
        const CD3DX12_RANGE readRange(0, 0);
        void* mappedData = nullptr;
        ThrowIfFailed(
            m_buffer->Map(0, &readRange, &mappedData),
            "定数バッファを開く");
        m_mappedData = static_cast<std::byte*>(mappedData);

        Log::Info(std::format("定数バッファを作成（{} バイト × {} か所）", m_regionSize, bufferCount));
    }

    ConstantBuffer::~ConstantBuffer()
    {
        // GPU を待つのは持ち主の Renderer の役目。ここでは開いた住所を閉じるだけ
        m_buffer->Unmap(0, nullptr);
    }

    void ConstantBuffer::UploadBytes(UINT index, std::span<const std::byte> data)
    {
        UploadBytes(index, data.data(), static_cast<UINT>(data.size()));
    }

    void ConstantBuffer::Bind(UINT index, ID3D12GraphicsCommandList* commandList, UINT rootParameterIndex) const
    {
        // index 番の場所の GPU での住所を、ルートシグネチャの rootParameterIndex 番に渡す
        const D3D12_GPU_VIRTUAL_ADDRESS address = m_buffer->GetGPUVirtualAddress() + static_cast<UINT64>(m_regionSize) * index;
        commandList->SetGraphicsRootConstantBufferView(rootParameterIndex, address);
    }

    void ConstantBuffer::UploadBytes(UINT index, const void* data, UINT size)
    {
        // 用意した大きさより大きい値は入らないので、知らせて止める
        if (size > m_dataSize)
        {
            Log::Error(std::format("定数バッファに入らない（{} バイト。入るのは {} バイトまで）", size, m_dataSize));
            throw std::runtime_error("constant data too large");
        }

        // index 番の場所の先頭に、値をそのまま写す
        std::byte* destination = m_mappedData + static_cast<std::size_t>(m_regionSize) * index;
        std::memcpy(destination, data, size);
    }
}
