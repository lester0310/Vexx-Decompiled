// Vexx (GJXP51) - Span Area 1: fn_80196d18
// Address: 0x80196D18 - 0x80196D34 (size 0x1C)
// Symbol: PoleBottomExtent__13CPlayerObjectFP6CActor (PoleBottomExtent__13CPlayerObjectFP6CActor)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CE98;
}

float CPlayerObject::PoleBottomExtent(CActor* entry) {
    return entry->m_position.y -
        entry->m_scale.y * lbl_8027CE98;
}
