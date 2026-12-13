#include "Graphics/DxHelper.h"
#include "Core/Log.h"

#include <format>
#include <stdexcept>

namespace Shakunage
{
    void ThrowIfFailed(HRESULT hr, const std::string& message, std::source_location location)
    {
        // 成功していれば何もしない
        if (SUCCEEDED(hr))
        {
            return;
        }

        // 何に失敗したか、エラーコード、呼んだファイルと行を1行にまとめる
        const std::string text = std::format(
            "{} に失敗（HRESULT: 0x{:08X}）{}({})",
            message,
            static_cast<unsigned int>(hr),
            location.file_name(),
            location.line());

        Log::Error(text);
        throw std::runtime_error(text);
    }
}
