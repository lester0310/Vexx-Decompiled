

#include "game/player.hpp"

extern "C" {
extern const vector3 lbl_8031E440;
extern const float lbl_8027CF94;

static inline void Zero(vector3& v, float f) {
    v.z = f;
    v.y = f;
    v.x = f;
}

}

void CPlayerObject::MonkeyBarForwardExit(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    CPlayerClimb* base = &player->m_climb;
    player->unknown14304 = lbl_8031E440;
    base->m_isClimbing = 1;

    if (player->m_physics == 0)
        player->AddPhysics();
    float zero = lbl_8027CF94;
    Zero(*(&player->m_physics->m_velocity), zero);
    Zero(*(&player->m_movement), zero);
    player->m_movingHand = 2;
    int res = base->GetClimbHandPosSlotFromMode(static_cast<eMascotAIMode>(52));
    base->m_handPositionSlot = res;
*(int*)(base->unknown88) = 1;
player->unknown3036 = 0;
}
