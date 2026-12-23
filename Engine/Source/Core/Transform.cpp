#include "Core/Transform.h"

namespace Shakunage
{
    DirectX::XMMATRIX Transform::CalculateWorldMatrix() const
    {
        const DirectX::XMMATRIX scale = DirectX::XMMatrixScaling(m_scale.x, m_scale.y, m_scale.z);
        const DirectX::XMMATRIX rotation = DirectX::XMMatrixRotationRollPitchYaw(
            m_rotation.x,
            m_rotation.y,
            m_rotation.z);
        const DirectX::XMMATRIX translation = DirectX::XMMatrixTranslation(
            m_position.x,
            m_position.y,
            m_position.z);

        // 左から順に効く。その場で大きさを変えて回してから、最後に動かす
        return scale * rotation * translation;
    }
}
