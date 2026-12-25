// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF10;
extern const float lbl_8027CF14;

}

void CPlayerObject::PauseDrowningTimer(int flag) {
    if (flag) {
        m_drowningRate = lbl_8027CF10;
        return;
    }
    m_drowningRate = lbl_8027CF14;
}
