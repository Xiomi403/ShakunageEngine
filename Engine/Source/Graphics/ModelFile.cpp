#include "Graphics/ModelFile.h"
#include "Core/Log.h"
#include "Core/StringUtil.h"

#include <format>
#include <fstream>
#include <iterator>
#include <stdexcept>

namespace Shakunage::ModelFile
{
    std::vector<char> ReadBytes(const std::filesystem::path& path)
    {
        std::ifstream file(path, std::ios::binary);
        if (!file)
        {
            ThrowLoadError(path, "ファイルを開けない");
        }

        return std::vector<char>(
            std::istreambuf_iterator<char>(file),
            std::istreambuf_iterator<char>());
    }

    void ThrowLoadError(const std::filesystem::path& path, const std::string& reason)
    {
        const std::string message = std::format("モデルの読み込みに失敗（{}）: {}", ToUtf8(path.wstring()), reason);
        Log::Error(message);
        throw std::runtime_error(message);
    }
}
