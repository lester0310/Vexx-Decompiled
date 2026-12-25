// IdentityBoneCallBack__13CPlayerObjectFPC7matrix4PC7matrix4RC7vector3iPv (1092 B), bone callback in the CPlayerObject damage family
// (PS2 name suggestion: CPlayerObject::IdentityBoneCallBack).
// Builds two bone matrices through a virtual call, strips their translation,
// inverts the second with matrix4::InvertSRT (x_files/x_math_m4_inline.hpp,
// determinant cofactors kept in locals as Vexx's copy does) and stores
// inv(m2) * m1 at this+3768. The 0.0f/0.0001f/1.0f pool owns
// .rodata 0x8027C240..0x8027C24C.

#include "game/paired_matrix.hpp"
#include "game/player.hpp"

const matrix4* CPlayerObject::IdentityBoneCallBack(const matrix4*, const matrix4*, const vector3&, int bone, void* data) {
    CPlayerObject* player = static_cast<CPlayerObject*>(data);
    matrix4 m1;
    matrix4 m2;
    player->m_geometry->GetBindMatrix(bone, m1);
    player->m_geometry->GetBindMatrix(4, m2);
    m1.ClearTranslation();
    m2.ClearTranslation();
    m2.InvertSRT();
    m1 = MultiplyAffine(m2, m1);
    return &(player->m_boneMatrix = m1);
}
