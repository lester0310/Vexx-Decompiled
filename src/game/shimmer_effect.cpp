// Vexx (GJXP51) - CShimmerEffectPS2: the heat haze of the console; shimmer_effect_draw.cpp draws it
// Range: 0x801F4284 - 0x801F43CC (328 bytes, 3 functions)
// Built with -mps-float.
#include "game/shimmer_effect_class.hpp"

// 0x801F4284 (64 bytes)
CShimmerEffect* CShimmerEffect::Alloc(ScreenLevel* level, EffectBitmap* bitmap) { return new CShimmerEffectPS2(level, bitmap); }

// 0x801F42C4 (128 bytes)
CShimmerEffectPS2::CShimmerEffectPS2(ScreenLevel* level, EffectBitmap* bitmap) : CShimmerEffect(level, bitmap) {
    x_printf__FPCce(lbl_80287F18);
    FrameStore_AddUser__FPv(ScreenCopies::Get());
    FrameStore_AddAuxUser__FPv(ScreenCopies::Get());
}

// 0x801F4344 (136 bytes)
CShimmerEffectPS2::~CShimmerEffectPS2() {
    FrameStore_Release__FPv(ScreenCopies::Get());
    FrameStore_ReleaseAux__FPv(ScreenCopies::Get());
    x_printf__FPCce(lbl_80287F30);
}
