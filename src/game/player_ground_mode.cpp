#include "game/player.hpp"

struct Stepper {
    int unknown0;
    int m_isActive;
};

static inline Stepper* StepperOf(const CActorSpecialties* specialties) { return reinterpret_cast<Stepper*>(specialties->m_stepper); }

int CPlayerObject::InGroundWalkingMode() const {
    bool no_spec = (m_specialties.Get() == 0);
    Stepper* g = 0;
    if (!no_spec) {
        g = StepperOf(m_specialties.Get());
    }
    if (g != 0) {
        Stepper* g2 = 0;
        if (!no_spec) {
            g2 = StepperOf(m_specialties.Get());
        }
        if (g2->m_isActive != 0) {
            return 1;
        }
    }
    int mode = (m_mode.Get() != 0) ? m_mode->m_current : 0;
    return mode == 0x18;
}
