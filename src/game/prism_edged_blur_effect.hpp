#ifndef GAME_PRISM_EDGED_BLUR_EFFECT_HPP
#define GAME_PRISM_EDGED_BLUR_EFFECT_HPP
// CPrismEdgedBlurFullscreenEffect: the picture with blurred, colored edges. PrismEdgedBlurFullscreenEffect.cpp writes the class table.
#pragma interface
#include "game/materials_effects_types.hpp"
#pragma interface

struct CPrismEdgedBlurFullscreenEffect : CFullscreenEffect {
    int depth;                  // 36
    x_bitmap* oldTarget;        // 40
    float red, green, blue;     // 44
    CPrismEdgedBlurFullscreenEffect();
    ~CPrismEdgedBlurFullscreenEffect();
    void PreRender();
    void PostRender();
    void Display();
    void Clear();
};

#endif
