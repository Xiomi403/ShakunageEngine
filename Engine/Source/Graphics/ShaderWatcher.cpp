#include "Graphics/ShaderWatcher.h"

#include <system_error>

namespace Shakunage
{
    namespace
    {
        // 時刻を見る間隔の秒数。毎フレームフォルダを読むと重いので、少し間をあける
        constexpr float kCheckInterval = 0.5f;

        // 見張るファイルの拡張子
        constexpr const wchar_t* kShaderExtension = L".hlsl";
    }

    ShaderWatcher::ShaderWatcher(const std::filesystem::path& directory)
        : m_directory(directory)
    {
        // 今の時刻を覚えておき、これより後の保存だけを知らせる
        m_lastWriteTime = ReadLatestWriteTime();
    }

    bool ShaderWatcher::Update(float deltaTime)
    {
        // 間隔が来るまでは時刻を見ない
        m_elapsedTime += deltaTime;
        if (m_elapsedTime < kCheckInterval)
        {
            return false;
        }
        m_elapsedTime = 0.0f;

        // 前に見た時刻と同じなら、保存し直されていない
        const std::filesystem::file_time_type writeTime = ReadLatestWriteTime();
        if (writeTime == m_lastWriteTime)
        {
            return false;
        }

        // 新しい時刻を覚えて、次からはこれより後の保存だけを知らせる
        m_lastWriteTime = writeTime;
        return true;
    }

    std::filesystem::file_time_type ShaderWatcher::ReadLatestWriteTime() const
    {
        // フォルダが読めなかったときは、前の時刻のままにして「変わっていない」ことにする
        std::error_code error;
        std::filesystem::directory_iterator iterator(m_directory, error);
        if (error)
        {
            return m_lastWriteTime;
        }

        // フォルダの中の .hlsl のうち、一番新しい保存の時刻を探す
        std::filesystem::file_time_type latestTime{};
        for (const std::filesystem::directory_entry& entry : iterator)
        {
            if (entry.path().extension() != kShaderExtension)
            {
                continue;
            }

            const std::filesystem::file_time_type writeTime = entry.last_write_time(error);
            if (!error && writeTime > latestTime)
            {
                latestTime = writeTime;
            }
        }
        return latestTime;
    }
}
