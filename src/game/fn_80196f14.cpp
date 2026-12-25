// Vexx (GJXP51) - Span Area 1: fn_80196f14
// Address: 0x80196F14 - 0x80196F7C (size 0x68)
// Symbol: SetModeData__13CPlayerObjectFPC20PlayerModeDataStruct (SetModeData__13CPlayerObjectFPC20PlayerModeDataStruct)

#include "game/player.hpp"

extern "C" {
extern float lbl_802A7A40;
void fn_80197548(CPlayerObject* self, float val);

}

void CPlayerObject::SetModeData(const PlayerModeDataStruct* param) {
    if (m_powerup == 2) {
        fn_80197548(this, lbl_802A7A40 * m_parameters.fStoneGravityScale);
    } else {
        fn_80197548(this, param->m_gravity);
    }
    m_physics->m_friction = param->m_friction;
}
