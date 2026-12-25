// 0x8018455C: Detach carried object upon taking damage or entering water

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C1C8;
extern const float lbl_8027C1CC;
extern float lbl_8031E3A8[];

void FloatBlend__FffRffi(float*, int, float, float, float);

}

void CPlayerObject::ManageSinkingIntoGroundState() {
    CCollisionPart* part = m_collision.Get()->m_parts.m_first[0];
    float height = part->m_info.m_position.y;

    bool damaged = false;
    if (unknown2124 != 0) {
        const CCollision::CFace* carrier = m_ground.m_face;
        if (carrier != 0 && (carrier->m_flags & 0x80) != 0) {
            damaged = true;
        }
    }

    if (damaged) {
        if (height < lbl_8027C1C8) {
            float blended;
            FloatBlend__FffRffi(&blended, 1, height, lbl_8027C1C8, lbl_8027C1CC);
            part->m_info.m_position.y = blended;
        }
    } else if (height > lbl_8031E3A8[1]) {
        part->m_info.m_position = *(vector3*)lbl_8031E3A8;
    }
}
