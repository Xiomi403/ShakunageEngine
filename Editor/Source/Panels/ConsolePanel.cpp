#include "Panels/ConsolePanel.h"
#include "Core/Log.h"

#include <imgui.h>

namespace Shakunage
{
    namespace
    {
        // ログの種類ごとの文字の色。赤・緑・青・透明度を 0〜1 で持つ
        constexpr ImVec4 kInfoColor = ImVec4(0.85f, 0.85f, 0.85f, 1.0f);
        constexpr ImVec4 kWarningColor = ImVec4(1.0f, 0.8f, 0.3f, 1.0f);
        constexpr ImVec4 kErrorColor = ImVec4(1.0f, 0.4f, 0.4f, 1.0f);

        // ログの種類に合った文字の色を返す
        ImVec4 GetLevelColor(LogLevel level)
        {
            switch (level)
            {
            case LogLevel::Warning:
                return kWarningColor;
            case LogLevel::Error:
                return kErrorColor;
            default:
                return kInfoColor;
            }
        }

        // ログの種類を表す頭の文字を返す。コンソールの窓と同じ書き方にする
        const char* GetLevelLabel(LogLevel level)
        {
            switch (level)
            {
            case LogLevel::Warning:
                return "[Warning]";
            case LogLevel::Error:
                return "[Error]";
            default:
                return "[Info]";
            }
        }
    }

    void ConsolePanel::Draw()
    {
        ImGui::Begin("Console");

        // ボタンは押されたフレームだけ true を返す。UI は毎フレーム組み直すので、毎フレーム尋ねればよい
        if (ImGui::Button("クリア"))
        {
            Log::Clear();
        }

        // 次の部品を、改行せずに同じ行の右に並べる
        ImGui::SameLine();
        ImGui::Checkbox("自動スクロール", &m_isAutoScroll);
        ImGui::Separator();

        // ログの一覧だけを、スクロールできる枠に入れる。ボタンは枠の外の上に残る
        ImGui::BeginChild("LogList");
        for (const LogEntry& entry : Log::GetEntries())
        {
            ImGui::TextColored(
                GetLevelColor(entry.m_level),
                "%s %s",
                GetLevelLabel(entry.m_level),
                entry.m_message.c_str());
        }

        // 一番下を見ている間だけ、新しいログに合わせて下まで送る。上へ戻して読んでいるときは邪魔しない
        if (m_isAutoScroll && ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
        {
            ImGui::SetScrollHereY(1.0f);
        }
        ImGui::EndChild();

        ImGui::End();
    }
}
