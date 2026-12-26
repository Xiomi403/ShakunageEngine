#pragma once

#include "Graphics/MeshData.h"

#include <filesystem>

namespace Shakunage::ModelLoader
{
    // path の .glb か .fbx のファイルを読み、中の部品を全部まとめた頂点とインデックスを返す
    // 読めないときは、理由をログに出して例外を投げる
    MeshData Load(const std::filesystem::path& path);
}
