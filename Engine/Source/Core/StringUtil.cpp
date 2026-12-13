#include "Core/StringUtil.h"

// Windows.h から使わない部分を省く／min・max の衝突を防ぐ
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

        // 変換すると何バイトになるかだけを調べる
        const int size = WideCharToMultiByte(
            CP_UTF8, 0,                                     // UTF-8 に変換する
            text.c_str(), static_cast<int>(text.size()),    // 変換する元の文字
            nullptr, 0,                                     // 入れ物を渡さない＝大きさを調べるだけ
            nullptr, nullptr);

        // ちょうどの大きさの入れ物を用意して、実際に変換する
        std::string result(size, '\0');
        WideCharToMultiByte(
            CP_UTF8, 0,
            text.c_str(), static_cast<int>(text.size()),
            result.data(), size,                            // ここに書き込んでもらう
            nullptr, nullptr);

        return result;
    }
}