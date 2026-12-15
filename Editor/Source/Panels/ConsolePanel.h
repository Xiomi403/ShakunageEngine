#pragma once

namespace Shakunage
{
    // エンジンのログを、種類ごとの色で並べて見せるパネル
    class ConsolePanel
    {
    public:
        // パネルを組む。毎フレーム、OnImGui の中で呼ぶ
        void Draw();

    private:
        // 一番下を見ているときに、新しいログに合わせて下まで送るか
        bool m_isAutoScroll = true;
    };
}
