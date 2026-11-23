// Vexx (GJXP51) - Span Area 1: fn_801985e4
// Address: 0x801985E4 - 0x8019863C (size 0x58)
// Symbol: fn_801985E4 (fn_801985E4)

extern "C" {
int fn_8018409C(void* self, const void* pos);
void* FluidRegionContaining__6CLevelCFRC7vector3(void* level, const void* pos);

int fn_801985E4(void* self, const void* pos) {
    int state = fn_8018409C(self, pos);
    int result = 0;
    if (state || FluidRegionContaining__6CLevelCFRC7vector3(*(void**)((char*)self + 0x58), pos)) {
        result = 1;
    }
    return result;
}
}
