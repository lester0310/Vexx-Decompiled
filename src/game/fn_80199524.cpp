// Vexx (GJXP51) - Span Area 1: ShouldBeCarriedBy__13CPlayerObjectCFRC6CActorRC10CCollision
// Address: 0x80199524 - 0x801995AC (size 0x88)
// Symbol: ShouldBeCarriedBy__13CPlayerObjectCFRC6CActorRC10CCollision

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CFB0;

}

int CPlayerObject::ShouldBeCarriedBy(const CActor& p2, const CCollision& obj) const {
    int ret = 0;
    if (CActor::ShouldBeCarriedBy(p2, obj) != 0)
    {
        if (obj.m_sourcePart == 0)
        {
            CCollisionGeometry* a4 = m_collision.Get();
            CCollisionPart** c = a4->m_parts.m_first;
            char* node = *(char**)c;
            float f13 = m_position.y;
            float f10 = obj.m_contact.m_touchPoint.y;
            float prod = *(float*)(node + 0x2C) * lbl_8027CFB0;
            float f12 = *(float*)(node + 0x8);
            if (f10 < (f13 + f12) - prod)
            {
                ret = 1;
            }
        }
    }
    return ret;
}
