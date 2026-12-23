#pragma once

#include <directx/d3d12.h>
#include <wrl/client.h>

#include <cstddef>
#include <span>
#include <type_traits>

namespace Shakunage
{
    // 全部の頂点に共通の値を、シェーダーが読める定数バッファとして渡すクラス
    // 値は毎フレーム変わりうるので、CPU から書けるメモリを、バックバッファの枚数分の場所に区切って使う
    class ConstantBuffer
    {
    public:
        // dataSize バイトまでの値を入れられる場所を、bufferCount 個ぶん用意する
        ConstantBuffer(ID3D12Device* device, UINT dataSize, UINT bufferCount);
        ~ConstantBuffer();

        ConstantBuffer(const ConstantBuffer&) = delete;
        ConstantBuffer& operator=(const ConstantBuffer&) = delete;

        // index 番の場所に data を写す。GPU がその場所を読み終えてから呼ぶこと
        // どんな構造体でも渡せるよう、テンプレートにして大きさを自動で求める
        // テンプレートは使う所から中身が見える必要があるので、この関数だけはヘッダに中身を書く
        template <typename T>
        void Upload(UINT index, const T& data)
        {
            // そのままメモリを写せる構造体だけを受け付ける
            static_assert(std::is_trivially_copyable_v<T>, "ConstantBuffer に渡す値は、そのまま写せる構造体にする");

            UploadBytes(index, &data, static_cast<UINT>(sizeof(T)));
        }
        // index 番の場所に、バイトの並び data をそのまま写す
        // マテリアルのように、中身の形が実行中に決まる値を渡すときに使う
        void UploadBytes(UINT index, std::span<const std::byte> data);
        // index 番の場所を、ルートシグネチャの rootParameterIndex 番の定数バッファとして commandList に書き込む
        void Bind(UINT index, ID3D12GraphicsCommandList* commandList, UINT rootParameterIndex) const;

    private:
        // index 番の場所に、data から size バイトを写す
        void UploadBytes(UINT index, const void* data, UINT size);

        // 入れられる値の大きさと、1つの場所の大きさ
        // 定数バッファの場所は 256 バイトごとに区切る決まりなので、場所の大きさは値の大きさより大きくなる
        UINT m_dataSize;
        UINT m_regionSize;

        // CPU から書けるメモリと、そこへ書き込むための住所
        // 住所は作ってから片付けるまで開いたままにする
        Microsoft::WRL::ComPtr<ID3D12Resource> m_buffer;
        std::byte* m_mappedData = nullptr;
    };
}
