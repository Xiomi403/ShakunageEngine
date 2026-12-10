// ============================================================
// Log.cpp  ―  ログ出力の「定義」（中身）
// ============================================================
#include "Core/Log.h"

#define WIN32_LEAN_AND_MEAN   // Windows.h から使わない部分を省いて、ビルドを軽くする
#define NOMINMAX              // Windows.h の min / max が std::min / std::max とぶつかるのを防ぐ
#include <Windows.h>

#include <iostream>

namespace Shakunage::Log
{
    void Initialize()
    {
        // コンソールの文字コードを UTF-8 にする（日本語が文字化けしないように）
        SetConsoleOutputCP(CP_UTF8);
    }

    void Warning(const std::string& message)
    {
        std::cout << "[Warning] " << message << "\n";
    }

    void Error(const std::string& message)
    {
        std::cout << "[Error] " << message << "\n";
    }

    void Info(const std::string& message)
    {
        std::cout << "[Info] " << message << "\n";
    }
}
