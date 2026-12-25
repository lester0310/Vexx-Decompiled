// 0x80193748 (0x90 bytes)

#include "game/player.hpp"

extern "C" {
extern const float lbl_802A7A3C;
extern const float lbl_8027CCEC;
extern const float lbl_8027CCF0;

}

void CPlayerObject::IdleSetup(CActor& actor) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    self->SetStepping(1, lbl_802A7A3C, lbl_802A7A3C);
    self->unknown2808 = lbl_8027CCEC;
    if (self->unknown2616) {
        self->PlayAnyModeAnimationFrom(self->unknown2616);
        self->m_animationMode = self->unknown2616;
        self->unknown2616 = 0;
    }
    self->SetTwitchAnimTimer();
    self->unknown2624 = 0;
    self->unknown2628 = lbl_8027CCF0;
    self->ZeroPitchAndRoll();
}
