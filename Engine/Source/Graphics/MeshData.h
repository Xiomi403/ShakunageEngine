#pragma once

#include "Graphics/Vertex.h"

#include <cstdint>
#include <vector>

namespace Shakunage
{
    // 物の形のデータ。頂点と、頂点を使う順番であるインデックスをまとめた構造体
    // CPU 側のデータで、Mesh を作るときに GPU へ写す
    struct MeshData
    {
        std::vector<Vertex> m_vertices;
        std::vector<std::uint32_t> m_indices;
    };
}
