#include "game/player.hpp"

extern "C" {
extern const float lbl_8027A590;
extern const float lbl_8027A594;

void UseUnderwaterSwimCam__13CJinxedCameraFi(void*, int);
void* FluidRegionContaining__6CLevelCFRC7vector3(void*, const vector3&);

// 0x801787B0: ExitWater__13CPlayerObjectFv
}

void CPlayerObject::ExitWater() {
    if (m_powerup == 2)
        return;
    if (unknown3144 != 0)
        return;

    radian3 angles = m_rotation.Angles();
    angles.x = lbl_8027A590;
    angles.z = lbl_8027A590;
    SetRotations(angles);

    if (GetJinxedCamera() != 0)
        UseUnderwaterSwimCam__13CJinxedCameraFi(GetJinxedCamera(), 0);

    if (m_powerup == 3) {
        SetMode(70);
    } else {
        vector3 pos = m_position;
        pos.y = pos.y - lbl_8027A594;
        if (FluidRegionContaining__6CLevelCFRC7vector3(m_level, pos) != 0)
            SetMode(63);
        else
            SetMode(1);
    }
}
