// Vexx (GJXP51) - Motion blur effect
// Range: 0x801F18B4 - 0x801F1A6C (440 bytes, 6 functions)
// Built with -mps-float.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F18B4 (120 bytes)
int __ct__30CMotionBlurFullscreenEffectPS2Fv(Argument0_fn_801F18B4* argument0) {
    __ct__27CMotionBlurFullscreenEffectFv(argument0);
    argument0->field48 = 0;
    argument0->field32 = reinterpret_cast<int>(&__vt__30CMotionBlurFullscreenEffectPS2);
    x_printf__FPCce(lbl_80287BF8);
    argument0->field40 = ENG_GetRenderTarget__Fv();
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D4C(lbl_802A7E40);
    return reinterpret_cast<int>(argument0);
}

// 0x801F192C (136 bytes)
void __dt__30CMotionBlurFullscreenEffectPS2Fv(Argument0_fn_801F192C* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&__vt__30CMotionBlurFullscreenEffectPS2);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    lbl_802A7E40->field36 = 0;
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(lbl_802A7E40);
    x_printf__FPCce(lbl_80287C14);
    __dt__27CMotionBlurFullscreenEffectFv(argument0, argument1);
}

// 0x801F19B4 (80 bytes)
void Set__30CMotionBlurFullscreenEffectPS2FQ315CPostProcessing7CEffect11EffectState(Argument0_fn_801F19B4* argument0, int argument1) {
    argument0->field8 = argument1;
    if (argument1 == 0) {
        if (lbl_802A7E40 == 0) {
            fn_801F6D08();
        }
        lbl_802A7E40->field36 = argument1;
    }
}

// 0x801F1A04 (60 bytes)
void PreRender__30CMotionBlurFullscreenEffectPS2Fv(Argument0_fn_801F1A04* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 == 0) {
        argument0->field48 = _s_pPostProcessing__15CPostProcessing->field64;
    }
    argument0->field36 = argument0->field36 + 1;
}

// 0x801F1A40 (40 bytes)
void PostRender__30CMotionBlurFullscreenEffectPS2Fv(Argument0_fn_801F1A40* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 <= 0) {
        return;
    }
    argument0->field36 = argument0->field36 - 1;
}

// 0x801F1A68 (4 bytes)
void Clear__30CMotionBlurFullscreenEffectPS2Fv() {
}
}
