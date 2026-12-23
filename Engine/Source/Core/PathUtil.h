#pragma once

#include <filesystem>

namespace Shakunage
{
    // 実行している exe が置かれているフォルダを返す
    std::filesystem::path GetExecutableDirectory();

    // シェーダーのファイルを置くフォルダを返す
    // ビルドのときに Engine/Shaders の中身を、exe の横の Shaders へ写している
    // Debug ビルドでは、ホットリロードのために元の Engine/Shaders を返す
    std::filesystem::path GetShaderDirectory();

    // 画像などのアセットを置くフォルダを返す
    // ビルドのときにリポジトリの Assets の中身を、exe の横の Assets へ写している
    std::filesystem::path GetAssetDirectory();
}
