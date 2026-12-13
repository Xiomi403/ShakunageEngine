#pragma once

#include <string>

namespace Shakunage
{
    // ワイド文字列をUTF-8のstd::stringに変換する
    std::string ToUtf8(const std::wstring& text);
}