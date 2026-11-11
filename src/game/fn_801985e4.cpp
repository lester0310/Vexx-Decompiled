extern "C" {
int fn_8018409C(void* self);
void* FluidRegionContaining__6CLevelCFRC7vector3(void* level, const void* pos);
int fn_801985E4(void* self, const void* pos) {
    int state = fn_8018409C(self);
    int result = 0;
    if (state || FluidRegionContaining__6CLevelCFRC7vector3(*(void**)((char*)self + 0x58), pos)) {
        result = 1;
    }
    return result;
}
}
