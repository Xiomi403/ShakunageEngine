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
    namespace
    {
        // ためておけるログの上限。これを超えたら古い物から消す
        constexpr std::size_t kMaxEntryCount = 1000;

        // ためたログ。外からは GetEntries で見て、Clear で消すことだけができる
        std::vector<LogEntry> entries;

        // ログを1件ためる。上限を超えたら、一番古いログを消す
        void AddEntry(LogLevel level, const std::string& message)
        {
            entries.push_back({ level, message });

            if (entries.size() > kMaxEntryCount)
            {
                entries.erase(entries.begin());
            }
        }
    }

    void Initialize()
    {
        // コンソールの文字コードを UTF-8 にして、日本語が文字化けしないようにする
        SetConsoleOutputCP(CP_UTF8);
    }

    void Info(const std::string& message)
    {
        std::cout << "[Info] " << message << "\n";
        AddEntry(LogLevel::Info, message);
    }

    void Warning(const std::string& message)
    {
        std::cout << "[Warning] " << message << "\n";
        AddEntry(LogLevel::Warning, message);
    }

    void Error(const std::string& message)
    {
        std::cout << "[Error] " << message << "\n";
        AddEntry(LogLevel::Error, message);
    }

    const std::vector<LogEntry>& GetEntries()
    {
        return entries;
    }

    void Clear()
    {
        entries.clear();
    }
}
