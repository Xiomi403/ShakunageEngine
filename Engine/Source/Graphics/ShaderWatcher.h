#pragma once

#include <filesystem>

namespace Shakunage
{
    // フォルダの中の .hlsl が保存し直されたかを、一定の間隔で最後に保存した時刻を見て調べるクラス
    class ShaderWatcher
    {
    public:
        // directory の中の .hlsl を見張り始める。今の時刻を覚えて、これより後の保存だけを知らせる
        explicit ShaderWatcher(const std::filesystem::path& directory);

        // 時間を deltaTime 秒進め、間隔が来たら時刻を見る。保存し直されていたら true を返す
        bool Update(float deltaTime);

    private:
        // フォルダの中の .hlsl のうち、一番新しい保存の時刻を返す。フォルダが読めなかったときは前の時刻を返す
        std::filesystem::file_time_type ReadLatestWriteTime() const;

        // 見張るフォルダ
        std::filesystem::path m_directory;
        // 前に見たときの、一番新しい保存の時刻
        std::filesystem::file_time_type m_lastWriteTime{};
        // 前に時刻を見てから進んだ秒数
        float m_elapsedTime = 0.0f;
    };
}
