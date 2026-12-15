#pragma once

#include <string>
#include <vector>

namespace Shakunage
{
    // ログの種類
    enum class LogLevel
    {
        Info,
        Warning,
        Error
    };

    // ためておく1件分のログ
    struct LogEntry
    {
        LogLevel m_level = LogLevel::Info;
        std::string m_message;
    };
}

namespace Shakunage::Log
{
    // コンソールで日本語を表示できるようにする。起動時に1回だけ呼ぶ
    void Initialize();

    // 情報を表示する
    void Info(const std::string& message);

    // 注意を表示する
    void Warning(const std::string& message);

    // エラーを表示する
    void Error(const std::string& message);

    // ためておいたログを、古い順に返す。コンソールパネルが毎フレーム読む
    const std::vector<LogEntry>& GetEntries();

    // ためておいたログをすべて消す
    void Clear();
}
