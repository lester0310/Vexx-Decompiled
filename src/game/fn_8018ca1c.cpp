// ActualLeaningSpineBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4i (3024 B), bone callback in the CPlayerObject family
// (PS2 name suggestion: CPlayerObject::ActualLeaningSpineBoneCallBack, low).
// Inverts the orientation (translation cleared) into the matrix at
// this+0xEB8, builds a roll about the bone's forward axis (angle this+0x3868)
// and a tilt about the horizontal axis of the smoothed normal at this+0x3858
// (angle -this+0x3864), both in that local frame, and stores
// base * (tilt * roll) at this+0xEB8. Twin of ActualLeaningRootBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4i (same inlines).
//
// Owns .rodata 0x8027C458..0x8027C46C.

#include "game/paired_matrix.hpp"
#include "game/player.hpp"

static inline const matrix4& GetBone(CPlayerObject* player) {
    if (player->m_oldParts) {
        CActor* parent = player->m_parent;
        player->RecomputeMatrices(parent ? parent->Refresh() : 0);
        player->m_oldParts = 0;
    }
    return player->m_objectToWorld;
}

inline matrix4 operator*(const matrix4& a, const matrix4& b) { return MultiplyAffine(a, b); }

const matrix4* CPlayerObject::ActualLeaningSpineBoneCallBack(const matrix4* orient, const matrix4* base, int) {
    matrix4 rotation = *orient;
    rotation.ClearTranslation();
    m_boneMatrix = rotation;
    bool inverted = m_boneMatrix.InvertSRT();

    matrix4 roll;
    roll.Identity();
    vector3 v(0.0f, 0.0f, 1.0f);
    v = GetBone(this).TransformNoTranslate(v);
    v = m_boneMatrix * v;
    Normalize(v);
    roll.SetupAxisRotate(unknown14440, v);

    vector3 n = unknown14424;
    matrix4 tilt;
    tilt.Identity();
    v.Set(-n.z, 0.0f, n.x);
    v = m_boneMatrix * v;
    Normalize(v);
    tilt.SetupAxisRotate(-unknown14436, v);
    tilt = tilt * roll;

    m_boneMatrix = *base;
    m_boneMatrix = m_boneMatrix * tilt;
    return &m_boneMatrix;
}
