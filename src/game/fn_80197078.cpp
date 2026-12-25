// Vexx (GJXP51) - Span Area 1: SurfaceIsWall__13CPlayerObjectCF7vector3
// Address: 0x80197078 - 0x801970A8 (size 0x30)
// Symbol: SurfaceIsWall__13CPlayerObjectCF7vector3 (SurfaceIsWall__13CPlayerObjectCF7vector3)

#include "game/player.hpp"

extern "C" {
extern const float lbl_8027CEA4;
extern const float fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;

}

int CPlayerObject::SurfaceIsWall(vector3 entry) const {
    float value = entry.y;
    if (value < lbl_8027CEA4)
        value = -value;
    return value < fPLAYER_MIN_WALL_SLOPE_NORMAL_Y;
}
