#pragma once

#include <string>

namespace Shakunage::Log
{
    // コンソールで日本語を表示できるようにする。起動時に1回だけ呼ぶ
    void Initialize();

    // 注意を表示する
    void Warning(const std::string& message);

    // エラーを表示する
    void Error(const std::string& message);

    // 情報を表示する
    void Info(const std::string& message);
}
