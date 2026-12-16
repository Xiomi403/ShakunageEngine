#pragma once

#include "Graphics/Vertex.h"

#include <directx/d3d12.h>
#include <wrl/client.h>

#include <cstddef>
#include <span>

namespace Shakunage
{
    // 頂点を GPU が読めるメモリに写し、描くときに頂点バッファとして渡すクラス
    // 頂点は毎フレーム変わりうるので、CPU から書けるメモリを、バックバッファの枚数分の場所に区切って使う
    class VertexBuffer
    {
    public:
        // 頂点を maxVertexCount 個まで入れられる場所を、bufferCount 個ぶん用意する
        VertexBuffer(ID3D12Device* device, UINT maxVertexCount, UINT bufferCount);
        ~VertexBuffer();

        VertexBuffer(const VertexBuffer&) = delete;
        VertexBuffer& operator=(const VertexBuffer&) = delete;

        // index 番の場所に vertices を写す。GPU がその場所を読み終えてから呼ぶこと
        void Upload(UINT index, std::span<const Vertex> vertices);
        // index 番の場所を、これから描く頂点バッファとして commandList に書き込む
        void Bind(UINT index, ID3D12GraphicsCommandList* commandList) const;

    private:
        // 1つの場所に入る頂点の数と、1つの場所の大きさ
        UINT m_maxVertexCount;
        UINT m_regionSize;

        // CPU から書けるメモリと、そこへ書き込むための住所
        // 住所は作ってから片付けるまで開いたままにする
        Microsoft::WRL::ComPtr<ID3D12Resource> m_buffer;
        std::byte* m_mappedData = nullptr;
    };
}
