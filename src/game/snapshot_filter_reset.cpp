// Vexx (GJXP51) - CShimmerEffectPS2::PreRender
// Range: 0x801F43CC - 0x801F43F8 (44 bytes, 1 function)
// Built with -mps-float.
#include "game/shimmer_effect_class.hpp"

// 0x801F43CC (44 bytes)
void CShimmerEffectPS2::PreRender() {
    CShimmerEffect::PreRender();
    // INFERRED: nothing reads this. Retail keeps the object after the call, so something here used it and was compiled away.
    // The two drawing functions make the same choice (Onto).
    ScreenLevel* level = m_level ? m_level : screenEffects->level;
}
