#include "Graphics/Material.h"
#include "Core/Log.h"

#include <algorithm>
#include <cstring>
#include <format>
#include <utility>

namespace Shakunage
{
    namespace
    {
        // 新しく見つかった値の最初の値。色や明るさに掛ける値なら、1 は「変えない」になる
        constexpr float kDefaultValue = 1.0f;
    }

    void Material::SetLayout(const MaterialLayout& layout)
    {
        // 新しい一覧の大きさで中身を作り直す
        std::vector<std::byte> data(layout.m_size);

        for (const MaterialProperty& property : layout.m_properties)
        {
            // 値の場所を float の並びとして扱い、まず全部を最初の値にする
            float* destination = reinterpret_cast<float*>(data.data() + property.m_offset);
            const UINT floatCount = GetFloatCount(property.m_type);
            std::fill_n(destination, floatCount, kDefaultValue);

            // 前の一覧に名前と型が同じ値があれば、今の値を引き継ぐ
            // 読み込み直すたびに、スライダーで調整した値が最初に戻らないようにするため
            for (const MaterialProperty& oldProperty : m_layout.m_properties)
            {
                if (oldProperty.m_name == property.m_name && oldProperty.m_type == property.m_type)
                {
                    std::memcpy(destination, m_data.data() + oldProperty.m_offset, floatCount * sizeof(float));
                    break;
                }
            }
        }

        m_layout = layout;
        m_data = std::move(data);

        Log::Info(std::format(
            "マテリアルの値の一覧を更新（{} 個・{} バイト）",
            m_layout.m_properties.size(),
            m_layout.m_size));
    }

    const MaterialLayout& Material::GetLayout() const
    {
        return m_layout;
    }

    float* Material::GetValue(const MaterialProperty& property)
    {
        // 中身の先頭から property.m_offset バイト進んだ所を、float の並びとして返す
        return reinterpret_cast<float*>(m_data.data() + property.m_offset);
    }

    std::span<const std::byte> Material::GetData() const
    {
        return m_data;
    }
}
