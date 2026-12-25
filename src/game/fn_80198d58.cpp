

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF7C;
extern const float lbl_802A7AA8;
extern const vector3 lbl_8031E434;
}

static inline void SetVelocity(CPlayerObject* p, const vector3& v) {
    if (p->m_physics == 0)
        p->AddPhysics();
    p->m_physics->m_velocity = v;
}

void CPlayerObject::ClimbDownSetup(CActor& actor) {
    CPlayerObject* player = static_cast<CPlayerObject*>(&actor);
    SetVelocity(player, vector3(lbl_8027CF7C, lbl_802A7AA8, lbl_8027CF7C));
    player->unknown14328[0] = 0;
    char* base = reinterpret_cast<char*>(player) + 0xF68;
    *(int*)(base + 0x54) = 0;
    player->unknown14304 = lbl_8031E434;
}
