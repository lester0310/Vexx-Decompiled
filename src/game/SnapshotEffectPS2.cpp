// Vexx (GJXP51) - CSnapshotEffectPS2: draws a picture of the screen
// Range: 0x801F43F8 - 0x801F47A8 (944 bytes, 11 functions). INFERRED: the file name, from the class.
// Built with -mps-float. Owns .rodata 0x80287FB8-0x8028805C, so the constants must stay literals.
#include "game/minigame_decls.hpp"

extern "C" {
extern const char __vt__18CSnapshotEffectPS2[];  // the method table of CSnapshotEffectPS2
SnapshotEffect* __ct__18CSnapshotEffectPS2FP8x_bitmap(SnapshotEffect* self, ScreenBitmap* bitmap);
void __ct__15CSnapshotEffectFP8x_bitmap(SnapshotEffect* self, ScreenBitmap* bitmap);
void __dt__15CSnapshotEffectFv(SnapshotEffect* self, int mode);
void GXTexModeSync();

// Strings of the inline functions in x_debug.hpp, not used in this build
extern const char lbl_80287FB8[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80287FE4[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80288000[] = "Filename not saved in release builds.";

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
SnapshotEffect* Alloc__15CSnapshotEffectFP8x_bitmap(ScreenBitmap* bitmap) {
    return __ct__18CSnapshotEffectPS2FP8x_bitmap(static_cast<SnapshotEffect*>(operator new(1296)), bitmap);
}

// 0x801F467C (20 bytes): the size of the picture
void fn_801F467C(int* width, int* height) {
    *width = 640;
    *height = 480;
}

// 0x801F4690 (8 bytes)
int sym_CSnapshotEffect_InTextureRender() {
    return 0;
}

// String of the inline functions that wait for a resource, not used in this build
extern const char lbl_80288030[] = "Blocking on an async load for CRC=%x.\n";

// 0x801F4698 (60 bytes)
SnapshotEffect* __ct__18CSnapshotEffectPS2FP8x_bitmap(SnapshotEffect* self, ScreenBitmap* bitmap) {
    __ct__15CSnapshotEffectFP8x_bitmap(self, bitmap);
    self->table = __vt__18CSnapshotEffectPS2;
    return self;
}

// 0x801F46D4 (48 bytes)
void __dt__18CSnapshotEffectPS2Fv(SnapshotEffect* self, int mode) {
    self->table = __vt__18CSnapshotEffectPS2;
    __dt__15CSnapshotEffectFv(self, mode);
}

void PreRender__18CSnapshotEffectPS2Fv() {}
void PostRender__18CSnapshotEffectPS2Fv() {}
void SetTextureForRender__18CSnapshotEffectPS2FP8x_bitmap() {}

// 0x801F4710 (152 bytes): the screen has changed, so the next effect needs a new copy.
void FinishUsingMaterial__18CSnapshotEffectPS2Fv() {
    ScreenCopies::Get()->isCurrent = 0;
    ENG_SetAlphaBlendEnable__Fi(0);
    beginMaterials();
    GXSetBlendMode(1, 4, 5, 0);
    GXTexModeSync();
}
}

// Strings of the inline functions in x_debug.hpp, not used in this build
extern "C" {
extern const char lbl_8028805C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80288088[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802880A4[] = "Filename not saved in release builds.";
extern const char lbl_802880CC[] = "Blocking on an async load for CRC=%x.\n";
extern const float lbl_802880F4 = 0.0f;
}
