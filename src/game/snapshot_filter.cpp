// Vexx (GJXP51) - Snapshot effect
// Range: 0x801F43F8 - 0x801F4698 (672 bytes, 5 functions)
// Built with -mps-float. Owns .rodata 0x80288028-0x80288030, so the constants must stay literals.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F43F8 (272 bytes)
void SetupToUseMaterial__18CSnapshotEffectPS2Fv() {
    beginMaterials();
    GXSetNumTevStages(1);
    GXLoadTexObj(ScreenCopies::Get()->Screen(), 0);
    GXSetNumTexGens(1);
    GXSetTexCoordGen2(0, 1, 4, 60, 0, 125);
    GXSetTevOrder(0, 0, 0, 255);
    GXSetTevOp(0, 3);
    GXSetBlendMode(1, 1, 0, 3);
    ENG_SetAlphaBlendEnable__Fi(1);
}

// 0x801F4508 (316 bytes)
void fn_801F4508(SnapshotEffect* self) {
    if (ScreenCopies::Get()->isCurrent)
        return;
    fn_800137F8(1, 1, 0, 1.0f, 1.0f, 0, 1, 0, 1, 0, 1);
    ScreenCamera* source = self->Source();
    ScreenLevel* level = self->Onto();
    if (level && source)
        level->Render(source);
    fn_801F6988(ScreenCopies::Get(), 1, 0, 0, 1, 0);
    ScreenCopies::Get()->isCurrent = 1;
}

// 0x801F4644 (56 bytes)
int Alloc__15CSnapshotEffectFP8x_bitmap(int argument0) {
    Result___nw__FUi* value18 = static_cast<Result___nw__FUi*>(operator new(1296));
    return __ct__18CSnapshotEffectPS2FP8x_bitmap(value18, argument0);
}

// 0x801F467C (20 bytes)
void fn_801F467C(Argument0_fn_801F467C* argument0, Argument1_fn_801F467C* argument1) {
    argument0->field0 = 640;
    argument1->field0 = 480;
}

// 0x801F4690 (8 bytes)
int sym_CSnapshotEffect_InTextureRender() {
    return 0;
}
}
