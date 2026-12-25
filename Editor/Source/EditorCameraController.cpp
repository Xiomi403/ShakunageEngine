#include "EditorCameraController.h"
#include "Core/Camera.h"
#include "Core/Input.h"

#include <DirectXMath.h>

#include <algorithm>

namespace Shakunage
{
    namespace
    {
        // マウスが1ピクセル動いたときに回る角度
        constexpr float kLookSpeed = DirectX::XMConvertToRadians(0.2f);
        // 上下に向ける角度の限界。真上や真下を越えると、画面がひっくり返る
        constexpr float kMaxPitch = DirectX::XMConvertToRadians(89.0f);

        // 1秒に動く距離と、Shift を押している間の倍率
        constexpr float kMoveSpeed = 5.0f;
        constexpr float kFastMultiplier = 3.0f;

        // マウスが動いた分だけ、カメラの向きを変える
        void Look(const Input& input, Camera& camera)
        {
            const DirectX::XMFLOAT2 delta = input.GetMouseDelta();
            camera.m_yaw = DirectX::XMScalarModAngle(camera.m_yaw + delta.x * kLookSpeed);
            camera.m_pitch = std::clamp(camera.m_pitch + delta.y * kLookSpeed, -kMaxPitch, kMaxPitch);
        }

        // 押されているキーの向きへ、カメラを動かす
        void Move(const Input& input, float deltaTime, Camera& camera)
        {
            // XMVECTOR を + や * で計算できるようにする
            using namespace DirectX;

            const XMVECTOR forward = camera.CalculateForward();
            const XMVECTOR right = camera.CalculateRight();
            const XMVECTOR up = XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f);

            // 押されているキーの向きをすべて足す
            XMVECTOR direction = XMVectorZero();
            if (input.IsKeyDown('W'))
            {
                direction += forward;
            }
            if (input.IsKeyDown('S'))
            {
                direction -= forward;
            }
            if (input.IsKeyDown('D'))
            {
                direction += right;
            }
            if (input.IsKeyDown('A'))
            {
                direction -= right;
            }
            if (input.IsKeyDown('E'))
            {
                direction += up;
            }
            if (input.IsKeyDown('Q'))
            {
                direction -= up;
            }

            // 斜めでも速さが変わらないよう、長さを 1 にそろえる。何も押していなければ 0 のまま
            direction = XMVector3Normalize(direction);

            const float speed = input.IsKeyDown(VK_SHIFT) ? kMoveSpeed * kFastMultiplier : kMoveSpeed;
            const XMVECTOR position = XMLoadFloat3(&camera.m_position) + direction * (speed * deltaTime);
            XMStoreFloat3(&camera.m_position, position);
        }
    }

    void EditorCameraController::Update(const Input& input, float deltaTime, Camera& camera)
    {
        // 右ボタンを押していない間は動かさない
        if (!input.IsKeyDown(VK_RBUTTON))
        {
            return;
        }

        Look(input, camera);
        Move(input, deltaTime, camera);
    }
}
