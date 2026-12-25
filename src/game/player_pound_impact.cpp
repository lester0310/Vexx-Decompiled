#include "game/player.hpp"

extern "C" {
extern const float lbl_8027BF14; // 0.0f

void ActivateTimeWarp__6CLevelFfff(void* level, float a, float b, float c);
void AddFloatingPhysics__6CActor(void* self);

static inline CFloatingPhysics* EnsureFloatingPhysics(CPlayerObject* self) {
    if (self->m_floatingPhysics.Get() == 0)
        AddFloatingPhysics__6CActor(self);
    return self->m_floatingPhysics.Get();
}

}

void CPlayerObject::LoseCurrentPowerup() {
    switch (m_powerup) {
    case 1:
        ActivateTimeWarp__6CLevelFfff(m_level, 0.0f, 0.0f, 0.0f);
        break;
    case 2:
        EnsureFloatingPhysics(this)->m_density = unknown2224[0];
        EnsureFloatingPhysics(this)->m_area = unknown2224[1];
        break;
    case 3:
        break;
    }

    m_powerup = 0;
    m_privateSettings &= ~0x01000000U;
}
