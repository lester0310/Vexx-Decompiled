#include "game/player.hpp"

extern "C" {
extern const float lbl_8027BF18;
void AddFloatingPhysics__6CActor(void*);

}

void CPlayerObject::GivePowerup(CPlayerObject::PlayerPowerupType arg) {
    m_powerup = arg;
    if (arg == 2) {
        CFloatingPhysics* phys = m_floatingPhysics.Get();
        float v1;
        if (phys != 0) {
            v1 = phys->m_density;
        } else {
            v1 = lbl_8027BF18;
        }
        unknown2224[0] = v1;

        phys = m_floatingPhysics.Get();
        float v2;
        if (phys != 0) {
            v2 = phys->m_area;
        } else {
            v2 = lbl_8027BF18;
        }
        unknown2224[1] = v2;

        if (m_floatingPhysics.Get() == 0) {
            AddFloatingPhysics__6CActor(this);
        }
        m_floatingPhysics->m_density = m_parameters.fStoneDensity;

        if (m_floatingPhysics.Get() == 0) {
            AddFloatingPhysics__6CActor(this);
        }
        m_floatingPhysics->m_area = m_parameters.fStoneDrag;
    }
}
