// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
int IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(void*, int);

}

int CPlayerObject::ModeAfterSkidComplete() {
    if (IsActive__68CJoystickHandler_13CPlayerObject_Q213CPlayerObject13ePlayerAction_i_CFQ213CPlayerObject13ePlayerAction(unknown1328, 7) == 0) {
        return 1;
    }
    return 0x18;
}
