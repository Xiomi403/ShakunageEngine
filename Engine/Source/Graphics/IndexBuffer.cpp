#include "Graphics/IndexBuffer.h"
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
        // インデックス1つの形式。std::uint16_t と同じ、0〜65535 の数
        constexpr DXGI_FORMAT kIndexFormat = DXGI_FORMAT_R16_UINT;
    }

    IndexBuffer::IndexBuffer(ID3D12Device* device, UINT maxIndexCount, UINT bufferCount)
        : m_maxIndexCount(maxIndexCount)
        , m_regionSize(static_cast<UINT>(sizeof(std::uint16_t)) * maxIndexCount)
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
            "インデックスバッファの作成");

        // CPU から書き込む住所を開き、片付けるまで閉じない
        // 読み取る範囲を 0〜0 にして、CPU からは読まないことを伝える
        const CD3DX12_RANGE readRange(0, 0);
        void* mappedData = nullptr;
        ThrowIfFailed(
            m_buffer->Map(0, &readRange, &mappedData),
            "インデックスバッファを開く");
        m_mappedData = static_cast<std::byte*>(mappedData);

        Log::Info(std::format("インデックスバッファを作成（{} 個 × {} か所）", maxIndexCount, bufferCount));
    }

    IndexBuffer::~IndexBuffer()
    {
        // GPU を待つのは持ち主の Renderer の役目。ここでは開いた住所を閉じるだけ
        m_buffer->Unmap(0, nullptr);
    }

    void IndexBuffer::Upload(UINT index, std::span<const std::uint16_t> indices)
    {
        // 用意した数より多いインデックスは入らないので、知らせて止める
        if (indices.size() > m_maxIndexCount)
        {
            Log::Error(std::format("インデックスが多すぎる（{} 個。入るのは {} 個まで）", indices.size(), m_maxIndexCount));
            throw std::runtime_error("too many indices");
        }

        // index 番の場所の先頭に、インデックスをそのまま写す
        std::byte* destination = m_mappedData + static_cast<std::size_t>(m_regionSize) * index;
        std::memcpy(destination, indices.data(), indices.size_bytes());
    }

    void IndexBuffer::Bind(UINT index, ID3D12GraphicsCommandList* commandList) const
    {
        // index 番の場所の GPU での住所と、場所の大きさ・インデックス1つの形式を伝える
        D3D12_INDEX_BUFFER_VIEW view{};
        view.BufferLocation = m_buffer->GetGPUVirtualAddress() + static_cast<UINT64>(m_regionSize) * index;
        view.SizeInBytes = m_regionSize;
        view.Format = kIndexFormat;
        commandList->IASetIndexBuffer(&view);
    }
}
