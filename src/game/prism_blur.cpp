// Vexx (GJXP51) - Prism edged blur effect
// Range: 0x801F2440 - 0x801F259C (348 bytes, 6 functions)
// Built with -mps-float.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F2440 (40 bytes)
int Alloc__31CPrismEdgedBlurFullscreenEffectFv() {
    Result___nw__FUi* value10 = static_cast<Result___nw__FUi*>(operator new(60));
    return __ct__34CPrismEdgedBlurFullscreenEffectPS2Fv(reinterpret_cast<Argument0_fn_801F2468*>(value10));
}

// 0x801F2468 (120 bytes)
int __ct__34CPrismEdgedBlurFullscreenEffectPS2Fv(Argument0_fn_801F2468* argument0) {
    __ct__31CPrismEdgedBlurFullscreenEffectFv(argument0);
    argument0->field56 = 0;
    argument0->field32 = reinterpret_cast<int>(&__vt__34CPrismEdgedBlurFullscreenEffectPS2);
    x_printf__FPCce(lbl_80287CE8);
    argument0->field40 = ENG_GetRenderTarget__Fv();
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F6D4C(lbl_802A7E40);
    return reinterpret_cast<int>(argument0);
}

// 0x801F24E0 (112 bytes)
void __dt__34CPrismEdgedBlurFullscreenEffectPS2Fv(Argument0_fn_801F24E0* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&__vt__34CPrismEdgedBlurFullscreenEffectPS2);
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    fn_801F59DC(lbl_802A7E40);
    x_printf__FPCce(lbl_80287D08);
    __dt__31CPrismEdgedBlurFullscreenEffectFv(argument0, argument1);
}

// 0x801F2550 (32 bytes)
void PreRender__34CPrismEdgedBlurFullscreenEffectPS2Fv(Argument0_fn_801F2550* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    argument0->field36 = argument0->field36 + 1;
}

// 0x801F2570 (40 bytes)
void PostRender__34CPrismEdgedBlurFullscreenEffectPS2Fv(Argument0_fn_801F2570* argument0) {
    if (static_cast<unsigned int>(argument0->field8 - 1) > 1) {
        return;
    }
    if (argument0->field36 <= 0) {
        return;
    }
    argument0->field36 = argument0->field36 - 1;
}

// 0x801F2598 (4 bytes)
void fn_801F2598() {
}
}
