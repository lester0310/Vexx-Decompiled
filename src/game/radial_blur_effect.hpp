#ifndef GAME_RADIAL_BLUR_EFFECT_HPP
#define GAME_RADIAL_BLUR_EFFECT_HPP
// CRadialBlurFullscreenEffect: the picture is blurred away from the middle. RadialBlurFullscreenEffect.cpp writes the class table.
#pragma interface
#include "game/materials_effects_types.hpp"
#pragma interface

struct CRadialBlurFullscreenEffect : CFullscreenEffect {
    int depth;                  // 36
    x_bitmap* oldTarget;        // 40
    float red, green, blue;     // 44
    CRadialBlurFullscreenEffect();
    ~CRadialBlurFullscreenEffect();
    void PreRender();
    void PostRender();
    void Display();
    void Clear();
};

#endif
