#pragma once

#include "Graphics/MaterialLayout.h"

#include <cstddef>
#include <span>
#include <vector>

namespace Shakunage
{
    // シェーダーの cbuffer MaterialConstants に渡す値を、まとめて持つクラス
    // どんな値があるかの一覧はシェーダーから受け取り、値の中身は定数バッファにそのまま写せる並びで持つ
    class Material
    {
    public:
        // 値の一覧を layout に入れ替える。名前と型が同じ値は今の値を引き継ぎ、新しい値は 1 から始める
        void SetLayout(const MaterialLayout& layout);

        // 値の一覧を返す。パネルがスライダーを並べるときに使う
        const MaterialLayout& GetLayout() const;
        // property の値の先頭を返す。float が型の数だけ続けて並んでいる
        float* GetValue(const MaterialProperty& property);
        // 定数バッファに写す中身を返す
        std::span<const std::byte> GetData() const;

    private:
        // 値の一覧
        MaterialLayout m_layout;
        // 値の中身。シェーダーの cbuffer と同じ並び・同じ大きさ
        std::vector<std::byte> m_data;
    };
}
