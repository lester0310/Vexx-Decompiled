

#include "game/player.hpp"

extern "C" {
extern const vector3 lbl_8031E428;
extern const float lbl_8027CF70;
}

static inline void Zero(vector3& v, float f) {
    v.z = f;
    v.y = f;
    v.x = f;
}

void CPlayerObject::ClimbIdleSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb* base = &player->m_climb;
    player->unknown14304 = lbl_8031E428;
    base->m_isClimbing = 1;

    if (player->m_physics == 0)
        player->AddPhysics();
    float zero = lbl_8027CF70;
    Zero(*(&player->m_physics->m_velocity), zero);
    Zero(*(&player->m_movement), zero);
    player->m_movingHand = 2;
    base->m_handPositionSlot = base->GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(46));
}
