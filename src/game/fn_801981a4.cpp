// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
float x_frand__Fff(float a, float b);

}

void CPlayerObject::SetTwitchAnimTimer() {
    m_twitchAnimTimer = x_frand__Fff(m_parameters.fMinTimeBetweenIdleTwitches, m_parameters.fMaxTimeBetweenIdleTwitches);
}
