#include "Graphics/DxHelper.h"
#include "Core/Log.h"

#include <format>
#include <stdexcept>

namespace Shakunage
{
    void ThrowIfFailed(HRESULT hr, const std::string& message, std::source_location location)
    {
        // 失敗していたら
        if (FAILED(hr))
        {
            // メッセージを表示
            const std::string text = std::format(
                "{} に失敗（HRESULT: 0x{:08X}）{}({})",
                message,                        // エラー内容
                static_cast<unsigned int>(hr),  // エラーコード
                location.file_name(),           // エラーが起きたファイル
                location.line());               // エラーが起きた行

            Log::Error(text);
            throw std::runtime_error(text);
        }
    }
}