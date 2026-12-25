

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A2F8;

static inline void Zero(vector3& v, float f) {
    v.z = f;
    v.y = f;
    v.x = f;
}

}

static inline vector3 TopOf(CPlayerObject* player, CActor* pole) {
    vector3 top = pole->m_position;
    top.y = player->PoleTopExtent(pole);
    top.y += player->DistanceFromRootToBottomOfFeet();
    return top;
}

static inline void Place(CPlayerObject* player, vector3 position) { player->SetPosition(position); }

void CPlayerObject::PoleSitSetup(CActor& actor) {
    CPlayerObject* p = static_cast<CPlayerObject*>(&actor);
    Place(p, TopOf(p, p->m_pole));

    if (p->m_physics == 0)
        p->AddPhysics();
    float zero = lbl_8027A2F8;
    Zero(*(&p->m_physics->m_velocity), zero);
    Zero(*(&p->m_movement), zero);

    p->m_poleYaw = p->ComputeRelativeToPoleYaw(p->m_pole);
}

extern "C" {
}
