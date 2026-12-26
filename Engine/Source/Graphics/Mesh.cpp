#include "Graphics/Mesh.h"
#include "Graphics/MeshData.h"
#include "Graphics/StaticBuffer.h"

#include <cstdint>
#include <span>

namespace Shakunage
{
    Mesh::Mesh(GraphicsDevice& device, const MeshData& data)
        : m_vertexBuffer(CreateStaticBuffer(device, std::as_bytes(std::span(data.m_vertices))))
        , m_indexBuffer(CreateStaticBuffer(device, std::as_bytes(std::span(data.m_indices))))
        , m_indexCount(static_cast<UINT>(data.m_indices.size()))
    {
        // 頂点バッファの住所・全体の大きさ・頂点1つ分の大きさを札に書く
        m_vertexBufferView.BufferLocation = m_vertexBuffer->GetGPUVirtualAddress();
        m_vertexBufferView.SizeInBytes = static_cast<UINT>(data.m_vertices.size() * sizeof(Vertex));
        m_vertexBufferView.StrideInBytes = static_cast<UINT>(sizeof(Vertex));

        // インデックスバッファの住所・全体の大きさ・数の型を札に書く
        m_indexBufferView.BufferLocation = m_indexBuffer->GetGPUVirtualAddress();
        m_indexBufferView.SizeInBytes = static_cast<UINT>(data.m_indices.size() * sizeof(std::uint32_t));
        m_indexBufferView.Format = DXGI_FORMAT_R32_UINT;
    }

    void Mesh::Draw(ID3D12GraphicsCommandList* commandList) const
    {
        // 頂点とインデックスの札を渡す
        commandList->IASetVertexBuffers(0, 1, &m_vertexBufferView);
        commandList->IASetIndexBuffer(&m_indexBufferView);

        // インデックスを3つずつ読み、その番号の頂点を結んだ三角形として描く
        commandList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        commandList->DrawIndexedInstanced(m_indexCount, 1, 0, 0, 0);
    }
}
