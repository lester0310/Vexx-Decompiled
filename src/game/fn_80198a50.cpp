

#include "game/player.hpp"

extern "C" {
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
extern float fPLAYER_COLL_SPHERE_HEAD_RADIUS;
extern float lbl_8027CF74;

}

void CPlayerObject::ClimbExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->m_climb.m_isClimbing = 0;
    self->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;

    CCollisionGeometry* limb = self->m_collision.Get();
    CCollisionPart** table = limb->m_parts.m_first;
    CCollisionPart* obj = table[2];
    obj->SetRadius(fPLAYER_COLL_SPHERE_HEAD_RADIUS);

    self->m_cliffGrabDelay = lbl_8027CF74;
}
