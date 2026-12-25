// Vexx (GJXP51) - Span Area 1: fn_80196d00
// Address: 0x80196D00 - 0x80196D18 (size 0x18)
// Symbol: PoleTopExtent__13CPlayerObjectFP6CActor (PoleTopExtent__13CPlayerObjectFP6CActor)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CE94;
}

float CPlayerObject::PoleTopExtent(CActor* entry) {
    return entry->m_position.y +
        entry->m_scale.y * lbl_8027CE94;
}
