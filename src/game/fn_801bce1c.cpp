// Vexx (GJXP51) - Span Area 1: fn_801bce1c
// Address: 0x801BCE1C - 0x801BCEA8 (size 0x8C)
// Symbol: Make__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFPCcPCcPCc (Make__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFPCcPCcPCc)

typedef unsigned int size_t;

extern "C" {
extern void* __vt__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith;
extern void* __vt__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith;
extern const float lbl_80282D10;

void* __nw__FUi(size_t);
void __ct__17CBaseShadowWraithFPCcPCcPCc(void*, void*, void*, void*);
void __ct__17safe_ptr_6CActor_FP6CActor(void*, void*);

void* Make__Q36Bosses15CBaseNormalYabu17CYabuShadowWraithFPCcPCcPCc(void* arg1, void* arg2, void* arg3) {
    char* obj = (char*)__nw__FUi(1448);
    __ct__17CBaseShadowWraithFPCcPCcPCc(obj, arg1, arg2, arg3);
    *(void**)(obj + 608) = &__vt__Q36Bosses15CBaseNormalYabu21CBaseYabuShadowWraith;
    __ct__17safe_ptr_6CActor_FP6CActor(obj + 1432, 0);
    *(void**)(obj + 608) = &__vt__Q36Bosses15CBaseNormalYabu17CYabuShadowWraith;
    *(int*)(obj + 1444) = 1;
    float zero = lbl_80282D10;
    *(float*)(obj + 1104) = zero;
    *(float*)(obj + 1108) = zero;
    return obj;
}
}
