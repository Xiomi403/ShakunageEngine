#pragma once

#include <directx/d3d12.h>

#include <string>
#include <vector>

namespace Shakunage
{
    // マテリアルの値1つの型。今は float を1〜4個並べた物だけを扱う
    enum class MaterialPropertyType
    {
        Float,
        Float2,
        Float3,
        Float4
    };

    // type の値が、float を何個並べた物かを返す
    constexpr UINT GetFloatCount(MaterialPropertyType type)
    {
        switch (type)
        {
        case MaterialPropertyType::Float:
            return 1;
        case MaterialPropertyType::Float2:
            return 2;
        case MaterialPropertyType::Float3:
            return 3;
        case MaterialPropertyType::Float4:
            return 4;
        }
        return 1;
    }

    // マテリアルの値1つの、名前・型・定数バッファの先頭から何バイト目にあるか
    struct MaterialProperty
    {
        std::string m_name;
        MaterialPropertyType m_type = MaterialPropertyType::Float;
        UINT m_offset = 0;
    };

    // シェーダーの cbuffer MaterialConstants の中身の一覧と、cbuffer 全体の大きさ
    struct MaterialLayout
    {
        std::vector<MaterialProperty> m_properties;
        UINT m_size = 0;
    };
}
