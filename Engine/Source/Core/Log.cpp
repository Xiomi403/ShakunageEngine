#include "Core/Log.h"

// Windows.h から使わない部分を省き、min と max が標準ライブラリとぶつかるのを防ぐ
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <iostream>

namespace Shakunage::Log
{
    void Initialize()
    {
        // コンソールの文字コードを UTF-8 にして、日本語が文字化けしないようにする
        SetConsoleOutputCP(CP_UTF8);
    }

    void Info(const std::string& message)
    {
        std::cout << "[Info] " << message << "\n";
    }

    void Warning(const std::string& message)
    {
        std::cout << "[Warning] " << message << "\n";
    }

    void Error(const std::string& message)
    {
        std::cout << "[Error] " << message << "\n";
    }
}
