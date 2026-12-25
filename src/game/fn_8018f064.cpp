// Vexx (GJXP51) - Span Area 1: fn_8018f064
// Address: 0x8018F064 - 0x8018F14C (size 0xE8)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027C4C4;
extern const float lbl_8027C4C8;

int JustStarted__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);

}

static inline void SetVelocity(CActor* actor, const vector3& velocity) {
    if (actor->m_physics == 0)
        actor->AddPhysics();
    actor->m_physics->m_velocity = velocity;
}

int CPlayerObject::CheckForDropFromWall() {
    if (JustStarted__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(unknown1328, 1)) {
        float f = m_parameters.unknown808;
        unknown14336 = f;
        unknown644 = lbl_8027C4C4;

        SetVelocity(this, BackwardInWorld() * lbl_8027C4C8);

        SetMode(30);
        return 1;
    }
    return 0;
}
