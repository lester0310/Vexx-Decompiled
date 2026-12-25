

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A560;
extern const float lbl_8027A564;
int fn_8017FD6C(CPlayerObject*);
void AddFloatingPhysics__6CActor(void*);

}

void CPlayerObject::HandleDeath() {
    SetMode(fn_8017FD6C(this));

    CActorMode* p = m_mode.Get();
    bool missing = p == 0;
    int first = missing ? 0 : p->m_current;
    if (first == 119) {
        m_oldParts |= 2;
        radian3& angles = m_rotation.EditAngles();
        m_isDead = 1;
        angles.x = lbl_8027A560;
    } else {
        int second = missing ? 0 : p->m_current;
        if (second == 120) {
            if (m_floatingPhysics.Get() == 0) AddFloatingPhysics__6CActor(this);
            m_floatingPhysics->m_density = lbl_8027A564;
            if (m_floatingPhysics.Get() == 0) AddFloatingPhysics__6CActor(this);
            m_floatingPhysics->unknown8[1] = lbl_8027A560;
        }
    }
    p = m_mode.Get();
    bool valid = p != 0;
    if (valid) p->m_isLocked = 1;
    CActor::HandleDeath();
}
