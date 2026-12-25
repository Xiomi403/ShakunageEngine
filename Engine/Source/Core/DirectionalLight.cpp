#include "Core/DirectionalLight.h"

namespace Shakunage
{
    DirectX::XMVECTOR DirectionalLight::CalculateDirection() const
    {
        // 何も回していないときの前の向きを、光の向きに回す
        const DirectX::XMMATRIX rotation = DirectX::XMMatrixRotationRollPitchYaw(m_pitch, m_yaw, 0.0f);
        return DirectX::XMVector3TransformNormal(DirectX::XMVectorSet(0.0f, 0.0f, 1.0f, 0.0f), rotation);
    }
}
