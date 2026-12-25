// Offsets are from the GameCube player object; the mode and tuning names
// remain provisional. Mode 3 selects the second set of swimming parameters.

#include "game/player.hpp"

float CPlayerObject::SwimForceScale() {
    int mode = m_powerup;
    float divisor = m_parameters.fMaxUnderwaterSwimForce;
    if (mode == 3)
        divisor = m_parameters.fPowerupMaxUnderwaterSwimForce;
    return m_swimForce / divisor;
}

float CPlayerObject::SwimmingTurnRate() {
    int mode = m_powerup;
    bool isMode3 = (mode == 3);
    float lower = m_parameters.fUnderwaterTurnRate;
    if (isMode3)
        lower = m_parameters.fPowerupUnderwaterTurnRate;
    float upper = m_parameters.fUnderwaterMaxTurnRate;
    if (isMode3)
        upper = m_parameters.fPowerupUnderwaterMaxTurnRate;
    float diff = upper - lower;
    float divisor = m_parameters.fMaxUnderwaterSwimForce;
    if (isMode3)
        divisor = m_parameters.fPowerupMaxUnderwaterSwimForce;
    float scale = m_swimForce / divisor;
    return lower + scale * diff;
}
