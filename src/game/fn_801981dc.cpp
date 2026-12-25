// Vexx GJXP51: shared-exit and call-signature recovery, 2026-11-19.

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF34;
float x_frand__Fff(float, float);

}

int CPlayerObject::BeginIdleTwitchAnim(float dt) {
    if (unknown620 != 0 && static_cast<unsigned int>(m_animationMode) <= 1) {
        float v = m_twitchAnimTimer - dt;
        m_twitchAnimTimer = v;
        if (v <= lbl_8027CF34) {
            int state = GetRandomIdleTwitchAnimMode();
            m_animationMode = state;
            PlayAnyModeAnimationFrom(m_animationMode);
            m_interests.m_isActive = 0;
            m_twitchAnimTimer =
                x_frand__Fff(m_parameters.fMinTimeBetweenIdleTwitches, m_parameters.fMaxTimeBetweenIdleTwitches);
        }
    }
    return 0;
}
