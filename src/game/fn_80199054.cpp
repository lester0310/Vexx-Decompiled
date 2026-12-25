// Vexx (GJXP51)

#include "game/player.hpp"

int CPlayerObject::IsCollisionClimbable(const CCollision& r4) const {
    CMaterial* r9 = r4.m_material;
    if (r9 != 0) {
        int r0 = r9->m_flags;
        int flag = 1;
        if ((r0 & 1) == 0) flag = 0;
        if (flag != 0) return 1;
    }
    const CCollision::CFace* face = r4.m_face;
    if (face != 0) {
        if (reinterpret_cast<const unsigned char*>(face)[25] & 4)
            return 1;
    }
    return 0;
}
