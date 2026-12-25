// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF38;

}

int CPlayerObject::TestForJoystickDirectionSnap() const {
    float dot = m_heading.Dot(unknown1484);
    int res = 0;
    if (dot < lbl_8027CF38) {
        res = 1;
    }
    return res;
}
