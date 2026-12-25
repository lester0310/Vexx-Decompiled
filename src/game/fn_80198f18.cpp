

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CF88;

}

static inline void Set(vector3& to, vector3 from) { to = from; }

void CPlayerObject::ClimbLeap(vector3 dir) {
    Set(m_climb.m_leapVelocity, WorldDirection(dir));
    unknown2668 = 4;
    m_cliffGrabDelay = lbl_8027CF88;

    SetMode(47);
}
