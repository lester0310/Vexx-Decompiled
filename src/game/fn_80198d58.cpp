

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF7C;
extern const float fPLAYER_CLIMB_DOWN_VELOCITY;
extern const vector3 fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_UP;
}

static inline void SetVelocity(CPlayerObject* p, const vector3& v) {
    if (p->m_physics == 0)
        p->AddPhysics();
    p->m_physics->m_velocity = v;
}

void CPlayerObject::ClimbDownSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    SetVelocity(player, vector3(lbl_8027CF7C, fPLAYER_CLIMB_DOWN_VELOCITY, lbl_8027CF7C));
    player->unknown14328[0] = 0;
    char* base = reinterpret_cast<char*>(player) + 0xF68;
    *(int*)(base + 0x54) = 0;
    player->unknown14304 = fPLAYER_POS_RELATIVE_TO_HAND_MIDPOINT_CLIMB_UP;
}
