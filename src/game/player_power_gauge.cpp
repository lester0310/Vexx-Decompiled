// 0x80188774: Reset and initialise the player suit transform energy gauge

#include "game/player.hpp"

extern "C" {
extern const float fPLAYER_COLL_SPHERE_HEAD_RADIUS;
extern vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;

void fn_800D1EE8(void *self, unsigned int flags);
}

void CPlayerObject::LedgeShimmyExit(CActor& actor) {
    CPlayerObject* object = static_cast<CPlayerObject*>(&actor);

    object->unknown2664 = 0;
    object->m_movingHand = 2;
    fn_800D1EE8(object, object->m_settings | 0x1C);

    CPlayerClimb* gauge = &object->m_climb;
    gauge->m_isClimbing = 0;
    float level = fPLAYER_COLL_SPHERE_HEAD_RADIUS;

    CCollisionGeometry* limb = object->m_collision.Get();
    CCollisionPart** table = limb->m_parts.m_first;
    CCollisionPart* sub = table[2];
    sub->SetRadius(level);

    object->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_DEFAULT;
}
