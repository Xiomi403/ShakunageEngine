#pragma once

namespace Shakunage::DebugLayer
{
    // Debug ビルドのときだけ、DX12 のデバッグレイヤーを有効にする
    // 有効にできなくても止めず、警告ログを出して続ける
    void Enable();
}
