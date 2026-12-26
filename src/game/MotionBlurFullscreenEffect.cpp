// Vexx (GJXP51) - CMotionBlurFullscreenEffect: 0x8007B214 - 0x8007B340
// INFERRED: the file name, from the class.
#include "game/materials_effects_types.hpp"

// No code of the game reads these
extern "C" {
extern const char lbl_8026178C[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_802617B8[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_802617D4[] = "Filename not saved in release builds.";
extern const char lbl_802617FC[] = "MotionBlurFullscreenEffect";
extern const char lbl_80261818[] = "Blocking on an async load for CRC=%x.\n";
}

extern "C" {
void ENG_SetClearBufferAtBeginRenderMode__Fiii(int, int, int);
// The original tools aligned each data section to 8 bytes, ours only to 4; the attribute gives the retail address. A port can drop it.
const char *s_pClassname__27CMotionBlurFullscreenEffect __attribute__((aligned(8))) = lbl_802617FC;    // the name of the effect
}

// The class table is linked from the retail data section, not emitted here.
#pragma implementation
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
        ENG_SetClearBufferAtBeginRenderMode__Fiii(1, 0, 1);
    else
        ENG_SetClearBufferAtBeginRenderMode__Fiii(1, 1, 1);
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

// Strings of the inline functions in x_debug.hpp, not used in this build. No code reads them: they are of two source files
// between this one and PrismEdgedBlurFullscreenEffect.cpp that left no code
extern const char lbl_80261844[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80261870[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_8026188C[] = "Filename not saved in release builds.";
extern const char lbl_802618B4[] = "Blocking on an async load for CRC=%x.\n";
extern const char lbl_802618DC[] = "C:/Projects/NewTech/TNT/x_files/x_debug.hpp";
extern const char lbl_80261908[] = "OS HALTED in DebugHalt()\n";
extern const char lbl_80261924[] = "Filename not saved in release builds.";
extern const char lbl_8026194C[] = "Blocking on an async load for CRC=%x.\n";
