#include "game/player.hpp"

extern "C" {
void fn_80180E90(CPlayerObject*);
}

int CPlayerObject::AttemptToHandleButtonPress(int action) {
    int ret = 0;
    bool enabled = (m_allowedActions & (1 << action)) != 0;
    if (enabled) {
        switch (action) {
        case 0:
            ret = AttemptToHandleJumpButtonPress();
            break;
        case 1:
            ret = AttemptToHandleActionButtonPress();
            break;
        case 2:
            ret = AttemptToHandleUppercut();
            break;
        case 3:
            ret = AttemptToHandlePulseJump();
            break;
        case 7:
            ret = AttemptToHandleCrouchButtonPress();
            break;
        case 9:
            ret = AttemptToHandleFlareKick();
            break;
        case 10:
            ret = AttemptToHandleSwanDive();
            break;
        case 13:
            ret = AttemptToHandleMightyGauntlets();
            break;
        case 11:
            fn_80180E90(this);
            ret = 1;
            break;
        }
    }
    return ret;
}
