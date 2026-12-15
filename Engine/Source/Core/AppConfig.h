#pragma once

#include <array>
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

        // 画面を塗る色。赤・緑・青・透明度を 0〜1 で持つ。最初は Unity のカメラに近い青にする
        std::array<float, 4> m_clearColor = { 0.19f, 0.30f, 0.47f, 1.0f };

        // パネルの文字に使うフォントの場所と大きさ。日本語を出すため、Windows に入っているメイリオを使う
        std::string m_fontPath = "C:\\Windows\\Fonts\\meiryo.ttc";
        float m_fontSize = 18.0f;

        // 裏で描く画面の枚数
        unsigned int m_backBufferCount = 2;
    };
}
