#include "Core/Input.h"

namespace Shakunage
{
    namespace
    {
        // GetAsyncKeyState の答えのうち、今押されているかを表すビット
        constexpr int kKeyDownBit = 0x8000;
    }

    Input::Input(HWND hwnd)
        : m_hwnd(hwnd)
    {
        // 最初のフレームで大きく動いたことにならないよう、今の位置から測り始める
        GetCursorPos(&m_lastMousePosition);
    }

    void Input::Update()
    {
        // ほかの窓を操作している間は、キーもマウスも使わない
        m_isFocused = GetForegroundWindow() == m_hwnd;

        // 取得に失敗したときは、前の位置のままにして動かなかったことにする
        POINT position = m_lastMousePosition;
        GetCursorPos(&position);

        // 前のフレームの位置との差が、このフレームで動いた量になる
        m_mouseDelta = { 0.0f, 0.0f };
        if (m_isFocused)
        {
            m_mouseDelta.x = static_cast<float>(position.x - m_lastMousePosition.x);
            m_mouseDelta.y = static_cast<float>(position.y - m_lastMousePosition.y);
        }

        m_lastMousePosition = position;
    }

    bool Input::IsKeyDown(int virtualKey) const
    {
        if (!m_isFocused)
        {
            return false;
        }

        return (GetAsyncKeyState(virtualKey) & kKeyDownBit) != 0;
    }

    DirectX::XMFLOAT2 Input::GetMouseDelta() const
    {
        return m_mouseDelta;
    }
}
