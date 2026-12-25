#include "Core/Camera.h"

namespace Shakunage
{
    DirectX::XMVECTOR Camera::CalculateForward() const
    {
        // 何も回していないときの前の向きを、カメラの向きに回す
        const DirectX::XMMATRIX rotation = DirectX::XMMatrixRotationRollPitchYaw(m_pitch, m_yaw, 0.0f);
        return DirectX::XMVector3TransformNormal(DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f), rotation);
    }

    DirectX::XMVECTOR Camera::CalculateRight() const
    {
        // 何も回していないときの右の向きを、カメラの向きに回す
        const DirectX::XMMATRIX rotation = DirectX::XMMatrixRotationRollPitchYaw(m_pitch, m_yaw, 0.0f);
        return DirectX::XMVector3TransformNormal(DirectX::XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f), rotation);
    }

    DirectX::XMMATRIX Camera::CalculateViewMatrix() const
    {
        // カメラの位置・前の向き・上の向きから作る
        return DirectX::XMMatrixLookToLH(
            DirectX::XMLoadFloat3(&m_position),
            CalculateForward(),
            DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
    }

    DirectX::XMMATRIX Camera::CalculateProjectionMatrix(float aspectRatio) const
    {
        return DirectX::XMMatrixPerspectiveFovLH(m_fieldOfView, aspectRatio, m_nearClip, m_farClip);
    }
}
