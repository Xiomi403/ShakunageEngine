#pragma once

#include <string>

namespace Shakunage
{
    // アプリの初期設定をまとめた構造体
    // 今はここに書いた値を使い、後からエディタで変えたり json に保存したりする
    struct AppConfig
    {
        // ウィンドウのタイトルと、起動したときの中身の大きさ
        std::wstring m_title = L"ShakunageEngine";
        int m_width = 1280;
        int m_height = 720;

        // 画面の書き換えの合図を待つか。反応の速さを優先して最初はオフにする
        bool m_vsync = false;

        // 裏で描く画面の枚数
        unsigned int m_backBufferCount = 2;
    };
}
