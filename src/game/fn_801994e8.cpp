// Vexx (GJXP51)

#include "game/player.hpp"

extern "C" {
float x_sqrt__Ff(float f);

}

float CPlayerObject::GetVelocityOverrideRemaining() const {
    return m_velocityOverride.Length();
}
