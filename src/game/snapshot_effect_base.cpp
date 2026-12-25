// Vexx (GJXP51) - Screen effects: base object and end of the pass
// Range: 0x801F4698 - 0x801F47A8 (272 bytes, 6 functions). Owns .rodata 0x80288058-0x8028805C.
#include "game/world_effects_front.hpp"
#include "game/platform_game_varargs.hpp"

extern "C" {
int __ct__18CSnapshotEffectPS2FP8x_bitmap(Argument0_fn_801F4698* argument0, int argument1) {
    __ct__15CSnapshotEffectFP8x_bitmap(argument0, argument1);
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1710);
    return reinterpret_cast<int>(argument0);
}

void __dt__18CSnapshotEffectPS2Fv(Argument0_fn_801F46D4* argument0, int argument1) {
    argument0->field32 = reinterpret_cast<int>(&lbl_802D1710);
    __dt__15CSnapshotEffectFv(argument0, argument1);
}

void PreRender__18CSnapshotEffectPS2Fv() {
}

void PostRender__18CSnapshotEffectPS2Fv() {
}

void SetTextureForRender__18CSnapshotEffectPS2FP8x_bitmap() {
}

void FinishUsingMaterial__18CSnapshotEffectPS2Fv() {
    if (lbl_802A7E40 == 0) {
        fn_801F6D08();
    }
    lbl_802A7E40->field36 = 0;
    ENG_SetAlphaBlendEnable__Fi(0);
    _g_pMaterialManager->Slot10(_g_pMaterialManager->field12496, 0, 0, 0.0f);
    GXSetBlendMode(1, 4, 5, 0);
    GXTexModeSync();
}
}
