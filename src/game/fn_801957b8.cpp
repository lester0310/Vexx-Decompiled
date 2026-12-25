// Vexx (GJXP51) - Span Area 1: fn_801957b8
// Address: 0x801957B8 - 0x80195830 (size 0x78)
// Symbol: PutHeartInGateAdvance__13CPlayerObjectFR6CActorf (PutHeartInGateAdvance__13CPlayerObjectFR6CActorf)

#include "game/player.hpp"

extern "C" {
void Release__6CActorFv(void* actor);

}

void CPlayerObject::PutHeartInGateAdvance(CActor& actor, float) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (self->m_animationHasEnded == 0) {
        return;
    }

    Release__6CActorFv(self);

    CActorMode* physics = self->m_mode.Get();
    int hasPhys = (physics != 0);
    if (hasPhys) {
        *(int*)((char*)physics + 0x24) = 0;
    }

    self->SetMode(1);
}
