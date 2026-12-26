// Vexx (GJXP51) - CMotionBlurFullscreenEffect: 0x8007B214 - 0x8007B340
// INFERRED: the file name, from the class.
#include "game/materials_effects_types.hpp"

extern "C" {
void fn_80006328(int, int, int);
extern const char* s_pClassname__27CMotionBlurFullscreenEffect;    // the name of the effect
}

// The class table is linked from the retail data section, not emitted here.
#pragma interface
struct CMotionBlurFullscreenEffect : CFullscreenEffect {
    int depth;              // 36
    int unknown40;          // 40
    float amount;           // 44
    CMotionBlurFullscreenEffect();
    ~CMotionBlurFullscreenEffect();
    void PreRender();
    void PostRender();
    void Set(int state_);
    void Display();
    void Clear();
};

// 0x8007B214
CMotionBlurFullscreenEffect::CMotionBlurFullscreenEffect()
    : CFullscreenEffect(s_pClassname__27CMotionBlurFullscreenEffect), depth(0), unknown40(0), amount(0.64f) {}

// 0x8007B270
CMotionBlurFullscreenEffect::~CMotionBlurFullscreenEffect() {}

// 0x8007B2A0
void CMotionBlurFullscreenEffect::Set(int state_) {
    state = state_;
    if (isActive())
        fn_80006328(1, 0, 1);
    else
        fn_80006328(1, 1, 1);
}

// 0x8007B2F0
void CMotionBlurFullscreenEffect::PreRender() {
    if (isActive())
        ++depth;
}

// 0x8007B310
void CMotionBlurFullscreenEffect::PostRender() {
    if (isActive() && depth > 0)
        --depth;
}

// 0x8007B338
void CMotionBlurFullscreenEffect::Display() {}

// 0x8007B33C
void CMotionBlurFullscreenEffect::Clear() {}
