#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace Shakunage::ModelFile
{
    // path のファイルの中身を、そのままバイトの並びとして読む。日本語の入ったパスでも開ける
    // 開けないときは、理由をログに出して例外を投げる
    std::vector<char> ReadBytes(const std::filesystem::path& path);

    // 失敗の理由とファイルの場所をログに出し、例外を投げて読み込みを止める
    [[noreturn]] void ThrowLoadError(const std::filesystem::path& path, const std::string& reason);
}
