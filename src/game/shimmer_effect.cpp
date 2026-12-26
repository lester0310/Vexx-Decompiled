// Vexx (GJXP51) - Shimmer effect
// Range: 0x801F4284 - 0x801F43CC (328 bytes, 3 functions)
// Built with -mps-float.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F4284 (64 bytes)
int Alloc__14CShimmerEffectFP6CLevelP8x_bitmap(int argument0, int argument1) {
    Result___nw__FUi* value1c = static_cast<Result___nw__FUi*>(operator new(56));
    return sym_ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap(reinterpret_cast<Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap*>(value1c), argument0, argument1);
}

// 0x801F42C4 (128 bytes)
int sym_ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap(Argument0___ct__17CShimmerEffectPS2FP6CLevelP8x_bitmap* argument0, int argument1, int argument2) {
    sym_ct__14CShimmerEffectFP6CLevelP8x_bitmap(argument0, argument1, argument2);
    argument0->field32 = reinterpret_cast<int>(&__vt__17CShimmerEffectPS2);
    x_printf__FPCce(lbl_80287F18);
    if (lbl_802A7E40 == 0) {
        FrameStore_Create__Fv();
    }
    FrameStore_AddUser__FPv(lbl_802A7E40);
    if (lbl_802A7E40 == 0) {
        FrameStore_Create__Fv();
    }
    FrameStore_AddAuxUser__FPv(lbl_802A7E40);
    return reinterpret_cast<int>(argument0);
}

// 0x801F4344 (136 bytes)
void __dt__17CShimmerEffectPS2Fv(Argument0_fn_801F4344* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&__vt__17CShimmerEffectPS2);
    if (lbl_802A7E40 == 0) {
        FrameStore_Create__Fv();
    }
    FrameStore_Release__FPv(lbl_802A7E40);
    if (lbl_802A7E40 == 0) {
        FrameStore_Create__Fv();
    }
    FrameStore_ReleaseAux__FPv(lbl_802A7E40);
    x_printf__FPCce(lbl_80287F30);
    __dt__14CShimmerEffectFv(argument0, argument1);
}
}
