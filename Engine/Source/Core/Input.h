#pragma once

// Windows.h から使わない部分を省き、min と max が標準ライブラリとぶつかるのを防ぐ
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>

#include <DirectXMath.h>

namespace Shakunage
{
    // キーボードとマウスの今の状態を調べるクラス
    class Input
    {
    public:
        // hwnd のウィンドウが一番前にある間だけ、入力を受け付ける
        explicit Input(HWND hwnd);

        Input(const Input&) = delete;
        Input& operator=(const Input&) = delete;

        // マウスが動いた量を測り直す。毎フレーム1回だけ呼ぶ
        void Update();

        // virtualKey のキーかマウスのボタンが、今押されているかどうかを返す
        bool IsKeyDown(int virtualKey) const;
        // 前のフレームからマウスが動いた量を、ピクセルで返す。x は右、y は下がプラス
        DirectX::XMFLOAT2 GetMouseDelta() const;

    private:
        HWND m_hwnd = nullptr;
        // ウィンドウが一番前にあるかどうか
        bool m_isFocused = false;
        // 前のフレームのマウスの位置と、そこから動いた量
        POINT m_lastMousePosition = {};
        DirectX::XMFLOAT2 m_mouseDelta = { 0.0f, 0.0f };
    };
}
