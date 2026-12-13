#pragma once

// Windows.h から使わない部分を省き、min と max が標準ライブラリとぶつかるのを防ぐ
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <source_location>
#include <string>

namespace Shakunage
{
    // HRESULT を確かめ、失敗していたら呼んだ場所付きのエラーログを出して例外を投げる
    // location は省略すると、呼んだ行の場所が自動で入る
    void ThrowIfFailed(
        HRESULT hr,
        const std::string& message,
        std::source_location location = std::source_location::current());
}
