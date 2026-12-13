#pragma once

#include <string>

namespace Shakunage
{
    // Windows や DX12 から返ってくるワイド文字列を、ログに出せる UTF-8 の std::string に変換する
    std::string ToUtf8(const std::wstring& text);
}
