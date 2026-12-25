#pragma once

namespace Shakunage
{
    struct Camera;
    class Input;

    // エディタのカメラを、マウスとキーボードで動かす関数をまとめた場所
    namespace EditorCameraController
    {
        // 右ボタンを押している間だけ、マウスで見回し、キーで移動する
        // WASD で前後左右、E と Q で上下に動き、Shift で速くなる
        void Update(const Input& input, float deltaTime, Camera& camera);
    }
}
