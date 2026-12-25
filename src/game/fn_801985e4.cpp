// Vexx (GJXP51) - Span Area 1: fn_801985e4
// Address: 0x801985E4 - 0x8019863C (size 0x58)
// Symbol: PointIsInFluidRegion__13CPlayerObjectCFRC7vector3 (PointIsInFluidRegion__13CPlayerObjectCFRC7vector3)

#include "game/player.hpp"

extern "C" {
void* FluidRegionContaining__6CLevelCFRC7vector3(void* level, const void* pos);

}

int CPlayerObject::PointIsInFluidRegion(const vector3& pos) const {
    int state = PointIsWithinSameFluidRegionAsPlayer(pos);
    int result = 0;
    if (state || FluidRegionContaining__6CLevelCFRC7vector3(m_level, &pos)) {
        result = 1;
    }
    return result;
}
