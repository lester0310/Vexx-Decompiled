

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CD5C;
extern const float lbl_8027CD60;

static inline void Zero(vector3& v, float f) {
    v.z = f;
    v.y = f;
    v.x = f;
}

}

void CPlayerObject::PoleClimbOnSetup(CActor& actor) {
    CPlayerObject* p = static_cast<CPlayerObject*>(&actor);
    CActor* other = p->m_pole;
    *(vector3*)(reinterpret_cast<char*>(p) + 0x3880) = other->m_position;

    if (p->m_physics == 0)
        p->AddPhysics();
    float zero = lbl_8027CD5C;
    Zero(*(&p->m_physics->m_velocity), zero);
    Zero(*(&p->m_movement), zero);

    vector3 pos = p->m_position;
    pos.y -= lbl_8027CD60;
    p->SetPosition(pos);
}
