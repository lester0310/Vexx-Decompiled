// Vexx (GJXP51) - Span Area 1: fn_801985e4
// Address: 0x801985E4 - 0x8019863C (size 0x58)
// Symbol: PointIsInFluidRegion__13CPlayerObjectCFRC7vector3 (PointIsInFluidRegion__13CPlayerObjectCFRC7vector3)

extern "C" {
int PointIsWithinSameFluidRegionAsPlayer__13CPlayerObjectCFRC7vector3(void* self, const void* pos);
void* FluidRegionContaining__6CLevelCFRC7vector3(void* level, const void* pos);

int PointIsInFluidRegion__13CPlayerObjectCFRC7vector3(void* self, const void* pos) {
    int state = PointIsWithinSameFluidRegionAsPlayer__13CPlayerObjectCFRC7vector3(self, pos);
    int result = 0;
    if (state || FluidRegionContaining__6CLevelCFRC7vector3(*(void**)((char*)self + 0x58), pos)) {
        result = 1;
    }
    return result;
}
}
