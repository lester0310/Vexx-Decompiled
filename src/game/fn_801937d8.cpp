// Vexx (GJXP51) - Span Area 1: fn_801937d8
// Address: 0x801937D8 - 0x8019381C (size 0x44)
// Symbol: IdleExit__13CPlayerObjectFR6CActor (IdleExit__13CPlayerObjectFR6CActor)

#include "game/player.hpp"

extern "C" {
extern const float lbl_802A7A3C;

}

void CPlayerObject::IdleExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    float value = lbl_802A7A3C;
    self->SetStepping(0, value, value);
    self->m_interests.m_isActive = 1;
}
