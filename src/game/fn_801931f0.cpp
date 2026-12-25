// Vexx (GJXP51) - Span Area 1: fn_801931f0
// Address: 0x801931F0 - 0x801931FC (size 0xC)
// Symbol: PrivateModeTable__13CPlayerObjectFv (PrivateModeTable__13CPlayerObjectFv)

#include "game/player.hpp"

extern "C" {
extern const CActorModeInfo m_ModeTable__13CPlayerObject[];

}

const CActorModeInfo* CPlayerObject::PrivateModeTable() {
    return m_ModeTable__13CPlayerObject;
}
