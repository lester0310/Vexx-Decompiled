#include "game/player.hpp"

class CWallClimber {
public:
    char unknown0[40];
    ActorRef m_carrier;  // 40. INFERRED: the name
};

CActor* CPlayerObject::CheckForSpecialCarrier() const {
    CActorMode* sub = m_mode.Get();
    int mode = 0;
    if (sub != 0) {
        mode = sub->m_current;
    }
    switch (mode) {
    case 0x26:
    case 0x27:
    case 0x28:
    case 0x29:
        return m_grip.m_left;

    case 0x49:
    case 0x4a:
    case 0x4b:
        return m_pole;

    case 0x4c:
        return m_pole;

    case 0x50:
        return m_pole;

    case 0x2a:
    case 0x2c:
    case 0x2d:
    case 0x2e:
    case 0x2f:
    case 0x31:
    case 0x33:
    case 0x34:
    case 0x35: {
        CWallClimber* ptr = m_leftClimber;
        return ptr->m_carrier.Get();
    }

    default:
        return 0;
    }
}
