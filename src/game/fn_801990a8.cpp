#include "game/player.hpp"

extern "C" {
extern const float lbl_802A7AB0;

}

void CPlayerObject::MonkeyBarForwardAdvance(CActor& actor, float arg) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    char stack_pad[6];
    (void)stack_pad;
    CPlayerClimb* sub = &self->m_climb;
    if (sub->CheckHandsAreNotTooFarApartReleaseIfTheyAre() == 0 && self->CheckForDropFromWall() == 0) {
        float val = lbl_802A7AB0;
        self->m_climb.unknown9804 = val;
        *(float*)(reinterpret_cast<char*>(self) + 0x36c0) = val;
        sub->MonkeyBarForwardAdvance();
        self->CalculateDesiredChangeInYawScreenRelative();
        self->TurnPlayerWhileMonkeybarClimbing(arg);
    }
}
