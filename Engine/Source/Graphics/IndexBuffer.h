#pragma once

#include <directx/d3d12.h>
#include <wrl/client.h>

#include <cstddef>
#include <cstdint>
#include <span>

namespace Shakunage
{
    // 頂点を使う順番であるインデックスを GPU が読めるメモリに写し、描くときにインデックスバッファとして渡すクラス
    // 頂点バッファと同じく、CPU から書けるメモリを、バックバッファの枚数分の場所に区切って使う
    class IndexBuffer
    {
    public:
        // インデックスを maxIndexCount 個まで入れられる場所を、bufferCount 個ぶん用意する
        IndexBuffer(ID3D12Device* device, UINT maxIndexCount, UINT bufferCount);
        ~IndexBuffer();

        IndexBuffer(const IndexBuffer&) = delete;
        IndexBuffer& operator=(const IndexBuffer&) = delete;

        // index 番の場所に indices を写す。GPU がその場所を読み終えてから呼ぶこと
        void Upload(UINT index, std::span<const std::uint16_t> indices);
        // index 番の場所を、これから描くインデックスバッファとして commandList に書き込む
        void Bind(UINT index, ID3D12GraphicsCommandList* commandList) const;

    private:
        // 1つの場所に入るインデックスの数と、1つの場所の大きさ
        UINT m_maxIndexCount;
        UINT m_regionSize;

        // CPU から書けるメモリと、そこへ書き込むための住所
        // 住所は作ってから片付けるまで開いたままにする
        Microsoft::WRL::ComPtr<ID3D12Resource> m_buffer;
        std::byte* m_mappedData = nullptr;
    };
}
