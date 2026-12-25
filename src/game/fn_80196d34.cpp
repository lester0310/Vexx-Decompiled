// Vexx (GJXP51) - Span Area 1: fn_80196d34

#include "game/player.hpp"

extern "C" {
extern float lbl_8031E3AC;
extern const float lbl_8027CE9C;
extern const float fPLAYER_COLL_SPHERE_FEET_RADIUS;

}

float CPlayerObject::DistanceFromRootToBottomOfFeet() const {
    float f = lbl_8031E3AC;
    if (f < lbl_8027CE9C) {
        f = -f;
    }
    return f + fPLAYER_COLL_SPHERE_FEET_RADIUS;
}
