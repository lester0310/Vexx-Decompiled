// CActor: position, rotation, orientation and scale.
#include "game/actor.hpp"

extern const float lbl_80267C3C, lbl_80267C40, lbl_80267C44;
extern "C" const float& max__H1Zf_5x_stdRCX01T1_RCX01(const float&, const float&);

inline float clampScale(const float& value, float minimum) {
    return max__H1Zf_5x_stdRCX01T1_RCX01(value, minimum);
}

void CActor::fn_800D2B60(float x, float y, float z) {
    m_oldParts |= kMoved;
    m_position.Set(x, y, z);
    SetGridPlacements();
}

void CActor::SetPosition(const vector3& position) {
    m_oldParts |= kMoved;
    m_position = position;
    SetGridPlacements();
}

vector3 CActor::fn_800D2BEC() const {
    vector3 result = m_position;
    result.y += m_height * fn_800D2394()->y;
    return result;
}

void CActor::SetRotations(float x, float y, float z) {
    m_rotation.EditAngles().Set(x, y, z);
    m_oldParts |= kRotated;
}

void CActor::SetRotations(const radian3& angles) {
    m_rotation.EditAngles() = angles;
    m_oldParts |= kRotated;
}

void CActor::SetOrientation(const radian3& angles) {
    m_orientation = angles;
    m_oldParts |= kOriented;
}

void CActor::GetUnscaledWorldDirection(vector3& direction) const {
    if (m_oldParts) {
        RecomputeMatrices(m_parent ? m_parent->Refresh() : 0);
        m_oldParts = 0;
    }
    const matrix4& matrix = m_objectToWorld;
    if (m_matrixParts & kScaled) {
        direction.x /= m_scale.x;
        direction.y /= m_scale.y;
        direction.z /= m_scale.z;
    }
    float x = direction.x, y = direction.y, z = direction.z;
    direction.x = matrix.M[0][0] * x + matrix.M[1][0] * y + matrix.M[2][0] * z;
    direction.y = matrix.M[0][1] * x + matrix.M[1][1] * y + matrix.M[2][1] * z;
    direction.z = matrix.M[0][2] * x + matrix.M[1][2] * y + matrix.M[2][2] * z;
}

void CActor::GetRotations(radian3* angles) const {
    *angles = m_rotation.Angles();
}

void CActor::SetRotation(const quaternion& rotation) {
    m_rotation.Set(rotation);
    m_oldParts |= kRotated;
}

void CActor::ResetScale() {
    m_scale.Set(lbl_80267C3C, lbl_80267C3C, lbl_80267C3C);
    m_oldParts |= kScaled;
    RefreshWorldSphere();
}

void CActor::SetScale(float x, float y, float z) {
    m_scale.x = clampScale(x, lbl_80267C40);
    m_scale.y = clampScale(y, lbl_80267C40);
    m_scale.z = clampScale(z, lbl_80267C40);
    m_oldParts |= kScaled;
    RefreshWorldSphere();
}

void CActor::SetScale(const vector3& scale) {
    m_scale.x = clampScale(scale.x, lbl_80267C44);
    m_scale.y = clampScale(scale.y, lbl_80267C44);
    m_scale.z = clampScale(scale.z, lbl_80267C44);
    m_oldParts |= kScaled;
    RefreshWorldSphere();
}
