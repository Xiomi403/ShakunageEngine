#pragma once

// Windows.h から使わない部分を省く／min・max の衝突を防ぐ（Window.h と同じ設定）
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <string>
#include <source_location>

namespace Shakunage
{
    // HRESULTを確かめる。失敗なら、場所付きのエラーログを出して例外を投げる
    void ThrowIfFailed(
        HRESULT hr, 
        const std::string& message,
        std::source_location location = std::source_location::current());
}