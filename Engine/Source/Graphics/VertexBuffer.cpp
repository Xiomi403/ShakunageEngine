#include "Graphics/VertexBuffer.h"
#include "Core/Log.h"
#include "Graphics/DxHelper.h"

#include <directx/d3dx12.h>

#include <cstring>
#include <format>
#include <stdexcept>

namespace Shakunage
{
    VertexBuffer::VertexBuffer(ID3D12Device* device, UINT maxVertexCount, UINT bufferCount)
        : m_maxVertexCount(maxVertexCount)
        , m_regionSize(static_cast<UINT>(sizeof(Vertex)) * maxVertexCount)
    {
        // CPU から書けて GPU からも読めるメモリであるアップロードヒープに、場所を bufferCount 個並べた大きさで作る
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
            "頂点バッファの作成");

        // CPU から書き込む住所を開く。アップロードヒープは開いたままでよいので、片付けるまで閉じない
        // 読み取る範囲を 0〜0 にして、CPU からは読まないことを伝える
        const CD3DX12_RANGE readRange(0, 0);
        void* mappedData = nullptr;
        ThrowIfFailed(
            m_buffer->Map(0, &readRange, &mappedData),
            "頂点バッファを開く");
        m_mappedData = static_cast<std::byte*>(mappedData);

        Log::Info(std::format("頂点バッファを作成（{} 個 × {} か所）", maxVertexCount, bufferCount));
    }

    VertexBuffer::~VertexBuffer()
    {
        // GPU を待つのは持ち主の Renderer の役目。ここでは開いた住所を閉じるだけ
        m_buffer->Unmap(0, nullptr);
    }

    void VertexBuffer::Upload(UINT index, std::span<const Vertex> vertices)
    {
        // 用意した数より多い頂点は入らないので、知らせて止める
        if (vertices.size() > m_maxVertexCount)
        {
            Log::Error(std::format("頂点が多すぎる（{} 個。入るのは {} 個まで）", vertices.size(), m_maxVertexCount));
            throw std::runtime_error("too many vertices");
        }

        // index 番の場所の先頭に、頂点をそのまま写す
        std::byte* destination = m_mappedData + static_cast<std::size_t>(m_regionSize) * index;
        std::memcpy(destination, vertices.data(), vertices.size_bytes());
    }

    void VertexBuffer::Bind(UINT index, ID3D12GraphicsCommandList* commandList) const
    {
        // index 番の場所の GPU での住所と、場所の大きさ・頂点1つ分の大きさを伝える
        D3D12_VERTEX_BUFFER_VIEW view{};
        view.BufferLocation = m_buffer->GetGPUVirtualAddress() + static_cast<UINT64>(m_regionSize) * index;
        view.SizeInBytes = m_regionSize;
        view.StrideInBytes = static_cast<UINT>(sizeof(Vertex));
        commandList->IASetVertexBuffers(0, 1, &view);
    }
}
