// Vexx (GJXP51) - Span Area 1: fn_801931e4
// Address: 0x801931E4 - 0x801931F0 (size 0xC)
// Symbol: ModeTable__13CPlayerObjectCFv (ModeTable__13CPlayerObjectCFv)

#include "game/player.hpp"

extern "C" {
extern const CActorModeInfo m_ModeTable__13CPlayerObject[];

}

const CActorModeInfo* CPlayerObject::ModeTable() const {
    return m_ModeTable__13CPlayerObject;
}
