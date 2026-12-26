// Vexx (GJXP51) - Snapshot effect: first function
// Range: 0x801F43CC - 0x801F43F8 (44 bytes, 1 function)
// Built with -mps-float.
#include "game/minigame_decls.hpp"

extern "C" {
// 0x801F43CC (44 bytes)
void PreRender__17CShimmerEffectPS2Fv(SnapshotEffect* self) {
    PreRender__14CShimmerEffectFv(self);
    // INFERRED: nothing reads this. Retail keeps self after the call, so something here used it and was compiled away. Snap__18CSnapshotEffectPS2Fv makes the
    // same choice (Onto).
    ScreenLevel* level = self->level ? self->level : screenEffects->level;
}
}
