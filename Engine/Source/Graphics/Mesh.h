#pragma once

#include <directx/d3d12.h>
#include <wrl/client.h>

namespace Shakunage
{
    class GraphicsDevice;
    struct MeshData;

    // 物の形を GPU 専用のメモリに持ち、描く命令を書き込むクラス
    // 作るときに1回だけ写すので、描くときに頂点を写し直さなくてよい
    class Mesh
    {
    public:
        // data の頂点とインデックスを GPU へ写す。写し終わったら data は捨ててよい
        Mesh(GraphicsDevice& device, const MeshData& data);

        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;

        // この形を描く命令を commandList に書き込む
        void Draw(ID3D12GraphicsCommandList* commandList) const;

    private:
        // GPU 専用のメモリに置いた、頂点とインデックス
        Microsoft::WRL::ComPtr<ID3D12Resource> m_vertexBuffer;
        Microsoft::WRL::ComPtr<ID3D12Resource> m_indexBuffer;

        // 上の2つの住所・大きさ・1つ分の形を GPU に伝える札
        D3D12_VERTEX_BUFFER_VIEW m_vertexBufferView{};
        D3D12_INDEX_BUFFER_VIEW m_indexBufferView{};

        // 描くときに読むインデックスの数
        UINT m_indexCount = 0;
    };
}
