// Vexx (GJXP51) - Span Area 1: fn_80193ad4
// Address: 0x80193AD4 - 0x80193B74 (size 0xA0)
// Symbol: SkidAdvance__13CPlayerObjectFR6CActorf (SkidAdvance__13CPlayerObjectFR6CActorf)

#include "game/player.hpp"

extern "C" {
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void *subobject, int mode);

}

void CPlayerObject::CrouchedIdleAdvance(CActor& actor, float elapsed) {
    CPlayerObject* self = static_cast<CPlayerObject*>(&actor);
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(self->unknown1328, 7) == 0 && self->CanStandFromCrouch()) {
        self->SetMode(1);
        return;
    }

    if (self->unknown2124 == 0)
        self->Fall(1);
    else
        self->ReduceVelocity(elapsed);
}
