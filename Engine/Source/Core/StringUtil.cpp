#include "Core/StringUtil.h"

// Windows.h から使わない部分を省き、min と max が標準ライブラリとぶつかるのを防ぐ
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

namespace Shakunage
{
    std::string ToUtf8(const std::wstring& text)
    {
        // 空の文字列なら、空のまま返す
        if (text.empty())
        {
            return std::string();
        }

        const int sourceLength = static_cast<int>(text.size());

        // 書き込み先を渡さずに呼び、変換すると何バイトになるかだけを調べる
        const int size = WideCharToMultiByte(
            CP_UTF8,
            0,
            text.c_str(),
            sourceLength,
            nullptr,
            0,
            nullptr,
            nullptr);

        // ちょうどの大きさの入れ物を用意し、今度は書き込み先を渡して実際に変換する
        std::string result(size, '\0');
        WideCharToMultiByte(
            CP_UTF8,
            0,
            text.c_str(),
            sourceLength,
            result.data(),
            size,
            nullptr,
            nullptr);

        return result;
    }
}
