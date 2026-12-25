// Vexx (GJXP51) - Radial blur effect
// Range: 0x801F30B4 - 0x801F3208 (340 bytes, 6 functions)
// Built with -mps-float.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F30B4 (40 bytes)
int Alloc__27CRadialBlurFullscreenEffectFv() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(56));
    return __ct__30CRadialBlurFullscreenEffectPS2Fv(reinterpret_cast<Argument0_fn_801F30DC*>(value10));
}

// 0x801F30DC (112 bytes)
int __ct__30CRadialBlurFullscreenEffectPS2Fv(Argument0_fn_801F30DC* argument0) {
    __ct__27CRadialBlurFullscreenEffectFv(argument0);
    argument0->field32 = reinterpret_cast<int>(&__vt__30CRadialBlurFullscreenEffectPS2);
    x_printf__FPCce(lbl_80287E08);
    argument0->field40 = ENG_GetRenderTarget__Fv();
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D4C(lbl_802A7E40);
    return reinterpret_cast<int>(argument0);
}

// 0x801F314C (112 bytes)
void __dt__30CRadialBlurFullscreenEffectPS2Fv(Argument0_fn_801F314C* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&__vt__30CRadialBlurFullscreenEffectPS2);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(lbl_802A7E40);
    x_printf__FPCce(lbl_80287E24);
    __dt__27CRadialBlurFullscreenEffectFv(argument0, argument1);
}

// 0x801F31BC (32 bytes)
void PreRender__30CRadialBlurFullscreenEffectPS2Fv(Argument0_fn_801F31BC* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    argument0->field36 = argument0->field36 + 1;
}

// 0x801F31DC (40 bytes)
void PostRender__30CRadialBlurFullscreenEffectPS2Fv(Argument0_fn_801F31DC* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 <= 0) {
        return;
    }
    argument0->field36 = argument0->field36 - 1;
}

// 0x801F3204 (4 bytes)
void fn_801F3204() {
}
}
