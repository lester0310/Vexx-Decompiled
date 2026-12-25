// Vexx (GJXP51) - Span Area 1: fn_80198e40
// Address: 0x80198E40 - 0x80198EB4 (size 0x74)
// Symbol: ClimbLeapAnticipateAdvance__13CPlayerObjectFR6CActorf (fn_80198e40)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF84;

}

void CPlayerObject::ClimbLeapAnticipateAdvance(CActor& actor, float time) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    CMesh* r = self->Mesh();
    if (r->GetAnimReachedEnd() != 0) {
        float f = lbl_8027CF84;
        self->m_cliffGrabDelay = f;
        self->SetMode(0x30);
    }
}
