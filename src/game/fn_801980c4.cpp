

#include "game/player.hpp"

extern "C" {
extern float lbl_8027CF18;        // non-const -> emits second lfs f0 at 0x44
extern const float lbl_8027CF1C;
extern const float lbl_8027CF20;
extern const float fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;

}

float CPlayerObject::RunningUphill() const {
    float ret = lbl_8027CF18;
    const char* phys = *(const char* const*)(&m_physics);
    vector3 vel = phys ? *(const vector3*)(phys + 0x1C) : CActor::m_ZeroVector;
    vel.y = lbl_8027CF18;

    if (unknown2124 != 0 && vel.LengthSquared() > lbl_8027CF1C)
    {
        float val = m_moveDirection.y;
        if (val > lbl_8027CF20)
        {
            ret = val / fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;
        }
    }
    return ret;
}
