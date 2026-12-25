// Vexx (GJXP51) - Span Area 1: fn_80194a64

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CD64;
extern const float lbl_8027CD68;

}

void CPlayerObject::PoleClimbOnExit(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    vector3 pos = self->m_position;
    pos.y += lbl_8027CD64;
    self->SetPosition(pos);
    if (self->GetBlendedCamera() != 0) {
        *(float*)((char*)self->GetBlendedCamera() + 0x528) = lbl_8027CD68;
    }
}
